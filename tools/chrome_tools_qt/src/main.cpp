/**
 * @file main.cpp
 * @brief Entry point, clean Fusion theme setup, --project loader, and @c --verify mode for Chrome Tools.
 */

#include "HelpDialog.h"
#include "MainWindow.h"

#include <QApplication>
#include <QCommandLineParser>
#include <QDir>
#include <QFileInfo>
#include <QGuiApplication>
#include <QIcon>
#include <QPalette>
#include <QPixmap>
#include <QScreen>
#include <QStyleFactory>
#include <QTabWidget>

static void applyCleanDarkTheme(QApplication& app)
{
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    QPalette pal;
    pal.setColor(QPalette::Window, QColor(36, 36, 36));
    pal.setColor(QPalette::WindowText, QColor(232, 232, 232));
    pal.setColor(QPalette::Base, QColor(27, 27, 27));
    pal.setColor(QPalette::AlternateBase, QColor(34, 34, 34));
    pal.setColor(QPalette::ToolTipBase, QColor(44, 44, 44));
    pal.setColor(QPalette::ToolTipText, QColor(236, 236, 236));
    pal.setColor(QPalette::Text, QColor(232, 232, 232));
    pal.setColor(QPalette::Button, QColor(50, 50, 50));
    pal.setColor(QPalette::ButtonText, QColor(232, 232, 232));
    pal.setColor(QPalette::BrightText, QColor(255, 255, 255));
    pal.setColor(QPalette::Highlight, QColor(80, 120, 165));
    pal.setColor(QPalette::HighlightedText, QColor(255, 255, 255));
    pal.setColor(QPalette::Disabled, QPalette::Text, QColor(130, 130, 130));
    pal.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(130, 130, 130));
    app.setPalette(pal);

    app.setStyleSheet(QStringLiteral(
        "QMainWindow, QDialog { background-color: #242424; }"
        "QMenuBar { background-color: #1e1e1e; border-bottom: 1px solid #383838; padding: 2px; }"
        "QMenuBar::item { padding: 4px 9px; border-radius: 3px; }"
        "QMenuBar::item:selected { background-color: #383838; }"
        "QMenu { background-color: #262626; border: 1px solid #3c3c3c; padding: 4px; }"
        "QMenu::item { padding: 5px 24px 5px 26px; border-radius: 3px; }"
        "QMenu::item:selected { background-color: #3a3a3a; }"
        "QMenu::indicator { width: 14px; height: 14px; margin-left: 6px; border: 1px solid #5c5c5c; border-radius: 3px; background-color: #1b1b1b; }"
        "QMenu::indicator:checked { background-color: #4f8bd6; border-color: #8bc0ff; }"
        "QToolBar { background-color: #2a2a2a; border-bottom: 1px solid #383838; spacing: 4px; padding: 3px 6px; }"
        "QToolButton { padding: 4px 8px; border: 1px solid #404040; border-radius: 4px; background-color: #323232; }"
        "QToolButton:hover { background-color: #3e3e3e; border-color: #5a5a5a; }"
        "QToolButton:checked { background-color: #32547d; border-color: #78b3f5; color: #ffffff; }"
        "QPushButton { padding: 4px 10px; border: 1px solid #424242; border-radius: 4px; background-color: #333333; }"
        "QPushButton:hover { background-color: #3e3e3e; border-color: #5c5c5c; }"
        "QPushButton:pressed { background-color: #282828; }"
        "QLineEdit, QPlainTextEdit, QSpinBox, QComboBox { "
        "  padding: 3px 6px; border: 1px solid #404040; border-radius: 4px; background-color: #1b1b1b; }"
        "QLineEdit:focus, QPlainTextEdit:focus, QSpinBox:focus, QComboBox:focus { border-color: #6a6a6a; }"
        "QGroupBox { border: 1px solid #3a3a3a; border-radius: 5px; margin-top: 8px; padding-top: 6px; font-weight: 600; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; color: #bdbdbd; }"
        "QTabWidget::pane { border: 1px solid #3a3a3a; border-radius: 4px; }"
        "QTabBar::tab { background-color: #2a2a2a; border: 1px solid #3a3a3a; padding: 5px 10px; margin-right: 2px; border-top-left-radius: 4px; border-top-right-radius: 4px; }"
        "QTabBar::tab:selected { background-color: #353535; border-bottom-color: #353535; color: #ffffff; }"
        "QTreeWidget, QListWidget, QTableWidget { border: 1px solid #3a3a3a; border-radius: 4px; background-color: #1b1b1b; }"
        "QHeaderView::section { background-color: #2c2c2c; padding: 4px 6px; border: none; border-right: 1px solid #3a3a3a; border-bottom: 1px solid #3a3a3a; }"
        "QStatusBar { background-color: #1e1e1e; border-top: 1px solid #383838; color: #b8b8b8; }"
    ));
}

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("Chrome Tools"));
    app.setApplicationVersion(QStringLiteral("2.0.0"));
    applyCleanDarkTheme(app);

    QCommandLineParser parser;
    parser.setApplicationDescription(
        QStringLiteral("Chrome Tools — Modular Cross-Platform Infinity Engine & GemRB Production Suite"));
    parser.addHelpOption();

    QCommandLineOption optRoot(QStringLiteral("root"), QStringLiteral("Project workspace root"), QStringLiteral("dir"));
    QCommandLineOption optProj(QStringLiteral("project"), QStringLiteral("Project .clproj manifest to activate"), QStringLiteral("file"));
    QCommandLineOption optWs(QStringLiteral("workspace"), QStringLiteral("Initial workspace"), QStringLiteral("name"));
    QCommandLineOption optArea(QStringLiteral("area"), QStringLiteral("Initial area file"), QStringLiteral("file"));
    QCommandLineOption optDlg(QStringLiteral("dialog"), QStringLiteral("Initial dialog"), QStringLiteral("name"));
    QCommandLineOption optScr(QStringLiteral("script"), QStringLiteral("Initial script"), QStringLiteral("name"));
    QCommandLineOption optAst(QStringLiteral("asset"), QStringLiteral("Initial asset"), QStringLiteral("file"));
    QCommandLineOption optVerify(QStringLiteral("verify"), QStringLiteral("Run offscreen Qt6 verification pass"));
    QCommandLineOption optShot(QStringLiteral("screenshot"), QStringLiteral("Screenshot output path for --verify"), QStringLiteral("file"));
    QCommandLineOption optSize(QStringLiteral("size"), QStringLiteral("Override initial window size WxH (e.g. 1152x700)"), QStringLiteral("WxH"));

    parser.addOptions({optRoot, optProj, optWs, optArea, optDlg, optScr, optAst, optVerify, optShot, optSize});
    parser.process(app);

    QString rootDir = parser.value(optRoot);
    if (rootDir.isEmpty()) {
        rootDir = QDir(QCoreApplication::applicationDirPath() + QStringLiteral("/../../..")).canonicalPath();
    }

    const QString iconPath = QDir(rootDir).filePath(QStringLiteral("icon.png"));
    if (QFileInfo::exists(iconPath)) {
        app.setWindowIcon(QIcon(iconPath));
    }

    MainWindow win(rootDir);
    if (parser.isSet(optProj)) {
        QString p = parser.value(optProj);
        if (QFileInfo(p).isRelative()) {
            p = QDir(rootDir).filePath(p);
        }
        win.activateProjectFile(p);
    }
    win.openInitialTargets(parser.value(optArea), parser.value(optDlg), parser.value(optScr), parser.value(optAst));
    if (parser.isSet(optWs)) {
        win.setActiveWorkspace(parser.value(optWs));
    }
    if (parser.isSet(optSize)) {
        const QStringList parts = parser.value(optSize).toLower().split(QLatin1Char('x'));
        if (parts.size() == 2) {
            const int rw = qMax(720, parts[0].toInt());
            const int rh = qMax(480, parts[1].toInt());
            win.resize(rw, rh);
        }
    }
    win.show();

    if (parser.isSet(optVerify) || parser.isSet(optShot)) {
        QApplication::processEvents();
        if (parser.isSet(optVerify)) {
            QTabWidget* tabs = win.tabWidget();
            for (int i = 0; i < tabs->count(); ++i) {
                tabs->setCurrentIndex(i);
                QApplication::processEvents();
            }
            if (parser.isSet(optWs)) {
                win.setActiveWorkspace(parser.value(optWs));
            } else {
                win.setActiveWorkspace(QStringLiteral("map"));
            }
            QApplication::processEvents();
        }
        const QString outShot = parser.isSet(optShot)
            ? parser.value(optShot)
            : QDir(rootDir).filePath(QStringLiteral("game/cache/chrome_tools_verify.png"));
        QDir().mkpath(QFileInfo(outShot).absolutePath());
        QPixmap pix(win.size());
        win.render(&pix);
        pix.save(outShot);

        if (parser.isSet(optVerify)) {
            HelpDialog help(rootDir, &win);
            help.show();
            QApplication::processEvents();
            QPixmap hpix(help.size());
            help.render(&hpix);
            hpix.save(QDir(rootDir).filePath(QStringLiteral("game/cache/chrome_tools_help_verify.png")));
            help.close();
            qInfo("CHROME_TOOLS_QT6_VERIFY_PASS");
        }

        qInfo("Saved verification screenshot: %s", qPrintable(outShot));
        return 0;
    }

    return app.exec();
}
