#ifndef MANUALTESTING_H
#define MANUALTESTING_H

#include <QWidget>
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class ManualTesting; }
QT_END_NAMESPACE

class MainWindow;
class Presenter;

class ManualTesting : public QWidget
{
    Q_OBJECT

public:
    ManualTesting(MainWindow* pointer, QWidget *parent = nullptr);
    ~ManualTesting();

    friend class Presenter;

public slots:
    void UpdateCommandWord(unsigned short cmdWord);
    void UpdateDataWordsTable();
    void UpdateResponseWordTable(QTableWidget* table);

private:
    Ui::ManualTesting*  ui;
    Presenter*          presenter;
};

#endif // MANUALTESTING_H

