#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <vector>
#include <memory>
#include <string>
#include <json.hpp>
#include <fmt/core.h>

namespace YAGE::Game {
using nlohmann::json;
using std::string;
using std::vector;
using std::weak_ptr;
using std::unique_ptr;

class GameObject;  // 前向声明，避免循环依赖

/* 仿 Unity Transform */
class Transform
{
    friend class GameObject;  // 允许 GameObject 访问私有构造函数和析构函数

    string             m_name       = "GameObject";  // 允许同名
    GameObject*        m_gameObject = nullptr;       // 由 GameObject 管理，确保有效
    Transform*         m_parent     = nullptr;       // 由树结构管理接口保证其有效性
    vector<Transform*> m_children;                   // 由树结构管理接口保证其有效性

    // Local space
    glm::vec3 m_localPosition{0.0f, 0.0f, 0.0f};
    glm::quat m_localRotation{1.0f, 0.0f, 0.0f, 0.0f};  // 单位四元数，无旋转
    glm::vec3 m_localScale{1.0f, 1.0f, 1.0f};

    // Cached matrices
    mutable glm::mat4 m_localToWorldMatrix{1.0f};  // 初始为单位矩阵
    mutable glm::mat4 m_worldToLocalMatrix{1.0f};  // 初始为单位矩阵
    mutable bool      m_dirty = true;

private:
    explicit Transform(GameObject* gameObject) {
        if (!gameObject)
            throw std::runtime_error("GameObject cannot be null.");
        m_gameObject = gameObject;
    }
    Transform(const Transform&)            = delete;  // 禁止拷贝
    Transform& operator=(const Transform&) = delete;  // 禁止拷贝
    Transform(Transform&&) noexcept;
    Transform& operator=(Transform&&) noexcept;

public:
    ~Transform();

    json toJson() const {
        json j;
        j["position"] = fmt::format("{{{:.2f},{:.2f},{:.2f}}}", m_localPosition.x, m_localPosition.y, m_localPosition.z);
        j["rotation"] = fmt::format("{{{:.2f},{:.2f},{:.2f},{:.2f}}}", m_localRotation.x, m_localRotation.y, m_localRotation.z, m_localRotation.w);
        j["scale"] = fmt::format("{{{:.2f},{:.2f},{:.2f}}}", m_localScale.x, m_localScale.y, m_localScale.z);
        return j;
    }

    /*====-------------- Transformation --------------====*/
public:
    bool dirty() const {
        return m_dirty;
    }

    /* local properties */
    const glm::vec3& localPosition() const {
        return m_localPosition;
    }
    void localPosition(const glm::vec3& position) {
        m_localPosition = position;
        markDirty();
    }
    const glm::quat& localRotation() const {
        return m_localRotation;
    }
    void localRotation(const glm::quat& rotation) {
        m_localRotation = rotation;
        markDirty();
    }
    glm::vec3 localEulerAngles() const {
        return glm::eulerAngles(m_localRotation);
    }
    void localEulerAngles(const glm::vec3& eulerAngles) { // 弧度
        m_localRotation = glm::quat(eulerAngles);
        markDirty();
    }
    const glm::vec3& localScale() const {
        return m_localScale;
    }
    void localScale(const glm::vec3& scale) {
        m_localScale = scale;
        markDirty();
    }

    /* matrix calculations */
    const glm::mat4& localToWorldMatrix() const;
    const glm::mat4& worldToLocalMatrix() const;

    glm::mat4 viewMatrix(bool reverse = false) const;

    /* world transform */
    glm::vec3 position() const;
    glm::quat rotation() const;
    glm::vec3 eulerAngles() const {
        return glm::eulerAngles(rotation());
    }
    glm::vec3 lossyScale() const;
    glm::vec3 right() const {
        return glm::normalize(glm::vec3(localToWorldMatrix()[0]));
    }
    glm::vec3 up() const {
        return glm::normalize(glm::vec3(localToWorldMatrix()[1]));
    }
    glm::vec3 forward() const {
        return glm::normalize(glm::vec3(localToWorldMatrix()[2]));
    }

    /* 移动与旋转 */
    void translate(const glm::vec3& translation);
    void rotate(const glm::quat& rotation);
    void rotateAround(const glm::vec3& axis, float angle, bool world=false);
    void lookAt(const glm::vec3& target, const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));
    void lookBack(const glm::vec3& target, const glm::vec3& up = glm::vec3(0.0f, 1.0f, 0.0f));

private:
    void updateMatrices() const;
    void markDirty() const;

    /*====-------------- Tree Management --------------====*/
public:
    GameObject* gameObject() const {
        return m_gameObject;
    }
    const string& name() const {
        return m_name;
    }
    void name(const string& newName) {
        m_name = newName;
    }
    Transform* root() const;
    Transform* parent() const;
    void       parent(Transform* parent, bool keepPosition = true);
    void       parent(Transform& parent, bool keepPosition = true);
    size_t     childCount() const;
    void       detachChildren();  // 所有子节点移动到 scene 下
    Transform* getChild(size_t index) const;
    Transform* findChild(const string& childName) const;  // 非递归子节点查找
    size_t     siblingIndex() const;                      // 获取当前 Transform 在同级中的索引
    void       siblingIndex(size_t index);                // 设置当前 Transform 在同级中的索引
    const vector<Transform*>& children() const {
        return m_children;
    }

    void moveToFirstSibling();  // 将当前 Transform 移动到同级的第一个位置
    void moveToLastSibling();   // 将当前 Transform 移动到同级的最后一个位置
    bool isDescendantOf(const Transform* target) const;

    /*====-------------- Private Utils --------------====*/
private:
    void clear() noexcept;
};

}  // namespace YAGE::Graphics
