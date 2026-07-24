#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "manualtesting.h"
#include "filetesting.h"
#include "radartesting.h"
#include "presenter.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    friend class Presenter;
    friend class ManualTesting;
    friend class FileTesting;
    friend class RadarTesting;

public slots:
    void LogMessage(const QString &message,QString weight = "normal",
                    QString style = "normal", QColor font_color = "white", QColor background = "black");
    void LogError(const QString &message);
    void LogSuccess(const QString &message);
    void ClearLog();

private:
    Ui::MainWindow* ui;
    Presenter*      presenter;
    ManualTesting*  manual_t;
    FileTesting*    file_t;
    RadarTesting*   radar_t;
};

#endif // MAINWINDOW_H
