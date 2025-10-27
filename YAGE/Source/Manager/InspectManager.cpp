#include <QDebug>
#include "InspectManager.h"
#include "GameEngine.h"
#include "Game/Scene.h"
#include "Game/GameObject.h"
#include "UI/SceneGraphWidget.h"
#include <vector>

namespace YAGE::Manager {
using namespace std;

void InspectManager::switchScene(Game::Scene* prevScene, Game::Scene* newScene) {
    if (prevScene && m_token > 0) {
        prevScene->offSceneChanged(m_token);
        m_changed = false;
    }
    if (newScene) {
        newScene->onSceneChanged([this]() {
            m_changed = true;
            return false;
        });
        m_changed = true;
    }
}

void InspectManager::update() {
    auto& engine = GameEngine::instance();
    if (engine.state() == EngineState::updating && m_changed) {
        Q_EMIT sceneGraphChanged(buildSceneGraphData());
        m_changed = false;
    }
    if (m_selectingGameObject) {
        Q_EMIT updateInspectData(getInspectData(m_selectingGameObject));
        // m_selectingGameObject = nullptr;
    }
}

const vector<Game::GameObject*>& InspectManager::getRootGameObjects() {
    if (!m_changed) return m_rootGameObjects;

    m_rootGameObjects.clear();
    auto& engine = GameEngine::instance();
    auto  scene  = engine.currScene();
    if (scene) {
        scene->traverseGameObjects("get root objects", [this](Game::GameObject* gameObject) {
            if (gameObject->transform().parent() == nullptr) {
                m_rootGameObjects.push_back(gameObject);
            }
        });
    }

    m_changed = false;
    return m_rootGameObjects;
}

void InspectManager::connectSceneGraph(UI::SceneGraphWidget* sceneGraphWidget) {
    connect(
        sceneGraphWidget, &UI::SceneGraphWidget::gameObjectSelected, this,
        &InspectManager::onGameObjectSelected
    );
}

void InspectManager::onGameObjectSelected(void* gameObjectToken) {
    auto& engine = GameEngine::instance();
    auto  scene  = engine.currScene();
    if (scene && scene->contains(m_selectingGameObject)) {
        m_selectingGameObject->renderEffect(Game::RenderEffect::none);  // 恢复默认渲染效果
    }
    m_selectingGameObject = static_cast<Game::GameObject*>(gameObjectToken);
    if (scene && scene->contains(m_selectingGameObject)) {
        m_selectingGameObject->renderEffect(Game::RenderEffect::outline);  // 设置为高亮渲染效果
    }
}

vector<GameObjectTreeNode> InspectManager::buildSceneGraphData() {
    const auto&                rootGameObjects = getRootGameObjects();
    vector<GameObjectTreeNode> rootNodes;
    for (Game::GameObject* gameObject: rootGameObjects) {
        rootNodes.push_back(buildTreeNode(gameObject));
    }
    return rootNodes;
}

GameObjectTreeNode InspectManager::buildTreeNode(Game::GameObject* gameObject) {
    GameObjectTreeNode node;
    node.name            = gameObject->name();
    node.gameObjectToken = gameObject;
    for (auto& children: gameObject->transform().children()) {
        node.children.push_back(buildTreeNode(children->gameObject()));
    }
    return node;
}

GameObjectInspectData InspectManager::getInspectData(Game::GameObject* gameObject) {
    GameObjectInspectData data;
    auto&                 engine = GameEngine::instance();
    auto                  scene  = engine.currScene();
    if (scene && scene->contains(gameObject)) {
        data.gameObjectToken                           = gameObject;
        data.data[type_index(typeid(Game::Transform))] = gameObject->transform().toJson();
        gameObject->traverseComponents([&data](Game::IComponent* component) {
            auto pair             = component->toJson();
            data.data[pair.first] = pair.second;
        });
    }
    return data;
}

}  // namespace YAGE::Manager
