#ifndef TMK_MAIN_H
#define TMK_MAIN_H

#include "tmk_driver.h"
#include "tmk_manual.h"
#include "tmk_file.h"
#include "tmk_radar.h"

#include <windows.h>

class MainWindow;
class ManualTesting;
class FileTesting;
class RadarTesting;
class Presenter;

class TMK_Main : public QObject
{
    Q_OBJECT

public:
    TMK_Main(QObject* parent = nullptr);
    ~TMK_Main();

    bool _InitializeTMK_(int tmkNum);
    void InitializeTMK(int tmkNum);
    void UpdateINITButton();
    void DeinitializeTMK();
    void GetTMKInfo();
    void ResetBC();

    friend class Presenter;
    friend class TMK_Manual;
    friend class TMK_File;
    friend class TMK_Radar;

signals:
    void LogMsg(QString message, QString weight = "normal", QString style = "normal", QColor color = "white", QColor background = "black");
    void LogErr(QString message);
    void LogSuc(QString message);
    void ClearLog();

private:
    TTmkConfigData      tmkCfg;
    TTmkEventData       tmkEvD;
    int                 TMK_num;
    HANDLE              hEvent;
    bool                bInitialized;
    bool                bBCReset;

    TMK_Manual*         tmk_manual;
    TMK_File*           tmk_file;
    TMK_Radar*          tmk_radar;
};

#endif // TMK_MAIN_H
