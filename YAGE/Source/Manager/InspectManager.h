#pragma once
#include <typeindex>
#include <unordered_map>
#include <QObject>
#include <vector>
#include <string>
#include "json.hpp"

namespace YAGE::UI {
class SceneGraphWidget;
}  // namespace YAGE::UI

namespace YAGE::Game {
class Scene;
class GameObject;
}  // namespace YAGE::Game

namespace YAGE::Manager {
using nlohmann::json;
using std::string;
using std::vector;

struct GameObjectTreeNode
{
    std::string                     name;
    void*                           gameObjectToken;
    std::vector<GameObjectTreeNode> children;
};

struct GameObjectInspectData
{
    void*                                               gameObjectToken = nullptr;
    std::unordered_map<std::type_index, nlohmann::json> data;
};

class InspectManager : public QObject
{
    Q_OBJECT

public:
    static InspectManager& instance() {
        static InspectManager instance;  // 单例模式
        return instance;
    }

private:
    bool                      m_changed = false;
    unsigned int              m_token   = 0;
    vector<Game::GameObject*> m_rootGameObjects;
    Game::GameObject*         m_selectingGameObject = nullptr;

    InspectManager(QObject* parent = nullptr): QObject(parent) { }

public:
    void switchScene(Game::Scene* prevScene, Game::Scene* newScene);
    void update();

    const vector<Game::GameObject*>& getRootGameObjects();

    void connectSceneGraph(UI::SceneGraphWidget* sceneGraphWidget);

Q_SIGNALS:
    void sceneGraphChanged(vector<GameObjectTreeNode> rootNodes);
    void updateInspectData(GameObjectInspectData data);

private Q_SLOTS:
    void onGameObjectSelected(void* gameObjectToken);

private:
    vector<GameObjectTreeNode> buildSceneGraphData();
    GameObjectTreeNode         buildTreeNode(Game::GameObject* gameObject);

    GameObjectInspectData getInspectData(Game::GameObject* gameObject);
};

}  // namespace YAGE::Manager
