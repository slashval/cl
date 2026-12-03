/**
 * @file MainWindow.cpp
 * @brief Top-level Qt6 MainWindow for Chrome Tools (Modular Aurora-style Production Suite).
 */

#include "MainWindow.h"
#include "AssetBrowserWidget.h"
#include "BlueprintEditorWidget.h"
#include "DialogEditorWidget.h"
#include "HelpDialog.h"
#include "MapEditorWidget.h"
#include "ProjectSettingsWidget.h"
#include "ScriptEditorWidget.h"
#include "ViewModeEditorWidget.h"
#include "WizardsDialog.h"

#include <QApplication>
#include <QClipboard>
#include <QCloseEvent>
#include <QComboBox>
#include <QDesktopServices>
#include <QDir>
#include <QDockWidget>
#include <QFileDialog>
#include <QFileInfo>
#include <QGuiApplication>
#include <QJsonArray>
#include <QJsonObject>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QProcess>
#include <QScreen>
#include <QSizePolicy>
#include <QStatusBar>
#include <QTabWidget>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>
#include <QTreeWidget>
#include <QUrl>

MainWindow::MainWindow(QString rootDir, QWidget* parent)
    : QMainWindow(parent)
    , m_bridge(std::move(rootDir))
{
    setWindowTitle(QStringLiteral("Chrome Tools"));
    setMinimumSize(680, 460);
    const QRect avail = QGuiApplication::primaryScreen()
        ? QGuiApplication::primaryScreen()->availableGeometry()
        : QRect(0, 0, 1280, 720);
    resize(qMin(1440, qMax(800, avail.width() - 32)),
           qMin(880, qMax(540, avail.height() - 48)));

    m_tabs = new QTabWidget(this);
    m_tabs->setUsesScrollButtons(true);
    m_tabs->setElideMode(Qt::ElideNone);
    m_projectTab = new ProjectSettingsWidget(&m_bridge, m_tabs);
    m_mapTab = new MapEditorWidget(&m_bridge, m_tabs);
    m_dialogTab = new DialogEditorWidget(&m_bridge, m_tabs);
    m_scriptTab = new ScriptEditorWidget(&m_bridge, m_tabs);
    m_assetTab = new AssetBrowserWidget(&m_bridge, m_tabs);
    m_bpTab = new BlueprintEditorWidget(&m_bridge, m_tabs);
    m_viewTab = new ViewModeEditorWidget(&m_bridge, m_tabs);

    m_tabs->addTab(m_projectTab, QStringLiteral("Project Settings"));
    m_tabs->addTab(m_mapTab, QStringLiteral("Area Map"));
    m_tabs->addTab(m_dialogTab, QStringLiteral("Dialog Tree"));
    m_tabs->addTab(m_scriptTab, QStringLiteral("Script Editor"));
    m_tabs->addTab(m_assetTab, QStringLiteral("Asset Browser"));
    m_tabs->addTab(m_bpTab, QStringLiteral("Blueprints && Tables"));
    m_tabs->addTab(m_viewTab, QStringLiteral("View Modes"));
    setCentralWidget(m_tabs);

    // Left Project Explorer Dock
    m_explorerDock = new QDockWidget(QStringLiteral("Module Explorer"), this);
    m_explorerDock->setFeatures(QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetClosable);
    m_explorer = new QTreeWidget(m_explorerDock);
    m_explorer->setHeaderLabel(QStringLiteral("Module Hierarchy"));
    m_explorer->setMinimumWidth(150);
    m_explorer->setContextMenuPolicy(Qt::CustomContextMenu);
    m_explorerDock->setWidget(m_explorer);
    addDockWidget(Qt::LeftDockWidgetArea, m_explorerDock);
    if (avail.width() < 1120) {
        m_explorerDock->hide();
    } else {
        resizeDocks({m_explorerDock}, {qMin(220, qMax(165, avail.width() / 6))}, Qt::Horizontal);
    }

    m_watcher = new QFileSystemWatcher(this);
    connect(m_watcher, &QFileSystemWatcher::fileChanged, this, &MainWindow::onWatchedFileChanged);

    setupMenusAndToolbars();

    // Cross-editor signal wiring
    connect(m_projectTab, &ProjectSettingsWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_projectTab, &ProjectSettingsWidget::projectChanged, this, [this](const QString& title, const QString& path) {
        updateWindowTitleBar(title, path);
        refreshProjectSwitcher();
        populateProjectExplorer();
    });
    connect(m_projectTab, &ProjectSettingsWidget::openNewProjectWizardRequested, this, &MainWindow::onRunProjectWizard);

    connect(m_mapTab, &MapEditorWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_mapTab, &MapEditorWidget::openDialogRequested, this, [this](const QString& d) {
        m_tabs->setCurrentWidget(m_dialogTab);
        m_dialogTab->loadDialog(d);
    });
    connect(m_mapTab, &MapEditorWidget::openScriptRequested, this, [this](const QString& s) {
        m_tabs->setCurrentWidget(m_scriptTab);
        m_scriptTab->loadByName(s);
    });
    connect(m_mapTab, &MapEditorWidget::buildScriptEventRequested, this, [this](const QString& s) {
        m_tabs->setCurrentWidget(m_scriptTab);
        m_scriptTab->openVisualEventBuilder(s);
    });
    connect(m_mapTab, &MapEditorWidget::openGimpRequested, this, &MainWindow::openInGimp);
    connect(m_mapTab, &MapEditorWidget::newAreaWizardRequested, this, &MainWindow::onRunAreaWizard);
    connect(m_mapTab, &MapEditorWidget::areaModified, this, [this]() {
        m_bpTab->setActiveArea(m_mapTab->currentArea());
        populateProjectExplorer();
    });

    connect(m_dialogTab, &DialogEditorWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_dialogTab, &DialogEditorWidget::dialogWizardRequested, this, &MainWindow::onRunDialogWizard);

    connect(m_scriptTab, &ScriptEditorWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_scriptTab, &ScriptEditorWidget::scriptWizardRequested, this, &MainWindow::onRunScriptWizard);
    connect(m_scriptTab, &ScriptEditorWidget::jumpToResourceRequested, this, &MainWindow::jumpToResource);

    connect(m_assetTab, &AssetBrowserWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_assetTab, &AssetBrowserWidget::openGimpRequested, this, &MainWindow::openInGimp);

    connect(m_bpTab, &BlueprintEditorWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_bpTab, &BlueprintEditorWidget::blueprintWizardRequested, this, &MainWindow::onRunBlueprintWizard);
    connect(m_bpTab, &BlueprintEditorWidget::areaModified, this, [this]() {
        if (!m_mapTab->currentArea().isEmpty()) {
            m_mapTab->loadArea(m_mapTab->currentArea());
        }
        populateProjectExplorer();
    });

    connect(m_viewTab, &ViewModeEditorWidget::statusMessage, this, &MainWindow::showStatus);
    connect(m_viewTab, &ViewModeEditorWidget::openGimpRequested, this, &MainWindow::openInGimp);

    connect(m_tabs, &QTabWidget::currentChanged, this, [this](int) {
        m_viewTab->flushPendingEdits();
        m_scriptTab->flushPendingEdits();
        m_bpTab->setActiveArea(m_mapTab->currentArea());
    });
    connect(&m_bridge, &CliBridge::historyChanged, this, &MainWindow::updateHistoryActions);
    connect(m_explorer, &QTreeWidget::itemActivated, this, &MainWindow::onExplorerItemActivated);
    connect(m_explorer, &QTreeWidget::itemClicked, this, &MainWindow::onExplorerItemActivated);
    connect(m_explorer, &QTreeWidget::customContextMenuRequested, this, &MainWindow::onExplorerContextMenu);

    reloadAll();
    m_tabs->setCurrentWidget(m_mapTab);
    showStatus(QStringLiteral("Chrome Tools ready."));
}

MainWindow::~MainWindow()
{
    if (m_gemrbProc && m_gemrbProc->state() != QProcess::NotRunning) {
        m_gemrbProc->terminate();
        m_gemrbProc->waitForFinished(1200);
    }
}

void MainWindow::setupMenusAndToolbars()
{
    auto* mb = menuBar();

    // 1. File Menu
    auto* fileMenu = mb->addMenu(QStringLiteral("File"));
    auto* actNewProj = fileMenu->addAction(QStringLiteral("New Project Wizard..."));
    auto* actOpenProj = fileMenu->addAction(QStringLiteral("Open Project (.clproj)..."));
    auto* actSaveAll = fileMenu->addAction(QStringLiteral("Save Project && Compile"));
    actSaveAll->setShortcut(QKeySequence(QStringLiteral("Ctrl+S")));
    fileMenu->addSeparator();
    m_autoSaveAction = fileMenu->addAction(QStringLiteral("Live Auto-Save"));
    m_autoSaveAction->setCheckable(true);
    m_autoSaveAction->setChecked(true);
    fileMenu->addSeparator();
    auto* actReload = fileMenu->addAction(QStringLiteral("Reload Workspace"));
    actReload->setShortcut(QKeySequence(QStringLiteral("F5")));
    fileMenu->addSeparator();
    auto* actQuit = fileMenu->addAction(QStringLiteral("Exit"));
    actQuit->setShortcut(QKeySequence::Quit);

    connect(actNewProj, &QAction::triggered, this, &MainWindow::onRunProjectWizard);
    connect(actOpenProj, &QAction::triggered, this, &MainWindow::onOpenProjectFile);
    connect(actSaveAll, &QAction::triggered, this, &MainWindow::saveAll);
    connect(m_autoSaveAction, &QAction::toggled, this, [this](bool on) {
        m_viewTab->setAutoSaveEnabled(on);
        m_scriptTab->setAutoSaveEnabled(on);
        showStatus(on ? QStringLiteral("Live Auto-Save enabled.") : QStringLiteral("Live Auto-Save paused."));
    });
    connect(actReload, &QAction::triggered, this, &MainWindow::reloadAll);
    connect(actQuit, &QAction::triggered, this, &MainWindow::close);

    // 2. Edit Menu
    auto* editMenu = mb->addMenu(QStringLiteral("Edit"));
    m_undoAction = editMenu->addAction(QStringLiteral("Undo"));
    m_undoAction->setShortcut(QKeySequence::Undo);
    m_undoAction->setEnabled(false);
    m_redoAction = editMenu->addAction(QStringLiteral("Redo"));
    m_redoAction->setShortcuts({QKeySequence::Redo, QKeySequence(QStringLiteral("Ctrl+Y"))});
    m_redoAction->setEnabled(false);
    connect(m_undoAction, &QAction::triggered, this, &MainWindow::performUndo);
    connect(m_redoAction, &QAction::triggered, this, &MainWindow::performRedo);
    editMenu->addSeparator();
    auto* actSearch = editMenu->addAction(QStringLiteral("Global Module Search..."));
    actSearch->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+F")));
    auto* actCompileScript = editMenu->addAction(QStringLiteral("Compile Current Script"));
    auto* actGimp = editMenu->addAction(QStringLiteral("Edit Selected Asset in GIMP"));
    connect(actSearch, &QAction::triggered, this, &MainWindow::onOpenGlobalSearch);
    connect(actCompileScript, &QAction::triggered, m_scriptTab, &ScriptEditorWidget::saveAndCompile);
    connect(actGimp, &QAction::triggered, this, [this]() {
        const QString ast = m_assetTab->currentAsset();
        openInGimp(ast.isEmpty() ? m_mapTab->currentArea() : ast);
    });

    // 3. View Menu
    auto* viewMenu = mb->addMenu(QStringLiteral("View"));
    const QList<QPair<QString, QString>> tabNav = {
        {QStringLiteral("Project Settings"), QStringLiteral("project")},
        {QStringLiteral("Area Map Editor"), QStringLiteral("map")},
        {QStringLiteral("Dialog Tree Editor"), QStringLiteral("dialog")},
        {QStringLiteral("Script && API Editor"), QStringLiteral("script")},
        {QStringLiteral("Asset Browser"), QStringLiteral("assets")},
        {QStringLiteral("Blueprints && Tables"), QStringLiteral("blueprints")},
        {QStringLiteral("View Modes"), QStringLiteral("views")},
    };
    int scNum = 1;
    for (const auto& nav : tabNav) {
        auto* a = viewMenu->addAction(nav.first);
        a->setShortcut(QKeySequence(QStringLiteral("Ctrl+%1").arg(scNum++)));
        connect(a, &QAction::triggered, this, [this, key = nav.second]() { setActiveWorkspace(key); });
    }
    viewMenu->addSeparator();
    viewMenu->addAction(m_explorerDock->toggleViewAction());

    // 4. Wizards Menu (Aurora Guided Creation)
    auto* wizMenu = mb->addMenu(QStringLiteral("Wizards"));
    auto* wProj = wizMenu->addAction(QStringLiteral("New Project Wizard..."));
    auto* wArea = wizMenu->addAction(QStringLiteral("New Area Wizard..."));
    auto* wNpc = wizMenu->addAction(QStringLiteral("New NPC + Dialog + Script Wizard..."));
    auto* wDlg = wizMenu->addAction(QStringLiteral("New Dialog Tree Wizard..."));
    auto* wScr = wizMenu->addAction(QStringLiteral("New Script Wizard..."));
    auto* wBp = wizMenu->addAction(QStringLiteral("New Item / Spell / Store Wizard..."));
    connect(wProj, &QAction::triggered, this, &MainWindow::onRunProjectWizard);
    connect(wArea, &QAction::triggered, this, &MainWindow::onRunAreaWizard);
    connect(wNpc, &QAction::triggered, this, &MainWindow::onRunNpcWizard);
    connect(wDlg, &QAction::triggered, this, &MainWindow::onRunDialogWizard);
    connect(wScr, &QAction::triggered, this, &MainWindow::onRunScriptWizard);
    connect(wBp, &QAction::triggered, this, &MainWindow::onRunBlueprintWizard);

    // 5. Tools Menu
    auto* toolsMenu = mb->addMenu(QStringLiteral("Tools"));
    auto* actValidate = toolsMenu->addAction(QStringLiteral("Validate Module Consistency..."));
    auto* actCompileAll = toolsMenu->addAction(QStringLiteral("Compile All Scripts && Dialogs"));
    auto* actRebuildKey = toolsMenu->addAction(QStringLiteral("Rebuild CHITIN.KEY Index"));
    auto* actOpenGimp = toolsMenu->addAction(QStringLiteral("Open Selected Asset in GIMP"));
    toolsMenu->addSeparator();
    auto* actRebuildAllStarter = toolsMenu->addAction(QStringLiteral("Sync Project Manifests (build_dev_assets)"));
    connect(actValidate, &QAction::triggered, this, &MainWindow::onOpenValidator);
    connect(actCompileAll, &QAction::triggered, this, &MainWindow::compileAll);
    connect(actRebuildKey, &QAction::triggered, this, &MainWindow::rebuildKey);
    connect(actOpenGimp, &QAction::triggered, this, [this]() {
        const QString ast = m_assetTab->currentAsset();
        if (!ast.isEmpty()) {
            openInGimp(ast);
        }
    });
    connect(actRebuildAllStarter, &QAction::triggered, this, &MainWindow::onRebuildDevAssets);

    // 6. Build & Run Menu
    auto* runMenu = mb->addMenu(QStringLiteral("Build && Run"));
    auto* actPlayTitle = runMenu->addAction(QStringLiteral("Launch GemRB: Title Screen"));
    auto* actPlayWorld = runMenu->addAction(QStringLiteral("Launch GemRB: WORLD VIEW"));
    auto* actPlayDialog = runMenu->addAction(QStringLiteral("Launch GemRB: DIALOG VIEW"));
    auto* actPlayVerify = runMenu->addAction(QStringLiteral("Run GemRB Module Verify (Headless)"));
    actPlayTitle->setShortcut(QKeySequence(QStringLiteral("Ctrl+R")));
    runMenu->addSeparator();
    auto* actStopGame = runMenu->addAction(QStringLiteral("Stop Running GemRB Instance"));
    connect(actPlayTitle, &QAction::triggered, this, [this]() { toggleGemRB(QStringLiteral("title")); });
    connect(actPlayWorld, &QAction::triggered, this, [this]() { toggleGemRB(QStringLiteral("world")); });
    connect(actPlayDialog, &QAction::triggered, this, [this]() { toggleGemRB(QStringLiteral("dialog")); });
    connect(actPlayVerify, &QAction::triggered, this, [this]() { toggleGemRB(QStringLiteral("verify")); });
    connect(actStopGame, &QAction::triggered, this, [this]() {
        if (m_gemrbProc && m_gemrbProc->state() != QProcess::NotRunning) {
            m_gemrbProc->terminate();
        }
    });

    // 7. Help Menu
    auto* helpMenu = mb->addMenu(QStringLiteral("Help"));
    auto* actHelp = helpMenu->addAction(QStringLiteral("Chrome Tools User Guide && Shortcuts"));
    actHelp->setShortcut(QKeySequence(QStringLiteral("F1")));
    auto* actDocs = helpMenu->addAction(QStringLiteral("Open Doxygen Documentation (HTML)"));
    auto* actAbout = helpMenu->addAction(QStringLiteral("About Chrome Tools"));
    connect(actHelp, &QAction::triggered, this, &MainWindow::showHelpDialog);
    connect(actDocs, &QAction::triggered, this, &MainWindow::onOpenDoxygenDocs);
    connect(actAbout, &QAction::triggered, this, &MainWindow::onAbout);

    // =========================================================================
    // Single Slim Top Toolbar (Project, Save/Undo, Dropdown Menus, Play Controls)
    // =========================================================================
    m_primaryToolbar = addToolBar(QStringLiteral("Module, Build && Play"));
    m_primaryToolbar->setMovable(false);
    m_primaryToolbar->setObjectName(QStringLiteral("PrimaryTaskbar"));
    m_primaryToolbar->setIconSize(QSize(16, 16));

    m_primaryToolbar->addWidget(new QLabel(QStringLiteral(" Project: "), m_primaryToolbar));
    m_projectCombo = new QComboBox(m_primaryToolbar);
    m_projectCombo->setMinimumWidth(115);
    m_projectCombo->setMaximumWidth(185);
    m_projectCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_primaryToolbar->addWidget(m_projectCombo);
    connect(m_projectCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onProjectComboChanged);

    auto* actToolbarSave = m_primaryToolbar->addAction(QStringLiteral("Save All"), this, &MainWindow::saveAll);
    actToolbarSave->setToolTip(QStringLiteral("Save all modified editors, compile, and sync project (Ctrl+S)"));
    m_primaryToolbar->addAction(m_undoAction);
    m_primaryToolbar->addAction(m_redoAction);

    // Compact Tools dropdown
    auto* toolsBtn = new QToolButton(m_primaryToolbar);
    toolsBtn->setText(QStringLiteral("Tools"));
    toolsBtn->setPopupMode(QToolButton::InstantPopup);
    auto* tbToolsMenu = new QMenu(toolsBtn);
    tbToolsMenu->addAction(QStringLiteral("Compile All Scripts && Dialogs"), this, &MainWindow::compileAll);
    tbToolsMenu->addAction(QStringLiteral("Validate Module..."), this, &MainWindow::onOpenValidator);
    tbToolsMenu->addAction(QStringLiteral("Global Search..."), this, &MainWindow::onOpenGlobalSearch);
    tbToolsMenu->addAction(QStringLiteral("Open Selected Asset in GIMP"), this, [this]() {
        const QString ast = m_assetTab->currentAsset();
        if (!ast.isEmpty()) {
            openInGimp(ast);
        } else if (!m_mapTab->currentArea().isEmpty()) {
            openInGimp(m_mapTab->currentArea());
        } else {
            showStatus(QStringLiteral("Select an asset or area first to open in GIMP."), true);
        }
    });
    tbToolsMenu->addSeparator();
    tbToolsMenu->addAction(QStringLiteral("Rebuild CHITIN.KEY Index"), this, &MainWindow::rebuildKey);
    tbToolsMenu->addAction(QStringLiteral("Reload All Workspace"), this, &MainWindow::reloadAll);
    tbToolsMenu->addAction(m_explorerDock->toggleViewAction());
    tbToolsMenu->addSeparator();
    tbToolsMenu->addAction(QStringLiteral("Project Settings"), this, [this]() { setActiveWorkspace(QStringLiteral("project")); });
    tbToolsMenu->addAction(QStringLiteral("User Guide (F1)"), this, &MainWindow::showHelpDialog);
    toolsBtn->setMenu(tbToolsMenu);
    m_primaryToolbar->addWidget(toolsBtn);

    // Compact Wizards dropdown
    auto* wizBtn = new QToolButton(m_primaryToolbar);
    wizBtn->setText(QStringLiteral("Wizards"));
    wizBtn->setPopupMode(QToolButton::InstantPopup);
    auto* tbWizMenu = new QMenu(wizBtn);
    tbWizMenu->addAction(QStringLiteral("New Project Wizard..."), this, &MainWindow::onRunProjectWizard);
    tbWizMenu->addAction(QStringLiteral("Open Project (.clproj)..."), this, &MainWindow::onOpenProjectFile);
    tbWizMenu->addSeparator();
    tbWizMenu->addAction(QStringLiteral("New Area Wizard..."), this, &MainWindow::onRunAreaWizard);
    tbWizMenu->addAction(QStringLiteral("New NPC + Dialog + Script Wizard..."), this, &MainWindow::onRunNpcWizard);
    tbWizMenu->addAction(QStringLiteral("New Dialog Tree Wizard..."), this, &MainWindow::onRunDialogWizard);
    tbWizMenu->addAction(QStringLiteral("New Script Wizard..."), this, &MainWindow::onRunScriptWizard);
    tbWizMenu->addAction(QStringLiteral("New Item / Store / Spell Wizard..."), this, &MainWindow::onRunBlueprintWizard);
    wizBtn->setMenu(tbWizMenu);
    m_primaryToolbar->addWidget(wizBtn);

    auto* spacer = new QWidget(m_primaryToolbar);
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    m_primaryToolbar->addWidget(spacer);

    m_primaryToolbar->addWidget(new QLabel(QStringLiteral(" Play: "), m_primaryToolbar));
    m_playModeCombo = new QComboBox(m_primaryToolbar);
    m_playModeCombo->setMaximumWidth(125);
    m_playModeCombo->addItem(QStringLiteral("Title Screen"), QStringLiteral("title"));
    m_playModeCombo->addItem(QStringLiteral("WORLD VIEW"), QStringLiteral("world"));
    m_playModeCombo->addItem(QStringLiteral("DIALOG VIEW"), QStringLiteral("dialog"));
    m_playModeCombo->addItem(QStringLiteral("Verify"), QStringLiteral("verify"));
    m_primaryToolbar->addWidget(m_playModeCombo);

    m_playBtn = new QToolButton(m_primaryToolbar);
    m_playBtn->setObjectName(QStringLiteral("PlayGemrbBtn"));
    m_playBtn->setText(QStringLiteral("▶ Run GemRB"));
    m_playBtn->setToolTip(QStringLiteral("Save edits and launch GemRB in selected Play Mode (Ctrl+R)"));
    m_playBtn->setStyleSheet(QStringLiteral(
        "QToolButton#PlayGemrbBtn { background-color: #266b43; color: #f2fff6; border: 1px solid #3ca167; "
        "border-radius: 3px; padding: 3px 10px; font-weight: 600; }"
        "QToolButton#PlayGemrbBtn:hover { background-color: #2f8553; }"));
    connect(m_playBtn, &QToolButton::clicked, this, [this]() { toggleGemRB(); });
    m_primaryToolbar->addWidget(m_playBtn);
}

void MainWindow::updateWindowTitleBar(const QString& projTitle, const QString& projPath)
{
    if (projTitle.isEmpty()) {
        setWindowTitle(QStringLiteral("Chrome Tools"));
        return;
    }
    const QString fn = QFileInfo(projPath).fileName();
    setWindowTitle(fn.isEmpty()
                       ? QStringLiteral("Chrome Tools — %1").arg(projTitle)
                       : QStringLiteral("Chrome Tools — %1 (%2)").arg(projTitle, fn));
}

void MainWindow::refreshProjectSwitcher()
{
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("project_list"), {}, &err);
    if (!err.isEmpty()) {
        return;
    }
    const QString activePath = res[QStringLiteral("active_path")].toString();
    const QJsonObject activeProj = res[QStringLiteral("active_project")].toObject();
    updateWindowTitleBar(activeProj[QStringLiteral("title")].toString(), activePath);

    m_projectCombo->blockSignals(true);
    m_projectCombo->clear();
    int activeIdx = -1;
    const QJsonArray list = res[QStringLiteral("projects")].toArray();
    for (int i = 0; i < list.size(); ++i) {
        const QJsonObject p = list[i].toObject();
        const QString title = p[QStringLiteral("title")].toString();
        const QString fn = QFileInfo(p[QStringLiteral("path")].toString()).fileName();
        m_projectCombo->addItem(QStringLiteral("%1 (%2)").arg(title, fn), p[QStringLiteral("path")].toString());
        if (p[QStringLiteral("active")].toBool() || p[QStringLiteral("path")].toString() == activePath) {
            activeIdx = i;
        }
    }
    if (activeIdx >= 0) {
        m_projectCombo->setCurrentIndex(activeIdx);
    }
    m_projectCombo->blockSignals(false);
}

void MainWindow::activateProjectFile(const QString& projPath)
{
    if (projPath.isEmpty()) {
        return;
    }
    if (hasAnyUnsavedChanges()) {
        const auto ans = QMessageBox::question(
            this, QStringLiteral("Unsaved Changes"),
            QStringLiteral("Save changes to the current project before switching?"),
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
            QMessageBox::Save);
        if (ans == QMessageBox::Cancel) {
            refreshProjectSwitcher();
            return;
        }
        if (ans == QMessageBox::Save) {
            flushAllDirtyEditors(true);
        }
    }
    QString err;
    const QJsonObject res = m_bridge.call(
        QStringLiteral("project_activate"),
        {{QStringLiteral("path"), projPath}, {QStringLiteral("save_previous"), false}},
        &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    reloadAll();
    const QString title = res[QStringLiteral("project")].toObject()[QStringLiteral("title")].toString();
    showStatus(QStringLiteral("Activated module: %1").arg(title));
}

void MainWindow::onProjectComboChanged(int idx)
{
    if (idx < 0) {
        return;
    }
    const QString path = m_projectCombo->itemData(idx).toString();
    if (!path.isEmpty()) {
        activateProjectFile(path);
    }
}

void MainWindow::onOpenProjectFile()
{
    const QString projPath = QFileDialog::getOpenFileName(
        this, QStringLiteral("Open Chrome Tools Project"),
        m_bridge.rootDir() + QStringLiteral("/projects"),
        QStringLiteral("Chrome Tools Projects (*.clproj)"));
    if (!projPath.isEmpty()) {
        activateProjectFile(projPath);
    }
}

void MainWindow::populateProjectExplorer()
{
    m_explorer->clear();

    QString err;
    const QJsonObject projRes = m_bridge.call(QStringLiteral("project_get"), {}, &err);
    const QJsonObject proj = projRes[QStringLiteral("project")].toObject();
    const QString projTitle = proj[QStringLiteral("title")].toString(QStringLiteral("Module"));
    const QString projId = proj[QStringLiteral("id")].toString(QStringLiteral("module"));

    auto* rootMod = new QTreeWidgetItem(m_explorer, {QStringLiteral("Module: %1 (%2.clproj)").arg(projTitle, projId)});
    auto* itemSettings = new QTreeWidgetItem(rootMod, {QStringLiteral("Project Settings")});
    itemSettings->setData(0, Qt::UserRole, QStringLiteral("project"));
    itemSettings->setData(0, Qt::UserRole + 1, QString());
    auto* itemViews = new QTreeWidgetItem(rootMod, {QStringLiteral("View Modes")});
    itemViews->setData(0, Qt::UserRole, QStringLiteral("views"));
    itemViews->setData(0, Qt::UserRole + 1, QString());

    auto* rootAreas = new QTreeWidgetItem(m_explorer, {QStringLiteral("Areas (.are)")});
    auto* rootDlgs = new QTreeWidgetItem(m_explorer, {QStringLiteral("Dialogs (.dlg)")});
    auto* rootScripts = new QTreeWidgetItem(m_explorer, {QStringLiteral("Scripts (.baf / .py)")});
    auto* rootCres = new QTreeWidgetItem(m_explorer, {QStringLiteral("Creatures (.cre)")});
    auto* rootItems = new QTreeWidgetItem(m_explorer, {QStringLiteral("Items (.itm)")});
    auto* rootSpells = new QTreeWidgetItem(m_explorer, {QStringLiteral("Spells (.spl)")});
    auto* rootStores = new QTreeWidgetItem(m_explorer, {QStringLiteral("Stores (.sto)")});
    auto* rootTables = new QTreeWidgetItem(m_explorer, {QStringLiteral("Worldmap & Tables (.wmp / .2da / .ids)")});
    auto* rootAssets = new QTreeWidgetItem(m_explorer, {QStringLiteral("Graphics & Audio")});

    const QJsonObject bp = m_bridge.call(QStringLiteral("bp_list"), {}, &err);
    for (const auto& a : bp[QStringLiteral("areas")].toArray()) {
        auto* it = new QTreeWidgetItem(rootAreas, {a.toString()});
        it->setData(0, Qt::UserRole, QStringLiteral("area"));
        it->setData(0, Qt::UserRole + 1, a.toString());
    }
    for (const auto& c : bp[QStringLiteral("creatures")].toArray()) {
        const QString f = c.toObject()[QStringLiteral("file")].toString();
        const QString nm = c.toObject()[QStringLiteral("long_name")].toString();
        auto* it = new QTreeWidgetItem(rootCres, {nm.isEmpty() ? f : QStringLiteral("%1 (%2)").arg(f, nm)});
        it->setData(0, Qt::UserRole, QStringLiteral("cre"));
        it->setData(0, Qt::UserRole + 1, f);
    }
    for (const auto& iv : bp[QStringLiteral("items")].toArray()) {
        const QString f = iv.toObject()[QStringLiteral("file")].toString();
        auto* it = new QTreeWidgetItem(rootItems, {f});
        it->setData(0, Qt::UserRole, QStringLiteral("itm"));
        it->setData(0, Qt::UserRole + 1, f);
    }
    for (const auto& sp : bp[QStringLiteral("spells")].toArray()) {
        const QString f = sp.toObject()[QStringLiteral("file")].toString();
        auto* it = new QTreeWidgetItem(rootSpells, {f});
        it->setData(0, Qt::UserRole, QStringLiteral("spl"));
        it->setData(0, Qt::UserRole + 1, f);
    }
    for (const auto& st : bp[QStringLiteral("stores")].toArray()) {
        const QString f = st.toObject()[QStringLiteral("file")].toString();
        auto* it = new QTreeWidgetItem(rootStores, {f});
        it->setData(0, Qt::UserRole, QStringLiteral("sto"));
        it->setData(0, Qt::UserRole + 1, f);
    }

    auto* wmpIt = new QTreeWidgetItem(rootTables, {QStringLiteral("worldmap.wmp")});
    wmpIt->setData(0, Qt::UserRole, QStringLiteral("wmp"));
    wmpIt->setData(0, Qt::UserRole + 1, QStringLiteral("worldmap.wmp"));
    for (const auto& t : bp[QStringLiteral("tables")].toArray()) {
        auto* it = new QTreeWidgetItem(rootTables, {t.toString()});
        it->setData(0, Qt::UserRole, QStringLiteral("table"));
        it->setData(0, Qt::UserRole + 1, t.toString());
    }

    const QJsonObject dlgs = m_bridge.call(QStringLiteral("dialog_list"), {}, &err);
    for (const auto& d : dlgs[QStringLiteral("dialogs")].toArray()) {
        auto* it = new QTreeWidgetItem(rootDlgs, {d.toString()});
        it->setData(0, Qt::UserRole, QStringLiteral("dlg"));
        it->setData(0, Qt::UserRole + 1, d.toString());
    }

    const QJsonObject scrs = m_bridge.call(QStringLiteral("script_list"), {}, &err);
    QMap<QString, QTreeWidgetItem*> scriptGroups;
    for (const auto& s : scrs[QStringLiteral("scripts")].toArray()) {
        const QJsonObject obj = s.toObject();
        const QString lbl = obj[QStringLiteral("label")].toString();
        const QString grp = obj[QStringLiteral("group")].toString(QStringLiteral("Other Scripts"));
        QTreeWidgetItem* grpItem = scriptGroups.value(grp, nullptr);
        if (!grpItem) {
            grpItem = new QTreeWidgetItem(rootScripts, {grp});
            scriptGroups.insert(grp, grpItem);
        }
        auto* it = new QTreeWidgetItem(grpItem, {lbl});
        it->setData(0, Qt::UserRole, QStringLiteral("script"));
        it->setData(0, Qt::UserRole + 1, lbl);
        it->setData(0, Qt::UserRole + 2, obj[QStringLiteral("path")].toString());
    }

    const QJsonObject asts = m_bridge.call(QStringLiteral("asset_list"), {}, &err);
    const QJsonArray aArr = asts[QStringLiteral("assets")].toArray();
    for (int i = 0; i < aArr.size() && i < 80; ++i) {
        const QString f = aArr[i].toObject()[QStringLiteral("file")].toString();
        auto* it = new QTreeWidgetItem(rootAssets, {f});
        it->setData(0, Qt::UserRole, QStringLiteral("asset"));
        it->setData(0, Qt::UserRole + 1, f);
    }

    rootMod->setExpanded(true);
    rootAreas->setExpanded(true);
    rootDlgs->setExpanded(true);
    rootCres->setExpanded(true);
}

void MainWindow::onExplorerContextMenu(const QPoint& pos)
{
    QTreeWidgetItem* item = m_explorer->itemAt(pos);
    QMenu menu(this);
    if (item) {
        const QString kind = item->data(0, Qt::UserRole).toString();
        const QString target = item->data(0, Qt::UserRole + 1).toString();
        const QString txt = item->text(0);
        if (!kind.isEmpty() && !target.isEmpty()) {
            menu.addAction(QStringLiteral("Open %1").arg(target), this, [this, kind, target]() {
                jumpToResource(kind, target);
            });
            if (kind == QStringLiteral("area") || kind == QStringLiteral("asset")) {
                menu.addAction(QStringLiteral("Open in GIMP"), this, [this, target]() {
                    openInGimp(target);
                });
            }
            if (kind == QStringLiteral("script")) {
                menu.addAction(QStringLiteral("Open & Compile Script"), this, [this, target]() {
                    jumpToResource(QStringLiteral("script"), target);
                    m_scriptTab->saveAndCompile();
                });
            }
            menu.addAction(QStringLiteral("Copy Name"), this, [target]() {
                if (auto* cb = QGuiApplication::clipboard()) {
                    cb->setText(target);
                }
            });
            menu.addSeparator();
        } else if (txt == QStringLiteral("Areas")) {
            menu.addAction(QStringLiteral("New Area Wizard..."), this, &MainWindow::onRunAreaWizard);
        } else if (txt == QStringLiteral("Dialogs")) {
            menu.addAction(QStringLiteral("New Dialog Tree Wizard..."), this, &MainWindow::onRunDialogWizard);
        } else if (txt == QStringLiteral("Scripts")) {
            menu.addAction(QStringLiteral("New Script Wizard..."), this, &MainWindow::onRunScriptWizard);
        } else if (txt.contains(QStringLiteral("Creatures")) || txt.contains(QStringLiteral("Items"))
                   || txt.contains(QStringLiteral("Spells")) || txt.contains(QStringLiteral("Stores"))) {
            menu.addAction(QStringLiteral("New NPC + Dialog + Script Wizard..."), this, &MainWindow::onRunNpcWizard);
            menu.addAction(QStringLiteral("New Item / Spell / Store Wizard..."), this, &MainWindow::onRunBlueprintWizard);
        }
    }
    menu.addAction(QStringLiteral("Global Search..."), this, &MainWindow::onOpenGlobalSearch);
    menu.addAction(QStringLiteral("Validate Module..."), this, &MainWindow::onOpenValidator);
    menu.addSeparator();
    menu.addAction(QStringLiteral("Expand All"), m_explorer, &QTreeWidget::expandAll);
    menu.addAction(QStringLiteral("Collapse All"), m_explorer, &QTreeWidget::collapseAll);
    menu.addAction(QStringLiteral("Refresh Explorer"), this, &MainWindow::populateProjectExplorer);
    menu.exec(m_explorer->viewport()->mapToGlobal(pos));
}

void MainWindow::onExplorerItemActivated(QTreeWidgetItem* item, int)
{
    if (!item) {
        return;
    }
    const QString kind = item->data(0, Qt::UserRole).toString();
    const QString target = item->data(0, Qt::UserRole + 1).toString();
    if (!kind.isEmpty()) {
        jumpToResource(kind, target);
    }
}

void MainWindow::jumpToResource(const QString& category, const QString& target)
{
    const QString c = category.toLower();
    if (c == QStringLiteral("project")) {
        m_tabs->setCurrentWidget(m_projectTab);
    } else if (c == QStringLiteral("views")) {
        m_tabs->setCurrentWidget(m_viewTab);
    } else if (c.contains(QStringLiteral("area"))) {
        m_tabs->setCurrentWidget(m_mapTab);
        m_mapTab->loadArea(target);
        m_bpTab->setActiveArea(m_mapTab->currentArea());
    } else if (c.contains(QStringLiteral("dlg")) || c.contains(QStringLiteral("dialog"))) {
        m_tabs->setCurrentWidget(m_dialogTab);
        m_dialogTab->loadDialog(target);
    } else if (c.contains(QStringLiteral("script")) || c == QStringLiteral("baf") || c == QStringLiteral("bcs")) {
        m_tabs->setCurrentWidget(m_scriptTab);
        m_scriptTab->loadByName(target);
    } else if (c.contains(QStringLiteral("asset"))) {
        m_tabs->setCurrentWidget(m_assetTab);
        m_assetTab->selectAsset(target);
    } else {
        m_tabs->setCurrentWidget(m_bpTab);
        m_bpTab->selectResource(c, target);
    }
}

void MainWindow::setActiveWorkspace(const QString& name)
{
    const QString w = name.trimmed().toLower();
    if (w == QStringLiteral("project")) m_tabs->setCurrentWidget(m_projectTab);
    else if (w == QStringLiteral("map") || w == QStringLiteral("area")) m_tabs->setCurrentWidget(m_mapTab);
    else if (w == QStringLiteral("dialog")) m_tabs->setCurrentWidget(m_dialogTab);
    else if (w == QStringLiteral("script")) m_tabs->setCurrentWidget(m_scriptTab);
    else if (w == QStringLiteral("assets") || w == QStringLiteral("asset")) m_tabs->setCurrentWidget(m_assetTab);
    else if (w == QStringLiteral("blueprints") || w == QStringLiteral("tables")) m_tabs->setCurrentWidget(m_bpTab);
    else if (w == QStringLiteral("views") || w == QStringLiteral("viewmodes")) m_tabs->setCurrentWidget(m_viewTab);
}

void MainWindow::openInitialTargets(const QString& area, const QString& dialog, const QString& script, const QString& asset)
{
    if (!area.isEmpty()) {
        m_tabs->setCurrentWidget(m_mapTab);
        m_mapTab->loadArea(area);
    } else if (!dialog.isEmpty()) {
        m_tabs->setCurrentWidget(m_dialogTab);
        m_dialogTab->loadDialog(dialog);
    } else if (!script.isEmpty()) {
        m_tabs->setCurrentWidget(m_scriptTab);
        m_scriptTab->loadByName(script);
    } else if (!asset.isEmpty()) {
        m_tabs->setCurrentWidget(m_assetTab);
        m_assetTab->selectAsset(asset);
    }
}

void MainWindow::showStatus(const QString& msg, bool isError)
{
    statusBar()->setStyleSheet(isError ? QStringLiteral("color: #f48c8c;") : QStringLiteral("color: #b8b8b8;"));
    statusBar()->showMessage(msg, 6000);
}

void MainWindow::openInGimp(const QString& assetName)
{
    QString target = assetName;
    if (target.endsWith(QStringLiteral(".are"), Qt::CaseInsensitive)) {
        target = target.section(QLatin1Char('.'), 0, 0).toUpper() + QStringLiteral(".MOS");
    }
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("asset_gimp_prep"), {{QStringLiteral("name"), target}}, &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    const QString editFile = res[QStringLiteral("edit_file")].toString();
    if (!editFile.isEmpty()) {
        WatchedGimpEntry entry;
        entry.editFile = editFile;
        entry.fname = res[QStringLiteral("fname")].toString();
        entry.ext = res[QStringLiteral("ext")].toString();
        entry.needsReimport = res[QStringLiteral("needs_reimport")].toBool();
        m_watchedGimp[editFile] = entry;
        if (!m_watcher->files().contains(editFile)) {
            m_watcher->addPath(editFile);
        }
    }
    if (!QProcess::startDetached(QStringLiteral("gimp"), {editFile})) {
        showStatus(QStringLiteral("GIMP binary not found in PATH; exported %1").arg(editFile), true);
        return;
    }
    showStatus(QStringLiteral("Opened %1 in GIMP (auto-reimport active on save).").arg(QFileInfo(editFile).fileName()));
}

void MainWindow::onWatchedFileChanged(const QString& path)
{
    if (!m_watchedGimp.contains(path) || !QFileInfo::exists(path)) {
        return;
    }
    QTimer::singleShot(450, this, [this, path]() {
        if (!m_watcher->files().contains(path) && QFileInfo::exists(path)) {
            m_watcher->addPath(path);
        }
        const WatchedGimpEntry e = m_watchedGimp.value(path);
        QString err;
        m_bridge.call(
            QStringLiteral("asset_sync"),
            {{QStringLiteral("edit_file"), e.editFile},
             {QStringLiteral("fname"), e.fname},
             {QStringLiteral("ext"), e.ext},
             {QStringLiteral("needs_reimport"), e.needsReimport}},
            &err);
        if (!err.isEmpty()) {
            showStatus(err, true);
            return;
        }
        m_mapTab->refreshTextures();
        m_assetTab->refreshList();
        showStatus(QStringLiteral("Synced GIMP edit back into %1").arg(e.fname));
    });
}

void MainWindow::toggleGemRB(const QString& overrideMode)
{
    if (m_gemrbProc && m_gemrbProc->state() != QProcess::NotRunning) {
        m_gemrbProc->terminate();
        m_playBtn->setText(QStringLiteral("▶ Run GemRB"));
        m_playBtn->setStyleSheet(QStringLiteral(
            "QToolButton#PlayGemrbBtn { background-color: #266b43; color: #f2fff6; border: 1px solid #3ca167; "
            "border-radius: 3px; padding: 3px 10px; font-weight: 600; }"
            "QToolButton#PlayGemrbBtn:hover { background-color: #2f8553; }"));
        showStatus(QStringLiteral("Stopped GemRB."));
        return;
    }
    flushAllDirtyEditors(true);

    const QString mode = overrideMode.isEmpty()
        ? m_playModeCombo->currentData().toString()
        : overrideMode;
    QStringList args;
    const QString runSh = m_bridge.rootDir() + QStringLiteral("/run_dev.sh");
    if (mode == QStringLiteral("verify")) {
        args << runSh << QStringLiteral("--verify");
    } else {
        args << runSh << QStringLiteral("--mode") << mode;
    }

    m_gemrbProc = new QProcess(this);
    m_gemrbProc->setWorkingDirectory(m_bridge.rootDir());
    connect(m_gemrbProc, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            this, [this, mode](int code, QProcess::ExitStatus) {
                m_playBtn->setText(QStringLiteral("▶ Run GemRB"));
                m_playBtn->setStyleSheet(QStringLiteral(
                    "QToolButton#PlayGemrbBtn { background-color: #266b43; color: #f2fff6; border: 1px solid #3ca167; "
                    "border-radius: 3px; padding: 3px 10px; font-weight: 600; }"
                    "QToolButton#PlayGemrbBtn:hover { background-color: #2f8553; }"));
                showStatus(QStringLiteral("GemRB (%1) exited with code %2").arg(mode).arg(code), code != 0);
            });
    m_gemrbProc->start(QStringLiteral("/bin/bash"), args);
    m_playBtn->setText(QStringLiteral("■ Stop GemRB"));
    m_playBtn->setStyleSheet(QStringLiteral(
        "QToolButton#PlayGemrbBtn { background-color: #7c2d2d; color: #fff2f2; border: 1px solid #c25555; "
        "border-radius: 3px; padding: 3px 10px; font-weight: 600; }"
        "QToolButton#PlayGemrbBtn:hover { background-color: #963838; }"));
    showStatus(QStringLiteral("Launched GemRB in mode: %1").arg(mode));
}

void MainWindow::rebuildKey()
{
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("key_rebuild"), {}, &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    showStatus(QStringLiteral("Rebuilt chitin.key (%1 resources)").arg(res[QStringLiteral("count")].toInt()));
}

void MainWindow::compileAll()
{
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("module_compile_all"), {}, &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    const QJsonArray errs = res[QStringLiteral("errors")].toArray();
    const QString summary = QStringLiteral("Compiled %1 BAF scripts, %2 WeiDU .D dialogs (chitin.key=%3, errors=%4)")
                                .arg(res[QStringLiteral("compiled_baf")].toInt())
                                .arg(res[QStringLiteral("compiled_dlg")].toInt())
                                .arg(res[QStringLiteral("key_count")].toInt())
                                .arg(errs.size());
    showStatus(summary, !errs.isEmpty());
    if (!errs.isEmpty()) {
        QStringList lines;
        for (const auto& e : errs) {
            lines << e.toString();
        }
        QMessageBox::warning(this, QStringLiteral("Compile All Warnings/Errors"), lines.join(QStringLiteral("\n")));
    }
}

bool MainWindow::hasAnyUnsavedChanges() const
{
    return m_projectTab->hasUnsavedChanges()
        || m_mapTab->hasUnsavedChanges()
        || m_dialogTab->hasUnsavedChanges()
        || m_scriptTab->hasUnsavedChanges()
        || m_bpTab->hasUnsavedChanges()
        || m_viewTab->hasUnsavedChanges();
}

bool MainWindow::flushAllDirtyEditors(bool syncAndKey)
{
    if (QWidget* fw = QApplication::focusWidget()) {
        fw->clearFocus();
    }
    bool allOk = true;
    allOk &= m_projectTab->saveIfDirty();
    allOk &= m_viewTab->saveIfDirty();
    allOk &= m_scriptTab->saveIfDirty();
    allOk &= m_mapTab->saveIfDirty();
    allOk &= m_dialogTab->saveIfDirty();
    allOk &= m_bpTab->saveIfDirty();

    if (syncAndKey) {
        QString syncErr;
        m_bridge.call(QStringLiteral("project_sync"), {}, &syncErr);
        if (!syncErr.isEmpty()) {
            showStatus(syncErr, true);
            allOk = false;
        }
        rebuildKey();
    }
    return allOk;
}

void MainWindow::saveAll()
{
    const bool ok = flushAllDirtyEditors(true);
    populateProjectExplorer();
    refreshProjectSwitcher();
    if (ok) {
        showStatus(QStringLiteral("Saved all modified modules, rebuilt chitin.key, and synced project."));
    }
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    if (QWidget* fw = QApplication::focusWidget()) {
        fw->clearFocus();
    }
    m_viewTab->flushPendingEdits();
    m_scriptTab->flushPendingEdits();
    if (hasAnyUnsavedChanges()) {
        const auto ans = QMessageBox::question(
            this, QStringLiteral("Unsaved Changes"),
            QStringLiteral("You have unsaved changes. Save before exiting Chrome Tools?"),
            QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
            QMessageBox::Save);
        if (ans == QMessageBox::Cancel) {
            event->ignore();
            return;
        }
        if (ans == QMessageBox::Save) {
            flushAllDirtyEditors(true);
        }
    }
    event->accept();
}

void MainWindow::updateHistoryActions(const QJsonObject& hist)
{
    if (m_undoAction) {
        const bool canU = hist.value(QStringLiteral("can_undo")).toBool();
        const QString lblU = hist.value(QStringLiteral("undo_label")).toString();
        m_undoAction->setEnabled(canU);
        m_undoAction->setText(QStringLiteral("Undo"));
        m_undoAction->setToolTip(canU && !lblU.isEmpty() ? QStringLiteral("Undo: %1 (Ctrl+Z)").arg(lblU) : QStringLiteral("Undo (Ctrl+Z)"));
    }
    if (m_redoAction) {
        const bool canR = hist.value(QStringLiteral("can_redo")).toBool();
        const QString lblR = hist.value(QStringLiteral("redo_label")).toString();
        m_redoAction->setEnabled(canR);
        m_redoAction->setText(QStringLiteral("Redo"));
        m_redoAction->setToolTip(canR && !lblR.isEmpty() ? QStringLiteral("Redo: %1 (Ctrl+Y)").arg(lblR) : QStringLiteral("Redo (Ctrl+Y)"));
    }
}

void MainWindow::performUndo()
{
    m_viewTab->flushPendingEdits();
    m_scriptTab->flushPendingEdits();
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("history_undo"), {}, &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    if (res.value(QStringLiteral("ok")).toBool()) {
        reloadAll();
        showStatus(QStringLiteral("Undid: %1").arg(res.value(QStringLiteral("label")).toString()));
    } else {
        showStatus(QStringLiteral("Nothing to undo."));
    }
}

void MainWindow::performRedo()
{
    QString err;
    const QJsonObject res = m_bridge.call(QStringLiteral("history_redo"), {}, &err);
    if (!err.isEmpty()) {
        showStatus(err, true);
        return;
    }
    if (res.value(QStringLiteral("ok")).toBool()) {
        reloadAll();
        showStatus(QStringLiteral("Redid: %1").arg(res.value(QStringLiteral("label")).toString()));
    } else {
        showStatus(QStringLiteral("Nothing to redo."));
    }
}

void MainWindow::reloadAll()
{
    refreshProjectSwitcher();
    m_projectTab->refresh();
    m_mapTab->loadArea(m_mapTab->currentArea());
    m_dialogTab->refreshList();
    m_scriptTab->refreshList();
    m_assetTab->refreshList();
    m_bpTab->refreshAll();
    m_bpTab->setActiveArea(m_mapTab->currentArea());
    m_viewTab->refresh();
    populateProjectExplorer();
    m_bridge.call(QStringLiteral("history_status"));
}

void MainWindow::onRunProjectWizard()
{
    QString outPath;
    QString outErr;
    if (Wizards::runNewProjectWizard(&m_bridge, this, &outPath, &outErr)) {
        reloadAll();
        showStatus(QStringLiteral("Created and activated project: %1").arg(QFileInfo(outPath).fileName()));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onRunAreaWizard()
{
    QString outArea;
    QString outErr;
    if (Wizards::runNewAreaWizard(&m_bridge, this, &outArea, &outErr)) {
        m_tabs->setCurrentWidget(m_mapTab);
        m_mapTab->loadArea(outArea);
        populateProjectExplorer();
        showStatus(QStringLiteral("Created area %1").arg(outArea));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onRunNpcWizard()
{
    QString outCre;
    QString outErr;
    if (Wizards::runNewNpcWizard(&m_bridge, nullptr, this, m_mapTab->currentArea(), &outCre, &outErr)) {
        reloadAll();
        m_tabs->setCurrentWidget(m_bpTab);
        m_bpTab->selectResource(QStringLiteral("cre"), outCre);
        showStatus(QStringLiteral("Created NPC + Dialog + Script: %1").arg(outCre));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onRunDialogWizard()
{
    QString outDlg;
    QString outErr;
    if (Wizards::runNewDialogWizard(&m_bridge, this, &outDlg, &outErr)) {
        m_dialogTab->refreshList();
        m_dialogTab->loadDialog(outDlg);
        m_tabs->setCurrentWidget(m_dialogTab);
        populateProjectExplorer();
        showStatus(QStringLiteral("Created dialog tree: %1").arg(outDlg));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onRunScriptWizard()
{
    QString outScript;
    QString outErr;
    if (Wizards::runNewScriptWizard(&m_bridge, this, &outScript, &outErr)) {
        m_scriptTab->refreshList();
        m_scriptTab->loadByName(outScript);
        m_tabs->setCurrentWidget(m_scriptTab);
        populateProjectExplorer();
        showStatus(QStringLiteral("Created script: %1").arg(outScript));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onRunBlueprintWizard()
{
    QString outKind;
    QString outFile;
    QString outErr;
    if (Wizards::runNewBlueprintWizard(&m_bridge, this, &outKind, &outFile, &outErr)) {
        m_bpTab->refreshAll();
        m_tabs->setCurrentWidget(m_bpTab);
        m_bpTab->selectResource(outKind, outFile);
        populateProjectExplorer();
        showStatus(QStringLiteral("Created %1 blueprint: %2").arg(outKind, outFile));
    } else if (!outErr.isEmpty()) {
        showStatus(outErr, true);
    }
}

void MainWindow::onOpenValidator()
{
    ModuleValidatorDialog dlg(&m_bridge, this);
    dlg.exec();
}

void MainWindow::onOpenGlobalSearch()
{
    GlobalSearchDialog dlg(&m_bridge, this);
    connect(&dlg, &GlobalSearchDialog::jumpRequested, this, &MainWindow::jumpToResource);
    dlg.exec();
}

void MainWindow::onRebuildDevAssets()
{
    flushAllDirtyEditors(true);
    QProcess p;
    p.setWorkingDirectory(m_bridge.rootDir());
    p.start(QStringLiteral("python3"), {m_bridge.rootDir() + QStringLiteral("/tools/build_dev_assets.py"), QStringLiteral("--sync-projects")});
    if (!p.waitForFinished(45000) || p.exitCode() != 0) {
        QMessageBox::warning(this, QStringLiteral("Manifest Sync Failed"),
                             QString::fromUtf8(p.readAllStandardError()));
        return;
    }
    reloadAll();
    showStatus(QStringLiteral("Synced project manifests & assets cleanly via build_dev_assets.py."));
}

void MainWindow::onOpenDoxygenDocs()
{
    const QString html = m_bridge.rootDir() + QStringLiteral("/docs/html/index.html");
    if (!QFileInfo::exists(html)) {
        QProcess p;
        p.setWorkingDirectory(m_bridge.rootDir());
        p.start(QStringLiteral("doxygen"), {m_bridge.rootDir() + QStringLiteral("/Doxyfile")});
        p.waitForFinished(60000);
    }
    if (QFileInfo::exists(html)) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(html));
        showStatus(QStringLiteral("Opened Doxygen documentation in browser."));
    } else {
        showStatus(QStringLiteral("Doxygen HTML not found at docs/html/index.html"), true);
    }
}

void MainWindow::showHelpDialog()
{
    HelpDialog dlg(m_bridge.rootDir(), this);
    dlg.exec();
}

void MainWindow::onAbout()
{
    QMessageBox::about(
        this,
        QStringLiteral("About Chrome Tools"),
        QStringLiteral(
            "<h3>Chrome Tools — Modular IE / GemRB Production Suite</h3>"
            "<p>Cross-platform Qt6 module suite modeled after the Neverwinter Nights Aurora Toolset "
            "for complete Infinity Engine / GemRB game production.</p>"
            "<p>Includes modular .clproj manifests, WORLD VIEW and DIALOG VIEW configurators, "
            "6 Guided Creation Wizards, 8-type Area Editor, WeiDU .D / DLG Tree Editor, "
            "1,818-entry Script & API Browser, CRE/ITM/SPL/STO/WMP/2DA/IDS/TLK Studio, and GIMP integration.</p>"));
}
