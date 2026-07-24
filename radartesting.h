#ifndef RADARTESTING_H
#define RADARTESTING_H

#include <QWidget>
#include <QTableWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class RadarTesting; }
QT_END_NAMESPACE

class MainWindow;
class Presenter;

class RadarTesting : public QWidget
{
    Q_OBJECT

public:
    RadarTesting(MainWindow* pointer, QWidget *parent = nullptr);
    ~RadarTesting();

    friend class Presenter;

public slots:
    void UpdateTable1(QTableWidget* table);
    void UpdateTable2_3(QTableWidget* table, int i);
    void UpdateTables(QTableWidgetItem* table_item, QString mode, int i);

private:
    Ui::RadarTesting*  ui;
    Presenter*         presenter;
};

#endif // RADARTESTING_H
