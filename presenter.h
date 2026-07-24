#ifndef PRESENTER_H
#define PRESENTER_H

#include <QObject>

#include "ui_mainwindow.h"
#include "ui_manualtesting.h"
#include "ui_filetesting.h"
#include "ui_radartesting.h"

#include "tmk_main.h"

class MainWindow;
class ManualTesting;
class FileTesting;
class RadarTesting;

class TMK_Main;

struct ManualConfig
{
    unsigned short address;
    unsigned short subaddress;
    unsigned short direction;
    unsigned short format;
    unsigned short nwords;
    unsigned short command;
};

class Presenter : public QObject
{
    Q_OBJECT
public:
    Presenter(MainWindow* pointer, QObject* parent = nullptr);
    ~Presenter();

    void set_manual_testing_ui(ManualTesting* pointer);
    void set_file_testing_ui(FileTesting* pointer);
    void set_radar_testing_ui(RadarTesting* pointer);
    void set_TMK_Manual_data();

    TMK_Main* get_function();

    friend class TMK_Main;

signals:
    void btnInit_clicked();
    void btnDeinit_clicked();
    void btnReset_clicked();
    void btnFile_clicked();
    void btnClearLog_clicked();
    void tabWidget_clicked(int index);
    void spinTMKNumber_valueChanged(int arg1);

    void spinRTAddress_valueChanged(int arg1);
    void spinSubAddress_valueChanged(int arg1);
    void spinDataWords_valueChanged(int arg1);
    void comboDirection_currentIndexChanged(int arg1);
    void comboFormat_currentIndexChanged(int arg1);
    void comboCommand_currentIndexChanged(int arg1);
    void btnUpdateDataWords_clicked();
    void btnSend_clicked();

    void btnFileSend_clicked();

    void btnFile1_clicked();
    void btnFile2_clicked();
    void btnFile3_clicked();
    void btnRadarSend_clicked();

private slots:
    void on_btnInit_clicked();
    void on_btnDeinit_clicked();
    void on_btnReset_clicked();
    void on_btnFile_clicked();
    void on_btnClearLog_clicked();
    void on_tabWidget_clicked(int index);
    void on_spinTMKNumber_valueChanged(int arg1);

    void on_spinRTAddress_valueChanged(int arg1);
    void on_spinSubAddress_valueChanged(int arg1);
    void on_spinDataWords_valueChanged(int arg1);
    void on_comboDirection_currentIndexChanged(int arg1);
    void on_comboFormat_currentIndexChanged(int arg1);
    void on_comboCommand_currentIndexChanged(int arg1);
    void on_btnUpdateDataWords_clicked();
    void on_btnSend_clicked();

    void on_btnFileSend_clicked();

    void on_btnFile1_clicked();
    void on_btnFile2_clicked();
    void on_btnFile3_clicked();
    void on_btnRadarSend_clicked();

    void on_invalid_file(const std::length_error& exception);

private:
    Ui::MainWindow*     main_window_ui;
    Ui::ManualTesting*  manual_testing_ui;
    Ui::FileTesting*    file_testing_ui;
    Ui::RadarTesting*   radar_testing_ui;

    MainWindow*         main_window;
    ManualTesting*      manual_testing;
    FileTesting*        file_testing;
    RadarTesting*       radar_testing;

    TMK_Main*           tmk_main;

    ManualConfig config;
};

#endif // PRESENTER_H
