#ifndef MAINWINDOW_H
#define MAINWINDOW_H

//std
#include <optional> //IWYU pragma:keep
#include <queue> //IWYU pragma:keep

//qt
#include <QMainWindow>
#include <QMessageBox>
#include <QApplication>
#include <QDateTime>
#include <QTimer>
#include <QHostInfo>
#include <QProcess>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QStandardPaths>
#include <QScreen>
#include <QFileDialog>
#include <QImageWriter>
#include <QFileInfo>
#include <QLocale>
#include <QListWidgetItem>
#include <QUrl>
#include <QDesktopServices>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
protected:
    void resizeEvent(QResizeEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event) override;
private slots:

    void updateTime();


    void onActionExitTriggered();

    void onActionAboutTriggered();

    void onActionAbout_QTTriggered();


    void onPushButtonClicked();
    void shootScreen();

    void onPushButton_2Clicked();

    void onPushButton_3Clicked();

    void onPushButton_4Clicked();

    void onPushButton_5Clicked();

    void onTextEditTextChanged();

    void onPushButton_6Clicked();

    void onCalendarWidget_3SelectionChanged();

    void onCalendarWidget_4SelectionChanged();

    void onSpinBox_2ValueChanged(int arg1);

    void onPushButton_7Clicked();

    void onPushButton_8Clicked();

    void onListWidgetItemClicked(QListWidgetItem *item);

    void onSudaClicked();

    void onSsisClicked();

    void onSitClicked();

    void onGhClicked();

    void onGiteeClicked();

    void onAg_gcClicked();

    void onRnClicked();

    void onZhClicked();

    void onLftClicked();

private:
    Ui::MainWindow *ui;
    QTimer *mainclock;
    void hwinfo();
    QDate countdown;
    QDate lastload;
    QDir  appdata;
    QString cdds;
    void loadcountdown();
    void makeappdata();
    QPixmap ori;
    void updateScreenshotLabel();
    bool textSaved;
    QString textfmt;
    QList<QPair<QString,QDate>> ctd;
    std::queue<char> caleCalclst;
    QListWidgetItem *selected;

};
#endif // MAINWINDOW_H
