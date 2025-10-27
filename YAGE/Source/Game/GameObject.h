#pragma once
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <unordered_map>
#include <typeindex>
#include <type_traits>
#include <limits>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "Graphics/Mesh.h"
#include "Transform.h"
#include "Game/IComponent.h"
#include "Utils/TemplateUtils.h"

namespace YAGE::Extends::Components {
class Camera;  // Camera 前向声明
class Light;
}  // namespace YAGE::Extends::Components

namespace YAGE::Game {
using Extends::Components::Light;
using Game::IComponent;
using Game::Transform;
using std::numeric_limits;
using std::shared_ptr;
using std::string;
using std::type_index;
using std::unique_ptr;
using std::unordered_map;
using std::vector;
using std::weak_ptr;

class Scene;  // 前向声明 Scene

enum class RenderEffect {
    none,
    outline,
    skybox,
    modelInstance,  //实例化渲染
    postProcessing, // 后处理，仅用于主相机
};

enum class RenderMask : uint32_t {
    none = 0,
    debug = 1 << 0,  // 调试渲染
    light = 1 << 1,  // 光源
};
inline RenderMask operator|(RenderMask lhs, RenderMask rhs) {
    return static_cast<RenderMask>(static_cast<uint32_t>(lhs) | static_cast<uint32_t>(rhs));
}
inline RenderMask operator&(RenderMask lhs, RenderMask rhs) {
    return static_cast<RenderMask>(static_cast<uint32_t>(lhs) & static_cast<uint32_t>(rhs));
}
inline RenderMask& operator|=(RenderMask& lhs, RenderMask rhs) {
    lhs = lhs | rhs;
    return lhs;
}
inline RenderMask& operator&=(RenderMask& lhs, RenderMask rhs) {
    lhs = lhs & rhs;
    return lhs;
}

class GameObject final
{
    friend class Scene;  // 允许 GameEngine 访问 GameObject 的私有成员

    bool                              m_active = true;
    shared_ptr<Graphics::Mesh>        m_mesh{};  // 网格，可以为空
    Transform                         m_transform;
    vector<unique_ptr<IComponent>>    m_components{};    // 组件列表
    unordered_map<type_index, size_t> m_componentMap{};  // 每种组件只能持有一个

    RenderEffect m_renderEffect = RenderEffect::none;  // 渲染效果
    RenderMask m_renderMask = RenderMask::none;  // 渲染掩码

    /* 这里拷贝控制没设为 private，允许其他代码构建 GameObject 但注意一定要移动到 Scene 上 */
public:
    GameObject();
    GameObject(shared_ptr<Graphics::Mesh> mesh);
    ~GameObject() = default;
    GameObject(GameObject&& other) noexcept;
    GameObject& operator=(GameObject&& other) noexcept;
    GameObject(const GameObject&)            = delete;
    GameObject& operator=(const GameObject&) = delete;

    const string& name() const {
        return m_transform.name();
    }
    shared_ptr<Graphics::Mesh> mesh() const {
        return m_mesh;
    }
    RenderEffect renderEffect() const {
        if (m_renderEffect != RenderEffect::none) return m_renderEffect;
        auto parent = m_transform.parent();
        if (parent) {
            return parent->gameObject()->renderEffect();
        } else {
            return m_renderEffect;
        }
    }
    void renderEffect(RenderEffect renderEffect) {
        m_renderEffect = renderEffect;
    }
    void setRenderMask(RenderMask mask) {
        m_renderMask = m_renderMask | mask;
    }
    void clearRenderMask() {
        m_renderMask = RenderMask::none;
    }
    bool hasRenderMask(RenderMask mask) const {
        return (m_renderMask & mask) != RenderMask::none;
    }
    void mesh(shared_ptr<Graphics::Mesh> mesh) {
        m_mesh = std::move(mesh);
    }
    Transform& transform() {
        return m_transform;
    }

    /*====-------------- Scene --------------====*/
public:
    Scene* scene() const;

    static void destroy(GameObject* gameObject);
    static void destroy(IComponent* component);
    static GameObject*
    instantiate(const std::string& name = "New GameObject", shared_ptr<Graphics::Mesh> mesh = nullptr);

    bool activeInHierarchy() const {
        if (!m_active) return false;  // 如果自身未激活，直接返回 false
        if (m_transform.parent()) return m_transform.parent()->gameObject()->activeInHierarchy();
        else return m_active;
    }
    bool activeSelf() const {
        return m_active;
    }
    void activeSelf(bool value) {
        if (m_active == value) return;
        bool oldActive  = activeInHierarchy();
        m_active        = value;
        bool currActive = activeInHierarchy();
        if (oldActive != currActive) {
            /* 这里要递归子 self 激活的节点，通知他们状态改变 */
            activeInHierarchy(currActive);
        }
    }

private:

    /* 该函数仅用于递归更新，不记录任何数据 */
    void activeInHierarchy(bool currActive) {
        /* 更新所有 Component */
        for (auto& component: m_components) {
            if (!component->selfEnabled()) continue;
            component->enabled(currActive, currActive);  // 激活时启用组件
        }

        /* 通知所有 activeSelf 的子节点 */
        for (Transform* child: m_transform.children()) {
            if (!child->gameObject()->activeSelf()) continue;
            child->gameObject()->activeInHierarchy(currActive);
        }
    }

    vector<IComponent*> selfDestroy();
    void                selfDestroyImpl(vector<IComponent*>& invalidComponents);

    /*====-------------- Component --------------====*/
public:
    size_t componentCount() const {
        return m_components.size();
    }

    IComponent* getComponent(type_index type) const;
    IComponent* getComponent(size_t index) const;

    template<typename T, typename... Args>
    std::enable_if_t<std::is_base_of_v<IComponent, T>, T*> addComponent(Args&&... args) {
        IComponent* ptr = getComponent<T>();
        if (ptr) return static_cast<T*>(ptr);

        // TODO == hxx 【反射】检查是否已存在 T 的父类或子类

        // 创建新组件，并添加到容器
        type_index typeIdx = type_index(typeid(T));
        T*         rawptr  = IComponent::create<T>(this, std::forward<Args>(args)...);
        m_components.push_back(unique_ptr<IComponent>(rawptr));
        m_componentMap[typeIdx] = m_components.size() - 1;
        initComponent(rawptr);
        return rawptr;
    }
    template<typename T>
    std::enable_if_t<std::is_base_of_v<IComponent, T>, T*> getComponent() const {
        type_index typeIdx = type_index(typeid(T));
        auto       it      = m_componentMap.find(typeIdx);
        if (it != m_componentMap.end()) {
            return static_cast<T*>(m_components[it->second].get());
        }
        return nullptr;
    }
    template<typename T>
    std::enable_if_t<std::is_base_of_v<IComponent, T>, size_t>
    getComponentIndex(const T* component) const {
        if (!component) return numeric_limits<size_t>::max();
        type_index typeIdx = type_index(typeid(*component));
        auto       it      = m_componentMap.find(typeIdx);
        if (it != m_componentMap.end()) {
            return it->second;  // 返回索引
        }
        return numeric_limits<size_t>::max();  // 未找到组件
    }
    template<typename Parent>
    std::enable_if_t<std::is_base_of_v<IComponent, Parent>, vector<Parent*>> getComponents() const {
        // TODO == hxx 【反射】该接口用到动态反射，能查找派生类
        return {};
    }

    void removeComponent(IComponent* component);

    void traverseComponents(
        const std::function<void(IComponent*)>& func,
        bool                                    includeInactive = false
    ) const {
        for (const auto& component: m_components) {
            if (!includeInactive && !component->enabled()) continue;
            func(component.get());
        }
    }

private:

    /* 删除组件，只允许 GameEngine 调用 */
    template<typename T>
    std::enable_if_t<std::is_base_of_v<IComponent, T>, bool> eraseComponent() {
        type_index typeIdx = type_index(typeid(T));
        return eraseComponent(typeIdx);
    }
    bool eraseComponent(IComponent* component);
    bool eraseComponent(type_index typeIdx);

    void initComponent(IComponent*);  // 模版里无法调用，这里做个转发

    /*====-------------- Rendering --------------====*/
public:
    void draw(const Transform* view, const glm::mat4& projection, const vector<Light*>& lights, bool reverseLook = false) const;
    void drawOutline(const Transform* view, const glm::mat4& projection, bool reverseLook = false) const;
    void drawInstance(const Transform* view, const glm::mat4& projection, const vector<glm::mat4>& modelMatrixs, const vector<Light*>& lights, bool reverseLook = false) const;
};

}  // namespace YAGE::Game
