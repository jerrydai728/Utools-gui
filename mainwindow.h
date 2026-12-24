#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QApplication>
#include <QDateTime>
#include <QTimer>
#include <QProcess>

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

private slots:

    void updateTime();


    void onActionExitTriggered();

    void onActionAboutTriggered();

    void onActionAbout_QTTriggered();


private:
    Ui::MainWindow *ui;
    QTimer *mainclock;
    void hwinfo();


};
#endif // MAINWINDOW_H
