/**
 * @file ProjectSettingsWidget.cpp
 * @brief Implementation of the Modular Project Settings (.clproj) Editor Workspace.
 */

#include "ProjectSettingsWidget.h"

#include <QApplication>
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QSplitter>
#include <QTableWidget>
#include <QVBoxLayout>

ProjectSettingsWidget::ProjectSettingsWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
{
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(8);

    auto* topBar = new QHBoxLayout();
    auto* newProjBtn = new QPushButton(QStringLiteral("New Project Wizard..."), this);
    auto* reloadBtn = new QPushButton(QStringLiteral("Reload Settings"), this);
    auto* saveBtn = new QPushButton(QStringLiteral("Save && Activate Project"), this);
    topBar->addWidget(new QLabel(QStringLiteral("Active Module Settings (.clproj):"), this));
    topBar->addStretch();
    topBar->addWidget(newProjBtn);
    topBar->addWidget(reloadBtn);
    topBar->addWidget(saveBtn);
    root->addLayout(topBar);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    // Left: Identity, Engine, Title Screen
    auto* leftScroll = new QScrollArea(this);
    leftScroll->setWidgetResizable(true);
    leftScroll->setFrameShape(QFrame::NoFrame);
    leftScroll->setMinimumWidth(210);
    auto* leftBody = new QWidget(leftScroll);
    auto* leftLay = new QVBoxLayout(leftBody);

    auto* idGroup = new QGroupBox(QStringLiteral("Module Identity"), leftBody);
    auto* idForm = new QFormLayout(idGroup);
    m_idEdit = new QLineEdit(idGroup);
    m_idEdit->setReadOnly(true);
    m_titleEdit = new QLineEdit(idGroup);
    m_subtitleEdit = new QLineEdit(idGroup);
    m_authorEdit = new QLineEdit(idGroup);
    m_versionEdit = new QLineEdit(idGroup);
    idForm->addRow(QStringLiteral("Project ID:"), m_idEdit);
    idForm->addRow(QStringLiteral("Game Title:"), m_titleEdit);
    idForm->addRow(QStringLiteral("Subtitle:"), m_subtitleEdit);
    idForm->addRow(QStringLiteral("Author:"), m_authorEdit);
    idForm->addRow(QStringLiteral("Version:"), m_versionEdit);
    leftLay->addWidget(idGroup);

    auto* engGroup = new QGroupBox(QStringLiteral("Engine && Starting Location"), leftBody);
    auto* engForm = new QFormLayout(engGroup);
    m_widthSpin = new QSpinBox(engGroup);
    m_widthSpin->setRange(640, 3840);
    m_heightSpin = new QSpinBox(engGroup);
    m_heightSpin->setRange(480, 2160);
    m_fullscreenCheck = new QCheckBox(QStringLiteral("Launch Fullscreen"), engGroup);
    m_skipTitleCheck = new QCheckBox(QStringLiteral("Skip Title Screen on Direct Start"), engGroup);
    m_dialogModeCombo = new QComboBox(engGroup);
    m_dialogModeCombo->addItem(QStringLiteral("Classic"), QStringLiteral("classic"));
    m_dialogModeCombo->addItem(QStringLiteral("Cinematic"), QStringLiteral("cinematic"));
    m_startAreaCombo = new QComboBox(engGroup);
    m_startAreaCombo->setEditable(true);
    m_startXSpin = new QSpinBox(engGroup);
    m_startXSpin->setRange(0, 8192);
    m_startYSpin = new QSpinBox(engGroup);
    m_startYSpin->setRange(0, 8192);
    m_musicEdit = new QLineEdit(engGroup);
    engForm->addRow(QStringLiteral("Screen Width:"), m_widthSpin);
    engForm->addRow(QStringLiteral("Screen Height:"), m_heightSpin);
    engForm->addRow(QStringLiteral("Display:"), m_fullscreenCheck);
    engForm->addRow(QStringLiteral("Startup:"), m_skipTitleCheck);
    engForm->addRow(QStringLiteral("Dialog Mode:"), m_dialogModeCombo);
    engForm->addRow(QStringLiteral("Starting Area:"), m_startAreaCombo);
    engForm->addRow(QStringLiteral("Start Spawn X:"), m_startXSpin);
    engForm->addRow(QStringLiteral("Start Spawn Y:"), m_startYSpin);
    engForm->addRow(QStringLiteral("Title Theme Music:"), m_musicEdit);
    leftLay->addWidget(engGroup);

    auto* tsGroup = new QGroupBox(QStringLiteral("Title Screen && Tutorial Guide"), leftBody);
    auto* tsForm = new QFormLayout(tsGroup);
    m_newGameLblEdit = new QLineEdit(tsGroup);
    m_defNameEdit = new QLineEdit(tsGroup);
    m_customNameCheck = new QCheckBox(QStringLiteral("Allow Player Custom Protagonist Name"), tsGroup);
    m_guideTitleEdit = new QLineEdit(tsGroup);
    m_guideTextEdit = new QPlainTextEdit(tsGroup);
    m_guideTextEdit->setMaximumHeight(110);
    tsForm->addRow(QStringLiteral("New Game Button:"), m_newGameLblEdit);
    tsForm->addRow(QStringLiteral("Default Protagonist:"), m_defNameEdit);
    tsForm->addRow(QStringLiteral("Name Entry:"), m_customNameCheck);
    tsForm->addRow(QStringLiteral("Guide Heading:"), m_guideTitleEdit);
    tsForm->addRow(QStringLiteral("Guide Content:"), m_guideTextEdit);
    leftLay->addWidget(tsGroup);
    leftLay->addStretch();
    leftScroll->setWidget(leftBody);
    splitter->addWidget(leftScroll);

    // Right: Party Roster + Tracked Variables
    auto* rightPane = new QWidget(this);
    rightPane->setMinimumWidth(200);
    auto* rightLay = new QVBoxLayout(rightPane);
    rightLay->setContentsMargins(4, 0, 0, 0);

    auto* partyGroup = new QGroupBox(QStringLiteral("Starting Party Roster"), rightPane);
    auto* partyLay = new QVBoxLayout(partyGroup);
    m_partyTable = new QTableWidget(0, 5, partyGroup);
    m_partyTable->setContextMenuPolicy(Qt::CustomContextMenu);
    m_partyTable->setHorizontalHeaderLabels({QStringLiteral("Slot"), QStringLiteral("CRE ResRef"), QStringLiteral("Name"), QStringLiteral("Portrait"), QStringLiteral("STR")});
    m_partyTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    auto* pBtnBar = new QHBoxLayout();
    auto* addPartyBtn = new QPushButton(QStringLiteral("Add Party Member"), partyGroup);
    auto* remPartyBtn = new QPushButton(QStringLiteral("Remove Selected"), partyGroup);
    pBtnBar->addWidget(addPartyBtn);
    pBtnBar->addWidget(remPartyBtn);
    pBtnBar->addStretch();
    partyLay->addWidget(m_partyTable, 1);
    partyLay->addLayout(pBtnBar);
    rightLay->addWidget(partyGroup, 1);

    auto* varsGroup = new QGroupBox(QStringLiteral("Project Tracked Variables && HUD Gauges"), rightPane);
    auto* varsLay = new QVBoxLayout(varsGroup);
    m_varsTable = new QTableWidget(0, 5, varsGroup);
    m_varsTable->setContextMenuPolicy(Qt::CustomContextMenu);
    m_varsTable->setHorizontalHeaderLabels({QStringLiteral("Variable ID"), QStringLiteral("Display Label"), QStringLiteral("Initial"), QStringLiteral("Min"), QStringLiteral("Max")});
    m_varsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    auto* vBtnBar = new QHBoxLayout();
    auto* addVarBtn = new QPushButton(QStringLiteral("Add Variable"), varsGroup);
    auto* remVarBtn = new QPushButton(QStringLiteral("Remove Selected"), varsGroup);
    vBtnBar->addWidget(addVarBtn);
    vBtnBar->addWidget(remVarBtn);
    vBtnBar->addStretch();
    varsLay->addWidget(m_varsTable, 1);
    varsLay->addLayout(vBtnBar);
    rightLay->addWidget(varsGroup, 1);

    splitter->addWidget(rightPane);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 1);
    root->addWidget(splitter, 1);

    connect(newProjBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::openNewProjectWizardRequested);
    connect(reloadBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::refresh);
    connect(saveBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::onSaveClicked);
    connect(addPartyBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::onAddPartyRow);
    connect(remPartyBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::onRemovePartyRow);
    connect(addVarBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::onAddVarRow);
    connect(remVarBtn, &QPushButton::clicked, this, &ProjectSettingsWidget::onRemoveVarRow);

    connect(m_partyTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        QMenu menu(this);
        menu.addAction(QStringLiteral("+ Add Party Member"), this, &ProjectSettingsWidget::onAddPartyRow);
        if (m_partyTable->itemAt(pos)) {
            m_partyTable->setCurrentItem(m_partyTable->itemAt(pos));
            menu.addAction(QStringLiteral("- Remove Selected Member"), this, &ProjectSettingsWidget::onRemovePartyRow);
        }
        menu.addSeparator();
        menu.addAction(QStringLiteral("Save Project Settings"), this, &ProjectSettingsWidget::onSaveClicked);
        menu.exec(m_partyTable->viewport()->mapToGlobal(pos));
    });
    connect(m_varsTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        QMenu menu(this);
        menu.addAction(QStringLiteral("+ Add Tracked Variable"), this, &ProjectSettingsWidget::onAddVarRow);
        if (m_varsTable->itemAt(pos)) {
            m_varsTable->setCurrentItem(m_varsTable->itemAt(pos));
            menu.addAction(QStringLiteral("- Remove Selected Variable"), this, &ProjectSettingsWidget::onRemoveVarRow);
        }
        menu.addSeparator();
        menu.addAction(QStringLiteral("Save Project Settings"), this, &ProjectSettingsWidget::onSaveClicked);
        menu.exec(m_varsTable->viewport()->mapToGlobal(pos));
    });

    auto markDirty = [this]() {
        if (!m_loading) m_dirty = true;
    };
    for (auto* le : {m_titleEdit, m_subtitleEdit, m_authorEdit, m_versionEdit, m_musicEdit, m_newGameLblEdit, m_defNameEdit, m_guideTitleEdit}) {
        connect(le, &QLineEdit::textEdited, this, markDirty);
    }
    connect(m_guideTextEdit, &QPlainTextEdit::textChanged, this, markDirty);
    for (auto* sp : {m_widthSpin, m_heightSpin, m_startXSpin, m_startYSpin}) {
        connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, markDirty);
    }
    for (auto* cb : {m_fullscreenCheck, m_skipTitleCheck, m_customNameCheck}) {
        connect(cb, &QCheckBox::toggled, this, markDirty);
    }
    connect(m_dialogModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, markDirty);
    connect(m_startAreaCombo, &QComboBox::currentTextChanged, this, markDirty);
    connect(m_partyTable, &QTableWidget::cellChanged, this, markDirty);
    connect(m_varsTable, &QTableWidget::cellChanged, this, markDirty);

    refresh();
}

bool ProjectSettingsWidget::saveIfDirty()
{
    if (!m_dirty) {
        return true;
    }
    return saveProject();
}

void ProjectSettingsWidget::refresh()
{
    m_loading = true;
    QString err;
    const QJsonObject res = m_bridge->call(QStringLiteral("project_get"), {}, &err);
    if (!err.isEmpty()) {
        m_loading = false;
        emit statusMessage(err, true);
        return;
    }
    m_proj = res.value(QStringLiteral("project")).toObject();
    m_projPath = res.value(QStringLiteral("path")).toString();

    m_idEdit->setText(m_proj.value(QStringLiteral("id")).toString());
    m_titleEdit->setText(m_proj.value(QStringLiteral("title")).toString());
    m_subtitleEdit->setText(m_proj.value(QStringLiteral("subtitle")).toString());
    m_authorEdit->setText(m_proj.value(QStringLiteral("author")).toString());
    m_versionEdit->setText(m_proj.value(QStringLiteral("version")).toString(QStringLiteral("1.0.0")));

    const QJsonObject eng = m_proj.value(QStringLiteral("engine")).toObject();
    m_widthSpin->setValue(eng.value(QStringLiteral("width")).toInt(800));
    m_heightSpin->setValue(eng.value(QStringLiteral("height")).toInt(600));
    m_fullscreenCheck->setChecked(eng.value(QStringLiteral("fullscreen")).toBool(false));
    m_skipTitleCheck->setChecked(eng.value(QStringLiteral("skip_title")).toBool(false));

    const QJsonObject dv = m_proj.value(QStringLiteral("dialog_view")).toObject();
    const QString dvModeRaw = dv.value(QStringLiteral("dialog_mode")).toString().toLower();
    const QString normMode = dvModeRaw.startsWith(QStringLiteral("cinematic"))
        ? QStringLiteral("cinematic")
        : QStringLiteral("classic");
    const int dmIdx = m_dialogModeCombo->findData(normMode);
    m_dialogModeCombo->setCurrentIndex(dmIdx >= 0 ? dmIdx : 0);
    m_startAreaCombo->clear();
    for (const QJsonValue& v : res.value(QStringLiteral("areas")).toArray()) {
        m_startAreaCombo->addItem(v.toString().section(QLatin1Char('.'), 0, 0).toUpper());
    }
    m_startAreaCombo->setCurrentText(eng.value(QStringLiteral("start_area")).toString(QStringLiteral("AR0001")).toUpper());
    m_startXSpin->setValue(eng.value(QStringLiteral("start_x")).toInt(400));
    m_startYSpin->setValue(eng.value(QStringLiteral("start_y")).toInt(400));
    m_musicEdit->setText(eng.value(QStringLiteral("theme_music")).toString(QStringLiteral("theme.mus")));

    const QJsonObject ts = m_proj.value(QStringLiteral("title_screen")).toObject();
    m_newGameLblEdit->setText(ts.value(QStringLiteral("new_game_label")).toString(QStringLiteral("New Game")));
    m_defNameEdit->setText(ts.value(QStringLiteral("default_name")).toString(QStringLiteral("Adventurer")));
    m_customNameCheck->setChecked(ts.value(QStringLiteral("allow_custom_name")).toBool(true));
    m_guideTitleEdit->setText(ts.value(QStringLiteral("guide_title")).toString());
    m_guideTextEdit->setPlainText(ts.value(QStringLiteral("guide_text")).toString());

    const QJsonArray party = m_proj.value(QStringLiteral("party")).toArray();
    m_partyTable->setRowCount(party.size());
    for (int i = 0; i < party.size(); ++i) {
        const QJsonObject m = party[i].toObject();
        m_partyTable->setItem(i, 0, new QTableWidgetItem(QString::number(m.value(QStringLiteral("slot")).toInt(i + 1))));
        m_partyTable->setItem(i, 1, new QTableWidgetItem(m.value(QStringLiteral("cre")).toString(QStringLiteral("protagon"))));
        m_partyTable->setItem(i, 2, new QTableWidgetItem(m.value(QStringLiteral("name")).toString()));
        m_partyTable->setItem(i, 3, new QTableWidgetItem(m.value(QStringLiteral("portrait")).toString(QStringLiteral("portr1L"))));
        m_partyTable->setItem(i, 4, new QTableWidgetItem(QString::number(m.value(QStringLiteral("str")).toInt(14))));
    }

    const QJsonArray vars = m_proj.value(QStringLiteral("variables")).toArray();
    m_varsTable->setRowCount(vars.size());
    for (int i = 0; i < vars.size(); ++i) {
        const QJsonObject v = vars[i].toObject();
        m_varsTable->setItem(i, 0, new QTableWidgetItem(v.value(QStringLiteral("name")).toString()));
        m_varsTable->setItem(i, 1, new QTableWidgetItem(v.value(QStringLiteral("label")).toString()));
        m_varsTable->setItem(i, 2, new QTableWidgetItem(QString::number(v.value(QStringLiteral("initial")).toInt())));
        m_varsTable->setItem(i, 3, new QTableWidgetItem(QString::number(v.value(QStringLiteral("min")).toInt(0))));
        m_varsTable->setItem(i, 4, new QTableWidgetItem(QString::number(v.value(QStringLiteral("max")).toInt(100))));
    }
    m_dirty = false;
    m_loading = false;
}

bool ProjectSettingsWidget::saveProject()
{
    if (QWidget* fw = QApplication::focusWidget()) {
        if (m_partyTable->isAncestorOf(fw) || m_varsTable->isAncestorOf(fw)) {
            fw->clearFocus();
        }
    }

    // Build a targeted patch so Project Settings saves never overwrite View Modes / ui_layout
    QJsonObject patch;
    patch[QStringLiteral("title")] = m_titleEdit->text().trimmed();
    patch[QStringLiteral("subtitle")] = m_subtitleEdit->text().trimmed();
    patch[QStringLiteral("author")] = m_authorEdit->text().trimmed();
    patch[QStringLiteral("version")] = m_versionEdit->text().trimmed();

    QJsonObject eng;
    eng[QStringLiteral("width")] = m_widthSpin->value();
    eng[QStringLiteral("height")] = m_heightSpin->value();
    eng[QStringLiteral("fullscreen")] = m_fullscreenCheck->isChecked();
    eng[QStringLiteral("skip_title")] = m_skipTitleCheck->isChecked();
    eng[QStringLiteral("start_area")] = m_startAreaCombo->currentText().trimmed().toUpper();
    eng[QStringLiteral("start_x")] = m_startXSpin->value();
    eng[QStringLiteral("start_y")] = m_startYSpin->value();
    eng[QStringLiteral("theme_music")] = m_musicEdit->text().trimmed();
    patch[QStringLiteral("engine")] = eng;

    QJsonObject dv;
    dv[QStringLiteral("dialog_mode")] = m_dialogModeCombo->currentData().toString();
    patch[QStringLiteral("dialog_view")] = dv;

    QJsonObject ts;
    ts[QStringLiteral("new_game_label")] = m_newGameLblEdit->text().trimmed();
    ts[QStringLiteral("default_name")] = m_defNameEdit->text().trimmed();
    ts[QStringLiteral("allow_custom_name")] = m_customNameCheck->isChecked();
    ts[QStringLiteral("guide_title")] = m_guideTitleEdit->text().trimmed();
    ts[QStringLiteral("guide_text")] = m_guideTextEdit->toPlainText();
    patch[QStringLiteral("title_screen")] = ts;

    const QJsonArray oldParty = m_proj.value(QStringLiteral("party")).toArray();
    QJsonArray party;
    for (int r = 0; r < m_partyTable->rowCount(); ++r) {
        auto cell = [&](int c) { return m_partyTable->item(r, c) ? m_partyTable->item(r, c)->text().trimmed() : QString(); };
        const QString oldSound = (r < oldParty.size()) ? oldParty[r].toObject().value(QStringLiteral("sound")).toString(QStringLiteral("male001")) : QStringLiteral("male001");
        party.append(QJsonObject{
            {QStringLiteral("slot"), cell(0).toInt() > 0 ? cell(0).toInt() : (r + 1)},
            {QStringLiteral("cre"), cell(1).isEmpty() ? QStringLiteral("protagon") : cell(1)},
            {QStringLiteral("name"), cell(2).isEmpty() ? QStringLiteral("Hero") : cell(2)},
            {QStringLiteral("portrait"), cell(3).isEmpty() ? QStringLiteral("portr1L") : cell(3)},
            {QStringLiteral("str"), cell(4).toInt() > 0 ? cell(4).toInt() : 14},
            {QStringLiteral("sound"), oldSound},
        });
    }
    patch[QStringLiteral("party")] = party;

    QJsonArray vars;
    for (int r = 0; r < m_varsTable->rowCount(); ++r) {
        auto cell = [&](int c) { return m_varsTable->item(r, c) ? m_varsTable->item(r, c)->text().trimmed() : QString(); };
        if (cell(0).isEmpty()) continue;
        vars.append(QJsonObject{
            {QStringLiteral("name"), cell(0).toUpper()},
            {QStringLiteral("label"), cell(1).isEmpty() ? cell(0) : cell(1)},
            {QStringLiteral("initial"), cell(2).toInt()},
            {QStringLiteral("min"), cell(3).toInt()},
            {QStringLiteral("max"), cell(4).toInt() > 0 ? cell(4).toInt() : 100},
        });
    }
    patch[QStringLiteral("variables")] = vars;

    QString err;
    const QJsonObject res = m_bridge->call(QStringLiteral("project_save"), {
        {QStringLiteral("project"), patch},
        {QStringLiteral("path"), m_projPath},
    }, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return false;
    }
    m_projPath = res.value(QStringLiteral("path")).toString();
    m_proj = res.value(QStringLiteral("project")).toObject();
    m_dirty = false;
    emit projectChanged(m_titleEdit->text().trimmed(), m_projPath);
    emit statusMessage(QStringLiteral("Saved project settings & updated GemRB runtime configuration."));
    return true;
}

void ProjectSettingsWidget::onSaveClicked() { saveProject(); }

void ProjectSettingsWidget::onAddPartyRow()
{
    const int r = m_partyTable->rowCount();
    m_partyTable->insertRow(r);
    m_partyTable->setItem(r, 0, new QTableWidgetItem(QString::number(r + 1)));
    m_partyTable->setItem(r, 1, new QTableWidgetItem(QStringLiteral("protagon")));
    m_partyTable->setItem(r, 2, new QTableWidgetItem(QStringLiteral("Companion")));
    m_partyTable->setItem(r, 3, new QTableWidgetItem(QStringLiteral("portr1L")));
    m_partyTable->setItem(r, 4, new QTableWidgetItem(QStringLiteral("13")));
    m_dirty = true;
}

void ProjectSettingsWidget::onRemovePartyRow()
{
    const int r = m_partyTable->currentRow();
    if (r >= 0) {
        m_partyTable->removeRow(r);
        m_dirty = true;
    }
}

void ProjectSettingsWidget::onAddVarRow()
{
    const int r = m_varsTable->rowCount();
    m_varsTable->insertRow(r);
    m_varsTable->setItem(r, 0, new QTableWidgetItem(QStringLiteral("NEW_VAR")));
    m_varsTable->setItem(r, 1, new QTableWidgetItem(QStringLiteral("Metric")));
    m_varsTable->setItem(r, 2, new QTableWidgetItem(QStringLiteral("0")));
    m_varsTable->setItem(r, 3, new QTableWidgetItem(QStringLiteral("0")));
    m_varsTable->setItem(r, 4, new QTableWidgetItem(QStringLiteral("100")));
    m_dirty = true;
}

void ProjectSettingsWidget::onRemoveVarRow()
{
    const int r = m_varsTable->currentRow();
    if (r >= 0) {
        m_varsTable->removeRow(r);
        m_dirty = true;
    }
}
