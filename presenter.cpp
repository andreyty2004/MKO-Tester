#include "presenter.h"
#include "tmk_variables.h"
#include "mainwindow.h"

#include <QDir>
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

Presenter::Presenter(MainWindow* pointer, QObject *parent)
    : QObject{parent}
    , main_window_ui(pointer->ui)
    , main_window(pointer)
    , manual_testing(pointer->manual_t)
    , file_testing(pointer->file_t)
    , radar_testing(pointer->radar_t)
{

    tmk_main = new TMK_Main(this);

    connect(this, &Presenter::btnInit_clicked,     this, [this]{on_btnInit_clicked();});
    connect(this, &Presenter::btnDeinit_clicked,   this, [this]{on_btnDeinit_clicked();});
    connect(this, &Presenter::btnReset_clicked,    this, [this]{on_btnReset_clicked();});
    connect(this, &Presenter::btnClearLog_clicked, this, [this]{on_btnClearLog_clicked();});
    connect(this, &Presenter::btnFile_clicked,     this, [this]{on_btnFile_clicked();});
    connect(this, &Presenter::tabWidget_clicked,   this, [this](int index){on_tabWidget_clicked(index);});
    connect(this, &Presenter::spinTMKNumber_valueChanged, this, [this](int arg1){on_spinTMKNumber_valueChanged(arg1);});

    connect(this, &Presenter::spinRTAddress_valueChanged, this, [this](int arg1){on_spinRTAddress_valueChanged(arg1);});
    connect(this, &Presenter::spinSubAddress_valueChanged, this, [this](int arg1){on_spinSubAddress_valueChanged(arg1);});
    connect(this, &Presenter::spinDataWords_valueChanged, this, [this](int arg1){on_spinDataWords_valueChanged(arg1);});
    connect(this, &Presenter::comboDirection_currentIndexChanged, this, [this](int arg1){on_comboDirection_currentIndexChanged(arg1);});
    connect(this, &Presenter::comboFormat_currentIndexChanged, this, [this](int arg1){on_comboFormat_currentIndexChanged(arg1);});
    connect(this, &Presenter::comboCommand_currentIndexChanged, this, [this](int arg1){on_comboCommand_currentIndexChanged(arg1);});
    connect(this, &Presenter::btnUpdateDataWords_clicked, this, [this]{on_btnUpdateDataWords_clicked();});
    connect(this, &Presenter::btnSend_clicked, this, [this]{on_btnSend_clicked();});

    connect(this, &Presenter::btnFileSend_clicked, this, [this]{on_btnFileSend_clicked();});

    connect(this, &Presenter::btnFile1_clicked, this, [this]{on_btnFile1_clicked();});
    connect(this, &Presenter::btnFile2_clicked, this, [this]{on_btnFile2_clicked();});
    connect(this, &Presenter::btnFile3_clicked, this, [this]{on_btnFile3_clicked();});
    connect(this, &Presenter::btnRadarSend_clicked, this, [this]{on_btnRadarSend_clicked();});

    connect(tmk_main, &TMK_Main::LogMsg, main_window, &MainWindow::LogMessage);
    connect(tmk_main, &TMK_Main::LogErr, main_window, &MainWindow::LogError);
    connect(tmk_main, &TMK_Main::LogSuc, main_window, &MainWindow::LogSuccess);
    connect(tmk_main, &TMK_Main::ClearLog, main_window, &MainWindow::ClearLog);
}

Presenter::~Presenter()
{
    delete tmk_main;
}

/*
 *=======================================
 *
 * FUNCTION FOR TMK_MAIN
 *
 *=======================================
*/

QString lastPath = QDir::homePath();

void Presenter::on_btnInit_clicked()
{
    if(tmk_main->bInitialized && main_window_ui->spinTMKNumber->value() != tmk_main->TMK_num)
        main_window_ui->btnInit->setEnabled(true);
    else if(tmk_main->bInitialized)
        main_window_ui->btnInit->setEnabled(false);

    tmk_main->InitializeTMK(main_window_ui->spinTMKNumber->value());

    if(tmk_main->bInitialized)
    {
        main_window_ui->btnInit->setDisabled(true);
        main_window_ui->btnDeinit->setEnabled(true);
        main_window_ui->btnReset->setEnabled(true);
        manual_testing_ui->btnSend->setEnabled(true);
        file_testing_ui->btnFileSend->setEnabled(true);
        radar_testing_ui->btnRadarSend->setEnabled(true);
    }
    else
    {
        main_window_ui->btnInit->setEnabled(true);
        main_window_ui->btnDeinit->setDisabled(true);
        main_window_ui->btnReset->setDisabled(true);
        manual_testing_ui->btnSend->setDisabled(true);
        file_testing_ui->btnFileSend->setDisabled(true);
        radar_testing_ui->btnRadarSend->setDisabled(true);
    }

}

void Presenter::on_spinTMKNumber_valueChanged(int arg1)
{
    Q_UNUSED(arg1);
    if(tmk_main->bInitialized && main_window_ui->spinTMKNumber->value() != tmk_main->TMK_num)
    {
        main_window_ui->btnInit->setEnabled(true);
    }
    else if(tmk_main->bInitialized)
        main_window_ui->btnInit->setEnabled(false);
}

void Presenter::on_btnDeinit_clicked()
{
    main_window_ui->btnDeinit->setDisabled(true);
    main_window_ui->btnInit->setEnabled(true);
    manual_testing_ui->btnSend->setDisabled(true);
    file_testing_ui->btnFileSend->setDisabled(true);
    main_window->LogMessage("ТМК отключен");

    tmk_main->DeinitializeTMK();
}

void Presenter::on_btnReset_clicked()
{
    tmk_main->ResetBC();

    // Очистка таблицы ответных слов
    manual_testing_ui->tableResponseWords->setRowCount(0);

    // Очистка таблицы в режиме ЦБК-ПСС
    if(main_window_ui->tabWidget->currentIndex() == 2)
    {
        radar_testing_ui->tableWidget1->clearContents();
        radar_testing_ui->tableWidget2->clearContents();
        radar_testing_ui->tableWidget3->clearContents();

        tmk_main->tmk_radar->reset_files();
    }

    if(tmk_main->tmk_manual->getFormat() == CC_FMT_2)
    {
        manual_testing_ui->tableDataWords->clearContents();
        manual_testing_ui->tableDataWords->setRowCount(0);
    }
}

void Presenter::on_btnFile_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(main_window_ui->centralwidget, QObject::tr("Open File"), lastPath, QObject::tr("Text Files (*.txt)"));

    if (fileName.isEmpty())
        return;
    else
    {
        lastPath = QFileInfo(fileName).absolutePath();
        main_window_ui->tabWidget->setCurrentIndex(1);
    }

    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(main_window_ui->centralwidget, QObject::tr("Ошибка!"), QObject::tr("Невозможно открыть файл для чтения"));
        return;
    }

    file_testing_ui->tableFileContent->clearContents();
    tmk_main->tmk_file->ReadFile(&file);
}

void Presenter::on_btnClearLog_clicked()
{
    main_window->ClearLog();
}

void Presenter::on_tabWidget_clicked(int index)
{
    if(index == 1)
    {
        main_window_ui->tabWidget->setMaximumHeight(file_testing_ui->groupBoxDataWords->height() +
                                                    file_testing_ui->btnFileSend->height() + 1);
    }
    else
    {
        main_window_ui->tabWidget->setMaximumHeight(16777215);
    }
}

/*
 *=======================================
 *
 * FUNCTION FOR TMK_MANUAL
 *
 *=======================================
*/

void Presenter::set_manual_testing_ui(ManualTesting* pointer)
{
    manual_testing = pointer;
    manual_testing_ui = pointer->ui;

    set_TMK_Manual_data();

    connect(tmk_main->tmk_manual, &TMK_Manual::UpdateCW, manual_testing, &ManualTesting::UpdateCommandWord);
    connect(tmk_main->tmk_manual, &TMK_Manual::UpdateDW, manual_testing, &ManualTesting::UpdateDataWordsTable);
    connect(tmk_main->tmk_manual, &TMK_Manual::UpdateResponseWordTable, manual_testing, &ManualTesting::UpdateResponseWordTable);

    tmk_main->tmk_manual->UpdateCommandWord();
    tmk_main->tmk_manual->UpdateDataWordsTable();
}

void Presenter::set_TMK_Manual_data()
{
    int format_idx = manual_testing_ui->comboFormat->currentIndex();
    switch(format_idx)
    {
        case 0: config.format = CC_FMT_1; break;
        case 1: config.format = CC_FMT_2; break;
        case 2: config.format = CC_FMT_4; break;
        case 3: config.format = CC_FMT_5; break;
        case 4: config.format = CC_FMT_6; break;
        case 5: config.format = CC_FMT_7; break;
        case 6: config.format = CC_FMT_9; break;
        case 7: config.format = CC_FMT_10; break;
    }

    QString commandText = manual_testing_ui->comboCommand->currentText();

    if(commandText == "CMD_DYNAMIC_BUS_CONTROL")        config.command = CMD_DYNAMIC_BUS_CONTROL;
    else if(commandText == "CMD_SYNCHRONIZE")           config.command = CMD_SYNCHRONIZE;
    else if(commandText == "CMD_TRANSMIT_STATUS_WORD")  config.command = CMD_TRANSMIT_STATUS_WORD;
    else if(commandText == "CMD_INITIATE_SELF_TEST")    config.command = CMD_INITIATE_SELF_TEST;
    else if(commandText == "CMD_TRANSMITTER_SHUTDOWN")  config.command = CMD_TRANSMITTER_SHUTDOWN;
    else if(commandText == "CMD_OVERRIDE_TRANSMITTER_SHUTDOWN")         config.command = CMD_OVERRIDE_TRANSMITTER_SHUTDOWN;
    else if(commandText == "CMD_INHIBIT_TERMINAL_FLAG_BIT")             config.command = CMD_INHIBIT_TERMINAL_FLAG_BIT;
    else if(commandText == "CMD_OVERRIDE_INHIBIT_TERMINAL_FLAG_BIT")    config.command = CMD_OVERRIDE_INHIBIT_TERMINAL_FLAG_BIT;
    else if(commandText == "CMD_RESET_REMOTE_TERMINAL")                 config.command = CMD_RESET_REMOTE_TERMINAL;
    else if(commandText == "CMD_TRANSMIT_VECTOR_WORD")          config.command = CMD_TRANSMIT_VECTOR_WORD;
    else if(commandText == "CMD_SYNCHRONIZE_WITH_DATA_WORD")    config.command = CMD_SYNCHRONIZE_WITH_DATA_WORD;
    else if(commandText == "CMD_TRANSMIT_LAST_COMMAND_WORD")    config.command = CMD_TRANSMIT_LAST_COMMAND_WORD;
    else if(commandText == "CMD_TRANSMIT_BUILT_IN_TEST_WORD")   config.command = CMD_TRANSMIT_BUILT_IN_TEST_WORD;

    config.address      = manual_testing_ui->spinRTAddress->value();
    config.subaddress   = manual_testing_ui->spinSubAddress->value();
    config.direction    = manual_testing_ui->comboDirection->currentIndex();
    config.nwords       = manual_testing_ui->spinDataWords->value();

    tmk_main->tmk_manual->getManualConfig(config);
}

void Presenter::on_spinRTAddress_valueChanged(int arg1)
{
    Q_UNUSED(arg1);
    set_TMK_Manual_data();
    tmk_main->tmk_manual->UpdateCommandWord();
}

void Presenter::on_spinSubAddress_valueChanged(int arg1)
{
    Q_UNUSED(arg1);
    set_TMK_Manual_data();
    tmk_main->tmk_manual->UpdateCommandWord();
}

void Presenter::on_comboDirection_currentIndexChanged(int arg1)
{
    Q_UNUSED(arg1);
    set_TMK_Manual_data();
    tmk_main->tmk_manual->UpdateCommandWord();
}

void Presenter::on_comboFormat_currentIndexChanged(int arg1)
{
    Q_UNUSED(arg1);
    unsigned short format;

    switch(manual_testing_ui->comboFormat->currentIndex())
    {
        case 0: format = CC_FMT_1; break;
        case 1: format = CC_FMT_2; break;
        case 2: format = CC_FMT_4; break;
        case 3: format = CC_FMT_5; break;
        case 4: format = CC_FMT_6; break;
        case 5: format = CC_FMT_7; break;
        case 6: format = CC_FMT_9; break;
        case 7: format = CC_FMT_10; break;
    }


    if(format == CC_FMT_4 || format == CC_FMT_9)
    {
        manual_testing_ui->comboCommand->setVisible(true);
        manual_testing_ui->comboCommand->clear();

        manual_testing_ui->comboCommand->insertItem(0, "CMD_DYNAMIC_BUS_CONTROL");
        manual_testing_ui->comboCommand->insertItem(1, "CMD_SYNCHRONIZE");
        manual_testing_ui->comboCommand->insertItem(2, "CMD_TRANSMIT_STATUS_WORD");
        manual_testing_ui->comboCommand->insertItem(3, "CMD_INITIATE_SELF_TEST");
        manual_testing_ui->comboCommand->insertItem(4, "CMD_TRANSMITTER_SHUTDOWN");
        manual_testing_ui->comboCommand->insertItem(5, "CMD_OVERRIDE_TRANSMITTER_SHUTDOWN");
        manual_testing_ui->comboCommand->insertItem(6, "CMD_INHIBIT_TERMINAL_FLAG_BIT");
        manual_testing_ui->comboCommand->insertItem(7, "CMD_OVERRIDE_INHIBIT_TERMINAL_FLAG_BIT");
        manual_testing_ui->comboCommand->insertItem(8, "CMD_RESET_REMOTE_TERMINAL");

        if(format == CC_FMT_9)
        {
            manual_testing_ui->comboCommand->removeItem(0);
            manual_testing_ui->comboCommand->removeItem(1);
        }

    }
    else if(format == CC_FMT_5 || format == CC_FMT_6 || format == CC_FMT_10)
    {
        manual_testing_ui->comboCommand->setVisible(true);
        manual_testing_ui->comboCommand->clear();

        manual_testing_ui->comboCommand->insertItem(0, "CMD_TRANSMIT_VECTOR_WORD");
        manual_testing_ui->comboCommand->insertItem(1, "CMD_SYNCHRONIZE_WITH_DATA_WORD");
        manual_testing_ui->comboCommand->insertItem(2, "CMD_TRANSMIT_LAST_COMMAND_WORD");
        manual_testing_ui->comboCommand->insertItem(3, "CMD_TRANSMIT_BUILT_IN_TEST_WORD");
        manual_testing_ui->comboCommand->insertItem(4, "CMD_TRANSMITTER_SHUTDOWN");
        manual_testing_ui->comboCommand->insertItem(5, "CMD_OVERRIDE_TRANSMITTER_SHUTDOWN");

        if(format == CC_FMT_10)
        {
            manual_testing_ui->comboCommand->removeItem(0);
            manual_testing_ui->comboCommand->removeItem(1);
            manual_testing_ui->comboCommand->removeItem(1);
        }
    }
    else
        manual_testing_ui->comboCommand->hide();

    // set RT_DIRECTION 1
    if(format == CC_FMT_1 || format == CC_FMT_7)
    {
        manual_testing_ui->comboDirection->setCurrentIndex(0);
        manual_testing_ui->comboDirection->setDisabled(true);
    }
    else if(format == CC_FMT_2 || format == CC_FMT_4 || format == CC_FMT_9)
    {
        manual_testing_ui->comboDirection->setCurrentIndex(1);
        manual_testing_ui->comboDirection->setDisabled(true);
    }

    // set ADDRESSes
    if(format == CC_FMT_4 || format == CC_FMT_5 || format == CC_FMT_6 || format == CC_FMT_9 || format == CC_FMT_10)
    {
        manual_testing_ui->spinSubAddress->setMaximum(31);
        manual_testing_ui->spinSubAddress->setValue(31);
        manual_testing_ui->spinSubAddress->setDisabled(true);

        if(format == CC_FMT_9 || format == CC_FMT_10)
        {
            manual_testing_ui->spinRTAddress->setMaximum(31);
            manual_testing_ui->spinRTAddress->setValue(31);
            manual_testing_ui->spinRTAddress->setDisabled(true);
        }
        else
        {
            manual_testing_ui->spinRTAddress->setMaximum(30);
            manual_testing_ui->spinRTAddress->setValue(DEFAULT_RT_ADDRESS);
            manual_testing_ui->spinRTAddress->setEnabled(true);
        }
    }
    else if(format == CC_FMT_1 || format == CC_FMT_2)
    {
        manual_testing_ui->spinRTAddress->setMaximum(30);
        manual_testing_ui->spinRTAddress->setValue(DEFAULT_RT_ADDRESS);
        manual_testing_ui->spinRTAddress->setEnabled(true);

        manual_testing_ui->spinSubAddress->setMaximum(30);
        manual_testing_ui->spinSubAddress->setValue(DEFAULT_SUBADDRESS);
        manual_testing_ui->spinSubAddress->setEnabled(true);
    }
    if(format == CC_FMT_7)
    {
        manual_testing_ui->spinRTAddress->setMaximum(31);
        manual_testing_ui->spinRTAddress->setValue(31);
        manual_testing_ui->spinRTAddress->setDisabled(true);
    }

    // set DATAWORDS
    if(format == CC_FMT_1 || format == CC_FMT_2 || format == CC_FMT_7 || format == CC_FMT_10)
    {
        manual_testing_ui->spinDataWords->setEnabled(true);
        manual_testing_ui->spinDataWords->setMaximum(32);
        manual_testing_ui->spinDataWords->setMinimum(1);
        manual_testing_ui->spinDataWords->setValue(1);

        if(format == CC_FMT_2)
        {
            manual_testing_ui->tableDataWords->clearContents();
            manual_testing_ui->tableDataWords->setRowCount(0);
        }
        else if(format == CC_FMT_10)
        {
            manual_testing_ui->spinDataWords->setMaximum(1);
            manual_testing_ui->spinDataWords->setValue(1);
        }

//        tmk_main->tmk_manual->UpdateDataWordsTable();
    }
    else if(format == CC_FMT_4 || format == CC_FMT_5 || format == CC_FMT_6 || format == CC_FMT_9)
    {
        manual_testing_ui->spinDataWords->setDisabled(true);
        manual_testing_ui->spinDataWords->setMinimum(0);
        manual_testing_ui->spinDataWords->setValue(0);
        manual_testing_ui->tableDataWords->clearContents();

        if(format == CC_FMT_5)
        {
            manual_testing_ui->tableDataWords->setRowCount(0);
        }
        else if(format == CC_FMT_6)
        {
            manual_testing_ui->spinDataWords->setEnabled(true);
            manual_testing_ui->spinDataWords->setMaximum(1);
            manual_testing_ui->spinDataWords->setMinimum(1);
            manual_testing_ui->spinDataWords->setValue(1);
        }

        tmk_main->tmk_manual->UpdateDataWordsTable();
    }


    set_TMK_Manual_data();
    tmk_main->tmk_manual->UpdateCommandWord();
}

void Presenter::on_comboCommand_currentIndexChanged(int arg1)
{
    Q_UNUSED(arg1);

    set_TMK_Manual_data();

    // set RT_DIRECTION 2
    if(config.format == CC_FMT_5 || config.format == CC_FMT_6 || config.format == CC_FMT_10)
    {
        if(config.command == CMD_TRANSMIT_VECTOR_WORD ||
            config.command == CMD_TRANSMIT_LAST_COMMAND_WORD ||
            config.command == CMD_TRANSMIT_BUILT_IN_TEST_WORD)
        {
            manual_testing_ui->comboDirection->setCurrentIndex(1);
            manual_testing_ui->comboDirection->setDisabled(true);
        }
        else
        {
            manual_testing_ui->comboDirection->setCurrentIndex(0);
            manual_testing_ui->comboDirection->setDisabled(true);
        }
    }

    set_TMK_Manual_data();
    tmk_main->tmk_manual->UpdateCommandWord();
}

void Presenter::on_spinDataWords_valueChanged(int arg1)
{
    Q_UNUSED(arg1);

    set_TMK_Manual_data();

    tmk_main->tmk_manual->UpdateCommandWord();

    unsigned short box = manual_testing_ui->comboFormat->currentIndex();

    if(box != 1 && box != 2 && box != 3 && box != 4)
        tmk_main->tmk_manual->UpdateDataWordsTable();
}

void Presenter::on_btnUpdateDataWords_clicked()
{
    unsigned short box = manual_testing_ui->comboFormat->currentIndex();

    if(box != 1 && box != 2 && box != 3 && box != 4)
        tmk_main->tmk_manual->UpdateDataWordsTable();
}

void Presenter::on_btnSend_clicked()
{
    unsigned short txData[MAX_DATA_WORDS];
    if(config.format == CC_FMT_1 || config.format == CC_FMT_6 || config.format == CC_FMT_7 || config.format == CC_FMT_10)
    {
        for (int i = 0; i < config.nwords; i++)
        {
            bool ok;
            QString hexStr = manual_testing_ui->tableDataWords->item(i, 0)->text();
            if (hexStr.startsWith("0x"))
            {
                hexStr = hexStr.mid(2);
            }
            txData[i] = hexStr.toUShort(&ok, 16);

            if (!ok)
            {
                main_window->LogError(QString("Ошибка преобразования слова данных %1").arg(i+1));
                return;
            }

            main_window->LogMessage(QString("Слово данных %1: 0x%2").arg(i+1).arg(txData[i], 4, 16, QChar('0')));
        }
    }

    tmk_main->tmk_manual->ManualSend(txData);
}

/*
 *=======================================
 *
 * FUNCTION FOR TMK_FILE
 *
 *=======================================
*/

void Presenter::set_file_testing_ui(FileTesting* pointer)
{
    file_testing_ui = pointer->ui;
    file_testing = pointer;

    connect(tmk_main->tmk_file, &TMK_File::UpdateFCT, file_testing, &FileTesting::UpdateFileContentTable);
    connect(tmk_main->tmk_file, &TMK_File::InvalidFile, this, [this](const std::length_error& arg1){on_invalid_file(arg1);});
};

void Presenter::on_btnFileSend_clicked()
{
     tmk_main->tmk_file->FileSend();
}

void Presenter::on_invalid_file(const std::length_error& exception)
{
    QMessageBox::critical(main_window_ui->centralwidget, QObject::tr("Ошибка!"), QObject::tr(exception.what()));
}

/*
 *=======================================
 *
 * FUNCTION FOR TMK_RADAR
 *
 *=======================================
*/

void Presenter::set_radar_testing_ui(RadarTesting* pointer)
{
    radar_testing_ui = pointer->ui;
    radar_testing = pointer;

    connect(tmk_main->tmk_radar, &TMK_Radar::UpdT1, radar_testing, &RadarTesting::UpdateTable1);
    connect(tmk_main->tmk_radar, &TMK_Radar::UpdT2_3, radar_testing, &RadarTesting::UpdateTable2_3);
    connect(tmk_main->tmk_radar, &TMK_Radar::UpdT_INT, radar_testing, &RadarTesting::UpdateTables);
    connect(tmk_main->tmk_radar, &TMK_Radar::InvalidFile, this, [this](const std::length_error& arg1){on_invalid_file(arg1);});

}

TMK_Main* Presenter::get_function() {return tmk_main;}

void Presenter::on_btnFile1_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(main_window_ui->centralwidget, QObject::tr("Open File"), lastPath, QObject::tr("Text Files (*.txt)"));

    if (fileName.isEmpty())
        return;
    else
        lastPath = QFileInfo(fileName).absolutePath();


    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(main_window_ui->centralwidget, QObject::tr("Error"), QObject::tr("Could not open file for reading"));
        return;
    }

    radar_testing_ui->tableWidget1->clearContents();
    tmk_main->tmk_radar->ReadFile1(&file);
}

void Presenter::on_btnFile2_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(main_window_ui->centralwidget, QObject::tr("Open File"), lastPath, QObject::tr("Text Files (*.txt)"));

    if (fileName.isEmpty())
        return;
    else
        lastPath = QFileInfo(fileName).absolutePath();


    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(main_window_ui->centralwidget, QObject::tr("Error"), QObject::tr("Could not open file for reading"));
        return;
    }

    radar_testing_ui->tableWidget2->clearContents();
    tmk_main->tmk_radar->ReadFile2_3(&file, 2);
}

void Presenter::on_btnFile3_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(main_window_ui->centralwidget, QObject::tr("Open File"), lastPath, QObject::tr("Text Files (*.txt)"));

    if (fileName.isEmpty())
        return;
    else
        lastPath = QFileInfo(fileName).absolutePath();


    QFile file(fileName);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(main_window_ui->centralwidget, QObject::tr("Error"), QObject::tr("Could not open file for reading"));
        return;
    }

    radar_testing_ui->tableWidget3->clearContents();
    tmk_main->tmk_radar->ReadFile2_3(&file, 3);
}

void Presenter::on_btnRadarSend_clicked()
{
    tmk_main->tmk_radar->RadarSend(main_window_ui->textLog);
}
