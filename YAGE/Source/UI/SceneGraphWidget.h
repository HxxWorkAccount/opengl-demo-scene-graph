#pragma once
#include <QTreeWidget>
#include <QTreeWidgetItem>
#include <QDebug>
#include "Manager/InspectManager.h"

namespace YAGE::UI {

class GameObjectItem : public QTreeWidgetItem
{
public:
    void* m_gameObjectToken;  // 用于存储游戏对象的唯一标识符
    GameObjectItem(void* gameObjectToken, QTreeWidget* treeview, const QStringList& strings)
        : QTreeWidgetItem(treeview, strings), m_gameObjectToken(gameObjectToken) { }
    GameObjectItem(void* gameObjectToken, QTreeWidgetItem* parent, const QStringList& strings)
        : QTreeWidgetItem(parent, strings), m_gameObjectToken(gameObjectToken) { }
};

class SceneGraphWidget : public QTreeWidget
{
    Q_OBJECT

    bool m_connectToInspectManager = false;

public:
    explicit SceneGraphWidget(QWidget* parent = nullptr);

Q_SIGNALS:
    void gameObjectSelected(void* gameObjectToken);

private Q_SLOTS:
    void onSceneGraphUpdated(std::vector<Manager::GameObjectTreeNode> rootNodes);

private:
    void onItemSelectionChanged(QTreeWidgetItem* current, QTreeWidgetItem* previous);

    GameObjectItem*
    generateGameObjectItem(const Manager::GameObjectTreeNode& node, QTreeWidget* treeview);
    
    GameObjectItem*
    generateGameObjectItem(const Manager::GameObjectTreeNode& node, GameObjectItem* parentItem);
};

}  // namespace YAGE::UI
