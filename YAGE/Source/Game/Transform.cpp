#include <stdexcept>
#include <algorithm>
#include <format>
#define GLM_ENABLE_EXPERIMENTAL  // 允许使用 decompose
#include <glm/gtx/matrix_decompose.hpp>
#include "Transform.h"
#include "GameObject.h"

namespace YAGE::Game {

using namespace std;

/*====-------------- Transformation --------------====*/

Transform::~Transform() {
    // BUG hxx 销毁时报错
    if (m_parent) {
        auto& siblings = m_parent->m_children;
        auto  it       = remove(siblings.begin(), siblings.end(), this);
        assert(
            it != siblings.end() &&
            "Transform parent does not contain the Transform being "
            "destroyed."
        );
        siblings.erase(it, siblings.end());
    }
    // 没必要处理 m_children 了，如果一个 Transform 被销毁，则其子节点也必然被销毁，无须再维护
}

Transform::Transform(Transform&& other) noexcept
    : m_name(std::move(other.m_name)),
      m_gameObject(nullptr),  // 移动后持有对方的 GO 没有意义，应由 GameObject 负责设置
      m_parent(other.m_parent),
      m_children(std::move(other.m_children)),
      m_localPosition(other.m_localPosition),
      m_localRotation(other.m_localRotation),
      m_localScale(other.m_localScale),
      m_localToWorldMatrix(other.m_localToWorldMatrix),
      m_worldToLocalMatrix(other.m_worldToLocalMatrix),
      m_dirty(other.m_dirty) {
    if (m_parent) {
        auto& siblings = m_parent->m_children;
        auto  it       = find(siblings.begin(), siblings.end(), &other);
        assert(it != siblings.end() && "Transform parent does not contain the moved Transform.");
        *it = this;
    }
    if (!m_children.empty()) {
        for (Transform* child: m_children)
            child->m_parent = this;
    }
    other.clear();
}
Transform& Transform::operator=(Transform&& other) noexcept {
    if (this != &other) {
        m_name               = std::move(other.m_name);
        m_gameObject         = nullptr;
        m_parent             = other.m_parent;
        m_children           = std::move(other.m_children);
        m_localPosition      = other.m_localPosition;
        m_localRotation      = other.m_localRotation;
        m_localScale         = other.m_localScale;
        m_localToWorldMatrix = other.m_localToWorldMatrix;
        m_worldToLocalMatrix = other.m_worldToLocalMatrix;
        m_dirty              = other.m_dirty;

        if (m_parent) {
            auto& siblings = m_parent->m_children;
            auto  it       = find(siblings.begin(), siblings.end(), &other);
            assert(it != siblings.end() && "Transform parent does not contain the moved Transform.");
            *it = this;
        }
        if (!m_children.empty()) {
            for (Transform* child: m_children)
                child->m_parent = this;
        }
        other.clear();
    }
    return *this;
}

const glm::mat4& Transform::localToWorldMatrix() const {
    if (m_dirty) updateMatrices();
    return m_localToWorldMatrix;
}

const glm::mat4& Transform::worldToLocalMatrix() const {
    if (m_dirty) updateMatrices();
    return m_worldToLocalMatrix;
}

glm::mat4 Transform::viewMatrix(bool reverse) const {
    if (reverse)
        return glm::lookAt(position(), position() + forward(), up());
    else
        return glm::lookAt(position(), position() - forward(), up());
}

glm::vec3 Transform::position() const {
    return glm::vec3(localToWorldMatrix()[3]);
}

glm::quat Transform::rotation() const {
    if (m_parent) {
        return m_parent->rotation() * m_localRotation;
    }
    return m_localRotation;
}

glm::vec3 Transform::lossyScale() const {
    glm::vec3 scale, translation, skew;  // skew 是错切
    glm::vec4 perspective;
    glm::quat orientation;
    glm::decompose(localToWorldMatrix(), scale, orientation, translation, skew, perspective);
    return scale;
}

void Transform::translate(const glm::vec3& translation) {
    m_localPosition += translation;
    markDirty();
}

void Transform::rotate(const glm::quat& rotation) {
    m_localRotation = rotation * m_localRotation;
    markDirty();
}

void Transform::rotateAround(const glm::vec3& axis, float angle, bool world) {
    if (world) {
        glm::quat globalRotation = glm::angleAxis(glm::radians(angle), glm::normalize(axis));
        // 尝试获取父节点的全局旋转
        glm::quat parentWorldRotation =
            m_parent ? m_parent->rotation() : glm::quat(1.0f, 0.0f, 0.0f, 0.0f);
        // 先还原到全局旋转，然后应用 globalRotation，再回到局部旋转
        glm::quat rotationInParentSpace =
            glm::inverse(parentWorldRotation) * globalRotation * parentWorldRotation;
        m_localRotation = rotationInParentSpace * m_localRotation;
    } else {
        glm::quat rotation = glm::angleAxis(glm::radians(angle), glm::normalize(axis));
        // m_localRotation    = rotation * m_localRotation;
        m_localRotation    = m_localRotation * rotation;
    }
    markDirty();
}

// TODO == hxx 让 lookAt 支持子物体，这里 target 和 up 应该是全局坐标

void Transform::lookAt(const glm::vec3& target, const glm::vec3& up) {
    glm::vec3 direction = glm::normalize(target - position());
    // GLM 把 -z 朝向 direction，这与 forward 定义相反，所以取反一下
    m_localRotation = glm::quatLookAt(-direction, up);
    markDirty();
}
void Transform::lookBack(const glm::vec3& target, const glm::vec3& up) {
    glm::vec3 direction = glm::normalize(target - position());
    m_localRotation     = glm::quatLookAt(direction, up);
    markDirty();
}

void Transform::updateMatrices() const {
    glm::mat4 localMatrix =
        glm::translate(glm::mat4(1.0f), m_localPosition) * glm::mat4_cast(m_localRotation) *
        glm::scale(glm::mat4(1.0f), m_localScale);

    if (m_parent) {
        m_localToWorldMatrix = m_parent->localToWorldMatrix() * localMatrix;
    } else {
        m_localToWorldMatrix = localMatrix;
    }

    m_worldToLocalMatrix = glm::inverse(m_localToWorldMatrix);
    m_dirty              = false;
}

void Transform::markDirty() const {
    if (m_dirty) return;
    m_dirty = true;
    for (Transform* child: m_children) {
        child->markDirty();
    }
}

/*====-------------- Tree Management --------------====*/

Transform* Transform::root() const {
    Transform* current = const_cast<Transform*>(this);
    while (current->m_parent != nullptr) {
        current = current->m_parent;
    }
    return current;
}

Transform* Transform::parent() const {
    return m_parent;
}

void Transform::parent(Transform& newParent, bool keepPosition) {
    parent(&newParent, keepPosition);
}

void Transform::parent(Transform* newParent, bool keepPosition) {
    if (m_parent == newParent) {
        return;
    }

    // 检查结构合法性
    if (newParent && newParent->isDescendantOf(this)) {
        throw std::runtime_error("Cannot set parent to a descendant Transform.");
    }

    // Record old world transform
    glm::mat4 oldWorldMatrix = glm::mat4(1.0f);
    if (keepPosition)
        oldWorldMatrix = localToWorldMatrix();

    // Detach from old parent
    if (m_parent) {
        auto& siblings = m_parent->m_children;
        auto  it       = std::remove(siblings.begin(), siblings.end(), this);
        assert(
            it != siblings.end() &&
            "Transform parent does not contain the Transform being "
            "detached."
        );
        siblings.erase(it, siblings.end());
    }

    // Attach to new parent
    m_parent = newParent;
    if (m_parent) {
        m_parent->m_children.push_back(this);
    }

    // Keep world transform
    if (keepPosition) {
        glm::mat4 newParentWorldToLocal =
            newParent ? newParent->worldToLocalMatrix() : glm::mat4(1.0f);
        glm::mat4 newLocalMatrix = newParentWorldToLocal * oldWorldMatrix;

        glm::vec3 skew;
        glm::vec4 perspective;
        glm::decompose(
            newLocalMatrix, m_localScale, m_localRotation, m_localPosition, skew, perspective
        );
    }

    markDirty();
}

size_t Transform::childCount() const {
    return m_children.size();
}

void Transform::detachChildren() {
    for (Transform* child: m_children) {
        child->parent(nullptr);
    }
    m_children.clear();
}

Transform* Transform::getChild(size_t index) const {
    if (index >= m_children.size())
        throw std::out_of_range(
            format("Child index out of range: {} (max: {})", index, m_children.size() - 1)
        );
    return m_children[index];
}

Transform* Transform::findChild(const string& childName) const {
    for (Transform* child: m_children) {
        if (child->m_name == childName) {
            return child;
        }
    }
    return nullptr;
}

size_t Transform::siblingIndex() const {
    if (!m_parent) {
        return 0;
    }
    const auto& siblings = m_parent->m_children;
    auto        it       = std::find(siblings.begin(), siblings.end(), this);
    assert(it != siblings.end() && "Transform parent does not contain the Transform being queried.");
    return std::distance(siblings.begin(), it);
}

void Transform::siblingIndex(size_t index) {
    if (!m_parent) {
        return;
    }
    auto& siblings = m_parent->m_children;
    if (index >= siblings.size())  // clamp
        index = siblings.size() - 1;

    size_t oldIndex = siblingIndex();
    if (oldIndex == index) return;
    siblings.erase(siblings.begin() + oldIndex);
    siblings.insert(siblings.begin() + index, this);
}

void Transform::moveToFirstSibling() {
    siblingIndex(0);
}

void Transform::moveToLastSibling() {
    if (m_parent) {
        siblingIndex(m_parent->childCount() - 1);
    }
}

bool Transform::isDescendantOf(const Transform* target) const {
    if (!target) return false;
    for (const Transform* p = m_parent; p != nullptr; p = p->m_parent) {
        if (p == target) return true;
    }
    return false;
}

void Transform::clear() noexcept {
    m_gameObject = nullptr;
    m_parent     = nullptr;
}

}  // namespace YAGE::Game
