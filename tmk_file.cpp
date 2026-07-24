#include "tmk_file.h"
#include "tmk_main.h"
#include "tmk_utils.h"
#include "tmk_variables.h"

#include <QTextStream>
#include <QDebug>

TMK_File::TMK_File(TMK_Main* pointer)
    : tmk_main(pointer)
{}

TMK_File::~TMK_File()
{}

void TMK_File::ReadFile(QFile* file)
{
    QTextStream in(file);

    format.clear();
    cmdWord.clear();
    ansWord.clear();
    txData.clear();

    QString line;
    int temp = 0;

    while (!in.atEnd())
    {
        line = in.readLine();
        QList<QString> fields = line.split(" ");
        try
        {
            if(fields.length() < 2)
                throw std::length_error("Неверно заданы параметры в файле");

            cmdWord.append(std::move(fields[0]));
            ansWord.append(std::move(fields[1]));

            if(fields.length() > 2)
                for(int i = 2; i < fields.length(); ++i)
                {
                    txData.push_back(QList<QString>());
                    txData[temp].append(std::move(fields[i]));
                }
            bool ok;
            unsigned short format_tmp = DetermineFormat(cmdWord[temp].toUShort(&ok, 16), txData[temp].isEmpty());
            format.append(format_tmp);

            ++temp;
        }
        catch(const std::length_error& e) {emit InvalidFile(e); break;}
    }
    file->close();
    UpdateFileContentTable();
}

void TMK_File::UpdateFileContentTable()
{
    int count_rows = cmdWord.length();

    QTableWidget* temp_table = new QTableWidget;

    temp_table->setRowCount(count_rows);
    temp_table->setColumnCount(4);

    for (int i = 0; i < count_rows; ++i)
    {
        QString format_tmp;
        switch(format[i])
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

        QTableWidgetItem *format_ = new QTableWidgetItem(format_tmp);
        temp_table->setItem(i, 0, format_);

        QTableWidgetItem *cmd_word = new QTableWidgetItem(cmdWord[i]);
        temp_table->setItem(i, 1, cmd_word);

        QTableWidgetItem *ans_word  = new QTableWidgetItem(ansWord[i]);
        temp_table->setItem(i, 2, ans_word);

        QTableWidgetItem *tx_Data  = new QTableWidgetItem();
        QString tmp = "";

        for(int j = 0; j < txData[i].length(); ++j)
        {
            tmp.append(txData[i][j]);
            tmp.append("  ");
        }
        tx_Data->setText(tmp);
        temp_table->setItem(i, 3, tx_Data);
    }
    emit UpdateFCT(temp_table);
}

 void TMK_File::FileSend()
 {
     if (!tmk_main->bInitialized || !tmk_main->bBCReset) {
         emit tmk_main->LogErr("Сначала выполните инициализацию и сброс контроллера");
         return;
     }

     emit tmk_main->ClearLog();

     // Установка базы
     bcdefbase(0);

     bool ok;
     for(int i = 0; i < cmdWord.length(); ++i)
     {
         bcputw(0, cmdWord[i].toUShort(&ok, 16));

         if(format[i] == CC_FMT_1 || format[i] == CC_FMT_6 || format[i] == CC_FMT_7 || format[i] == CC_FMT_10)
         {
             unsigned short txData_temp[MAX_DATA_WORDS];
             for(int j = 0; j < txData[i].length(); ++j)
                 txData_temp[j] = txData[i][j].toUShort(&ok, 16);

             bcputblk(1, txData_temp, txData[i].length());
         }
         bcstart(0, format[i]);
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== СООБЩЕНИЕ %1 ===========================================").arg(i + 1), "bold", "", Qt::cyan);

         QString format_tmp;
         switch(format[i])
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
         emit tmk_main->LogMsg(QString("Формат:\t\t        %1").arg(format_tmp), "bold", "", Qt::gray);
         emit tmk_main->LogMsg(QString("КС:\t\t            %1").arg(cmdWord[i]), "bold", "", Qt::gray);
         if((format[i] == CC_FMT_7 || format[i] == CC_FMT_9 || format[i] == CC_FMT_10) && ansWord[i] != "XXXX")
             emit tmk_main->LogMsg(QString("ОС не передается в %1").arg(format_tmp), "bold", "", Qt::darkYellow);
         else
             emit tmk_main->LogMsg(QString("Ожидаемое ОС:\t    %1").arg(ansWord[i]), "bold", "", Qt::gray);

         QString tmp = "";

         for(int j = 0; j < txData[i].length(); ++j)
         {
             tmp.append(txData[i][j]);
             tmp.append("  ");
         }

         if(format[i] == CC_FMT_2 || format[i] == CC_FMT_5)
             emit tmk_main->LogMsg(QString("Ожидаемые ИС:\t %1").arg(tmp), "bold", "", Qt::gray);
         else if(format[i] == CC_FMT_4 || format[i] == CC_FMT_9)
             emit tmk_main->LogMsg(QString("ИС не передаются в %1").arg(format_tmp), "bold", "", Qt::darkYellow);
         else
             emit tmk_main->LogMsg(QString("Отправляемые ИС:\t  %1").arg(tmp), "bold", "", Qt::gray);

         emit tmk_main->LogMsg(QString("-----------------------------------------------------------------------"));

         CheckInterruptFile(i);
     }
 }

 void TMK_File::CheckInterruptFile(int i)
 {
         if (!tmk_main->hEvent) return;
         DWORD waitResult = WaitForSingleObject(tmk_main->hEvent, 1000);

         if (waitResult == WAIT_OBJECT_0)
         {
             ResetEvent(tmk_main->hEvent);

             tmkgetevd(&tmk_main->tmkEvD);

             emit tmk_main->LogSuc("ПОЛУЧЕНО ПРЕРЫВАНИЕ!");

             QString intType;
             switch (tmk_main->tmkEvD.nInt)
             {
                 case 1: intType = "Нормальное завершение (bclntNorm)";  break;
                 case 2: intType = "Исключительная ситуация (bclntExc)"; break;
                 case 5: intType = "Прерывание ТМК (tmkIntOth)";         break;
                 default: intType = "Неизвестный тип";
             }

             if(tmk_main->tmkEvD.nInt == 1)
                 emit tmk_main->LogMsg(QString("Тип прерывания: <span style='color:green;'>%1</span>").arg(intType), "bold");
             else
                 emit tmk_main->LogMsg(QString("Тип прерывания: <span style='color:orange;'>%1</span>").arg(intType), "bold");


             emit tmk_main->LogMsg(QString("Слово результата: 0x%1 | %2").arg(tmk_main->tmkEvD.bc.wResult, 4, 16, QChar('0')).arg(tmk_main->tmkEvD.bc.wResult == 0 ? "Нормальное завершение" : AnalyzeResultWord(tmk_main->tmkEvD.bc.wResult)), "bold");

             unsigned short AW1;
             unsigned short AW2;

             if(tmk_main->tmkEvD.nInt == 2)
             {
                 AW1 = tmk_main->tmkEvD.bc.wAW1;
                 AW2 = tmk_main->tmkEvD.bc.wAW2;
             }
             else
             {
                 DWORD temp = bcgetansw(format[i]);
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
             switch(format[i])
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

             if(format[i] == CC_FMT_7 || format[i] == CC_FMT_9 || format[i] == CC_FMT_10)
                 emit tmk_main->LogMsg(QString("ОС1:\t%1 \t |%2").arg(AW1, 4, 16, QChar('0')).arg(QString("Не определено для формата %1").arg(format_tmp)), "bold");
             else
                 emit tmk_main->LogMsg(QString("ОС1:\t%1 \t |%2").arg(AW1, 4, 16, QChar('0')).arg(AnalyzeResponseWord(AW1)), "bold");
             emit tmk_main->LogMsg(QString("OC2:\t%1 \t |%2").arg(AW2, 4, 16, QChar('0')).arg(AW2 == 0xFFFF ? QString("Не определено для формата %1").arg(format_tmp) : AnalyzeResponseWord(AW2)), "bold");

             if((format[i] == CC_FMT_2 || format[i] == CC_FMT_5))
             {
                 if(tmk_main->tmkEvD.nInt == 1)
                 {
                     bool ok;
                     unsigned short nwords = cmdWord[i].toUShort(&ok, 16) & 0x1F;
                     unsigned short rxData[MAX_DATA_WORDS];
                     bcgetblk(2, rxData, nwords);

                     for(int j = 0; j < nwords; ++j)
                         emit tmk_main->LogMsg(QString("ИС %1:\t%2").arg(j).arg(rxData[j], 4, 16, QChar('0')), "bold");
                 }
                 else
                     emit tmk_main->LogMsg(QString("ИС: не действительны"), "bold", "", "orange");
             }
         }
         else if(waitResult == WAIT_TIMEOUT)
         {
             emit tmk_main->LogErr("НЕ ПОЛУЧЕНО ПРЕРЫВАНИЕ!");
         }
 }

int TMK_File::DetermineFormat(unsigned short cmdWord, bool with_data)
{
    int subaddr = (cmdWord >> 5) & 0x1F;
    int address = (cmdWord >> 11) & 0x1F;


    if(address == 31)
    {
        if (subaddr == 31 || subaddr == 0)
        {
            if(with_data)
                return CC_FMT_10;
            return CC_FMT_9;
        }
        return CC_FMT_7;
    }

    if (subaddr == 31 || subaddr == 0)
    {
        int cmdCode = cmdWord & 0x1F;  // биты 4-0, код команды

        if (cmdCode == 16 || cmdCode == 18 || cmdCode == 19) return CC_FMT_5;
        if (cmdCode == 17 || cmdCode == 20 || cmdCode == 21) return CC_FMT_6;
        return CC_FMT_4;

    }

    int dir = (cmdWord >> 10) & 1;  // бит 10: 0 = прием, 1 = передача

    if (dir == 0)
        return CC_FMT_1;
    else
        return CC_FMT_2;
}

QString TMK_File::AnalyzeResponseWord(unsigned short word)
{
    QString analysis;

    int addr = (word >> 11) & 0x1F;
    analysis += QString("Адрес: %1").arg(addr);

    if (word & ERROR_MASK) analysis += "-Ошибка сообщения-";
    if (word & SREQ_MASK) analysis += "-Запрос обслуживания-";
    if (word & BRCST_MASK) analysis += "-Групповая команда-";
    if (word & BUSY_MASK) analysis += "-Подсистема занята-";
    if (word & SSFL_MASK) analysis += "-Неисправность подсистемы-";
    if (word & DNBA_MASK) analysis += "-Принято управление";
    if (word & RTFL_MASK) analysis += "-Неисправность терминала-";

    return analysis;
}

QString TMK_File::AnalyzeResultWord(unsigned short word)
{
    QString analysis;

    if (word & S_ERAO_MASK) analysis += "-Ошибка адреса ОУ в ОС-";
    if (word & S_MEO_MASK) analysis += "-Ошибка манчестерского кода при приеме-";
    if (word & S_IB_MASK) analysis += "-Установлен бит в полу флагов ОС-";
    if (word & S_TO_MASK) analysis += "-Таймаут при приеме-";
    if (word & S_EM_MASK) analysis += "-Ошибка доступа к ДОЗУ со стороны канала-";
    if (word & S_EBC_MASK) analysis += "-Ошибка эхоконтроля при передачи-";
    if (word & S_ELN_MASK) analysis += "-Ошибка числа ИС-";

    return analysis;
}


