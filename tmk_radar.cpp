#include "tmk_radar.h"
#include "tmk_main.h"
#include "tmk_utils.h"
#include "tmk_variables.h"

#include <QTextStream>
#include <QFileDialog>
#include <QMessageBox>
#include <QDir>

QString lastPathRadar = QDir::homePath();

TMK_Radar::TMK_Radar(TMK_Main* pointer)
    : tmk_main(pointer)
{}

TMK_Radar::~TMK_Radar()
{}

void TMK_Radar::ReadFile1(QFile* file)
{
    file1 = false;

    QTextStream in(file);

    format1.clear();
    cmdWord1.clear();
    txData1.clear();

    QString line;
    int temp = 0;

    try
    {
        while (!in.atEnd())
        {
            line = in.readLine();
            QList<QString> fields = line.split(" ");

            if(fields.length() == 0)
                throw std::length_error("Неверно заданы параметры в файле");

            cmdWord1.append(std::move(fields[0]));
            txData1.push_back(QList<QString>());
            if(fields.length() > 1)
                for(int i = 1; i < fields.length(); ++i)
                    txData1[temp].append(std::move(fields[i]));
            bool ok;
            unsigned short format_tmp = DetermineFormat(cmdWord1[temp].toUShort(&ok, 16), txData1[temp].isEmpty());
            format1.append(format_tmp);

            ++temp;
        }

        if(temp < 3)
            throw std::length_error("Неверно заданы параметры в файле");
    }
    catch(const std::length_error& e)
    {
        emit InvalidFile(e);
        file->close();
        return;
    }

    file->close();
    UpdateTable1();
}

void TMK_Radar::ReadFile2_3(QFile* file, int i)
{
    QTextStream in(file);

    try
    {
        if(i == 2)
        {
            file2 = false;

            format2.clear();
            cmdWord2.clear();
            txData2.clear();

            QString line;
            int temp = 0;

            while (!in.atEnd())
            {
                line = in.readLine();
                QList<QString> fields = line.split(" ");

                if(fields.length() == 0)
                    throw std::length_error("Неверно заданы параметры в файле");

                cmdWord2.append(std::move(fields[0]));
                txData2.push_back(QList<QString>());
                if(fields.length() > 1)
                    for(int i = 1; i < fields.length(); ++i)
                        txData2[temp].append(std::move(fields[i]));
                bool ok;
                unsigned short format_tmp = DetermineFormat(cmdWord2[temp].toUShort(&ok, 16), txData2[temp].isEmpty());
                format2.append(format_tmp);

                ++temp;
            }

            if(temp != 2)
                throw std::length_error("Неверно заданы параметры в файле");
        }
        else if(i == 3)
        {
            file3 = false;

            format3.clear();
            cmdWord3.clear();
            txData3.clear();

            QString line;
            int temp = 0;

            while (!in.atEnd())
            {
                line = in.readLine();
                QList<QString> fields = line.split(" ");

                if(fields.length() == 0)
                    throw std::length_error("Неверно заданы параметры в файле");

                cmdWord3.append(std::move(fields[0]));
                txData3.push_back(QList<QString>());
                if(fields.length() > 1)
                    for(int i = 1; i < fields.length(); ++i)
                        txData3[temp].append(std::move(fields[i]));
                bool ok;
                unsigned short format_tmp = DetermineFormat(cmdWord3[temp].toUShort(&ok, 16), txData3[temp].isEmpty());
                format3.append(format_tmp);

                ++temp;
            }

            if(temp != 2)
                throw std::length_error("Неверно заданы параметры в файле");
        }
    }
    catch(const std::length_error& e)
    {
        emit InvalidFile(e);
        file->close();
        return;
    }

    file->close();
    UpdateTable2_3(i);
 }

void TMK_Radar::UpdateTable1()
 {
     QTableWidget* temp_table = new QTableWidget;
     temp_table->setColumnCount(5);

     temp_table->setRowCount(3);
     temp_table->setItem(0, 0, new QTableWidgetItem("Принять массив тестовой информации"));
     temp_table->setItem(1, 0, new QTableWidgetItem("Передать массив тестовой информации"));
     temp_table->setItem(2, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));

     bool ok;
     unsigned short ray_count = (txData1[2][0].toUShort(&ok, 16) >> 5) & 0x3F;
     if(cmdWord1.length() != ray_count + 3)
     {
         emit tmk_main->LogErr(QString("%1").arg(cmdWord1.length()));
         emit tmk_main->LogErr("Указано недостаточное количество лучей в файле ОР");
         return;
     }

     temp_table->setRowCount(cmdWord1.length());

     for(int i = 0; i < cmdWord1.length(); ++i)
     {
         QString format_tmp;
         switch(format1[i])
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

         temp_table->setItem(i, 1, new QTableWidgetItem(QString("0x%1").arg(cmdWord1[i])));
         temp_table->setItem(i, 2, new QTableWidgetItem(QString("%1").arg(format_tmp)));

         QTableWidgetItem *tx_Data = new QTableWidgetItem();
         QString tmp = "";

         for(int j = 0; j < txData1[i].length(); ++j)
         {
             tmp.append(txData1[i][j]);
             tmp.append(" ");
         }
         tx_Data->setText(tmp);
         temp_table->setItem(i, 3, tx_Data);

         if(i >= 3)
         {
             temp_table->setItem(i, 0, new QTableWidgetItem(QString("Принять массив данных с параметрами для %1-го луча")
                                                                           .arg(i - ray_count + 1)));
             temp_table->setItem(i, 1, new QTableWidgetItem(QString("0x%1").arg(cmdWord1[i])));
             temp_table->setItem(i, 2, new QTableWidgetItem(QString("%1").arg(format_tmp)));
         }
     }

     emit UpdT1(temp_table);
     file1 = true;
 }

void TMK_Radar::UpdateTable2_3(int i)
 {
     QTableWidget* temp_table = new QTableWidget;
     temp_table->setColumnCount(5);

     if(i == 2)
     {
         temp_table->setRowCount(cmdWord2.length());
         temp_table->setItem(0, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));
         temp_table->setItem(1, 0, new QTableWidgetItem("Принять массив данных с общими параметрами для всех заданных лучей"));
     }
     else if(i == 3)
     {
         temp_table->setRowCount(cmdWord3.length());
         temp_table->setItem(0, 0, new QTableWidgetItem("Принять массив данных с параметрами съемки"));
         temp_table->setItem(1, 0, new QTableWidgetItem("Принять массив данных с общими параметрами для одного луча"));
     }

     if(i == 2)
     {
         for(int i = 0; i < cmdWord2.length(); ++i)
         {
             QString format_tmp;
             switch(format2[i])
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

             temp_table->setItem(i, 1, new QTableWidgetItem(QString("0x%1").arg(cmdWord2[i])));
             temp_table->setItem(i, 2, new QTableWidgetItem(QString("%1").arg(format_tmp)));

             QTableWidgetItem *tx_Data = new QTableWidgetItem();
             QString tmp = "";

             for(int j = 0; j < txData2[i].length(); ++j)
             {
                 tmp.append(txData2[i][j]);
                 tmp.append(" ");
             }
             tx_Data->setText(tmp);

             temp_table->setItem(i, 3, tx_Data);
         }
         file2 = true;
     }
     else if(i == 3)
     {
         for(int i = 0; i < cmdWord3.length(); ++i)
         {
             QString format_tmp;
             switch(format3[i])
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

             temp_table->setItem(i, 1, new QTableWidgetItem(QString("0x%1").arg(cmdWord3[i])));
             temp_table->setItem(i, 2, new QTableWidgetItem(QString("%1").arg(format_tmp)));

             QTableWidgetItem *tx_Data = new QTableWidgetItem();
             QString tmp = "";

             for(int j = 0; j < txData3[i].length(); ++j)
             {
                 tmp.append(txData3[i][j]);
                 tmp.append(" ");
             }
             tx_Data->setText(tmp);

             temp_table->setItem(i, 3, tx_Data);
         }
         file3 = true;
     }

     emit UpdT2_3(temp_table, i);
 }

void TMK_Radar::RadarSend(QTextEdit* textLog)
 {
     if(file1)
     {
         bool ok;
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [OP] ОТПРАВКА ТЕСТОВОГО МАССИВА ==========================================="), "bold", "", Qt::cyan);
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("----------------------------------------------------------"), "bold", "", Qt::gray);
         emit tmk_main->LogMsg("");

         // run test 32 data words send
         bcputw(0,cmdWord1[0].toUShort(&ok, 16));

         unsigned short tx_data[MAX_DATA_WORDS];
         for (int i = 0; i < MAX_DATA_WORDS; i++)
         {
             tx_data[i] = 0xA800 + (i * 0x20) + 0x22;
             textLog->moveCursor(QTextCursor::End);
             textLog->insertHtml(QString("<span style='color:gray; font-weight:bold;'>%1 </span>").arg(tx_data[i], 4, 16, QChar('0')));
             if((i + 1) % 10 == 0 && i != 0)
                 emit tmk_main->LogMsg("");
         }
         emit tmk_main->LogMsg(QString("----------------------------------------------------------"), "bold", "", Qt::gray);
         emit tmk_main->LogMsg("");

         bcputblk(1, tx_data, MAX_DATA_WORDS);
         bcstart(0, format1[0]);
         CheckInterruptRadar(textLog, "mode 1", 0);

         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [OP] ПРИНЯТЫЙ ТЕСТОВЫЙ МАССИВ ==========================================="), "bold", "", Qt::cyan);
         emit tmk_main->LogMsg("");

         // run test 32 data words receive
         bcputw(0, cmdWord1[1].toUShort(&ok, 16));
         bcstart(0, format1[1]);
         CheckInterruptRadar(textLog, "mode 1", 1);

         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [OP] ПРИНЯТЫЙ МАССИВ ДАННЫХ С ПАРАМЕТРАМИ СЪЕМКИ ============================="), "bold", "", Qt::cyan);
         emit tmk_main->LogMsg("");

         tx_data[0] = txData1[2][0].toUShort(&ok, 16);

         bcputw(0, cmdWord1[2].toUShort(&ok, 16));
         bcputblk(1, tx_data, 1);
         bcstart(0, format1[2]);
         CheckInterruptRadar(textLog, "mode 1", 2);

         // run other ray commands
         for(int i = 3; i < cmdWord1.length(); ++i)
         {
             emit tmk_main->LogMsg("");
             emit tmk_main->LogMsg(QString("=============== [OP] ДАННЫЕ %1-ГО ЛУЧА ===========================================").arg(i - 2), "bold", "", Qt::cyan);
             emit tmk_main->LogMsg("");

             for(int j = 0; j < txData1[i].length(); ++j)
                 tx_data[j] = txData1[i][j].toUShort(&ok, 16);

             bcputw(0, cmdWord1[i].toUShort(&ok, 16));
             bcputblk(1, tx_data, txData1[i].length());
             bcstart(0, format1[i]);
             CheckInterruptRadar(textLog, "mode 1", i);
         }
     }

     if(file2)
     {
         bool ok;

         // 1 command
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [ДПР, КР] ПРИНЯТЬ МАССИВ ДАННЫХ С ПАРАМЕТРАМИ СЪЕМКИ ===========================================") + "", "bold", "", Qt::cyan);

         unsigned short tx_data[MAX_DATA_WORDS];

         tx_data[0] = txData2[0][0].toUShort(&ok, 16);

         bcputw(0, cmdWord2[0].toUShort(&ok, 16));
         bcputblk(1, tx_data, 1);
         bcstart(0, format2[0]);
         CheckInterruptRadar(textLog, "mode 2", 0);

         // 2 command
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [ДПР, КР] ПРИНЯТЬ МАССИВ С ОБЩ ПАРАМЕТРАМИ ДЛЯ ВСЕХ ЛУЧЕЙ ======================================") + "", "bold", "", Qt::cyan);

         for(int j = 0; j < txData2[1].length(); ++j)
             tx_data[j] = txData2[1][j].toUShort(&ok, 16);

         bcputw(0, cmdWord2[1].toUShort(&ok, 16));
         bcputblk(1, tx_data, txData2[1].length());
         bcstart(0, format2[1]);
         CheckInterruptRadar(textLog, "mode 2", 1);
     }

     if(file3)
     {
         bool ok;

         // 1 command
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [ДНР, ЮР] ПРИНЯТЬ МАССИВ ДАННЫХ С ПАРАМЕТРАМИ СЪЕМКИ ===========================================") + "", "bold", "", Qt::cyan);

         unsigned short tx_data[MAX_DATA_WORDS];

         tx_data[0] = txData3[0][0].toUShort(&ok, 16);

         bcputw(0, cmdWord3[0].toUShort(&ok, 16));
         bcputblk(1, tx_data, 1);
         bcstart(0, format3[0]);
         CheckInterruptRadar(textLog, "mode 3", 0);

         // 2 command
         emit tmk_main->LogMsg("");
         emit tmk_main->LogMsg(QString("=============== [ДНР, ЮР] ПРИНЯТЬ МАССИВ ДАННЫХ С ПАРАМЕТРАМИ ДЛЯ ОДНОГО ЛУЧА ==================================") + "", "bold", "", Qt::cyan);

         for(int j = 0; j < txData3[1].length(); ++j)
             tx_data[j] = txData3[1][j].toUShort(&ok, 16);

         bcputw(0, cmdWord3[1].toUShort(&ok, 16));
         bcputblk(1, tx_data, txData3[1].length());
         bcstart(0, format3[1]);
         CheckInterruptRadar(textLog, "mode 3", 1);
     }

 }

void TMK_Radar::CheckInterruptRadar(QTextEdit* textLog, QString mode, int i)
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
             case 5: intType = "Прерывание ТМК (tmkIntOth)";         break; // нужно ли?
             default: intType = "Неизвестный тип";
         }

         if(tmk_main->tmkEvD.nInt == 1)
             emit tmk_main->LogMsg(QString("Тип прерывания: <span style='color:green;'>%1</span>").arg(intType), "bold");
         else
             emit tmk_main->LogMsg(QString("Тип прерывания: <span style='color:orange;'>%1</span>").arg(intType), "bold");

         emit tmk_main->LogMsg(QString("Слово результата: 0x%1 | %2").arg(tmk_main->tmkEvD.bc.wResult, 4, 16, QChar('0')).arg(tmk_main->tmkEvD.bc.wResult == 0 ? "Нормальное завершение" : AnalyzeResultWord(tmk_main->tmkEvD.bc.wResult)), "bold");

         unsigned short format;
         QString cmdWord;

         if(mode == "mode 1")
         {
             format = format1[i];
             cmdWord = cmdWord1[i];
         }
         else if(mode == "mode 2")
         {
             format = format2[i];
             cmdWord = cmdWord2[i];
         }
         else // mode 3
         {
             format = format3[i];
             cmdWord = cmdWord3[i];
         }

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

         if(format == CC_FMT_7 || format == CC_FMT_9 || format == CC_FMT_10)
             emit tmk_main->LogMsg(QString("ОС1:\t%1 \t |%2").arg(AW1, 4, 16, QChar('0')).arg(QString("Не определено для формата %1").arg(format_tmp)), "bold");
         else
             emit tmk_main->LogMsg(QString("ОС1:\t%1 \t |%2").arg(AW1, 4, 16, QChar('0')).arg(AnalyzeResponseWord(AW1)), "bold");
         emit tmk_main->LogMsg(QString("OC2:\t%1 \t |%2").arg(AW2, 4, 16, QChar('0')).arg(AW2 == 0xFFFF ? QString("Не определено для формата %1").arg(format_tmp) : AnalyzeResponseWord(AW2)), "bold");

         if((format == CC_FMT_2 || format == CC_FMT_5))
         {
             if(tmk_main->tmkEvD.nInt == 1)
             {
                 bool ok;
                 unsigned short nwords = cmdWord.toUShort(&ok, 16) & 0x1F;
                 if(nwords == 0) nwords = 32;

                 unsigned short rxData[MAX_DATA_WORDS];
                 bcgetblk(2, rxData, nwords);

                 emit tmk_main->LogMsg(QString("Принятые ИС:"), "bold");
                 emit tmk_main->LogMsg("");
                 for(int j = 0; j < nwords; ++j)
                 {
                     textLog->moveCursor(QTextCursor::End);
                     textLog->insertPlainText(QString("%1 ").arg(rxData[j], 4, 16, QChar('0')));
                     if((j + 1) % 10 == 0 && j != 0)
                         emit tmk_main->LogMsg("");
                 }
             }
             else
                 emit tmk_main->LogMsg(QString("ИС: не действительны"), "bold", "", "orange");
         }

         QTableWidgetItem* table_item = new QTableWidgetItem(QString("%1").arg(AW1, 4, 16, QChar('0')));
         if(tmk_main->tmkEvD.nInt == 1)
             table_item->setBackground(Qt::darkGreen);
         else
             table_item->setBackground(Qt::darkYellow);

         emit UpdT_INT(table_item, mode, i);
     }
     else if(waitResult == WAIT_TIMEOUT)
     {
         emit tmk_main->LogErr("НЕ ПОЛУЧЕНО ПРЕРЫВАНИЕ!");
     }
 }

int TMK_Radar::DetermineFormat(unsigned short cmdWord, bool with_data)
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

QString TMK_Radar::AnalyzeResponseWord(unsigned short word)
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

QString TMK_Radar::AnalyzeResultWord(unsigned short word)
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
