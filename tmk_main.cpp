#include "tmk_main.h"
#include "presenter.h"

#include <QDebug>

TMK_Main::TMK_Main(QObject* parent)
    : QObject{parent}
    , TMK_num(0)
    , hEvent(nullptr)
    , bInitialized(false)
    , bBCReset(false)
{
    tmk_manual  = new TMK_Manual(this);
    tmk_file    = new TMK_File(this);
    tmk_radar   = new TMK_Radar(this);
}

TMK_Main::~TMK_Main()
{
    if (bInitialized)
    {
        tmkdone(ALL_TMKS);
        TmkClose();
        if (hEvent)
            CloseHandle(hEvent);
    }

    delete tmk_manual;
    delete tmk_file;
    delete tmk_radar;
}


bool TMK_Main::_InitializeTMK_(int tmkNum)
{
    emit ClearLog();
    emit LogMsg("------ИНИЦИАЛИЗАЦИЯ ТМК------", "bold");

    if (TmkOpen() != 0)
    {
        emit LogErr("TmkOpen() - не удалось открыть драйвер");
        emit LogMsg("------------------------------------------\n", "bold");

        return false;
    }
    emit LogSuc("TmkOpen()");

    if (tmkconfig(tmkNum) != 0)
    {
        emit LogErr("tmkconfig() - не удалось сконфигурировать устройство");
        emit LogMsg("------------------------------------------\n", "bold");
        TmkClose();
        return false;
    }
    emit LogSuc("tmkconfig()");

    tmkselect(tmkNum);
    emit LogMsg("ТМК выбран");
    emit LogMsg("------------------------------------------\n", "bold");
    return true;
}

void TMK_Main::InitializeTMK(int tmkNum)
{
    if(bInitialized)
    {
        TmkClose();
        bInitialized = false;
    }

    if (_InitializeTMK_(tmkNum))
    {
        GetTMKInfo();

        hEvent = CreateEvent(NULL, TRUE, FALSE, NULL);
        if (!hEvent)
        {
            emit LogErr("CreateEvent() - не удалось создать событие");
            return;
        }

        bInitialized = true;

        emit LogSuc("ТМК успешно инициализирован");
    }
}

void TMK_Main::DeinitializeTMK()
{
    tmkdone(ALL_TMKS);
    TmkClose();
    if (hEvent)
        CloseHandle(hEvent);
}

void TMK_Main::GetTMKInfo()
{
    tmkgetinfo(&tmkCfg);

    emit LogMsg("------ИНФОРМАЦИЯ О ТМК--------","bold","",Qt::gray);
    emit LogMsg(QString("Номер ТМК:\t           %1").arg(TMK_num), "", "", Qt::gray);
    emit LogMsg(QString("Тип устройства:\t      %1").arg(tmkCfg.nType), "", "", Qt::gray);
    emit LogMsg(QString("Название:\t\t          %1").arg(tmkCfg.szName), "", "", Qt::gray);
    emit LogMsg(QString("I/O порты:\t\t         0x%1").arg(tmkCfg.wPorts1, 3, 16, QChar('0')), "", "", Qt::gray);
    emit LogMsg("------------------------------------------","bold","",Qt::gray);
}

void TMK_Main::ResetBC()
{
    if (!bInitialized) return;

    if (bcreset() != 0) {
        emit LogErr("bcreset() - ошибка сброса контроллера канала");
        return;
    }

    emit LogSuc("bcreset() - контроллер канала сброшен");
    bBCReset = true;

    // Определение обработчика прерываний
    tmkdefevent(hEvent, TRUE);
    emit LogMsg("Обработчик прерываний настроен");
}
