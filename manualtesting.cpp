#include <QTableWidgetItem>
#include <QHeaderView>
#include <QMessageBox>
#include <QDebug>

#include "manualtesting.h"
#include "ui_manualtesting.h"
#include "mainwindow.h"
#include "tmk_variables.h"
#include "tmk_utils.h"

ManualTesting::ManualTesting(MainWindow* pointer, QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ManualTesting)
    , presenter(pointer->presenter)
{
    ui->setupUi(this);

    // Настройка подсказок для форматов сообщений
    ui->comboDirection->setCurrentIndex(0);
    ui->comboDirection->setEnabled(false);

    ui->comboFormat->setItemData(0, "КК передает КС на прием и указанное число ИС. ОУ передает ОС.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(1, "КК передает КС на передачу. ОУ передает ОС и указанное в КС число ИС.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(2, "КК передает КС управления. ОУ передает ОС.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(3, "КК передает КС управления. ОУ передает ОС и 1хИС.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(4, "КК передает КС управления и 1хИС. ОУ передает ОС.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(5, "КК передает групповое КС на прием и указанное число ИС. ОУ ничего не передает.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(6, "КК передает групповое КС управления. ОУ ничего не передает.", Qt::ToolTipRole);
    ui->comboFormat->setItemData(7, "КК передает групповое КС управления и 1xИС. ОУ ничего не передает.", Qt::ToolTipRole);

    // настройка списка комманд для КУ
    ui->comboCommand->hide();
    QSizePolicy sp_retain = ui->comboCommand->sizePolicy();
    sp_retain.setRetainSizeWhenHidden(true);
    ui->comboCommand->setSizePolicy(sp_retain);

    // Настройка таблицы для слов данных
    ui->tableDataWords->setColumnCount(2);
    QStringList headers;
    headers << "Значение (HEX)" << "Значение (BIN)";
    ui->tableDataWords->setHorizontalHeaderLabels(headers);
    ui->tableDataWords->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    // ui->tableDataWords->setEditTriggers(QAbstractItemView::DoubleClicked);

    // Настройка таблицы для ответных слов
    ui->tableResponseWords->setColumnCount(4);
    headers.clear();
    headers << "Параметр" << "Значение (HEX)" << "Значение (BIN)" << "Описание";
    ui->tableResponseWords->setHorizontalHeaderLabels(headers);
    ui->tableResponseWords->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Установка начальных значений
    ui->spinRTAddress->setValue(DEFAULT_RT_ADDRESS);
    ui->spinSubAddress->setValue(DEFAULT_SUBADDRESS);
    ui->spinDataWords->setValue(DEFAULT_DATA_SIZE);
    ui->spinDataWords->setMaximum(MAX_DATA_WORDS);

    connect(ui->spinRTAddress,  QOverload<int>::of(&QSpinBox::valueChanged),            presenter, &Presenter::spinRTAddress_valueChanged);
    connect(ui->spinSubAddress, QOverload<int>::of(&QSpinBox::valueChanged),            presenter, &Presenter::spinSubAddress_valueChanged);
    connect(ui->spinDataWords,  QOverload<int>::of(&QSpinBox::valueChanged),            presenter, &Presenter::spinDataWords_valueChanged);
    connect(ui->comboDirection, QOverload<int>::of(&QComboBox::currentIndexChanged),    presenter, &Presenter::comboDirection_currentIndexChanged);
    connect(ui->comboFormat,    QOverload<int>::of(&QComboBox::currentIndexChanged),    presenter, &Presenter::comboFormat_currentIndexChanged);
    connect(ui->comboCommand,   QOverload<int>::of(&QComboBox::currentIndexChanged),    presenter, &Presenter::comboCommand_currentIndexChanged);
    connect(ui->btnUpdateDataWords,     &QPushButton::clicked, presenter, &Presenter::btnUpdateDataWords_clicked);
    connect(ui->btnSend,                &QPushButton::clicked, presenter, &Presenter::btnSend_clicked);

    presenter->set_manual_testing_ui(this);
}

ManualTesting::~ManualTesting()
{
    delete ui;
}

void ManualTesting::UpdateCommandWord(unsigned short cmdWord)
{
    int addr = ui->spinRTAddress->value();
    int dir = ui->comboDirection->currentIndex();
    int subaddr = ui->spinSubAddress->value();
    int nwords = ui->spinDataWords->value();

    ui->lineCmdWordHex->setText(QString("0x%1").arg(cmdWord, 4, 16, QChar('0')));
    ui->lineCmdWordBin->setText(ToBinaryCW(cmdWord));

    // Разбор командного слова
    QString analysis;
    analysis += QString("Адрес ОУ: %1 | ").arg(addr);
    analysis += (dir == 0) ? "Прием" : "Передача";
    analysis += QString(" | Подадрес: %1 | Слов данных: %2")
                    .arg(subaddr).arg(nwords == 0 ? 32 : nwords);
    ui->lineCmdAnalysis->setText(analysis);
}

void ManualTesting::UpdateDataWordsTable()
{
    int count = ui->spinDataWords->value();
    ui->tableDataWords->setRowCount(count);

    for (int i = 0; i < count; i++)
    {
        // QTableWidgetItem *numItem = new QTableWidgetItem(QString::number(i + 1));
        // numItem->setFlags(numItem->flags() & ~Qt::ItemIsEditable);
        // manual_t->tableDataWords->setItem(i, 0, numItem);

        // Значение по умолчанию
        unsigned short defaultVal = 0xA800 + (i * 0x20) + 0x22;
        // в 16-ю
        QTableWidgetItem *hexItem = new QTableWidgetItem(QString("0x%1").arg(defaultVal, 4, 16, QChar('0')));
        ui->tableDataWords->setItem(i, 0, hexItem);
        // в 2-ю
        QTableWidgetItem *binItem = new QTableWidgetItem(QString("%1").arg(ToBinaryString(defaultVal)));
        binItem->setFlags(binItem->flags() & ~Qt::ItemIsEditable);
        ui->tableDataWords->setItem(i, 1, binItem);
    }
}

void ManualTesting::UpdateResponseWordTable(QTableWidget* table)
{
    ui->tableResponseWords->setRowCount(table->rowCount());

    for(int i = 0; i < table->rowCount(); ++i)
    {
        for(int j = 0; j < table->columnCount(); ++j)
        {
            ui->tableResponseWords->setItem(i, j, new QTableWidgetItem(*table->item(i, j)));
        }
    }
}

