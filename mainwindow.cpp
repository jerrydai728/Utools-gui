#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mainclock = new QTimer(this);
    connect(ui->actionExit,&QAction::triggered,this,&MainWindow::onActionExitTriggered);
    connect(ui->actionAbout_QT, &QAction::triggered, this, &MainWindow::onActionAbout_QTTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(mainclock,&QTimer::timeout,this,&MainWindow::updateTime);
    mainclock->start(100);
    ui->infotext->setText(tr("<p>Host name: %1</p>"
                             "<p></p>"
                             ));
}


MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onActionExitTriggered()
{
    this->close();
}


void MainWindow::onActionAboutTriggered()
{
    QMessageBox::about(this,
                       tr("About %1").arg(QCoreApplication::applicationName()),
                       tr("<h3>%1 %2</h3>"
                          "<p>by JerryDai (c) 2026</p>")
                           .arg(QCoreApplication::applicationName(),
                                QCoreApplication::applicationVersion()));
}


void MainWindow::onActionAbout_QTTriggered()
{
    qApp->aboutQt();
}

void MainWindow::updateTime(){
    ui->date->setText(tr("%1").arg(QLocale().toString(QDate::currentDate())));
    ui->lcdNumber->display(QTime::currentTime().toString("HH:mm:ss"));
}

void MainWindow::hwinfo(){
    QProcess process(this);
    process.setProgram("lib/hwinfo.exe");
    process.waitForStarted();
    process.waitForFinished();
}