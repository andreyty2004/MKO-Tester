#include "radartesting.h"
#include "ui_radartesting.h"
#include "mainwindow.h"

RadarTesting::RadarTesting(MainWindow* pointer, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RadarTesting)
    , presenter(pointer->presenter)
{
    ui->setupUi(this);

    presenter->set_radar_testing_ui(this);

    // Настройка таблицы для данных из файла
    ui->tableWidget1->setColumnCount(5);
    ui->tableWidget2->setColumnCount(5);
    ui->tableWidget3->setColumnCount(5);

    QList<QString> headers;
    headers << "Команда" << "КС (HEX)" << "Формат" << "СД (HEX)" << "ОС (НЕХ)";

    ui->tableWidget1->setHorizontalHeaderLabels(headers);
    ui->tableWidget2->setHorizontalHeaderLabels(headers);
    ui->tableWidget3->setHorizontalHeaderLabels(headers);

    ui->tableWidget1->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget2->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget3->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);


    ui->tableWidget1->setRowCount(3);
    ui->tableWidget1->setItem(0, 0, new QTableWidgetItem("Принять массив тестовой информации"));
    ui->tableWidget1->setItem(1, 0, new QTableWidgetItem("Передать массив тестовой информации"));
    ui->tableWidget1->setItem(2, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));


    ui->tableWidget2->setRowCount(2);
    ui->tableWidget2->setItem(0, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));
    ui->tableWidget2->setItem(1, 0, new QTableWidgetItem("Принять массив данных с общими параметрами для всех заданных лучей"));

    ui->tableWidget3->setRowCount(2);
    ui->tableWidget3->setItem(0, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));
    ui->tableWidget3->setItem(1, 0, new QTableWidgetItem("Принять массив данных с общими параметрами для одного луча"));

    connect(ui->btnFile1, &QPushButton::clicked, presenter, &Presenter::btnFile1_clicked);
    connect(ui->btnFile2, &QPushButton::clicked, presenter, &Presenter::btnFile2_clicked);
    connect(ui->btnFile3, &QPushButton::clicked, presenter, &Presenter::btnFile3_clicked);
    connect(ui->btnRadarSend, &QPushButton::clicked, presenter, &Presenter::btnRadarSend_clicked);
}

RadarTesting::~RadarTesting()
{
    delete ui;
}

void RadarTesting::UpdateTable1(QTableWidget* table)
{
    ui->tableWidget1->setRowCount(table->rowCount());

    for(int i = 0; i < table->rowCount(); ++i)
    {
        for(int j = 0; j < table->columnCount() - 1; ++j)
        {
            ui->tableWidget1->setItem(i, j, new QTableWidgetItem(*table->item(i, j)));
        }
    }
}

void RadarTesting::UpdateTable2_3(QTableWidget* table, int i)
{
    if(i == 2)
    {
        ui->tableWidget2->setRowCount(table->rowCount());

        for(int i = 0; i < table->rowCount(); ++i)
        {
            for(int j = 0; j < table->columnCount() - 1; ++j)
            {
                ui->tableWidget2->setItem(i, j, new QTableWidgetItem(*table->item(i, j)));
            }
        }
    }
    else if(i == 3)
    {
        ui->tableWidget3->setRowCount(table->rowCount());

        for(int i = 0; i < table->rowCount(); ++i)
        {
            for(int j = 0; j < table->columnCount() - 1; ++j)
            {
                ui->tableWidget3->setItem(i, j, new QTableWidgetItem(*table->item(i, j)));
            }
        }
    }

}

void RadarTesting::UpdateTables(QTableWidgetItem *table_item, QString mode, int i)
{
    if(mode == "mode 1")
    {
        ui->tableWidget1->setItem(i, 4, table_item);
    }
    else if(mode == "mode 2")
    {
        ui->tableWidget2->setItem(i, 4, table_item);
    }
    else if(mode == "mode 3")
    {
        ui->tableWidget3->setItem(i, 4, table_item);
    }
}
