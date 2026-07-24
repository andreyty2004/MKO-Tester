#ifndef TMK_MANUAL_H
#define TMK_MANUAL_H

#include <QTableWidget>
#include "tmk_variables.h"

class TMK_Main;
class ManualTesting;
struct ManualConfig;

class TMK_Manual: public QObject
{
    Q_OBJECT

public:
    TMK_Manual(TMK_Main* pointer);
    ~TMK_Manual();

    void UpdateCommandWord();
    void UpdateDataWordsTable();
    void UpdateFormat(int format_);
    void UpdateCommand(QString commandText);
    void UpdateFormatParams();

    void ManualSend(unsigned short txData[MAX_DATA_WORDS]);
    void CheckInterruptManual();

    void getManualConfig(const ManualConfig& config);

    QString AnalyzeResponseWord(unsigned short word);
    QString AnalyzeResultWord(unsigned short word);

    unsigned short getFormat() {return format;}

signals:
    void UpdateCW(unsigned short cmdWord);
    void UpdateDW();
    void UpdateResponseWordTable(QTableWidget* table);

private:
    TMK_Main*           tmk_main;

    unsigned short address;
    unsigned short subaddress;
    unsigned short direction;
    unsigned short nwords;

    unsigned short format;
    unsigned short command;

    unsigned short base = 0;
};

#endif // TMK_MANUAL_H
