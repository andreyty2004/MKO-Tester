#include "tmk_manual.h"
#include "tmk_main.h"
#include "tmk_utils.h"
#include "presenter.h"

#include <QDebug>

TMK_Manual::TMK_Manual(TMK_Main* pointer)
    : tmk_main(pointer)
{}

TMK_Manual::~TMK_Manual()
{}


void TMK_Manual::getManualConfig(const ManualConfig &config)
{
    address     = config.address;
    subaddress  = config.subaddress;
    direction   = config.direction;
    nwords      = config.nwords;
    format      = config.format;
    command     = config.command;
}

void TMK_Manual::UpdateCommandWord()
{
    unsigned short cmdWord;
    if(format == CC_FMT_1 || format == CC_FMT_2 || format == CC_FMT_7)
        cmdWord = CW(address, direction, subaddress, nwords);
    else
        cmdWord = CWM(address, command);

    emit UpdateCW(cmdWord);
}

void TMK_Manual::UpdateDataWordsTable()
{
    emit UpdateDW();
}

void TMK_Manual::ManualSend(unsigned short txData[MAX_DATA_WORDS])
{
    if (!tmk_main->bInitialized || !tmk_main->bBCReset) {
        emit tmk_main->LogErr("Сначала выполните инициализацию и сброс контроллера");
        return;
    }

    emit tmk_main->ClearLog();
    emit tmk_main->LogMsg("------ОТПРАВКА СООБЩЕНИЯ------","bold","","gray");

    bcdefbase(base);

    // UpdateFormat();

    unsigned short cmdWord;
    if(format == CC_FMT_1 || format == CC_FMT_2 || format == CC_FMT_7)
    {
        cmdWord = CW(address, direction, subaddress, nwords);
        bcputw(0, cmdWord);
    }
    else
    {
        cmdWord = CWM(address, command);
        bcputw(0, cmdWord);
    }

    emit tmk_main->LogMsg(QString("Командное слово (HEX): 0x%1").arg(cmdWord, 4, 16, QChar('0')));

    if(format == CC_FMT_1 || format == CC_FMT_6 || format == CC_FMT_7 || format == CC_FMT_10) // if format is 4-5-6 add widget dynamically to layout
    {
        if (nwords > 0)
        {
            bcputblk(1, txData, nwords);
        }
    }

    // Запуск передачи
    switch(format)
    {
        case CC_FMT_1: bcstart(base, CC_FMT_1); break;
        case CC_FMT_2: bcstart(base, CC_FMT_2); break;
        case CC_FMT_4: bcstart(base, CC_FMT_4); break;
        case CC_FMT_5: bcstart(base, CC_FMT_5); break;
        case CC_FMT_6: bcstart(base, CC_FMT_6); break;
        case CC_FMT_7: bcstart(base, CC_FMT_7); break;
        case CC_FMT_9: bcstart(base, CC_FMT_9); break;
        case CC_FMT_10: bcstart(base, CC_FMT_10); break;
    }

    CheckInterruptManual();
}

void TMK_Manual::CheckInterruptManual()
{
    if (!tmk_main->hEvent) return;

    DWORD waitResult = WaitForSingleObject(tmk_main->hEvent, 1000);

    if (waitResult == WAIT_OBJECT_0)
    {
        ResetEvent(tmk_main->hEvent);

        // Получение данных прерывания
        tmkgetevd(&tmk_main->tmkEvD);

        // Отображение результатов
        QTableWidget* temp_table = new QTableWidget;
        temp_table->setColumnCount(4);

        temp_table->setRowCount(0);

        int row = 0;

        // Тип прерывания
        temp_table->insertRow(row);
        temp_table->setItem(row, 0, new QTableWidgetItem("Тип прерывания"));
        temp_table->setItem(row, 1, new QTableWidgetItem(QString::number(tmk_main->tmkEvD.nInt)));
        temp_table->setItem(row, 2, new QTableWidgetItem("-"));

        QString intType;
        switch (tmk_main->tmkEvD.nInt)
        {
            case 1: intType = "Нормальное завершение (bclntNorm)";  break;
            case 2: intType = "Исключительная ситуация (bclntExc)"; break;
            default: intType = "Неизвестный тип";
        }
        temp_table->setItem(row, 3, new QTableWidgetItem(intType));
        row++;

        // Режим
        temp_table->insertRow(row);
        temp_table->setItem(row, 0, new QTableWidgetItem("Режим"));
        temp_table->setItem(row, 1, new QTableWidgetItem(QString::number(tmk_main->tmkEvD.wMode)));
        temp_table->setItem(row, 2, new QTableWidgetItem("-"));

        QString mode;
        switch (tmk_main->tmkEvD.wMode)
        {
            case BC_MODE: mode = "Контроллер канала (КК)";      break;
            case RT_MODE: mode = "Оконечное устройство (ОУ)";   break;
            case MT_MODE: mode = "Монитор (МТ)";                break;
            default: mode = "Не определен";
        }
        temp_table->setItem(row, 3, new QTableWidgetItem(mode));

        row++;
        // Результат
        temp_table->insertRow(row);
        temp_table->setItem(row, 0, new QTableWidgetItem("Слово результата"));
        temp_table->setItem(row, 1, new QTableWidgetItem(
                                                          QString("0x%1").arg(tmk_main->tmkEvD.bc.wResult, 4, 16, QChar('0'))));
        temp_table->setItem(row, 2, new QTableWidgetItem(
                                                          ToBinaryString(tmk_main->tmkEvD.bc.wResult)));
        temp_table->setItem(row, 3, new QTableWidgetItem(
                                                          tmk_main->tmkEvD.bc.wResult == 0 ? "Нормальное завершение" : AnalyzeResultWord(tmk_main->tmkEvD.bc.wResult)));
        row++;

        unsigned short AW1;
        unsigned short AW2;

        if(tmk_main->tmkEvD.nInt == 2)
        {
            AW1 = tmk_main->tmkEvD.bc.wAW1;
            AW2 = tmk_main->tmkEvD.bc.wAW2;
        }
        else
        {
            DWORD temp = bcgetansw(format);
            QString temp_str = ToBinaryString(temp);
            QString aw1, aw2;
            temp_str.remove(" ");
            for(int i = 0; i <= 15; ++i)
                aw2 += temp_str[i];

            for(int i = 16; i <= 31; ++i)
                aw1 += temp_str[i];
            bool ok;
            AW1 = aw1.toUShort(&ok, 2);
            AW2 = aw2.toUShort(&ok, 2);
        }

        QString format_tmp;
        switch(format)
        {
            case CC_FMT_1: format_tmp = "CC_FMT_1"; break;
            case CC_FMT_2: format_tmp = "CC_FMT_2"; break;
            case CC_FMT_4: format_tmp = "CC_FMT_4"; break;
            case CC_FMT_5: format_tmp = "CC_FMT_5"; break;
            case CC_FMT_6: format_tmp = "CC_FMT_6"; break;
            case CC_FMT_7: format_tmp = "CC_FMT_7"; break;
            case CC_FMT_9: format_tmp = "CC_FMT_9"; break;
            case CC_FMT_10: format_tmp = "CC_FMT_10"; break;
        }

        // Ответное слово 1
        temp_table->insertRow(row);
        temp_table->setItem(row, 0, new QTableWidgetItem("Ответное слово 1"));
        temp_table->setItem(row, 1, new QTableWidgetItem(
                                                          QString("0x%1").arg(AW1, 4, 16, QChar('0'))));
        temp_table->setItem(row, 2, new QTableWidgetItem(
                                                          ToBinaryString(AW1)));
        temp_table->setItem(row, 3, new QTableWidgetItem(format == CC_FMT_7 || format == CC_FMT_9 || format == CC_FMT_10 ?
                                                          QString("Не определено для формата %1").arg(format_tmp) : AnalyzeResponseWord(AW1)));
        row++;

        // Ответное слово 2
        temp_table->insertRow(row);
        temp_table->setItem(row, 0, new QTableWidgetItem("Ответное слово 2"));
        temp_table->setItem(row, 1, new QTableWidgetItem(
                                                          QString("0x%1").arg(AW2, 4, 16, QChar('0'))));
        temp_table->setItem(row, 2, new QTableWidgetItem(
                                                          ToBinaryString(AW2)));
        temp_table->setItem(row, 3, new QTableWidgetItem(
                                                          AW2 == 0xFFFF ? QString("Не определено для формата %1").arg(format_tmp) : AnalyzeResponseWord(AW2)));

        // Слова данных усли ОУ их передает
        if((format == CC_FMT_2 || format == CC_FMT_5) && tmk_main->tmkEvD.nInt == 1)
        {
            if(format == CC_FMT_5) nwords = 1;

            unsigned short rxData[MAX_DATA_WORDS];
            bcgetblk(2, rxData, nwords);

            temp_table->setRowCount(nwords);

            for (int i = 0; i < nwords; ++i)
            {
                QTableWidgetItem *hexItem = new QTableWidgetItem(QString("0x%1").arg(rxData[i], 4, 16, QChar('0')));
                temp_table->setItem(i, 0, hexItem);

                QTableWidgetItem *binItem = new QTableWidgetItem(ToBinaryString(rxData[i]));
                temp_table->setItem(i, 1, binItem);
            }
        }

        emit UpdateResponseWordTable(temp_table);

        emit tmk_main->LogSuc("ПОЛУЧЕНО ПРЕРЫВАНИЕ!");
    }
    else if(waitResult == WAIT_TIMEOUT)
    {
        emit tmk_main->LogErr("НЕ ПОЛУЧЕНО ПРЕРЫВАНИЕ!");
    }
    emit tmk_main->LogMsg("--------------------------------------------", "bold", "", Qt::gray);
}


QString TMK_Manual::AnalyzeResponseWord(unsigned short word)
{
    QString analysis;

    int addr = (word >> 11) & 0x1F;
    analysis += QString("Адрес: %1").arg(addr);

    if (word & ERROR_MASK)  analysis +=  "-Ошибка сообщения-";
    if (word & SREQ_MASK)   analysis +=  "-Запрос обслуживания-";
    if (word & BRCST_MASK)  analysis +=  "-Групповая команда-";
    if (word & BUSY_MASK)   analysis +=  "-Подсистема занята-";
    if (word & SSFL_MASK)   analysis +=  "-Неисправность подсистемы-";
    if (word & DNBA_MASK)   analysis +=  "-Принято управление";
    if (word & RTFL_MASK)   analysis +=  "-Неисправность терминала-";

    return analysis;
}

QString TMK_Manual::AnalyzeResultWord(unsigned short word)
{
    QString analysis;

    if (word & S_ERAO_MASK) analysis    +=  "-Ошибка адреса ОУ в ОС-";
    if (word & S_MEO_MASK) analysis     +=  "-Ошибка манчестерского кода при приеме-";
    if (word & S_IB_MASK) analysis      +=  "-Установлен бит в поле флагов ОС-";
    if (word & S_TO_MASK) analysis      +=  "-Таймаут при приеме-";
    if (word & S_EM_MASK) analysis      +=  "-Ошибка доступа к ДОЗУ со стороны канала-";
    if (word & S_EBC_MASK) analysis     +=  "-Ошибка эхоконтроля при передачи-";
    if (word & S_ELN_MASK) analysis     +=  "-Ошибка числа ИС-";

    return analysis;
}





