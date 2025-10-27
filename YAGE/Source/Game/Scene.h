#pragma once
#include <vector>
#include <functional>
#include <unordered_map>
#include <memory>
#include "GameObject.h"
#include "Graphics/Mesh.h"
#include "Game/IComponent.h"
#include "Extends/Components/Camera.h"
#include "Extends/Components/Light.h"
#include "Utils/EventEmitter.h"

namespace YAGE::Game {
using Extends::Components::Camera;
using Extends::Components::Light;
using Game::IComponent;
using std::function;
using std::unique_ptr;
using std::unordered_map;
using std::vector;

enum class PendingComponentAction {
    start,
    destroy,
};

enum class PendingGameObjectAction {
    destroy,
};

enum class SceneState {
    uninitialized,  // 未初始化
    loaded,         // 已初始化
    updating,       // 正在运行逻辑
    rendering,      // 正在渲染
    stopped,        // 已停止
};

class Scene
{
    using SceneChangedEmitter = Utils::EventEmitter<>;

    mutable SceneState                 m_state = SceneState::uninitialized;
    vector<unique_ptr<GameObject>>     m_gameObjects;    // 场景中的游戏对象（根节点）
    unordered_map<GameObject*, size_t> m_gameObjectMap;  // 用于快速查找 GameObject 的索引
    unordered_map<IComponent*, PendingComponentAction>  m_pendingComponentActions;
    unordered_map<GameObject*, PendingGameObjectAction> m_pendingGameObjectActions;

    mutable bool    m_dirty      = true;     // 是否需要重排相机
    Camera*         m_mainCamera = nullptr;  // 主相机
    vector<Camera*> m_cameras;

    vector<Light*> m_lights;

    SceneChangedEmitter m_sceneChangedEmitter;

    vector<std::function<void()>> m_postDrawActions;

public:
    using SceneChangedCallback = SceneChangedEmitter::CallbackType;

    /*====-------------- Copy Control --------------====*/
public:
    Scene()                        = default;
    ~Scene()                       = default;
    Scene(const Scene&)            = delete;
    Scene& operator=(const Scene&) = delete;
    Scene(Scene&&)                 = default;
    Scene& operator=(Scene&&)      = default;

    /*====-------------- Life --------------====*/
public:
    void load(void (*loadScene)(Scene*));
    void update();
    void draw() const;
    void unload();

private:
    void updatePendingActions();

    /*====-------------- GameObject Management --------------====*/
public:
    Camera* mainCamera() const {
        return m_mainCamera;
    }
    void mainCamera(Camera* camera);
    void _depthChanged() const { /* 仅供 camera 组件调用 */
        m_dirty = true;
    }
    void _addCamera(Camera* camera); /* 仅供 camera 组件调用 */

    void _addLight(Light* light) {
        m_lights.push_back(light);
    }
    void _removeLight(Light* light) {
        auto it = std::find(m_lights.begin(), m_lights.end(), light);
        if (it != m_lights.end()) {
            std::swap(*it, m_lights.back());
            m_lights.pop_back();
        }
    }

    bool contains(GameObject* gameObject) const {
        return m_gameObjectMap.find(gameObject) != m_gameObjectMap.end();
    }
    GameObject* createGameObject(
        const std::string&         name = "New GameObject",
        shared_ptr<Graphics::Mesh> mesh = nullptr
    );
    void destroyComponent(IComponent* component);
    void destroyGameObject(GameObject* gameObject);
    void setPendingAction(IComponent* component, PendingComponentAction action);
    void setPendingAction(GameObject* gameObject, PendingGameObjectAction action);

    void _initComponent(Game::IComponent*);  // 动态初始化，仅供 GameObject 调用
    void _rawDestroyComponent(IComponent* component);

    void traverseComponents(
        const string&               actionName,
        function<void(IComponent*)> action,
        function<bool(IComponent*)> filter = nullptr
    );
    void traverseGameObjects(
        const string&               actionName,
        function<void(GameObject*)> action,
        function<bool(GameObject*)> filter = nullptr
    );

private:
    void sortCameras();

    void initComponents();
    void eraseGameObject(GameObject* gameObject, vector<IComponent*>);

    /*====-------------- Events --------------====*/
public:
    void addPostDrawAction(std::function<void()> action) {
        m_postDrawActions.push_back(std::move(action));
    }
    unsigned int onSceneChanged(SceneChangedCallback callback) {
        return m_sceneChangedEmitter.on(std::move(callback));
    }
    void offSceneChanged(unsigned int token) {
        m_sceneChangedEmitter.off(token);
    }
};

}  // namespace YAGE::Game
