#ifndef FILETESTING_H
#define FILETESTING_H

#include <QTableWidget>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui { class FileTesting; }
QT_END_NAMESPACE

class MainWindow;
class Presenter;

class FileTesting : public QWidget
{
    Q_OBJECT

public:
    FileTesting(MainWindow* pointer, QWidget *parent = nullptr);
    ~FileTesting();

    void UpdateFileContentTable(QTableWidget* table);
    void test();

    friend class Presenter;

private:
    Ui::FileTesting *ui;
    Presenter* presenter;
};

#endif // FILETESTING_H


