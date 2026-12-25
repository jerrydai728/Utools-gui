#include "mainwindow.h"
#include "ui_mainwindow.h"
QString pwshcmd(const QString &args){
    QProcess p;
    p.start("powershell", {"-c",args});
    if (!p.waitForStarted(3000)) {
        return {};
    }
    if (!p.waitForFinished(8000)) {
        p.kill();
        return {};
    }
    QString result = QString::fromLocal8Bit(p.readAllStandardOutput());
    return result;
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);
    mainclock = new QTimer(this);
    connect(ui->actionExit,&QAction::triggered,this,&MainWindow::onActionExitTriggered);
    connect(ui->actionAbout_QT, &QAction::triggered, this, &MainWindow::onActionAbout_QTTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(mainclock,&QTimer::timeout,this,&MainWindow::updateTime);
    mainclock->start(100);
    this->hwinfo();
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
    QString host = QHostInfo::localHostName();
    QString macnm=pwshcmd("$s=Get-CimInstance CIM_ComputerSystem;echo ($s.Manufacturer+\" \"+$s.Model)");
    QString winv=pwshcmd("(Get-CimInstance Win32_OperatingSystem).Caption");
    QString cpun=pwshcmd("(Get-CimInstance Win32_Processor).Name");
    QString bb=pwshcmd("(Get-CimInstance Win32_BaseBoard).Product");
    QString gpun=pwshcmd("(Get-CimInstance Win32_VideoController|Sort-Object).Caption");
    gpun.replace("\r","");
    gpun.replace("\n","</center><center>");
    QString ram=pwshcmd("$k=@{};foreach ($f in Get-CimInstance Win32_PhysicalMemory){$k[($f.Capacity/1073741824)]+=1};foreach ($r in $k.Keys){echo (\"\"+$r+\"GB × \"+$k[$r]+\"`n\")}");
    ram.replace("\r","");
    ram.replace("\n","</center><center>");
    QString aux=pwshcmd("(Get-CimInstance Win32_SoundDevice).Name");
    aux.replace("\r","");
    aux.replace("\n","</center><center>");
    QString nw=pwshcmd("(Get-NetAdapter -Physical | Where-Object Status -eq \"Up\").InterfaceDescription");
    nw.replace("\r","");
    nw.replace("\n","</center><center>");
    ui->infotext->setText(tr("<p>Host name:</p>"
                             "<center>%1</center>"
                             "<p>Machine Model NO.:</p>"
                             "<center>%2</center>"
                             "<p>Windows version:</p>"
                             "<center>%3</center>"
                             "<p>Processor:</p>"
                             "<center>%4</center>"
                             "<p>Base board:"
                             "<center>%5</center>"
                             "<p>GPU:</p>"
                             "<center>%6</center>"
                             "<p>RAM:</p>"
                             "<center>%7</center>"
                             "<p>Audio:</p>"
                             "<center>%8</center>"
                             "<p>Network:</p>"
                             "<center>%9</center>"
                             ).arg(host,macnm,winv,cpun,bb,gpun,ram,aux,nw));
}
void MainWindow::onPushButtonClicked()
{
    ui->label_3->setText(tr("Setting up"));
    QDate d=ui->calendarWidget->selectedDate();
    this->countdown=d;
    QFile f(this->appdata.absolutePath()+"/countdown.txt");
    if (!f.open(QIODevice::WriteOnly | QIODevice::Text))
        return;
    QTextStream st(&f);
    st << d.toString();
    ui->label_3->setText(tr("Success"));
    ui->label_3->setText("");
}
void MainWindow::makeappdata(){
    this->appdata.setPath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    if(appdata.exists())return;
    appdata.mkpath(appdata.absolutePath());
}
void MainWindow::loadcountdown(){
    QFile f(this->appdata.absolutePath()+"/countdown.txt");
    if(!f.exists()){
        this->countdown=QDate::currentDate();
    }
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream st(&f);
    QString date = st.readLine();
    this->countdown.fromString(date);
}