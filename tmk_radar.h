#ifndef TMK_RADAR_H
#define TMK_RADAR_H

#include <QFile>
#include <QTableWidget>
#include <QTextEdit>

class TMK_Main;

class TMK_Radar : public QObject
{
    Q_OBJECT

public:
    TMK_Radar(TMK_Main* pointer);
    ~TMK_Radar();

    void ReadFile1(QFile * file);
    void ReadFile2_3(QFile * file, int i);

    void UpdateTable1();
    void UpdateTable2_3(int i);

    void RadarSend(QTextEdit* textLog);
    void CheckInterruptRadar(QTextEdit* textLog, QString mode, int i);

    QString AnalyzeResponseWord(unsigned short word);
    QString AnalyzeResultWord(unsigned short word);
    int DetermineFormat(unsigned short cmdWord, bool with_data);

    void reset_files() {file1 = 0; file2 = 0; file3 = 0;}

signals:

    void UpdT1(QTableWidget * table);
    void UpdT2_3(QTableWidget * table, int i);
    void UpdT_INT(QTableWidgetItem * table_item, QString mode, int i);
    void InvalidFile(const std::length_error& exception);

private:
    TMK_Main*           tmk_main;

    static QString      lastDir;

    QList<unsigned short>   format1, format2, format3;
    QList<QString>          cmdWord1, cmdWord2, cmdWord3;
    QList<QList<QString>>   txData1, txData2, txData3;
    bool file1 = 0, file2 = 0, file3 = 0;
};

#endif // TMK_RADAR_H
