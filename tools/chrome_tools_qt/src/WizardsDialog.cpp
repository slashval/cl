/**
 * @file WizardsDialog.cpp
 * @brief Guided Creation Wizards, Module Validator, and Global Search & Jump dialogs.
 */

#include "WizardsDialog.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

namespace Wizards {

bool runNewProjectWizard(CliBridge* bridge, QWidget* parent, QString* outPath, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New Project / Module Wizard"));
    dlg.resize(460, 360);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();

    auto* idEdit = new QLineEdit(QStringLiteral("my_module"), &dlg);
    auto* titleEdit = new QLineEdit(QStringLiteral("My New Adventure"), &dlg);
    auto* subEdit = new QLineEdit(QStringLiteral("Custom Infinity Engine Module"), &dlg);
    auto* authorEdit = new QLineEdit(QStringLiteral("Game Developer"), &dlg);
    auto* areaEdit = new QLineEdit(QStringLiteral("AR0001"), &dlg);
    auto* colsSpin = new QSpinBox(&dlg);
    colsSpin->setRange(10, 40);
    colsSpin->setValue(20);
    auto* rowsSpin = new QSpinBox(&dlg);
    rowsSpin->setRange(8, 30);
    rowsSpin->setValue(15);
    auto* themeCombo = new QComboBox(&dlg);
    themeCombo->addItems({QStringLiteral("grid"), QStringLiteral("courtyard"), QStringLiteral("dungeon"), QStringLiteral("urban")});
    auto* protagEdit = new QLineEdit(QStringLiteral("Adventurer"), &dlg);

    form->addRow(QStringLiteral("Project Folder ID:"), idEdit);
    form->addRow(QStringLiteral("Game Title:"), titleEdit);
    form->addRow(QStringLiteral("Subtitle:"), subEdit);
    form->addRow(QStringLiteral("Author:"), authorEdit);
    form->addRow(QStringLiteral("Starting Area ResRef:"), areaEdit);
    form->addRow(QStringLiteral("Area Width (64px tiles):"), colsSpin);
    form->addRow(QStringLiteral("Area Height (64px tiles):"), rowsSpin);
    form->addRow(QStringLiteral("Blank Map Theme:"), themeCombo);
    form->addRow(QStringLiteral("Default Protagonist:"), protagEdit);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;

    const QJsonObject res = bridge->call(QStringLiteral("project_create"), {
        {QStringLiteral("id"), idEdit->text().trimmed()},
        {QStringLiteral("title"), titleEdit->text().trimmed()},
        {QStringLiteral("subtitle"), subEdit->text().trimmed()},
        {QStringLiteral("author"), authorEdit->text().trimmed()},
        {QStringLiteral("start_area"), areaEdit->text().trimmed()},
        {QStringLiteral("cols"), colsSpin->value()},
        {QStringLiteral("rows"), rowsSpin->value()},
        {QStringLiteral("theme"), themeCombo->currentText()},
        {QStringLiteral("protag_name"), protagEdit->text().trimmed()},
    }, outError);
    if (outError && !outError->isEmpty()) return false;
    if (outPath) *outPath = res.value(QStringLiteral("path")).toString();
    return true;
}

bool runNewAreaWizard(CliBridge* bridge, QWidget* parent, QString* outAreaFile, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New Area Wizard (.ARE / .WED / .TIS / .MOS / Masks)"));
    dlg.resize(440, 290);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();

    auto* resEdit = new QLineEdit(QStringLiteral("ar0300"), &dlg);
    auto* titleEdit = new QLineEdit(QStringLiteral("New Area"), &dlg);
    auto* colsSpin = new QSpinBox(&dlg);
    colsSpin->setRange(8, 40);
    colsSpin->setValue(20);
    auto* rowsSpin = new QSpinBox(&dlg);
    rowsSpin->setRange(6, 30);
    rowsSpin->setValue(15);
    auto* themeCombo = new QComboBox(&dlg);
    themeCombo->addItems({QStringLiteral("grid"), QStringLiteral("courtyard"), QStringLiteral("dungeon"), QStringLiteral("urban")});
    auto* scriptCheck = new QCheckBox(QStringLiteral("Generate Linked Area BAF/BCS Script"), &dlg);
    scriptCheck->setChecked(true);

    form->addRow(QStringLiteral("Area ResRef (<= 8 chars):"), resEdit);
    form->addRow(QStringLiteral("Area Title Banner:"), titleEdit);
    form->addRow(QStringLiteral("Width (64px tiles):"), colsSpin);
    form->addRow(QStringLiteral("Height (64px tiles):"), rowsSpin);
    form->addRow(QStringLiteral("Template Style:"), themeCombo);
    form->addRow(QStringLiteral("Startup Script:"), scriptCheck);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;
    const QString stem = resEdit->text().trimmed().toLower();
    const QJsonObject res = bridge->call(QStringLiteral("area_new"), {
        {QStringLiteral("resref"), stem},
        {QStringLiteral("title"), titleEdit->text().trimmed()},
        {QStringLiteral("cols"), colsSpin->value()},
        {QStringLiteral("rows"), rowsSpin->value()},
        {QStringLiteral("theme"), themeCombo->currentText()},
        {QStringLiteral("script"), stem.toUpper()},
        {QStringLiteral("create_script"), scriptCheck->isChecked()},
    }, outError);
    if (outError && !outError->isEmpty()) return false;
    if (outAreaFile) *outAreaFile = res.value(QStringLiteral("area_file")).toString();
    return true;
}

bool runNewNpcWizard(CliBridge* bridge, CliBridge*, QWidget* parent, const QString& activeArea, QString* outCre, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New NPC / Creature Wizard"));
    dlg.resize(450, 380);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();

    auto* resEdit = new QLineEdit(QStringLiteral("npc01"), &dlg);
    auto* nameEdit = new QLineEdit(QStringLiteral("Village Watchman"), &dlg);
    auto* roleCombo = new QComboBox(&dlg);
    roleCombo->addItems({QStringLiteral("Friendly NPC (128)"), QStringLiteral("Hostile Enemy (255)"), QStringLiteral("Party Member (2)")});
    auto* hpSpin = new QSpinBox(&dlg);
    hpSpin->setRange(1, 999);
    hpSpin->setValue(35);
    auto* dlgCheck = new QCheckBox(QStringLiteral("Create Linked Conversation (.dlg)"), &dlg);
    dlgCheck->setChecked(true);
    auto* dlgTpl = new QComboBox(&dlg);
    dlgTpl->addItems({QStringLiteral("npc"), QStringLiteral("merchant"), QStringLiteral("quest"), QStringLiteral("branching")});
    auto* bcsCheck = new QCheckBox(QStringLiteral("Create Linked AI Script (.baf -> .bcs)"), &dlg);
    bcsCheck->setChecked(true);
    auto* placeCheck = new QCheckBox(QStringLiteral("Place Immediately in %1").arg(activeArea), &dlg);
    placeCheck->setChecked(!activeArea.isEmpty());
    auto* xSpin = new QSpinBox(&dlg);
    xSpin->setRange(0, 4096);
    xSpin->setValue(460);
    auto* ySpin = new QSpinBox(&dlg);
    ySpin->setRange(0, 4096);
    ySpin->setValue(460);

    form->addRow(QStringLiteral("Creature ResRef (<= 8 chars):"), resEdit);
    form->addRow(QStringLiteral("Display Name:"), nameEdit);
    form->addRow(QStringLiteral("Allegiance Role:"), roleCombo);
    form->addRow(QStringLiteral("Max Hit Points:"), hpSpin);
    form->addRow(QStringLiteral("Conversation:"), dlgCheck);
    form->addRow(QStringLiteral("Dialog Template:"), dlgTpl);
    form->addRow(QStringLiteral("Script:"), bcsCheck);
    form->addRow(QStringLiteral("Area Placement:"), placeCheck);
    form->addRow(QStringLiteral("Spawn X:"), xSpin);
    form->addRow(QStringLiteral("Spawn Y:"), ySpin);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;
    const int eaMap[3] = {128, 255, 2};
    bridge->call(QStringLiteral("wizard_npc"), {
        {QStringLiteral("resref"), resEdit->text().trimmed().toLower()},
        {QStringLiteral("name"), nameEdit->text().trimmed()},
        {QStringLiteral("ea"), eaMap[qBound(0, roleCombo->currentIndex(), 2)]},
        {QStringLiteral("hp"), hpSpin->value()},
        {QStringLiteral("create_dlg"), dlgCheck->isChecked()},
        {QStringLiteral("dlg_template"), dlgTpl->currentText()},
        {QStringLiteral("create_bcs"), bcsCheck->isChecked()},
        {QStringLiteral("place_in_area"), placeCheck->isChecked() ? activeArea : QString()},
        {QStringLiteral("x"), xSpin->value()},
        {QStringLiteral("y"), ySpin->value()},
    }, outError);
    if (outError && !outError->isEmpty()) return false;
    if (outCre) *outCre = resEdit->text().trimmed().toLower() + QStringLiteral(".cre");
    return true;
}

bool runNewDialogWizard(CliBridge* bridge, QWidget* parent, QString* outDlg, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New Conversation Wizard (.D -> .DLG)"));
    dlg.resize(420, 210);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();
    auto* resEdit = new QLineEdit(QStringLiteral("npc01"), &dlg);
    auto* tplCombo = new QComboBox(&dlg);
    tplCombo->addItems({QStringLiteral("npc"), QStringLiteral("merchant"), QStringLiteral("quest"), QStringLiteral("branching")});
    form->addRow(QStringLiteral("Dialog ResRef (<= 8 chars):"), resEdit);
    form->addRow(QStringLiteral("Conversation Template:"), tplCombo);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;
    const QJsonObject res = bridge->call(QStringLiteral("dialog_new"), {
        {QStringLiteral("name"), resEdit->text().trimmed()},
        {QStringLiteral("template"), tplCombo->currentText()},
    }, outError);
    if (outError && !outError->isEmpty()) return false;
    if (outDlg) *outDlg = res.value(QStringLiteral("file")).toString();
    return true;
}

bool runNewScriptWizard(CliBridge* bridge, QWidget* parent, QString* outScript, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New Script Wizard (BAF / Python GUIScript)"));
    dlg.resize(420, 220);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();
    auto* resEdit = new QLineEdit(QStringLiteral("custom01"), &dlg);
    auto* kindCombo = new QComboBox(&dlg);
    kindCombo->addItems({QStringLiteral("baf"), QStringLiteral("gui")});
    auto* tplCombo = new QComboBox(&dlg);
    tplCombo->addItems({QStringLiteral("area"), QStringLiteral("npc"), QStringLiteral("cutscene"), QStringLiteral("global-trigger")});
    form->addRow(QStringLiteral("Script Name:"), resEdit);
    form->addRow(QStringLiteral("Script Language:"), kindCombo);
    form->addRow(QStringLiteral("BAF Template:"), tplCombo);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;
    const QJsonObject res = bridge->call(QStringLiteral("script_new"), {
        {QStringLiteral("name"), resEdit->text().trimmed()},
        {QStringLiteral("type"), kindCombo->currentText()},
        {QStringLiteral("template"), tplCombo->currentText()},
    }, outError);
    if (outError && !outError->isEmpty()) return false;
    if (outScript) *outScript = res.value(QStringLiteral("label")).toString();
    return true;
}

bool runNewBlueprintWizard(CliBridge* bridge, QWidget* parent, QString* outKind, QString* outFile, QString* outError)
{
    QDialog dlg(parent);
    dlg.setWindowTitle(QStringLiteral("New Item / Store / Spell Blueprint Wizard"));
    dlg.resize(440, 250);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();
    auto* typeCombo = new QComboBox(&dlg);
    typeCombo->addItems({QStringLiteral("itm"), QStringLiteral("sto"), QStringLiteral("spl")});
    auto* resEdit = new QLineEdit(QStringLiteral("relic01"), &dlg);
    auto* nameEdit = new QLineEdit(QStringLiteral("Silver Charm"), &dlg);
    auto* paramSpin = new QSpinBox(&dlg);
    paramSpin->setRange(1, 99999);
    paramSpin->setValue(50);

    form->addRow(QStringLiteral("Blueprint Type (ITM/STO/SPL):"), typeCombo);
    form->addRow(QStringLiteral("ResRef (<= 8 chars):"), resEdit);
    form->addRow(QStringLiteral("Display Name:"), nameEdit);
    form->addRow(QStringLiteral("Price / Sell Markup % / Level:"), paramSpin);
    lay->addLayout(form);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    lay->addWidget(btns);
    QObject::connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    QObject::connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() != QDialog::Accepted) return false;
    const QString k = typeCombo->currentText();
    const QString stem = resEdit->text().trimmed().toLower();
    if (k == QStringLiteral("itm")) {
        const QJsonObject r = bridge->call(QStringLiteral("itm_new"), {{QStringLiteral("name"), stem}, {QStringLiteral("item_name"), nameEdit->text().trimmed()}}, outError);
        if (outFile) *outFile = r.value(QStringLiteral("file")).toString();
    } else if (k == QStringLiteral("sto")) {
        const QJsonObject r = bridge->call(QStringLiteral("sto_new"), {{QStringLiteral("name"), stem}, {QStringLiteral("store_name"), nameEdit->text().trimmed()}}, outError);
        if (outFile) *outFile = r.value(QStringLiteral("file")).toString();
    } else {
        const QJsonObject r = bridge->call(QStringLiteral("spl_new"), {{QStringLiteral("name"), stem}, {QStringLiteral("spell_name"), nameEdit->text().trimmed()}, {QStringLiteral("level"), qBound(1, paramSpin->value(), 9)}}, outError);
        if (outFile) *outFile = r.value(QStringLiteral("file")).toString();
    }
    if (outKind) *outKind = k;
    return !outError || outError->isEmpty();
}

}  // namespace Wizards

ModuleValidatorDialog::ModuleValidatorDialog(CliBridge* bridge, QWidget* parent)
    : QDialog(parent)
    , m_bridge(bridge)
{
    setWindowTitle(QStringLiteral("Module Consistency Validator"));
    resize(760, 480);
    auto* lay = new QVBoxLayout(this);

    auto* top = new QHBoxLayout();
    auto* reBtn = new QPushButton(QStringLiteral("Re-run Validation"), this);
    auto* closeBtn = new QPushButton(QStringLiteral("Close"), this);
    top->addWidget(new QLabel(QStringLiteral("Cross-Reference Integrity Report (ARE, CRE, ITM, SPL, STO, DLG, chitin.key):"), this));
    top->addStretch();
    top->addWidget(reBtn);
    lay->addLayout(top);

    m_table = new QTableWidget(0, 3, this);
    m_table->setHorizontalHeaderLabels({QStringLiteral("Severity"), QStringLiteral("Resource"), QStringLiteral("Details")});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(m_table, 1);

    auto* bot = new QHBoxLayout();
    bot->addStretch();
    bot->addWidget(closeBtn);
    lay->addLayout(bot);

    connect(reBtn, &QPushButton::clicked, this, &ModuleValidatorDialog::runValidation);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    runValidation();
}

void ModuleValidatorDialog::runValidation()
{
    QString err;
    const QJsonObject rep = m_bridge->call(QStringLiteral("module_validate"), {}, &err);
    m_table->setRowCount(0);
    if (!err.isEmpty()) {
        m_table->setRowCount(1);
        m_table->setItem(0, 0, new QTableWidgetItem(QStringLiteral("ERROR")));
        m_table->setItem(0, 1, new QTableWidgetItem(QStringLiteral("Validator")));
        m_table->setItem(0, 2, new QTableWidgetItem(err));
        return;
    }

    const QJsonArray issues = rep.value(QStringLiteral("issues")).toArray();
    if (issues.isEmpty()) {
        m_table->setRowCount(1);
        m_table->setItem(0, 0, new QTableWidgetItem(QStringLiteral("PASS")));
        m_table->setItem(0, 1, new QTableWidgetItem(QStringLiteral("All Module Files")));
        m_table->setItem(0, 2, new QTableWidgetItem(QStringLiteral("0 errors, 0 warnings.")));
        return;
    }
    m_table->setRowCount(issues.size());
    for (int i = 0; i < issues.size(); ++i) {
        const QJsonObject o = issues[i].toObject();
        m_table->setItem(i, 0, new QTableWidgetItem(o.value(QStringLiteral("severity")).toString()));
        m_table->setItem(i, 1, new QTableWidgetItem(o.value(QStringLiteral("resource")).toString()));
        m_table->setItem(i, 2, new QTableWidgetItem(o.value(QStringLiteral("message")).toString()));
    }
}

GlobalSearchDialog::GlobalSearchDialog(CliBridge* bridge, QWidget* parent)
    : QDialog(parent)
    , m_bridge(bridge)
{
    setWindowTitle(QStringLiteral("Global Module Search && Jump"));
    resize(780, 480);
    auto* lay = new QVBoxLayout(this);

    auto* top = new QHBoxLayout();
    m_queryEdit = new QLineEdit(this);
    m_queryEdit->setPlaceholderText(QStringLiteral("Search across scripts, dialogs, areas, creatures, items, spells, stores, dialog.tlk..."));
    auto* goBtn = new QPushButton(QStringLiteral("Search"), this);
    top->addWidget(m_queryEdit, 1);
    top->addWidget(goBtn);
    lay->addLayout(top);

    m_table = new QTableWidget(0, 4, this);
    m_table->setHorizontalHeaderLabels({QStringLiteral("Category"), QStringLiteral("File"), QStringLiteral("Location"), QStringLiteral("Snippet")});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(m_table, 1);

    auto* bot = new QHBoxLayout();
    auto* jumpBtn = new QPushButton(QStringLiteral("Jump to Selected"), this);
    auto* closeBtn = new QPushButton(QStringLiteral("Close"), this);
    bot->addWidget(jumpBtn);
    bot->addStretch();
    bot->addWidget(closeBtn);
    lay->addLayout(bot);

    connect(goBtn, &QPushButton::clicked, this, &GlobalSearchDialog::runSearch);
    connect(m_queryEdit, &QLineEdit::returnPressed, this, &GlobalSearchDialog::runSearch);
    connect(jumpBtn, &QPushButton::clicked, this, [this]() { onActivateRow(m_table->currentRow()); });
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int r, int) { onActivateRow(r); });
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::reject);
}

void GlobalSearchDialog::runSearch()
{
    const QString q = m_queryEdit->text().trimmed();
    if (q.isEmpty()) return;
    const QJsonObject res = m_bridge->call(QStringLiteral("module_search"), {{QStringLiteral("query"), q}});
    const QJsonArray arr = res.value(QStringLiteral("matches")).toArray();
    m_table->setRowCount(arr.size());
    for (int i = 0; i < arr.size(); ++i) {
        const QJsonObject m = arr[i].toObject();
        auto* c0 = new QTableWidgetItem(m.value(QStringLiteral("category")).toString());
        c0->setData(Qt::UserRole, m.value(QStringLiteral("target")).toString());
        m_table->setItem(i, 0, c0);
        m_table->setItem(i, 1, new QTableWidgetItem(m.value(QStringLiteral("file")).toString()));
        m_table->setItem(i, 2, new QTableWidgetItem(m.value(QStringLiteral("location")).toString()));
        m_table->setItem(i, 3, new QTableWidgetItem(m.value(QStringLiteral("snippet")).toString()));
    }
}

void GlobalSearchDialog::onActivateRow(int row)
{
    if (row < 0 || row >= m_table->rowCount()) return;
    const QString cat = m_table->item(row, 0)->text();
    const QString target = m_table->item(row, 0)->data(Qt::UserRole).toString();
    emit jumpRequested(cat, target);
    accept();
}
