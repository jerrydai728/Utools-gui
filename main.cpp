#include "mainwindow.h"

#include <QApplication>
#include <QLocale>
#include <QTranslator>
#include <QSettings>
#include <QLibraryInfo>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // 1) 决定目标语言：用户保存的选择优先，否则取系统首选语言
    QSettings settings("YourCompany", "Utools-gui");
    QString langCode = settings.value("language").toString();

    QLocale targetLocale;
    if (!langCode.isEmpty()) {
        targetLocale = QLocale(langCode);            // 用户显式选择
    } else {
        const QStringList sysLangs = QLocale::system().uiLanguages();
        targetLocale = sysLangs.isEmpty() ? QLocale(QLocale::English)
                                          : QLocale(sysLangs.first());
    }

    // 2) 设置全局 Locale —— 影响日期、数字、货币格式
    QLocale::setDefault(targetLocale);

    // 3) 加载 Qt 基础翻译（qtbase_zh_CN.qm 等，用于标准对话框/按钮）
    QTranslator qtTranslator;
    const QString qtTransPath = QLibraryInfo::path(QLibraryInfo::TranslationsPath);
    if (qtTranslator.load(targetLocale, "qtbase", "_", qtTransPath)) {
        a.installTranslator(&qtTranslator);
    }

    // 4) 加载应用翻译，带 fallback
    QTranslator appTranslator;
    QStringList candidates;
    if (!langCode.isEmpty()) candidates << langCode;   // 用户选择优先
    candidates << QLocale::system().uiLanguages();      // 再回退系统语言

    for (const QString &locale : std::as_const(candidates)) {
        const QString baseName = "Utools-gui_" + QLocale(locale).name();
        if (appTranslator.load(":/i18n/" + baseName)) {
            a.installTranslator(&appTranslator);
            break;
        }
    }
    MainWindow w;
    w.show();
    return QApplication::exec();
}
