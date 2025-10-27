#pragma once
#include <QApplication>
#include <QOpenGLWidget>
#include <QSurfaceFormat>
#include <QDialog>
#include <QStringList>
#include <QTableWidget>
#include <QCheckBox>
#include "ui_MainDialog.h"
#include "InspectorPanel.h"

namespace YAGE::UI {

class MainDialog : public QMainWindow
{
    Q_OBJECT

private:
    Ui::MainDialog* ui;
    InspectorPanel* inspectorPanel;

public:
    explicit MainDialog(QWidget* parent = nullptr): QMainWindow(parent), ui(new Ui::MainDialog) {
        ui->setupUi(this);

        QVBoxLayout* layout = qobject_cast<QVBoxLayout*>(ui->scrollAreaWidgetContents->layout());
        if (!layout) {
            layout = new QVBoxLayout(ui->scrollAreaWidgetContents);
            ui->scrollAreaWidgetContents->setLayout(layout);
        }
        layout->setAlignment(Qt::AlignTop);

        inspectorPanel = new InspectorPanel(ui->scrollAreaWidgetContents);

        // for (int i = 0; i < 6; ++i) {
        //     QTableWidget* table = new QTableWidget(2 + i, 2, ui->scrollAreaWidgetContents);
        //     table->setHorizontalHeaderLabels(
        //         QStringList()
        //         << "Property"
        //         << "Value"
        //     );
        //     table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        //     table->verticalHeader()->setVisible(false);

        //     // 关键：设置固定高度
        //     int rowHeight    = table->verticalHeader()->defaultSectionSize();
        //     int headerHeight = table->horizontalHeader()->height();
        //     int totalHeight = headerHeight + rowHeight * table->rowCount() + 2;  // +2 适当补偿边框
        //     table->setFixedHeight(totalHeight);

        //     layout->addWidget(table);
        // }

        // ui->tableWidget->verticalHeader()->setVisible(false);
        // ui->tableWidget->setColumnCount(2);
        // QStringList headers;
        // headers << "Property"
        //         << "Value";
        // ui->tableWidget->setHorizontalHeaderLabels(headers);
        // ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

        // // 假设有3个属性
        // ui->tableWidget->setRowCount(3);

        // QTableWidgetItem* item0 = new QTableWidgetItem("颜色");
        // item0->setFlags(item0->flags() & ~Qt::ItemIsEditable);
        // ui->tableWidget->setItem(0, 0, item0);

        // QCheckBox* checkBox = new QCheckBox("红色");
        // ui->tableWidget->setCellWidget(0, 1, checkBox);

        // QTableWidgetItem* item1 = new QTableWidgetItem("宽度");
        // item1->setFlags(item1->flags() & ~Qt::ItemIsEditable);
        // ui->tableWidget->setItem(1, 0, item1);
        // ui->tableWidget->setItem(1, 1, new QTableWidgetItem("100"));

        // QTableWidgetItem* item2 = new QTableWidgetItem("可见");
        // item2->setFlags(item2->flags() & ~Qt::ItemIsEditable);
        // ui->tableWidget->setItem(2, 0, item2);
        // ui->tableWidget->setItem(2, 1, new QTableWidgetItem("是"));
    }
    ~MainDialog() {
        delete ui;
    }
};

}  // namespace YAGE::UI
