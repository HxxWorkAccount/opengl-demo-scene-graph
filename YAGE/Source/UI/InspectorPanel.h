#pragma once
#include <typeindex>
#include <vector>
#include <unordered_map>
#include <QObject>
#include <QDialog>
#include <QTableWidget>
#include <QHeaderView>
#include <QtWidgets/QVBoxLayout>
#include <json.hpp>
#include "Manager/InspectManager.h"

// - Inspector
//   - [x] 收到 InspectManager 发送的序列化数据
//   - [x] clear 并生成 TableWidgetController
// - TableWidgetController
//   - [x] 持有 typeid
//   - [x] 可以删除自己
//   - [x] 可以读取并显示序列化数据

namespace YAGE::UI {
using nlohmann::json;

class InspectorPanel;

class PropertyTable : public QObject
{
    Q_OBJECT

    std::type_index m_componentTypeIndex;
    InspectorPanel* m_inspectorPanel;
    QTableWidget*   m_table;
    size_t          m_hash = 0;

public:
    PropertyTable(QWidget* parent, InspectorPanel* inspectorPanel, std::type_index typeIndex);

    void release();
    void update();
};

class InspectorPanel : public QObject
{
    Q_OBJECT

    QWidget*                                            m_scrollArea;
    std::unordered_map<std::type_index, PropertyTable*> m_propertyTables;
    std::unordered_map<std::type_index, json>           m_serializedData;
    void*                                               m_gameObjectToken = nullptr;

public:
    InspectorPanel(QWidget* scrollArea, QObject* parent = nullptr)
        : QObject(parent), m_scrollArea(scrollArea) {
        connect(
            &Manager::InspectManager::instance(), &Manager::InspectManager::updateInspectData, this,
            &InspectorPanel::onUpdateInspectData
        );
    }

    void clear() {
        for (auto& [typeIndex, propertyTable]: m_propertyTables) {
            propertyTable->release();
            propertyTable->deleteLater();
        }
        m_propertyTables.clear();
        m_serializedData.clear();
        m_gameObjectToken = nullptr;
    }

    void onUpdateInspectData(Manager::GameObjectInspectData data) {
        if (m_gameObjectToken != data.gameObjectToken) {
            clear();
        }
        m_gameObjectToken = data.gameObjectToken;
        m_serializedData  = std::move(data.data);
        for (const auto& [typeIndex, _]: m_serializedData) {
            if (m_propertyTables.find(typeIndex) == m_propertyTables.end()) {
                m_propertyTables[typeIndex] = new PropertyTable(m_scrollArea, this, typeIndex);
            }
            m_propertyTables[typeIndex]->update();
        }
        for (auto it = m_propertyTables.begin(); it != m_propertyTables.end();) {
            if (m_serializedData.find(it->first) == m_serializedData.end()) {
                it->second->release();
                it->second->deleteLater();
                it = m_propertyTables.erase(it);
            } else {
                ++it;
            }
        }
    }

    bool getSerializedData(std::type_index typeIndex, json& result) const {
        auto it = m_serializedData.find(typeIndex);
        if (it != m_serializedData.end()) {
            result = it->second;
            return true;
        }
        return false;
    }
};

}  // namespace YAGE::UI
