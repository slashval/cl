/**
 * @file MainWindow.h
 * @brief Top-level Qt6 MainWindow for Chrome Tools (Modular Aurora-style Production Suite).
 */

#pragma once

#include "CliBridge.h"

#include <QFileSystemWatcher>
#include <QMainWindow>
#include <QMap>
#include <QProcess>

class AssetBrowserWidget;
class BlueprintEditorWidget;
class DialogEditorWidget;
class MapEditorWidget;
class ProjectSettingsWidget;
class QAction;
class QCloseEvent;
class QComboBox;
class QDockWidget;
class QTabWidget;
class QToolBar;
class QToolButton;
class QTreeWidget;
class QTreeWidgetItem;
class ScriptEditorWidget;
class ViewModeEditorWidget;

/**
 * @class MainWindow
 * @brief Unified cross-platform Qt6 IDE hosting 7 modular editors, 2-row Taskbar & Wizards, GemRB runner, and GIMP watcher.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QString rootDir, QWidget* parent = nullptr);
    ~MainWindow() override;

    /** @brief Switches active workspace tab by name (@c project, @c map, @c dialog, @c script, @c assets, @c blueprints, @c views). */
    void setActiveWorkspace(const QString& name);

    /** @brief Opens the specified area, dialog, script, or asset directly. */
    void openInitialTargets(const QString& area, const QString& dialog, const QString& script, const QString& asset);

    /** @brief Activates a @c .clproj manifest on startup or from CLI @c --project. */
    void activateProjectFile(const QString& projPath);

    /** @brief Returns the tab widget for verification and inspection. */
    QTabWidget* tabWidget() const { return m_tabs; }

    /** @brief Opens the native Help & Shortcuts dialog. */
    void showHelpDialog();

public slots:
    void showStatus(const QString& msg, bool isError = false);
    void openInGimp(const QString& assetName);
    void toggleGemRB(const QString& overrideMode = QString());
    void rebuildKey();
    void compileAll();
    void saveAll();
    void reloadAll();
    void performUndo();
    void performRedo();
    void updateHistoryActions(const QJsonObject& hist);

protected:
    void closeEvent(QCloseEvent* event) override;

private slots:
    void onProjectComboChanged(int idx);
    void onOpenProjectFile();
    void onExplorerItemActivated(QTreeWidgetItem* item, int column);
    void onExplorerContextMenu(const QPoint& pos);
    void onWatchedFileChanged(const QString& path);
    void onRebuildDevAssets();
    void onOpenDoxygenDocs();
    void onAbout();

    void onRunProjectWizard();
    void onRunAreaWizard();
    void onRunNpcWizard();
    void onRunDialogWizard();
    void onRunScriptWizard();
    void onRunBlueprintWizard();
    void onOpenValidator();
    void onOpenGlobalSearch();
    void jumpToResource(const QString& category, const QString& target);

private:
    struct WatchedGimpEntry {
        QString editFile;
        QString fname;
        QString ext;
        bool needsReimport = false;
    };

    void setupMenusAndToolbars();
    void refreshProjectSwitcher();
    void populateProjectExplorer();
    void updateWindowTitleBar(const QString& projTitle = QString(), const QString& projPath = QString());
    bool flushAllDirtyEditors(bool syncAndKey = true);
    bool hasAnyUnsavedChanges() const;

    CliBridge m_bridge;
    QDockWidget* m_explorerDock = nullptr;
    QTreeWidget* m_explorer = nullptr;
    QTabWidget* m_tabs = nullptr;

    QToolBar* m_primaryToolbar = nullptr;
    QComboBox* m_projectCombo = nullptr;
    QComboBox* m_playModeCombo = nullptr;

    ProjectSettingsWidget* m_projectTab = nullptr;
    MapEditorWidget* m_mapTab = nullptr;
    DialogEditorWidget* m_dialogTab = nullptr;
    ScriptEditorWidget* m_scriptTab = nullptr;
    AssetBrowserWidget* m_assetTab = nullptr;
    BlueprintEditorWidget* m_bpTab = nullptr;
    ViewModeEditorWidget* m_viewTab = nullptr;

    QToolButton* m_playBtn = nullptr;
    QAction* m_undoAction = nullptr;
    QAction* m_redoAction = nullptr;
    QAction* m_autoSaveAction = nullptr;
    QProcess* m_gemrbProc = nullptr;
    QFileSystemWatcher* m_watcher = nullptr;
    QMap<QString, WatchedGimpEntry> m_watchedGimp;
};
