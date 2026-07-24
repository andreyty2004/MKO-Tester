#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    presenter  = new Presenter(this);

    manual_t    = new ManualTesting(this, this);
    file_t      = new FileTesting(this, this);
    radar_t     = new RadarTesting(this, this);



    setWindowTitle("МКО Контроллер");
    setWindowIcon(QIcon(":images/icon.png"));

    ui->tabWidget->clear();
    ui->tabWidget->insertTab(0, manual_t, QString("Ручное тестирование"));
    ui->tabWidget->insertTab(1, file_t, QString("Тестирование с файла"));
    ui->tabWidget->insertTab(2, radar_t, QString("ЦБК - ПСС"));

    connect(ui->btnInit,        &QPushButton::clicked, presenter, &Presenter::btnInit_clicked);
    connect(ui->btnDeinit,      &QPushButton::clicked, presenter, &Presenter::btnDeinit_clicked);
    connect(ui->btnReset,       &QPushButton::clicked, presenter, &Presenter::btnReset_clicked);
    connect(ui->btnFile,        &QPushButton::clicked, presenter, &Presenter::btnFile_clicked);
    connect(ui->btnClearLog,    &QPushButton::clicked, presenter, &Presenter::btnClearLog_clicked);
    connect(ui->tabWidget,      &QTabWidget::currentChanged, presenter, &Presenter::tabWidget_clicked);
    connect(ui->spinTMKNumber,  QOverload<int>::of(&QSpinBox::valueChanged), presenter, &Presenter::spinTMKNumber_valueChanged);

    LogMessage("Программа запущена. Нажмите '✔' для начала работы.");
}

MainWindow::~MainWindow()
{
    delete presenter;
    delete ui;
}

void MainWindow::LogMessage(const QString &message, QString weight, QString style, QColor font_color, QColor background)
{
    QString weight_tmp, style_tmp;

    if(weight == "") weight_tmp = "normal";
    else weight_tmp = weight;

    if(style == "") style_tmp = "normal";
    else style_tmp = style;

    QList<QString> msg_temp;


    for(int i = 0; i < message.count('\t'); ++i)
        msg_temp.push_back(QString());
    msg_temp.push_back(QString());

    int counter = 0;
    for(int i = 0; i < message.length(); ++i)
    {
        if(message[i] == '\t')
        {
            if(i != 0)
            {
                if(msg_temp[counter] == "")
                {
                    msg_temp[counter].append('\t');
                    counter++;;
                }
                else
                {
                    msg_temp.push_back(QString());
                    msg_temp[counter + 1].append('\t');
                    counter += 2;
                }
            }
            else
            {
                msg_temp[counter].append('\t');
                counter++;
            }
        }
        else
            msg_temp[counter].append(message[i]);
    }

    QString result_string;
    ui->textLog->append("");
    for(int i = 0; i < msg_temp.size(); ++i)
    {
        ui->textLog->moveCursor(QTextCursor::End);

        if(msg_temp[i] == "\t")
        {
            result_string = msg_temp[i];
            ui->textLog->insertPlainText(result_string);
        }
        else
        {
            result_string = QString("<span style='color:%1; background-color:%2; font-weight:%3; font-style:%4;'>%5</span>")
            .arg(font_color.name()).arg(background.name()).arg(weight_tmp).arg(style_tmp).arg(msg_temp[i]);
            ui->textLog->insertHtml(result_string);
        }
    }
}

void MainWindow::LogError(const QString &message)
{
    ui->textLog->append(QString("<font color='red'><b>ОШИБКА:</b> %1</font>").arg(message));
}

void MainWindow::LogSuccess(const QString &message)
{
    ui->textLog->append(QString("<font color='green'>✓ %1</font>").arg(message));
}

void MainWindow::ClearLog()
{
    ui->textLog->clear();
}
