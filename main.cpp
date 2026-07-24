#include <QApplication>
#include <QTextCodec>

#include "mainwindow.h"

#include <QFile>
#include <QTextStream>
#include <QDebug>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    #if QT_VERSION < QT_VERSION_CHECK(6,0,0)
        QTextCodec::setCodecForLocale(QTextCodec::codecForName("UTF-8"));
    #endif

    // QFile styleSheetFile("./Adaptic.qss");
    // styleSheetFile.open(QFile::ReadOnly);
    // QString styleSheet = QLatin1String(styleSheetFile.readAll());
    // app.setStyleSheet(styleSheet);
    // QFile file("Adaptic.qss");
    // if (file.open(QFile::ReadOnly | QFile::Text))
    // {
    //     QTextStream stream(&file);
    //     app.setStyleSheet(stream.readAll());
    //     file.close();
    // }

    try
    {
        MainWindow w;
        w.show();
        return app.exec();
    }
    catch(...)
    {
        qDebug() << "Error!";
        tmkdone(ALL_TMKS);
        TmkClose();
    }

}
