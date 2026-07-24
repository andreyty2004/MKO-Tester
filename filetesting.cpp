#include <QTableWidgetItem>
#include <QHeaderView>

#include "filetesting.h"
#include "ui_filetesting.h"
#include "mainwindow.h"

#include <QDebug>

FileTesting::FileTesting(MainWindow* pointer, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FileTesting)
    , presenter(pointer->presenter)
{
    ui->setupUi(this);

    presenter->set_file_testing_ui(this);

    // Настройка таблицы для данных из файла
    ui->tableFileContent->setColumnCount(4);
    QList<QString> headers;
    headers << "Формат" << "КС (HEX)" << "ОС (НЕХ)" << "СД (HEX)";
    ui->tableFileContent->setHorizontalHeaderLabels(headers);
    ui->tableFileContent->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableFileContent->setEditTriggers(QAbstractItemView::DoubleClicked);

    connect(ui->btnFileSend, &QPushButton::clicked, presenter, &Presenter::btnFileSend_clicked);
}

FileTesting::~FileTesting()
{
    delete ui;
}

void FileTesting::UpdateFileContentTable(QTableWidget* table)
{
    ui->tableFileContent->setRowCount(table->rowCount());

    for(int i = 0; i < table->rowCount(); ++i)
    {
        for(int j = 0; j < table->columnCount(); ++j)
        {
            ui->tableFileContent->setItem(i, j, new QTableWidgetItem(*table->item(i, j)));
        }
    }
}
