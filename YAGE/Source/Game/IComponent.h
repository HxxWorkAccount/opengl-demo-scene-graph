#pragma once
#include <utility>
#include <memory>
#include <typeindex>
#include <type_traits>
#include <json.hpp>
#include "Game/Transform.h"

namespace YAGE::Game {
class GameObject;
class Scene;
}  // namespace YAGE::Game

namespace YAGE::Game {
using std::type_index;
using nlohmann::json;

// TODO == hxx 【反射】安装 Refureku，在 addComponent 接口通过反射避免同时存在父子组件（兄弟组件是允许的）
enum class ComponentState {
    none,
    destroyed,
    didAwake,
    didEnable,
    didStart,
};

class IComponent
{
    friend class Game::Scene;
    friend class Game::GameObject;

    ComponentState m_state      = ComponentState::none;  // 初始化状态
    bool           m_enabled    = true;
    GameObject*    m_gameObject = nullptr;

protected:
    IComponent(GameObject* gameObject, bool enable = true)
        : m_gameObject(gameObject), m_enabled(enable) { }

    template<typename T, typename... Args>
    static std::enable_if_t<
        std::is_base_of_v<IComponent, T> && !std::is_same_v<IComponent, std::remove_cv_t<T>>,
        T*>
    create(Args&&... args) {
        T* component = new T(std::forward<Args>(args)...);
        return component;
    }

public:
    virtual ~IComponent() = default; /* 理论上不应该重写析构函数，用 onDestroy */

    virtual std::pair<type_index, json> toJson() const;

    /*====-------------- Events --------------====*/
    // 以下函数由 Scene 负责调用
private:
    void doAwake();
    void enableAndStart();
    void doStart();
    void doUpdate() {
        update();
    }
    void doLateUpdate() {
        lateUpdate();
    }
    void doDestroy();

    // 下面函数只能重写不能调用
protected:
    /* init */
    virtual void awake() { };
    virtual void onEnable() { };
    virtual void start() { };

    /* game logic (after input event) */
    virtual void update() { };
    virtual void lateUpdate() { };

    /* stop or die */
    virtual void onDisable() { };
    virtual void onDestroy() { }; /* 即使对象非激活，也会触发 */

    /*====-------------- Property --------------====*/
public:
    bool didAwake() const {
        return m_state >= ComponentState::didAwake;
    }
    bool didStart() const {
        return m_state >= ComponentState::didStart;
    }
    bool selfEnabled() const {
        return m_enabled;
    }
    bool        enabled() const;
    void        enabled(bool value);
    void        enabled(bool value, bool activeInHierarchy);
    GameObject& gameObject() const {
        return *m_gameObject;
    }
    Transform& transform() const;
};

}  // namespace YAGE::Game::Component
