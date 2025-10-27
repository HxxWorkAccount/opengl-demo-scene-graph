#include <QDebug>
#include "Scene.h"
#include "Utils/TemplateUtils.h"
#include "Extends/Materials/MiscMaterials.h"
#include "Extends/Components/TestComponent.h"
#include "Extends/Components/CameraPitch.h"
#include "Extends/Components/CameraMove.h"

namespace YAGE::Game {
using std::function;
using Extends::Components::Camera;
using Game::IComponent;

void Scene::load(void (*loadScene)(Scene*)) {
    if (m_state != SceneState::uninitialized) {
        qDebug() << "Scene already loaded or in progress.";
        return;
    }
    loadScene(this);
    m_state = SceneState::loaded;

    initComponents();
}

void Scene::update() {
    m_state = SceneState::updating;

    updatePendingActions();

    /* update */
    traverseComponents("update", [](IComponent* component) {
        component->doUpdate();
    }, [](IComponent* component) { return component->didAwake() && component->enabled(); });

    /* late update */
    traverseComponents("late update", [](IComponent* component) {
        component->doLateUpdate();
    }, [](IComponent* component) { return component->didAwake() && component->enabled(); });
}

void Scene::updatePendingActions() {
    unordered_map<IComponent*, PendingComponentAction> pendingComponentActions =
        std::move(m_pendingComponentActions);
    m_pendingComponentActions.clear();
    for (auto& [component, action]: pendingComponentActions) {
        if (action == PendingComponentAction::start) {
            if (!component->enabled()) continue;
            try {
                component->doStart();
            } catch (const std::exception& e) {
                qDebug() << "Component start failed:" << e.what();
            }
        } else if (action == PendingComponentAction::destroy) {
            _rawDestroyComponent(component);
        }
    }

    /* GameObject 延迟操作 */
    unordered_map<GameObject*, PendingGameObjectAction> pendingGameObjectActions =
        std::move(m_pendingGameObjectActions);
    m_pendingGameObjectActions.clear();
    for (auto& [gameObject, action]: pendingGameObjectActions) {
        if (action == PendingGameObjectAction::destroy) {
            try {
                auto invalidComponents = gameObject->selfDestroy();
                eraseGameObject(gameObject, invalidComponents);
            } catch (const std::exception& e) {
                qDebug() << "GameObject destroy failed:" << e.what();
            }
        }
    }
}

void Scene::draw() const {
    m_state = SceneState::rendering;

    if (m_dirty) const_cast<Scene*>(this)->sortCameras();  // 如果需要重排相机，先排序

    /* 渲染相机 */
    for (auto camera: m_cameras) {
        auto beginIt = Utils::PtrIterator(m_gameObjects.begin());
        auto endIt   = Utils::PtrIterator(m_gameObjects.end());
        camera->draw(beginIt, endIt, m_lights);
    }
    
    /* 渲染阴影贴图 */
    for (auto light: m_lights) {
        auto beginIt = Utils::PtrIterator(m_gameObjects.begin());
        auto endIt   = Utils::PtrIterator(m_gameObjects.end());
        light->drawDepthMap(beginIt, endIt);
    }
    
    /* 后处理 */
    try {
        for (const auto& action: m_postDrawActions) {
            action();
        }
    } catch (const std::exception& e) {
        qDebug() << "Post-processing failed:" << e.what();
    }
}

void Scene::unload() {
    /* 回收所有资源 */
    traverseComponents("destroy", [](IComponent* component) {
        component->enabled(false);
        component->doDestroy();
    });
    m_pendingComponentActions.clear();
    m_pendingGameObjectActions.clear();
    m_gameObjects.clear();
    m_gameObjectMap.clear();
    m_mainCamera = nullptr;
    m_cameras.clear();
    m_state = SceneState::stopped;
}

void Scene::mainCamera(Camera* camera) {
    // for (auto& cam: m_cameras) {
    //     if (cam == camera) {
    //         m_mainCamera = camera;
    //         return;
    //     }
    // }
    // throw std::runtime_error("Camera not found in scene.");
    m_mainCamera = camera;
}

void Scene::_addCamera(Camera* camera) {
    if (m_dirty) sortCameras();  // 如果需要重排相机，先排序
    int i;
    for (i = 0; i < m_cameras.size(); ++i) {
        if (m_cameras[i]->depth() == camera->depth() && m_cameras[i] == camera)
            return;  // 相机已存在。。。
        if (m_cameras[i]->depth() > camera->depth()) break;
    }
    m_cameras.insert(m_cameras.begin() + i, camera);
}

GameObject* Scene::createGameObject(const std::string& name, shared_ptr<Graphics::Mesh> mesh) {
    auto gameObject = std::make_unique<GameObject>(mesh);
    gameObject->transform().name(name);
    GameObject* rawPtr = gameObject.get();
    m_gameObjects.push_back(std::move(gameObject));
    m_gameObjectMap[rawPtr] = m_gameObjects.size() - 1;
    m_sceneChangedEmitter.emit();
    return m_gameObjects.back().get();
}

void Scene::destroyComponent(IComponent* component) {
    if (component == nullptr) return;
    m_pendingComponentActions[component] = PendingComponentAction::destroy;
}

void Scene::destroyGameObject(GameObject* gameObject) {
    if (gameObject == nullptr) return;
    m_pendingGameObjectActions[gameObject] = PendingGameObjectAction::destroy;
}

void Scene::sortCameras() {
    std::sort(
        m_cameras.begin(), m_cameras.end(),
        [](const Camera* a, const Camera* b) {
        return a->depth() < b->depth();
    }
    );
    m_dirty = false;
}

void Scene::initComponents() {
    traverseComponents("awake", [](IComponent* component) { component->doAwake(); });

    /* 调用 onEnable */
    traverseComponents("enable", [](IComponent* component) {
        component->enabled(true);
    }, [](IComponent* component) { return component->enabled(); });
}

void Scene::_initComponent(Game::IComponent* component) {
    if (m_state == SceneState::uninitialized) return;  // 未初始化则会统一初始化
    try {
        component->doAwake();
        if (component->enabled()) component->enabled(true);
    } catch (const std::exception& e) {
        qDebug() << "Component initialization failed:" << e.what();
    }
}

void Scene::_rawDestroyComponent(IComponent* component) {
    Game::GameObject& gameObject = component->gameObject();
    try {
        component->enabled(false);
        component->doDestroy();
        gameObject.eraseComponent(component);
        auto it = std::find(m_cameras.begin(), m_cameras.end(), component);
        if (it != m_cameras.end()) {
            m_cameras.erase(it);
            if (m_mainCamera == component)
                m_mainCamera = nullptr;  // 如果被销毁的是主相机，清空主相机
        }
    } catch (const std::exception& e) {
        qDebug() << "Component destroy failed:" << e.what();
    }
}

void Scene::eraseGameObject(GameObject* gameObject, vector<IComponent*> invalidComponent) {
    /* 注：camera 的维护由 Camera 组件负责 */
    auto it = m_gameObjectMap.find(gameObject);
    if (it != m_gameObjectMap.end()) {
        size_t index = it->second;
        std::swap(m_gameObjects[index], m_gameObjects.back());
        if (index < m_gameObjects.size() - 1) {
            m_gameObjectMap[m_gameObjects[index].get()] = index;  // 更新索引
        }
        m_gameObjects.pop_back();
        m_gameObjectMap.erase(it);
        m_sceneChangedEmitter.emit();
    }
    m_pendingGameObjectActions.erase(gameObject);
    for (IComponent* component: invalidComponent) {
        m_pendingComponentActions.erase(component);
    }
}

void Scene::setPendingAction(IComponent* component, PendingComponentAction action) {
    auto it = m_pendingComponentActions.find(component);
    if (it != m_pendingComponentActions.end() && action != PendingComponentAction::destroy &&
        it->second == PendingComponentAction::destroy) {
        qDebug() << "Component already marked for destruction, ignoring new action.";
        return;
    }
    m_pendingComponentActions[component] = action;
}

void Scene::setPendingAction(GameObject* gameObject, PendingGameObjectAction action) {
    auto it = m_pendingGameObjectActions.find(gameObject);
    if (it != m_pendingGameObjectActions.end() && action != PendingGameObjectAction::destroy &&
        it->second == PendingGameObjectAction::destroy) {
        qDebug() << "GameObject already marked for destruction, ignoring new action.";
        return;
    }
    m_pendingGameObjectActions[gameObject] = action;
}

void Scene::traverseComponents(
    const string&               actionName,
    function<void(IComponent*)> action,
    function<bool(IComponent*)> filter
) {
    for (auto& gameObject: m_gameObjects) {
        for (auto& component: gameObject->m_components) {
            try {
                if (filter && !filter(component.get())) continue;
                action(component.get());
            } catch (const std::exception& e) {
                qDebug() << "Component action '" << QString::fromStdString(actionName)
                         << "' failed:" << e.what();
            }
        }
    }
}

void Scene::traverseGameObjects(
    const string&               actionName,
    function<void(GameObject*)> action,
    function<bool(GameObject*)> filter
) {
    for (auto& gameObject: m_gameObjects) {
        try {
            if (filter && !filter(gameObject.get())) continue;
            action(gameObject.get());
        } catch (const std::exception& e) {
            qDebug() << "GameObject action '" << QString::fromStdString(actionName)
                     << "' failed:" << e.what();
        }
    }
}

}  // namespace YAGE::Game
