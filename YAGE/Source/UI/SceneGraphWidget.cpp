#include "SceneGraphWidget.h"

namespace YAGE::UI {
using namespace std;

SceneGraphWidget::SceneGraphWidget(QWidget* parent): QTreeWidget(parent) {
    setColumnCount(1);
    setHeaderLabels({"Scene Graph"});
    setSelectionMode(QAbstractItemView::SingleSelection);
    setEditTriggers(QAbstractItemView::NoEditTriggers);
    setAlternatingRowColors(true);
    setRootIsDecorated(false);
    setUniformRowHeights(true);

    connect(this, &QTreeWidget::currentItemChanged, this, &SceneGraphWidget::onItemSelectionChanged);
    connect(
        &Manager::InspectManager::instance(), &Manager::InspectManager::sceneGraphChanged, this,
        &SceneGraphWidget::onSceneGraphUpdated
    );
}

void SceneGraphWidget::onSceneGraphUpdated(std::vector<Manager::GameObjectTreeNode> rootNodes) {
    qDebug() << "Scene graph updated with" << rootNodes.size() << "root nodes";
    clear();
    auto* rootItem = new GameObjectItem(nullptr, this, {"Scene"});
    for (const auto& rootNode: rootNodes) {
        generateGameObjectItem(rootNode, rootItem);
    }
    rootItem->setExpanded(true);  // 默认展开根节点
    addTopLevelItem(rootItem);
}

GameObjectItem* SceneGraphWidget::
    generateGameObjectItem(const Manager::GameObjectTreeNode& node, QTreeWidget* treeview) {
    auto* rootItem =
        new GameObjectItem(node.gameObjectToken, treeview, {QString::fromStdString(node.name)});
    for (const auto& childNode: node.children) {
        auto* childItem = generateGameObjectItem(childNode, rootItem);
        // rootItem->addChild(childItem);
    }
    return rootItem;
}

GameObjectItem* SceneGraphWidget::
    generateGameObjectItem(const Manager::GameObjectTreeNode& node, GameObjectItem* parentItem) {
    auto* item =
        new GameObjectItem(node.gameObjectToken, parentItem, {QString::fromStdString(node.name)});

    for (const auto& childNode: node.children) {
        auto* childItem = generateGameObjectItem(childNode, item);
        // item->addChild(childItem);
    }

    return item;
}

void SceneGraphWidget::onItemSelectionChanged(QTreeWidgetItem* current, QTreeWidgetItem* previous) {
    if (!m_connectToInspectManager) {
        Manager::InspectManager::instance().connectSceneGraph(this);
        m_connectToInspectManager = true;
    }
    if (current) {
        Q_EMIT gameObjectSelected(static_cast<GameObjectItem*>(current)->m_gameObjectToken);
        // qDebug() << "Item selected:" << current->text(0);
    } else {
        Q_EMIT gameObjectSelected(nullptr);
        // qDebug() << "Selection cleared.";
    }
}

}  // namespace YAGE::UI
