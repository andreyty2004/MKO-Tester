#ifndef TMK_FILE_H
#define TMK_FILE_H

#include <QObject>
#include <QTableWidget>
#include <QFileDialog>

class TMK_Main;

class TMK_File : public QObject
{
    Q_OBJECT

public:
    TMK_File(TMK_Main* pointer);
    ~TMK_File();

    void ReadFile(QFile* file);
    void UpdateFileContentTable();

    void FileSend();
    void CheckInterruptFile(int i);

    QString AnalyzeResponseWord(unsigned short word);
    QString AnalyzeResultWord(unsigned short word);
    int DetermineFormat(unsigned short cmdWord, bool with_data);

signals:
    void UpdateFCT(QTableWidget* table);
    void InvalidFile(const std::length_error& e);

private:
    TMK_Main*           tmk_main;

    static QString      lastDir;

    QList<unsigned short>   format;
    QList<QString>          cmdWord;
    QList<QString>          ansWord;
    QList<QList<QString>>   txData;
};

#endif // TMK_FILE_H
