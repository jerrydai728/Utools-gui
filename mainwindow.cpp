#include "mainwindow.h"
#include "ui_mainwindow.h"
QString pwshcmd(const QString &args){
    QProcess p;
    p.start("powershell", {"-nop","-c",args});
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
QString decode(QByteArray &raw){
    std::optional<QStringConverter::Encoding> enc = QStringConverter::encodingForData(raw);
    if(!enc){
        // trying UTF-8,then GBK
        QStringDecoder utf8(QStringConverter::Utf8);
        QString text=utf8(raw);
        if(!utf8.hasError()){
            return text;
        }
        QStringDecoder gb("GB18030");
        text=gb(raw);
        if(!gb.hasError()){
            return text;
        }
        return QString::fromLocal8Bit(raw);
    }
    QStringDecoder decoder(*enc,QStringConverter::Flag::Stateless);
    QString text=decoder(raw);
    if(!decoder.hasError()){
        return text;
    }
    return QString::fromLocal8Bit(raw);
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tabWidget->setCurrentWidget(ui->tab_m);
    connect(ui->lft, &QPushButton::clicked, this, &MainWindow::onLftClicked);
    connect(ui->zh, &QPushButton::clicked, this, &MainWindow::onZhClicked);
    connect(ui->rn, &QPushButton::clicked, this, &MainWindow::onRnClicked);
    connect(ui->ag_gc, &QPushButton::clicked, this, &MainWindow::onAg_gcClicked);
    connect(ui->gitee, &QPushButton::clicked, this, &MainWindow::onGiteeClicked);
    connect(ui->gh, &QPushButton::clicked, this, &MainWindow::onGhClicked);
    connect(ui->sit, &QPushButton::clicked, this, &MainWindow::onSitClicked);
    connect(ui->ssis, &QPushButton::clicked, this, &MainWindow::onSsisClicked);
    connect(ui->suda, &QPushButton::clicked, this, &MainWindow::onSudaClicked);
    ui->suda->installEventFilter(this);
    ui->ssis->installEventFilter(this);
    ui->sit->installEventFilter(this);
    ui->gh->installEventFilter(this);
    ui->gitee->installEventFilter(this);
    ui->ag_gc->installEventFilter(this);
    ui->rn->installEventFilter(this);
    ui->zh->installEventFilter(this);
    ui->lft->installEventFilter(this);
    connect(ui->listWidget, &QListWidget::itemClicked, this, &MainWindow::onListWidgetItemClicked);
    connect(ui->pushButton_8, &QPushButton::clicked, this, &MainWindow::onPushButton_8Clicked);
    this->lastload=QDate::currentDate().addDays(-1);
    connect(ui->pushButton_7, &QPushButton::clicked, this, &MainWindow::onPushButton_7Clicked);
    connect(ui->spinBox_2, &QSpinBox::valueChanged, this, &MainWindow::onSpinBox_2ValueChanged);
    connect(ui->calendarWidget_4, &QCalendarWidget::selectionChanged, this, &MainWindow::onCalendarWidget_4SelectionChanged);
    connect(ui->calendarWidget_3, &QCalendarWidget::selectionChanged, this, &MainWindow::onCalendarWidget_3SelectionChanged);
    connect(ui->pushButton_6, &QPushButton::clicked, this, &MainWindow::onPushButton_6Clicked);
    connect(ui->textEdit, &QTextEdit::textChanged, this, &MainWindow::onTextEditTextChanged);
    connect(ui->pushButton_5, &QPushButton::clicked, this, &MainWindow::onPushButton_5Clicked);
    connect(ui->pushButton_4, &QPushButton::clicked, this, &MainWindow::onPushButton_4Clicked);
    connect(ui->pushButton_3, &QPushButton::clicked, this, &MainWindow::onPushButton_3Clicked);
    connect(ui->pushButton_2, &QPushButton::clicked, this, &MainWindow::onPushButton_2Clicked);
    this->makeappdata();
    this->loadcountdown();
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);
    mainclock = new QTimer(this);
    connect(ui->actionExit,&QAction::triggered,this,&MainWindow::onActionExitTriggered);
    connect(ui->actionAbout_QT, &QAction::triggered, this, &MainWindow::onActionAbout_QTTriggered);
    connect(ui->actionAbout, &QAction::triggered, this, &MainWindow::onActionAboutTriggered);
    connect(mainclock,&QTimer::timeout,this,&MainWindow::updateTime);
    mainclock->start(100);
    this->hwinfo();
}
void MainWindow::resizeEvent(QResizeEvent *){
    if(ui->tabWidget->currentIndex()==3){
        if(!ori.isNull()){
            QSize scaledSize=ori.size();
            scaledSize.scale(ui->label_5->size(),Qt::KeepAspectRatio);
            if(scaledSize!=ui->label_5->pixmap().size()){
                updateScreenshotLabel();
            }
        }
    }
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
    if(this->ctd.empty()){
        ui->label_4->setText("");
        return;
    }
    if(QDate::currentDate()!=this->lastload){
        QString txt="";
        for (const auto &i : std::as_const(this->ctd)) {
            qint64 days=QDate::currentDate().daysTo(i.second);
            if(days>0){
                txt+=(tr("Days to %1: %2 days.").arg(i.first,QString::number(days)));
                txt+="\n";
            }else if(days==0){
                txt+=(tr("%1: Right Today").arg(i.first));
                txt+="\n";
            }else{
                txt+=(tr("%1: Passed").arg(i.first));
                txt+="\n";
            }
        }
        ui->label_4->setText(txt);
    }
    this->lastload=QDate::currentDate();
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
    QString nw=pwshcmd("(Get-NetAdapter -Physical | Where-Object Status -eq 'Up').InterfaceDescription");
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
    this->ctd.append({ui->lineEdit->text(),d});
    QFile f(this->appdata.absolutePath()+"/countdown.txt");
    if (!f.open(QIODevice::Append | QIODevice::Text))
        return;
    QTextStream st(&f);
    st <<"\n"<< ui->lineEdit->text() << ":" << d.toString();
    ui->label_3->setText(tr("Success"));
    ui->listWidget->addItem(ui->lineEdit->text()+":"+QLocale().toString(d));
    ui->label_3->setText("");
}
void MainWindow::makeappdata(){
    this->appdata.setPath(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation));
    if(this->appdata.exists())return;
    this->appdata.mkpath(appdata.absolutePath());
}
void MainWindow::loadcountdown(){
    QFile f(this->appdata.absolutePath()+"/countdown.txt");
    if(!f.exists()){
        this->ctd={};
    }
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QTextStream st(&f);
    QString line;
    QStringList lst;
    QDate cdd;
    while (!st.atEnd()) {
        line=st.readLine();
        lst=line.split(":");
        cdd=QDate::fromString(lst.last());
        lst.removeLast();
        line=lst.join(":");
        ctd.append({line,cdd});
        ui->listWidget->addItem(line+":"+QLocale().toString(cdd));
    }
}
void MainWindow::updateScreenshotLabel()
{
    if (ori.isNull()) {
        ui->pushButton_3->setEnabled(false);
        ui->label_5->setText(tr("Grabbing \"%1\" failed.").arg(screen()->name()));
    } else {
        ui->pushButton_3->setEnabled(true);
        ui->label_5->setPixmap(ori.scaled(ui->label_5->size(),
                                                         Qt::KeepAspectRatio,
                                                         Qt::SmoothTransformation));
    }
}
void MainWindow::shootScreen()
{
    QApplication::beep();
    ori = screen()->grabWindow(0);
    updateScreenshotLabel();
    ui->pushButton_2->setDisabled(false);
    if (ui->checkBox->isChecked())
        show();
}
void MainWindow::onPushButton_2Clicked()
{
    if (ui->checkBox->isChecked())
        hide();
    ui->pushButton_2->setDisabled(true);

    QTimer::singleShot(ui->spinBox->value() * 1000, this, &MainWindow::shootScreen);
}


void MainWindow::onPushButton_3Clicked()
{
    const QString format = "png";
    QString initialPath = QStandardPaths::writableLocation(QStandardPaths::PicturesLocation);
    if (initialPath.isEmpty())
        initialPath = QDir::currentPath();
    initialPath += tr("/untitled.") + format;

    QFileDialog fileDialog(this, tr("Save As"), initialPath);
    fileDialog.setAcceptMode(QFileDialog::AcceptSave);
    fileDialog.setFileMode(QFileDialog::AnyFile);
    fileDialog.setDirectory(initialPath);
    QStringList mimeTypes;
    const QList<QByteArray> baMimeTypes = QImageWriter::supportedMimeTypes();
    for (const QByteArray &bf : baMimeTypes)
        mimeTypes.append(QLatin1String(bf));
    fileDialog.setMimeTypeFilters(mimeTypes);
    fileDialog.selectMimeTypeFilter("image/" + format);
    fileDialog.setDefaultSuffix(format);
    if (fileDialog.exec() != QDialog::Accepted)
        return;
    const QString fileName = fileDialog.selectedFiles().constFirst();
    if (!ori.save(fileName)) {
        QMessageBox::warning(this, tr("Save Error"), tr("The image could not be saved to \"%1\".")
                                 .arg(QDir::toNativeSeparators(fileName)));
    }
}


void MainWindow::onPushButton_4Clicked()
{
    if((!ui->textEdit->toPlainText().isEmpty())&&(!textSaved)){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this,tr("Not Saved"),tr("Modifications not saved.Save it first?Otherwise, you will lose unsaved  modifications."),QMessageBox::Yes|QMessageBox::No);
        if(reply == QMessageBox::Yes){
            ui->pushButton_5->click();
        }
    }
    QString initialPath=QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (initialPath.isEmpty())
        initialPath = QDir::currentPath();
    QFileDialog fileDialog(this, tr("Open"), initialPath);
    fileDialog.setAcceptMode(QFileDialog::AcceptOpen);
    fileDialog.setFileMode(QFileDialog::ExistingFile);
    fileDialog.setDirectory(initialPath);
    if (fileDialog.exec() != QDialog::Accepted)
        return;
    const QString fileName = fileDialog.selectedFiles().constFirst();
    QFile file(fileName);
    textfmt=QFileInfo(file).suffix();
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return;
    QByteArray raw = file.readAll();
    ui->textEdit->blockSignals(true);
    ui->textEdit->setText(decode(raw));
    textSaved=true;
    ui->textEdit->blockSignals(false);
}


void MainWindow::onPushButton_5Clicked()
{
    QString initialPath=QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (initialPath.isEmpty())
        initialPath = QDir::currentPath();
    initialPath += tr("/untitled.") + textfmt;
    QFileDialog fileDialog(this, tr("Save As"), initialPath);
    fileDialog.setAcceptMode(QFileDialog::AcceptSave);
    fileDialog.setFileMode(QFileDialog::AnyFile);
    fileDialog.setDirectory(initialPath);
    if (fileDialog.exec() != QDialog::Accepted)
        return;
    const QString fileName = fileDialog.selectedFiles().constFirst();
    QFile file(fileName);
    if(file.exists()){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this,tr("File Exists"),tr("File %1 exists.Overwrite it?"),QMessageBox::Yes|QMessageBox::No);
        if(reply == QMessageBox::No)
            return;
    }
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
        return;
    QTextStream out(&file);
    out << ui->textEdit->toPlainText();
    textSaved=true;
}


void MainWindow::onTextEditTextChanged()
{
    textSaved=false;
}


void MainWindow::onPushButton_6Clicked()
{
    if((!ui->textEdit->toPlainText().isEmpty())&&(!textSaved)){
        QMessageBox::StandardButton reply;
        reply = QMessageBox::question(this,tr("Not Saved"),tr("Modifications not saved.Save it first?Otherwise, you will lose unsaved modifications."),QMessageBox::Yes|QMessageBox::No);
        if(reply == QMessageBox::Yes){
            ui->pushButton_5->click();
        }
    }
    ui->textEdit->clear();
}


void MainWindow::onCalendarWidget_3SelectionChanged()
{
    caleCalclst.push(1);
    if(caleCalclst.size()==3)caleCalclst.pop();
}


void MainWindow::onCalendarWidget_4SelectionChanged()
{
    caleCalclst.push(2);
    if(caleCalclst.size()==3)caleCalclst.pop();
}


void MainWindow::onSpinBox_2ValueChanged(int arg1)
{
    caleCalclst.push(4);
    if(caleCalclst.size()==3)caleCalclst.pop();
}


void MainWindow::onPushButton_7Clicked()
{
    if(caleCalclst.size()<2)return;
    char a=caleCalclst.front();
    caleCalclst.pop();
    char b=caleCalclst.front();
    caleCalclst.pop();
    caleCalclst.push(a);
    caleCalclst.push(b);
    QDate res;
    switch (a|b) {
    case 3:
        ui->spinBox_2->setValue(ui->calendarWidget_3->selectedDate().daysTo(ui->calendarWidget_4->selectedDate()));
        break;
    case 5:
        res=ui->calendarWidget_3->selectedDate().addDays(ui->spinBox_2->value());
        ui->calendarWidget_4->blockSignals(true);
        ui->calendarWidget_4->setSelectedDate(res);
        ui->calendarWidget_4->blockSignals(false);
    case 6:
        res=ui->calendarWidget_4->selectedDate().addDays(0-(ui->spinBox_2->value()));
        ui->calendarWidget_3->blockSignals(true);
        ui->calendarWidget_3->setSelectedDate(res);
        ui->calendarWidget_3->blockSignals(false);
    default:
        break;
    }
}


void MainWindow::onPushButton_8Clicked()
{
    if(this->selected==nullptr)return;
    QFile f(this->appdata.absolutePath()+"/countdown.txt");
    if (!f.open(QIODevice::ReadWrite | QIODevice::Text))
        return;
    QStringList fo;
    {
        QTextStream ist(&f);
        fo=ist.readAll().split("\n");
    }
    int r=ui->listWidget->row(this->selected);
    this->selected=nullptr;
    QStringList l=ui->label_4->text().split("\n");
    this->ctd.removeAt(r);
    ui->listWidget->takeItem(r);
    fo.remove(r);
    f.seek(0);
    {
        QTextStream ost(&f);
        ost << fo.join("\n");
        ost.flush();
        f.resize(f.pos());
    }
    f.close();
    l.removeAt(r);
    ui->label_4->setText(l.join("\n"));
}


void MainWindow::onListWidgetItemClicked(QListWidgetItem *item)
{
    this->selected=item;
}

bool MainWindow::eventFilter(QObject *obj, QEvent *event){
    if(obj == ui->suda){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("SUDA offical website"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->ssis){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("SSIS offical website"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->sit){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("SUDA SIT platform offical website"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->gh){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My GitHub homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->gitee){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My Gitee homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->ag_gc){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My AtomCode homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->rn){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My RedNote homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->zh){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My ZHIHU homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }else     if(obj == ui->lft){
        if(event->type()==QEvent::Enter){
            ui->desc->setText(tr("My LOFTER homepage"));
        }else if(event->type()==QEvent::Leave){
            ui->desc->setText("");
        }
    }
    return QMainWindow::eventFilter(obj,event);
}

void MainWindow::onSudaClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://suda.edu.cn/")));
}


void MainWindow::onSsisClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://ssis.suda.edu.cn/")));
}


void MainWindow::onSitClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://sit.suda.edu.cn/")));
}


void MainWindow::onGhClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://github.com/jerrydai728")));
}


void MainWindow::onGiteeClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://gitee.com/jerrydai728")));
}


void MainWindow::onAg_gcClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://atomgit.com/jerrydai728")));
}


void MainWindow::onRnClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://www.xiaohongshu.com/user/profile/5e6f57c200000000010088be")));
}


void MainWindow::onZhClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://www.zhihu.com/people/jerrydai-97")));
}


void MainWindow::onLftClicked()
{
    QDesktopServices::openUrl(QUrl(QString("https://xinjinjumin249410857922.lofter.com")));
}

