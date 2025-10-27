#include <string>
#include <functional>
#include "InspectorPanel.h"
#include "Utils/CommonUtils.h"

namespace YAGE::UI {
using namespace std;

PropertyTable::PropertyTable(QWidget* parent, InspectorPanel* inspectorPanel, std::type_index typeIndex)
    : QObject(nullptr), m_componentTypeIndex(typeIndex), m_inspectorPanel(inspectorPanel) {
    m_table = new QTableWidget(0, 2, parent);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(parent->layout());
    layout->addWidget(m_table);
}

void PropertyTable::release() {
    if (m_table) {
        m_table->clear();
        m_table->deleteLater();
        m_table = nullptr;
    }
}

void PropertyTable::update() {
    json serializedData;
    if (m_inspectorPanel->getSerializedData(m_componentTypeIndex, serializedData)) {
        /* 用哈希进行比较 */
        size_t newHash = std::hash<json>{}(serializedData);
        if (newHash == m_hash)
            return;  // 数据没有变化，不需要更新
        m_hash = newHash;

        m_table->clear();
        string name = Utils::demangle(m_componentTypeIndex.name());
        m_table->setHorizontalHeaderLabels(QStringList() << QString::fromStdString(name) << "Value");

        // 先插入足够数量的行数
        int rowCount = m_table->rowCount();
        if (rowCount < serializedData.size()) {
            m_table->setRowCount(serializedData.size());
            for (int i = rowCount; i < serializedData.size(); ++i) {
                QTableWidgetItem* propertyItem = new QTableWidgetItem();
                QTableWidgetItem* valueItem    = new QTableWidgetItem();
                propertyItem->setFlags(propertyItem->flags() & ~Qt::ItemIsEditable);  // 设置为不可编辑
                valueItem->setFlags(valueItem->flags() & ~Qt::ItemIsEditable);  // 设置为不可编辑
                m_table->setItem(i, 0, propertyItem);
                m_table->setItem(i, 1, valueItem);
            }
        }

        rowCount = 0;
        for (const auto& [key, value]: serializedData.items()) {
            if (!value.is_string() && !value.is_number() && !value.is_boolean())
                continue;  // 只处理字符串、数字和布尔值
            m_table->setItem(rowCount, 0, new QTableWidgetItem(QString::fromStdString(key)));
            // 根据 value 的类型设置单元格内容
            if (value.is_string()) {
                m_table->setItem(
                    rowCount, 1,
                    new QTableWidgetItem(QString::fromStdString(value.get<std::string>()))
                );
            } else if (value.is_number()) {
                m_table->setItem(
                    rowCount, 1, new QTableWidgetItem(QString::number(value.get<double>()))
                );
            } else if (value.is_boolean()) {
                m_table->setItem(
                    rowCount, 1, new QTableWidgetItem(value.get<bool>() ? "true" : "false")
                );
            }
            rowCount++;
        }
        int rowHeight    = m_table->verticalHeader()->defaultSectionSize();
        int headerHeight = m_table->horizontalHeader()->height();
        int totalHeight  = headerHeight + rowHeight * rowCount + 2;  // +2 适当补偿边框
        m_table->setFixedHeight(totalHeight);
        m_table->updateGeometry();
    } else {
        m_table->setRowCount(0);
    }
}

}  // namespace YAGE::UI
