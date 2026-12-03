/**
 * @file BlueprintEditorWidget.cpp
 * @brief Qt6 Blueprints (.cre, .itm, .spl, .sto, .wmp), 2DA/IDS Spreadsheet, and dialog.tlk Studio.
 */

#include "BlueprintEditorWidget.h"

#include <QApplication>
#include <QBrush>
#include <QCheckBox>
#include <QClipboard>
#include <QComboBox>
#include <QDir>
#include <QFileInfo>
#include <QFormLayout>
#include <QFrame>
#include <QGridLayout>
#include <QGroupBox>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSpinBox>
#include <QSplitter>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTabWidget>
#include <QTableWidget>
#include <QVBoxLayout>

namespace {
QScrollArea* wrapInScrollArea(QWidget* body, QWidget* parent)
{
    auto* scroll = new QScrollArea(parent);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setMinimumWidth(240);
    scroll->setWidget(body);
    return scroll;
}
}

BlueprintEditorWidget::BlueprintEditorWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
{
    auto* rootLay = new QVBoxLayout(this);
    rootLay->setContentsMargins(6, 6, 6, 6);
    m_tabs = new QTabWidget(this);
    m_tabs->setUsesScrollButtons(true);
    rootLay->addWidget(m_tabs);

    // =========================================================================
    // Tab 0: Creatures (.CRE)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* lay = new QHBoxLayout(tab);
        auto* splitter = new QSplitter(Qt::Horizontal, tab);

        auto* leftW = new QWidget(splitter);
        leftW->setMinimumWidth(145);
        auto* leftLay = new QVBoxLayout(leftW);
        m_creList = new QListWidget(leftW);
        m_creList->setContextMenuPolicy(Qt::CustomContextMenu);
        auto* creBtnGrid = new QGridLayout();
        auto* newCreBtn = new QPushButton(QStringLiteral("New CRE"), leftW);
        auto* dupCreBtn = new QPushButton(QStringLiteral("Duplicate CRE"), leftW);
        auto* delCreBtn = new QPushButton(QStringLiteral("Delete CRE"), leftW);
        auto* wizCreBtn = new QPushButton(QStringLiteral("Wizard..."), leftW);
        auto* placeCreBtn = new QPushButton(QStringLiteral("Place in Active Area"), leftW);
        creBtnGrid->addWidget(newCreBtn, 0, 0);
        creBtnGrid->addWidget(dupCreBtn, 0, 1);
        creBtnGrid->addWidget(delCreBtn, 1, 0);
        creBtnGrid->addWidget(wizCreBtn, 1, 1);
        creBtnGrid->addWidget(placeCreBtn, 2, 0, 1, 2);
        leftLay->addWidget(new QLabel(QStringLiteral("Creature Blueprints (.cre):"), leftW));
        leftLay->addWidget(m_creList, 1);
        leftLay->addLayout(creBtnGrid);

        auto* rightBox = new QGroupBox(QStringLiteral("Creature Blueprint Inspector"), splitter);
        auto* rightLay = new QHBoxLayout(rightBox);

        auto* portCol = new QVBoxLayout();
        m_crePortrait = new QLabel(QStringLiteral("No Portrait"), rightBox);
        m_crePortrait->setFixedSize(132, 168);
        m_crePortrait->setAlignment(Qt::AlignCenter);
        m_crePortrait->setStyleSheet(QStringLiteral("background:#181818; border:1px solid #3c3c3c; border-radius:4px;"));
        m_creEquipLabel = new QLabel(QStringLiteral("Items: (none)"), rightBox);
        m_creEquipLabel->setWordWrap(true);
        m_creEquipLabel->setMaximumWidth(145);
        m_creEquipLabel->setStyleSheet(QStringLiteral("color:#a0a0a0; font-size:11px;"));
        portCol->addWidget(m_crePortrait);
        portCol->addWidget(m_creEquipLabel);
        portCol->addStretch(1);

        auto* formCol = new QVBoxLayout();
        auto* form = new QGridLayout();

        m_creName = new QLineEdit(rightBox);
        m_creSName = new QLineEdit(rightBox);
        m_creSName->setMaxLength(18);
        m_creDlg = new QLineEdit(rightBox);
        m_creDlg->setMaxLength(8);
        m_crePort = new QLineEdit(rightBox);
        m_crePort->setMaxLength(8);
        m_creScrOvr = new QLineEdit(rightBox);
        m_creScrOvr->setMaxLength(8);
        m_creScrCls = new QLineEdit(rightBox);
        m_creScrCls->setMaxLength(8);
        m_creScrGen = new QLineEdit(rightBox);
        m_creScrGen->setMaxLength(8);
        m_creAnimId = new QLineEdit(rightBox);

        m_creEa = new QSpinBox(rightBox);
        m_creEa->setRange(0, 255);
        m_creHp = new QSpinBox(rightBox);
        m_creHp->setRange(1, 9999);
        m_creAc = new QSpinBox(rightBox);
        m_creAc->setRange(-20, 20);
        m_creThac0 = new QSpinBox(rightBox);
        m_creThac0->setRange(-10, 25);
        m_creLevel = new QSpinBox(rightBox);
        m_creLevel->setRange(1, 50);
        m_creGold = new QSpinBox(rightBox);
        m_creGold->setRange(0, 999999);
        m_creXp = new QSpinBox(rightBox);
        m_creXp->setRange(0, 999999);

        m_creStr = new QSpinBox(rightBox);
        m_creStr->setRange(1, 25);
        m_creDex = new QSpinBox(rightBox);
        m_creDex->setRange(1, 25);
        m_creCon = new QSpinBox(rightBox);
        m_creCon->setRange(1, 25);
        m_creInt = new QSpinBox(rightBox);
        m_creInt->setRange(1, 25);
        m_creWis = new QSpinBox(rightBox);
        m_creWis->setRange(1, 25);
        m_creCha = new QSpinBox(rightBox);
        m_creCha->setRange(1, 25);

        int r = 0;
        form->addWidget(new QLabel(QStringLiteral("Display Name:"), rightBox), r, 0);
        form->addWidget(m_creName, r, 1, 1, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Script Name / Tag:"), rightBox), r, 0);
        form->addWidget(m_creSName, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Dialog (.DLG):"), rightBox), r, 2);
        form->addWidget(m_creDlg, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Override Script:"), rightBox), r, 0);
        form->addWidget(m_creScrOvr, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Class Script:"), rightBox), r, 2);
        form->addWidget(m_creScrCls, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("General Script:"), rightBox), r, 0);
        form->addWidget(m_creScrGen, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Portrait ResRef:"), rightBox), r, 2);
        form->addWidget(m_crePort, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Animation ID:"), rightBox), r, 0);
        form->addWidget(m_creAnimId, r, 1);
        form->addWidget(new QLabel(QStringLiteral("EA Allegiance:"), rightBox), r, 2);
        form->addWidget(m_creEa, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Hit Points:"), rightBox), r, 0);
        form->addWidget(m_creHp, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Armor Class:"), rightBox), r, 2);
        form->addWidget(m_creAc, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("THAC0:"), rightBox), r, 0);
        form->addWidget(m_creThac0, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Level:"), rightBox), r, 2);
        form->addWidget(m_creLevel, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Gold Dropped:"), rightBox), r, 0);
        form->addWidget(m_creGold, r, 1);
        form->addWidget(new QLabel(QStringLiteral("XP Value:"), rightBox), r, 2);
        form->addWidget(m_creXp, r, 3);
        ++r;

        auto* statBox = new QGroupBox(QStringLiteral("Ability Scores"), rightBox);
        auto* statLay = new QGridLayout(statBox);
        const QList<QPair<QString, QSpinBox*>> abils = {
            qMakePair(QStringLiteral("STR"), m_creStr),
            qMakePair(QStringLiteral("DEX"), m_creDex),
            qMakePair(QStringLiteral("CON"), m_creCon),
            qMakePair(QStringLiteral("INT"), m_creInt),
            qMakePair(QStringLiteral("WIS"), m_creWis),
            qMakePair(QStringLiteral("CHA"), m_creCha),
        };
        for (int i = 0; i < abils.size(); ++i) {
            const int sr = i / 3;
            const int sc = (i % 3) * 2;
            statLay->addWidget(new QLabel(abils[i].first + QStringLiteral(":"), statBox), sr, sc);
            statLay->addWidget(abils[i].second, sr, sc + 1);
        }

        auto* spLay = new QHBoxLayout();
        spLay->addWidget(new QLabel(QStringLiteral("Known Spells (.SPL):"), rightBox));
        m_creSpellsEdit = new QLineEdit(rightBox);
        m_creSpellsEdit->setPlaceholderText(QStringLiteral("Comma-separated Spell ResRefs (e.g. DETECT, BARDSONG)"));
        spLay->addWidget(m_creSpellsEdit, 1);

        auto* saveCreBtn = new QPushButton(QStringLiteral("Save Creature Blueprint && TLK"), rightBox);
        formCol->addLayout(form);
        formCol->addWidget(statBox);
        formCol->addLayout(spLay);
        formCol->addStretch(1);
        formCol->addWidget(saveCreBtn);

        rightLay->addLayout(portCol);
        rightLay->addLayout(formCol, 1);

        splitter->addWidget(leftW);
        splitter->addWidget(wrapInScrollArea(rightBox, splitter));
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 3);
        lay->addWidget(splitter);
        m_tabs->addTab(tab, QStringLiteral("Creatures (.CRE)"));

        connect(m_creList, &QListWidget::currentRowChanged, this, &BlueprintEditorWidget::onCreSelected);
        connect(m_creList, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            if (auto* item = m_creList->itemAt(pos)) {
                m_creList->setCurrentItem(item);
            }
            QMenu menu(this);
            menu.addAction(QStringLiteral("New CRE..."), this, &BlueprintEditorWidget::onNewCre);
            if (m_creList->currentRow() >= 0) {
                menu.addAction(QStringLiteral("Duplicate CRE..."), this, &BlueprintEditorWidget::onDupCre);
                menu.addAction(QStringLiteral("Place in Active Area"), this, &BlueprintEditorWidget::onPlaceCreInArea);
                menu.addAction(QStringLiteral("Delete CRE"), this, &BlueprintEditorWidget::onDelCre);
                menu.addSeparator();
                menu.addAction(QStringLiteral("Save Creature"), this, &BlueprintEditorWidget::onSaveCre);
            }
            menu.exec(m_creList->viewport()->mapToGlobal(pos));
        });
        for (auto* le : {m_creName, m_creSName, m_creDlg, m_crePort, m_creScrOvr, m_creScrCls, m_creScrGen, m_creAnimId, m_creSpellsEdit}) {
            connect(le, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_creDirty = true; });
        }
        for (auto* sp : {m_creEa, m_creHp, m_creAc, m_creThac0, m_creLevel, m_creGold, m_creXp, m_creStr, m_creDex, m_creCon, m_creInt, m_creWis, m_creCha}) {
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { if (!m_loading) m_creDirty = true; });
        }
        connect(saveCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveCre);
        connect(newCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onNewCre);
        connect(dupCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDupCre);
        connect(delCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDelCre);
        connect(wizCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::blueprintWizardRequested);
        connect(placeCreBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onPlaceCreInArea);
    }

    // =========================================================================
    // Tab 1: Items (.ITM)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* lay = new QHBoxLayout(tab);
        auto* splitter = new QSplitter(Qt::Horizontal, tab);

        auto* leftW = new QWidget(splitter);
        leftW->setMinimumWidth(145);
        auto* leftLay = new QVBoxLayout(leftW);
        m_itmList = new QListWidget(leftW);
        m_itmList->setContextMenuPolicy(Qt::CustomContextMenu);
        auto* itmBtns = new QHBoxLayout();
        auto* newItmBtn = new QPushButton(QStringLiteral("New ITM"), leftW);
        auto* dupItmBtn = new QPushButton(QStringLiteral("Duplicate"), leftW);
        auto* delItmBtn = new QPushButton(QStringLiteral("Delete"), leftW);
        itmBtns->addWidget(newItmBtn);
        itmBtns->addWidget(dupItmBtn);
        itmBtns->addWidget(delItmBtn);
        leftLay->addWidget(new QLabel(QStringLiteral("Item Blueprints (.itm):"), leftW));
        leftLay->addWidget(m_itmList, 1);
        leftLay->addLayout(itmBtns);

        auto* rightBox = new QGroupBox(QStringLiteral("Item Properties"), splitter);
        auto* rightLay = new QHBoxLayout(rightBox);
        auto* iconCol = new QVBoxLayout();
        m_itmIconPrev = new QLabel(QStringLiteral("Icon"), rightBox);
        m_itmIconPrev->setFixedSize(72, 72);
        m_itmIconPrev->setAlignment(Qt::AlignCenter);
        m_itmIconPrev->setStyleSheet(QStringLiteral("background:#181818; border:1px solid #3c3c3c; border-radius:4px;"));
        iconCol->addWidget(m_itmIconPrev);
        iconCol->addStretch(1);

        auto* formCol = new QVBoxLayout();
        auto* form = new QGridLayout();
        m_itmName = new QLineEdit(rightBox);
        m_itmUnidName = new QLineEdit(rightBox);
        m_itmDesc = new QPlainTextEdit(rightBox);
        m_itmDesc->setMaximumHeight(90);
        m_itmIcon = new QLineEdit(rightBox);
        m_itmIcon->setMaxLength(8);
        m_itmType = new QSpinBox(rightBox);
        m_itmType->setRange(0, 99);
        m_itmPrice = new QSpinBox(rightBox);
        m_itmPrice->setRange(0, 999999);
        m_itmWeight = new QSpinBox(rightBox);
        m_itmWeight->setRange(0, 500);
        m_itmMinStr = new QSpinBox(rightBox);
        m_itmMinStr->setRange(0, 25);
        m_itmLore = new QSpinBox(rightBox);
        m_itmLore->setRange(0, 200);
        m_itmEnch = new QSpinBox(rightBox);
        m_itmEnch->setRange(0, 10);
        m_itmStack = new QSpinBox(rightBox);
        m_itmStack->setRange(0, 999);

        int r = 0;
        form->addWidget(new QLabel(QStringLiteral("Identified Name:"), rightBox), r, 0);
        form->addWidget(m_itmName, r, 1, 1, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Unidentified Name:"), rightBox), r, 0);
        form->addWidget(m_itmUnidName, r, 1, 1, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Icon BAM/PNG:"), rightBox), r, 0);
        form->addWidget(m_itmIcon, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Item Type ID:"), rightBox), r, 2);
        form->addWidget(m_itmType, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Price (Gold):"), rightBox), r, 0);
        form->addWidget(m_itmPrice, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Weight (lbs):"), rightBox), r, 2);
        form->addWidget(m_itmWeight, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Min STR:"), rightBox), r, 0);
        form->addWidget(m_itmMinStr, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Lore to ID:"), rightBox), r, 2);
        form->addWidget(m_itmLore, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Enchantment (+):"), rightBox), r, 0);
        form->addWidget(m_itmEnch, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Max Stack:"), rightBox), r, 2);
        form->addWidget(m_itmStack, r, 3);

        m_itmEffectsTable = new QTableWidget(0, 7, rightBox);
        m_itmEffectsTable->setMinimumHeight(95);
        m_itmEffectsTable->setMaximumHeight(140);
        m_itmEffectsTable->setContextMenuPolicy(Qt::CustomContextMenu);
        m_itmEffectsTable->setHorizontalHeaderLabels({QStringLiteral("Opcode"), QStringLiteral("Target"), QStringLiteral("Param1"), QStringLiteral("Param2"), QStringLiteral("Timing"), QStringLiteral("Duration"), QStringLiteral("ResRef")});
        m_itmEffectsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        auto* itmFxBtns = new QHBoxLayout();
        auto* addItmFx = new QPushButton(QStringLiteral("+ Add Effect"), rightBox);
        auto* remItmFx = new QPushButton(QStringLiteral("- Remove Effect"), rightBox);
        itmFxBtns->addWidget(addItmFx);
        itmFxBtns->addWidget(remItmFx);
        itmFxBtns->addStretch();

        auto* saveItmBtn = new QPushButton(QStringLiteral("Save Item Blueprint && TLK"), rightBox);
        formCol->addLayout(form);
        formCol->addWidget(new QLabel(QStringLiteral("Identified Description:"), rightBox));
        formCol->addWidget(m_itmDesc);
        formCol->addWidget(new QLabel(QStringLiteral("Equipping Effects (EFF Opcodes):"), rightBox));
        formCol->addWidget(m_itmEffectsTable);
        formCol->addLayout(itmFxBtns);
        formCol->addWidget(saveItmBtn);

        connect(addItmFx, &QPushButton::clicked, this, [this]() {
            const int row = m_itmEffectsTable->rowCount();
            m_itmEffectsTable->insertRow(row);
            const QStringList defs = {QStringLiteral("0"), QStringLiteral("1"), QStringLiteral("1"), QStringLiteral("0"), QStringLiteral("2"), QStringLiteral("0"), QString()};
            for (int c = 0; c < 7; ++c) m_itmEffectsTable->setItem(row, c, new QTableWidgetItem(defs[c]));
            m_itmDirty = true;
        });
        connect(remItmFx, &QPushButton::clicked, this, [this]() {
            const int row = m_itmEffectsTable->currentRow();
            if (row >= 0) {
                m_itmEffectsTable->removeRow(row);
                m_itmDirty = true;
            }
        });
        connect(m_itmEffectsTable, &QTableWidget::customContextMenuRequested, this, [this, addItmFx, remItmFx](const QPoint& pos) {
            QMenu menu(this);
            menu.addAction(QStringLiteral("+ Add Effect Row"), addItmFx, &QPushButton::click);
            if (m_itmEffectsTable->itemAt(pos)) {
                m_itmEffectsTable->setCurrentItem(m_itmEffectsTable->itemAt(pos));
                menu.addAction(QStringLiteral("- Remove Effect Row"), remItmFx, &QPushButton::click);
            }
            menu.addSeparator();
            menu.addAction(QStringLiteral("Save Item Blueprint"), this, &BlueprintEditorWidget::onSaveItm);
            menu.exec(m_itmEffectsTable->viewport()->mapToGlobal(pos));
        });

        rightLay->addLayout(iconCol);
        rightLay->addLayout(formCol, 1);

        splitter->addWidget(leftW);
        splitter->addWidget(wrapInScrollArea(rightBox, splitter));
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 3);
        lay->addWidget(splitter);
        m_tabs->addTab(tab, QStringLiteral("Items (.ITM)"));

        connect(m_itmList, &QListWidget::currentRowChanged, this, &BlueprintEditorWidget::onItmSelected);
        connect(m_itmList, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            if (auto* item = m_itmList->itemAt(pos)) m_itmList->setCurrentItem(item);
            QMenu menu(this);
            menu.addAction(QStringLiteral("New ITM..."), this, &BlueprintEditorWidget::onNewItm);
            if (m_itmList->currentRow() >= 0) {
                menu.addAction(QStringLiteral("Duplicate ITM..."), this, &BlueprintEditorWidget::onDupItm);
                menu.addAction(QStringLiteral("Delete ITM"), this, &BlueprintEditorWidget::onDelItm);
                menu.addSeparator();
                menu.addAction(QStringLiteral("Save Item Blueprint"), this, &BlueprintEditorWidget::onSaveItm);
            }
            menu.exec(m_itmList->viewport()->mapToGlobal(pos));
        });
        for (auto* le : {m_itmName, m_itmUnidName, m_itmIcon}) {
            connect(le, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_itmDirty = true; });
        }
        connect(m_itmDesc, &QPlainTextEdit::textChanged, this, [this]() { if (!m_loading) m_itmDirty = true; });
        for (auto* sp : {m_itmType, m_itmPrice, m_itmWeight, m_itmMinStr, m_itmLore, m_itmEnch, m_itmStack}) {
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { if (!m_loading) m_itmDirty = true; });
        }
        connect(m_itmEffectsTable, &QTableWidget::cellChanged, this, [this]() { if (!m_loading) m_itmDirty = true; });
        connect(saveItmBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveItm);
        connect(newItmBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onNewItm);
        connect(dupItmBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDupItm);
        connect(delItmBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDelItm);
    }

    // =========================================================================
    // Tab 2: Spells (.SPL)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* lay = new QHBoxLayout(tab);
        auto* splitter = new QSplitter(Qt::Horizontal, tab);

        auto* leftW = new QWidget(splitter);
        leftW->setMinimumWidth(145);
        auto* leftLay = new QVBoxLayout(leftW);
        m_splList = new QListWidget(leftW);
        m_splList->setContextMenuPolicy(Qt::CustomContextMenu);
        auto* splBtns = new QHBoxLayout();
        auto* newSplBtn = new QPushButton(QStringLiteral("New SPL"), leftW);
        auto* delSplBtn = new QPushButton(QStringLiteral("Delete SPL"), leftW);
        splBtns->addWidget(newSplBtn);
        splBtns->addWidget(delSplBtn);
        leftLay->addWidget(new QLabel(QStringLiteral("Spell Blueprints (.spl):"), leftW));
        leftLay->addWidget(m_splList, 1);
        leftLay->addLayout(splBtns);

        auto* rightBox = new QGroupBox(QStringLiteral("Spell && Effect Blueprint Properties"), splitter);
        auto* rightLay = new QHBoxLayout(rightBox);
        auto* iconCol = new QVBoxLayout();
        m_splIconPrev = new QLabel(QStringLiteral("Icon"), rightBox);
        m_splIconPrev->setFixedSize(72, 72);
        m_splIconPrev->setAlignment(Qt::AlignCenter);
        m_splIconPrev->setStyleSheet(QStringLiteral("background:#181818; border:1px solid #3c3c3c; border-radius:4px;"));
        iconCol->addWidget(m_splIconPrev);
        iconCol->addStretch(1);

        auto* formCol = new QVBoxLayout();
        auto* form = new QGridLayout();
        m_splName = new QLineEdit(rightBox);
        m_splDesc = new QPlainTextEdit(rightBox);
        m_splDesc->setMaximumHeight(90);
        m_splType = new QComboBox(rightBox);
        m_splType->addItem(QStringLiteral("Wizard (Arcane)"), 1);
        m_splType->addItem(QStringLiteral("Priest (Divine)"), 2);
        m_splType->addItem(QStringLiteral("Innate / Ability"), 4);
        m_splLevel = new QSpinBox(rightBox);
        m_splLevel->setRange(1, 9);
        m_splIcon = new QLineEdit(rightBox);
        m_splIcon->setMaxLength(8);
        m_splTarget = new QSpinBox(rightBox);
        m_splTarget->setRange(0, 7);
        m_splRange = new QSpinBox(rightBox);
        m_splRange->setRange(0, 999);
        m_splCastTime = new QSpinBox(rightBox);
        m_splCastTime->setRange(0, 10);
        m_splOpcode = new QSpinBox(rightBox);
        m_splOpcode->setRange(0, 999);
        m_splParam1 = new QSpinBox(rightBox);
        m_splParam1->setRange(-9999, 9999);

        int r = 0;
        form->addWidget(new QLabel(QStringLiteral("Spell Name:"), rightBox), r, 0);
        form->addWidget(m_splName, r, 1, 1, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Spell Type:"), rightBox), r, 0);
        form->addWidget(m_splType, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Circle / Level:"), rightBox), r, 2);
        form->addWidget(m_splLevel, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Icon ResRef:"), rightBox), r, 0);
        form->addWidget(m_splIcon, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Target Mode (1-7):"), rightBox), r, 2);
        form->addWidget(m_splTarget, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Range (ft):"), rightBox), r, 0);
        form->addWidget(m_splRange, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Casting Time:"), rightBox), r, 2);
        form->addWidget(m_splCastTime, r, 3);
        ++r;
        form->addWidget(new QLabel(QStringLiteral("Primary Effect Opcode:"), rightBox), r, 0);
        form->addWidget(m_splOpcode, r, 1);
        form->addWidget(new QLabel(QStringLiteral("Effect Param 1:"), rightBox), r, 2);
        form->addWidget(m_splParam1, r, 3);

        m_splEffectsTable = new QTableWidget(0, 7, rightBox);
        m_splEffectsTable->setMinimumHeight(95);
        m_splEffectsTable->setMaximumHeight(140);
        m_splEffectsTable->setContextMenuPolicy(Qt::CustomContextMenu);
        m_splEffectsTable->setHorizontalHeaderLabels({QStringLiteral("Opcode"), QStringLiteral("Target"), QStringLiteral("Param1"), QStringLiteral("Param2"), QStringLiteral("Timing"), QStringLiteral("Duration"), QStringLiteral("ResRef")});
        m_splEffectsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
        auto* splFxBtns = new QHBoxLayout();
        auto* addSplFx = new QPushButton(QStringLiteral("+ Add Effect"), rightBox);
        auto* remSplFx = new QPushButton(QStringLiteral("- Remove Effect"), rightBox);
        splFxBtns->addWidget(addSplFx);
        splFxBtns->addWidget(remSplFx);
        splFxBtns->addStretch();

        auto* saveSplBtn = new QPushButton(QStringLiteral("Save Spell Blueprint (.SPL)"), rightBox);
        formCol->addLayout(form);
        formCol->addWidget(new QLabel(QStringLiteral("Spell Description:"), rightBox));
        formCol->addWidget(m_splDesc);
        formCol->addWidget(new QLabel(QStringLiteral("Ability Effect Opcodes (EFF):"), rightBox));
        formCol->addWidget(m_splEffectsTable);
        formCol->addLayout(splFxBtns);
        formCol->addWidget(saveSplBtn);

        connect(addSplFx, &QPushButton::clicked, this, [this]() {
            const int row = m_splEffectsTable->rowCount();
            m_splEffectsTable->insertRow(row);
            const QStringList defs = {QStringLiteral("17"), QStringLiteral("2"), QStringLiteral("10"), QStringLiteral("0"), QStringLiteral("1"), QStringLiteral("0"), QString()};
            for (int c = 0; c < 7; ++c) m_splEffectsTable->setItem(row, c, new QTableWidgetItem(defs[c]));
            m_splDirty = true;
        });
        connect(remSplFx, &QPushButton::clicked, this, [this]() {
            const int row = m_splEffectsTable->currentRow();
            if (row >= 0) {
                m_splEffectsTable->removeRow(row);
                m_splDirty = true;
            }
        });
        connect(m_splEffectsTable, &QTableWidget::customContextMenuRequested, this, [this, addSplFx, remSplFx](const QPoint& pos) {
            QMenu menu(this);
            menu.addAction(QStringLiteral("+ Add Effect Row"), addSplFx, &QPushButton::click);
            if (m_splEffectsTable->itemAt(pos)) {
                m_splEffectsTable->setCurrentItem(m_splEffectsTable->itemAt(pos));
                menu.addAction(QStringLiteral("- Remove Effect Row"), remSplFx, &QPushButton::click);
            }
            menu.addSeparator();
            menu.addAction(QStringLiteral("Save Spell Blueprint"), this, &BlueprintEditorWidget::onSaveSpl);
            menu.exec(m_splEffectsTable->viewport()->mapToGlobal(pos));
        });

        rightLay->addLayout(iconCol);
        rightLay->addLayout(formCol, 1);
        splitter->addWidget(leftW);
        splitter->addWidget(wrapInScrollArea(rightBox, splitter));
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 3);
        lay->addWidget(splitter);
        m_tabs->addTab(tab, QStringLiteral("Spells (.SPL)"));

        connect(m_splList, &QListWidget::currentRowChanged, this, &BlueprintEditorWidget::onSplSelected);
        connect(m_splList, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            if (auto* item = m_splList->itemAt(pos)) m_splList->setCurrentItem(item);
            QMenu menu(this);
            menu.addAction(QStringLiteral("New SPL..."), this, &BlueprintEditorWidget::onNewSpl);
            if (m_splList->currentRow() >= 0) {
                menu.addAction(QStringLiteral("Delete SPL"), this, &BlueprintEditorWidget::onDelSpl);
                menu.addSeparator();
                menu.addAction(QStringLiteral("Save Spell Blueprint"), this, &BlueprintEditorWidget::onSaveSpl);
            }
            menu.exec(m_splList->viewport()->mapToGlobal(pos));
        });
        // Keep primary opcode/param1 spinboxes and row 0 of effects table synchronized
        connect(m_splOpcode, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int val) {
            if (m_loading) return;
            m_splDirty = true;
            if (m_splEffectsTable->rowCount() > 0) {
                m_loading = true;
                m_splEffectsTable->setItem(0, 0, new QTableWidgetItem(QString::number(val)));
                m_loading = false;
            }
        });
        connect(m_splParam1, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int val) {
            if (m_loading) return;
            m_splDirty = true;
            if (m_splEffectsTable->rowCount() > 0) {
                m_loading = true;
                m_splEffectsTable->setItem(0, 2, new QTableWidgetItem(QString::number(val)));
                m_loading = false;
            }
        });
        connect(m_splEffectsTable, &QTableWidget::cellChanged, this, [this](int r, int c) {
            if (m_loading) return;
            m_splDirty = true;
            if (r == 0 && (c == 0 || c == 2) && m_splEffectsTable->item(0, c)) {
                m_loading = true;
                if (c == 0) m_splOpcode->setValue(m_splEffectsTable->item(0, 0)->text().toInt());
                else m_splParam1->setValue(m_splEffectsTable->item(0, 2)->text().toInt());
                m_loading = false;
            }
        });
        for (auto* le : {m_splName, m_splIcon}) {
            connect(le, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_splDirty = true; });
        }
        connect(m_splDesc, &QPlainTextEdit::textChanged, this, [this]() { if (!m_loading) m_splDirty = true; });
        connect(m_splType, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() { if (!m_loading) m_splDirty = true; });
        for (auto* sp : {m_splLevel, m_splTarget, m_splRange, m_splCastTime}) {
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { if (!m_loading) m_splDirty = true; });
        }
        connect(saveSplBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveSpl);
        connect(newSplBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onNewSpl);
        connect(delSplBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDelSpl);
    }

    // =========================================================================
    // Tab 3: Stores (.STO)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* lay = new QHBoxLayout(tab);
        auto* splitter = new QSplitter(Qt::Horizontal, tab);

        auto* leftW = new QWidget(splitter);
        leftW->setMinimumWidth(145);
        auto* leftLay = new QVBoxLayout(leftW);
        m_stoList = new QListWidget(leftW);
        m_stoList->setContextMenuPolicy(Qt::CustomContextMenu);
        auto* stoBtns = new QHBoxLayout();
        auto* newStoBtn = new QPushButton(QStringLiteral("New STO"), leftW);
        auto* delStoBtn = new QPushButton(QStringLiteral("Delete STO"), leftW);
        stoBtns->addWidget(newStoBtn);
        stoBtns->addWidget(delStoBtn);
        leftLay->addWidget(new QLabel(QStringLiteral("Merchant Stores (.sto):"), leftW));
        leftLay->addWidget(m_stoList, 1);
        leftLay->addLayout(stoBtns);

        auto* rightBox = new QGroupBox(QStringLiteral("Store Inventory && Pricing"), splitter);
        auto* rightLay = new QVBoxLayout(rightBox);
        auto* form = new QGridLayout();
        m_stoName = new QLineEdit(rightBox);
        m_stoType = new QComboBox(rightBox);
        m_stoType->addItem(QStringLiteral("0 - Store / Merchant"), 0);
        m_stoType->addItem(QStringLiteral("1 - Tavern"), 1);
        m_stoType->addItem(QStringLiteral("2 - Inn"), 2);
        m_stoType->addItem(QStringLiteral("3 - Temple"), 3);
        m_stoSellMarkup = new QSpinBox(rightBox);
        m_stoSellMarkup->setRange(10, 500);
        m_stoBuyMarkup = new QSpinBox(rightBox);
        m_stoBuyMarkup->setRange(10, 500);
        m_stoLore = new QSpinBox(rightBox);
        m_stoLore->setRange(0, 200);
        m_stoIdPrice = new QSpinBox(rightBox);
        m_stoIdPrice->setRange(0, 5000);

        form->addWidget(new QLabel(QStringLiteral("Store Title:"), rightBox), 0, 0);
        form->addWidget(m_stoName, 0, 1);
        form->addWidget(new QLabel(QStringLiteral("Store Type:"), rightBox), 0, 2);
        form->addWidget(m_stoType, 0, 3);
        form->addWidget(new QLabel(QStringLiteral("Sell Markup %:"), rightBox), 1, 0);
        form->addWidget(m_stoSellMarkup, 1, 1);
        form->addWidget(new QLabel(QStringLiteral("Buy Markup %:"), rightBox), 1, 2);
        form->addWidget(m_stoBuyMarkup, 1, 3);
        form->addWidget(new QLabel(QStringLiteral("Merchant Lore:"), rightBox), 2, 0);
        form->addWidget(m_stoLore, 2, 1);
        form->addWidget(new QLabel(QStringLiteral("Identify Price:"), rightBox), 2, 2);
        form->addWidget(m_stoIdPrice, 2, 3);
        rightLay->addLayout(form);

        auto* stockHdr = new QHBoxLayout();
        stockHdr->addWidget(new QLabel(QStringLiteral("Items For Sale:"), rightBox), 1);
        auto* addStockBtn = new QPushButton(QStringLiteral("+ Add Stock Item"), rightBox);
        auto* remStockBtn = new QPushButton(QStringLiteral("- Remove Stock Item"), rightBox);
        stockHdr->addWidget(addStockBtn);
        stockHdr->addWidget(remStockBtn);
        rightLay->addLayout(stockHdr);

        m_stoStockTable = new QTableWidget(0, 3, rightBox);
        m_stoStockTable->setMinimumHeight(110);
        m_stoStockTable->setContextMenuPolicy(Qt::CustomContextMenu);
        m_stoStockTable->setHorizontalHeaderLabels({QStringLiteral("Item ResRef"), QStringLiteral("Stock Qty"), QStringLiteral("Infinite Stock")});
        m_stoStockTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
        rightLay->addWidget(m_stoStockTable, 1);

        auto* saveStoBtn = new QPushButton(QStringLiteral("Save Store (.STO)"), rightBox);
        rightLay->addWidget(saveStoBtn);

        splitter->addWidget(leftW);
        splitter->addWidget(wrapInScrollArea(rightBox, splitter));
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 3);
        lay->addWidget(splitter);
        m_tabs->addTab(tab, QStringLiteral("Stores (.STO)"));

        connect(m_stoList, &QListWidget::currentRowChanged, this, &BlueprintEditorWidget::onStoSelected);
        connect(m_stoList, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            if (auto* item = m_stoList->itemAt(pos)) m_stoList->setCurrentItem(item);
            QMenu menu(this);
            menu.addAction(QStringLiteral("New STO..."), this, &BlueprintEditorWidget::onNewSto);
            if (m_stoList->currentRow() >= 0) {
                menu.addAction(QStringLiteral("Delete STO"), this, &BlueprintEditorWidget::onDelSto);
                menu.addSeparator();
                menu.addAction(QStringLiteral("Save Store"), this, &BlueprintEditorWidget::onSaveSto);
            }
            menu.exec(m_stoList->viewport()->mapToGlobal(pos));
        });
        connect(m_stoStockTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            QMenu menu(this);
            menu.addAction(QStringLiteral("+ Add Stock Item"), this, &BlueprintEditorWidget::onAddStoreStockRow);
            if (m_stoStockTable->itemAt(pos)) {
                m_stoStockTable->setCurrentItem(m_stoStockTable->itemAt(pos));
                menu.addAction(QStringLiteral("- Remove Stock Item"), this, &BlueprintEditorWidget::onRemoveStoreStockRow);
            }
            menu.addSeparator();
            menu.addAction(QStringLiteral("Save Store"), this, &BlueprintEditorWidget::onSaveSto);
            menu.exec(m_stoStockTable->viewport()->mapToGlobal(pos));
        });
        connect(m_stoName, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_stoDirty = true; });
        connect(m_stoType, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() { if (!m_loading) m_stoDirty = true; });
        for (auto* sp : {m_stoSellMarkup, m_stoBuyMarkup, m_stoLore, m_stoIdPrice}) {
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { if (!m_loading) m_stoDirty = true; });
        }
        connect(m_stoStockTable, &QTableWidget::cellChanged, this, [this]() { if (!m_loading) m_stoDirty = true; });
        connect(addStockBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onAddStoreStockRow);
        connect(remStockBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onRemoveStoreStockRow);
        connect(saveStoBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveSto);
        connect(newStoBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onNewSto);
        connect(delStoBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onDelSto);
    }

    // =========================================================================
    // Tab 4: Worldmap (.WMP)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* lay = new QHBoxLayout(tab);
        auto* splitter = new QSplitter(Qt::Horizontal, tab);

        auto* leftW = new QWidget(splitter);
        leftW->setMinimumWidth(145);
        auto* leftLay = new QVBoxLayout(leftW);
        m_wmpList = new QListWidget(leftW);
        leftLay->addWidget(new QLabel(QStringLiteral("Worldmap Area Nodes (worldmap.wmp):"), leftW));
        leftLay->addWidget(m_wmpList, 1);

        auto* rightBox = new QGroupBox(QStringLiteral("Selected Worldmap Area Entry"), splitter);
        auto* form = new QFormLayout(rightBox);
        m_wmpResRef = new QLineEdit(rightBox);
        m_wmpResRef->setMaxLength(8);
        m_wmpLongName = new QLineEdit(rightBox);
        m_wmpCaption = new QLineEdit(rightBox);
        m_wmpX = new QSpinBox(rightBox);
        m_wmpX->setRange(0, 4096);
        m_wmpY = new QSpinBox(rightBox);
        m_wmpY->setRange(0, 4096);
        auto* saveWmpBtn = new QPushButton(QStringLiteral("Save Worldmap Node"), rightBox);

        form->addRow(QStringLiteral("Area ResRef:"), m_wmpResRef);
        form->addRow(QStringLiteral("Area Long Name:"), m_wmpLongName);
        form->addRow(QStringLiteral("Map Caption (TLK):"), m_wmpCaption);
        form->addRow(QStringLiteral("Worldmap Coord X:"), m_wmpX);
        form->addRow(QStringLiteral("Worldmap Coord Y:"), m_wmpY);
        form->addRow(saveWmpBtn);

        splitter->addWidget(leftW);
        splitter->addWidget(wrapInScrollArea(rightBox, splitter));
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 2);
        lay->addWidget(splitter);
        m_tabs->addTab(tab, QStringLiteral("Worldmap (.WMP)"));

        connect(m_wmpList, &QListWidget::currentRowChanged, this, &BlueprintEditorWidget::onWmpNodeSelected);
        for (auto* le : {m_wmpResRef, m_wmpLongName, m_wmpCaption}) {
            connect(le, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_wmpDirty = true; });
        }
        for (auto* sp : {m_wmpX, m_wmpY}) {
            connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() { if (!m_loading) m_wmpDirty = true; });
        }
        connect(saveWmpBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveWmpNode);
    }

    // =========================================================================
    // Tab 5: Rules Tables (.2DA/.IDS) & Strings (dialog.tlk)
    // =========================================================================
    {
        auto* tab = new QWidget(m_tabs);
        auto* split = new QSplitter(Qt::Vertical, tab);
        auto* lay = new QVBoxLayout(tab);
        lay->addWidget(split);

        auto* tblBox = new QGroupBox(QStringLiteral("2DA / IDS Rules Spreadsheet"), split);
        auto* tblLay = new QVBoxLayout(tblBox);
        auto* bar = new QHBoxLayout();
        bar->addWidget(new QLabel(QStringLiteral("Table:"), tblBox));
        m_tblCombo = new QComboBox(tblBox);
        m_tblCombo->setMinimumWidth(145);
        m_tblCombo->setMaximumWidth(260);
        m_tblCombo->setMaxVisibleItems(24);
        auto* addRowBtn = new QPushButton(QStringLiteral("+ Row"), tblBox);
        auto* remRowBtn = new QPushButton(QStringLiteral("- Row"), tblBox);
        auto* saveTblBtn = new QPushButton(QStringLiteral("Save Table"), tblBox);
        bar->addWidget(m_tblCombo);
        bar->addWidget(addRowBtn);
        bar->addWidget(remRowBtn);
        bar->addStretch(1);
        bar->addWidget(saveTblBtn);
        tblLay->addLayout(bar);

        m_tblGrid = new QTableWidget(tblBox);
        m_tblGrid->setContextMenuPolicy(Qt::CustomContextMenu);
        tblLay->addWidget(m_tblGrid, 1);

        auto* tlkBox = new QGroupBox(QStringLiteral("dialog.tlk String Table Editor"), split);
        auto* tlkLay = new QVBoxLayout(tlkBox);
        auto* searchRow = new QHBoxLayout();
        m_tlkSearch = new QLineEdit(tlkBox);
        m_tlkSearch->setPlaceholderText(QStringLiteral("Filter dialog.tlk entries by text..."));
        auto* tlkSearchBtn = new QPushButton(QStringLiteral("Search TLK"), tlkBox);
        searchRow->addWidget(m_tlkSearch, 1);
        searchRow->addWidget(tlkSearchBtn);
        tlkLay->addLayout(searchRow);

        m_tlkTable = new QTableWidget(0, 2, tlkBox);
        m_tlkTable->setHorizontalHeaderLabels({QStringLiteral("StrRef"), QStringLiteral("Text")});
        m_tlkTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
        m_tlkTable->setSelectionBehavior(QAbstractItemView::SelectRows);
        m_tlkTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        m_tlkTable->setContextMenuPolicy(Qt::CustomContextMenu);
        tlkLay->addWidget(m_tlkTable, 1);

        auto* editRow = new QHBoxLayout();
        m_tlkEdit = new QLineEdit(tlkBox);
        m_tlkEdit->setPlaceholderText(QStringLiteral("Select a TLK row above to edit..."));
        auto* tlkSaveBtn = new QPushButton(QStringLiteral("Update StrRef"), tlkBox);
        editRow->addWidget(m_tlkEdit, 1);
        editRow->addWidget(tlkSaveBtn);
        tlkLay->addLayout(editRow);

        auto* newRow = new QHBoxLayout();
        m_tlkNew = new QLineEdit(tlkBox);
        m_tlkNew->setPlaceholderText(QStringLiteral("New string text to append to dialog.tlk..."));
        auto* tlkAddBtn = new QPushButton(QStringLiteral("Append StrRef"), tlkBox);
        newRow->addWidget(m_tlkNew, 1);
        newRow->addWidget(tlkAddBtn);
        tlkLay->addLayout(newRow);

        split->addWidget(tblBox);
        split->addWidget(tlkBox);
        split->setStretchFactor(0, 1);
        split->setStretchFactor(1, 1);

        m_tabs->addTab(tab, QStringLiteral("Tables (.2DA/.IDS) && TLK"));

        connect(m_tblCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
            if (idx < 0) return;
            const QString nm = m_tblCombo->itemData(idx, Qt::UserRole).toString();
            if (!nm.isEmpty()) {
                if (m_tblDirty && !m_tblPath.isEmpty()) {
                    onSaveTable();
                }
                onTableSelected(nm);
            }
        });
        connect(m_tblGrid, &QTableWidget::cellChanged, this, [this]() { if (!m_loading) m_tblDirty = true; });
        connect(m_tblGrid, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            QMenu menu(this);
            menu.addAction(QStringLiteral("+ Add Table Row"), this, &BlueprintEditorWidget::onAddTableRow);
            if (m_tblGrid->itemAt(pos)) {
                m_tblGrid->setCurrentItem(m_tblGrid->itemAt(pos));
                menu.addAction(QStringLiteral("- Delete Selected Row"), this, &BlueprintEditorWidget::onRemoveTableRow);
            }
            menu.addSeparator();
            menu.addAction(QStringLiteral("Save Table && Rebuild Index"), this, &BlueprintEditorWidget::onSaveTable);
            menu.exec(m_tblGrid->viewport()->mapToGlobal(pos));
        });
        connect(m_tlkTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
            auto* item = m_tlkTable->itemAt(pos);
            if (!item) return;
            m_tlkTable->setCurrentCell(item->row(), 0);
            QMenu menu(this);
            menu.addAction(QStringLiteral("Copy String Text"), this, [this, item]() {
                if (auto* t = m_tlkTable->item(item->row(), 1)) {
                    if (auto* cb = QGuiApplication::clipboard()) cb->setText(t->text());
                }
            });
            menu.addAction(QStringLiteral("Edit Selected StrRef"), m_tlkEdit, QOverload<>::of(&QLineEdit::setFocus));
            menu.exec(m_tlkTable->viewport()->mapToGlobal(pos));
        });
        connect(m_tlkEdit, &QLineEdit::textEdited, this, [this]() { if (!m_loading) m_tlkDirty = true; });
        connect(addRowBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onAddTableRow);
        connect(remRowBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onRemoveTableRow);
        connect(saveTblBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveTable);
        connect(tlkSearchBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onRefreshTlk);
        connect(m_tlkSearch, &QLineEdit::returnPressed, this, &BlueprintEditorWidget::onRefreshTlk);
        connect(m_tlkTable, &QTableWidget::currentCellChanged, this, [this](int r, int, int, int) { onTlkRowSelected(r); });
        connect(tlkSaveBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onSaveTlkEntry);
        connect(tlkAddBtn, &QPushButton::clicked, this, &BlueprintEditorWidget::onAppendTlkEntry);
    }
}

void BlueprintEditorWidget::commitTableEditor(QTableWidget* table)
{
    if (!table) return;
    if (QWidget* fw = QApplication::focusWidget()) {
        if (table->isAncestorOf(fw)) {
            fw->clearFocus();
        }
    }
}

QJsonArray BlueprintEditorWidget::collectEffectsTable(QTableWidget* table) const
{
    QJsonArray fxArr;
    for (int r = 0; r < table->rowCount(); ++r) {
        auto num = [&](int c, int def = 0) {
            return table->item(r, c) ? table->item(r, c)->text().toInt() : def;
        };
        const QString rr = table->item(r, 6) ? table->item(r, 6)->text().trimmed().toUpper() : QString();
        fxArr.append(QJsonObject{
            {QStringLiteral("opcode"), num(0, 0)},
            {QStringLiteral("target"), num(1, 1)},
            {QStringLiteral("param1"), num(2, 0)},
            {QStringLiteral("param2"), num(3, 0)},
            {QStringLiteral("timing"), num(4, 2)},
            {QStringLiteral("duration"), num(5, 0)},
            {QStringLiteral("prob1"), 100},
            {QStringLiteral("resref"), rr},
        });
    }
    return fxArr;
}

bool BlueprintEditorWidget::hasUnsavedChanges() const
{
    return m_creDirty || m_itmDirty || m_splDirty || m_stoDirty || m_wmpDirty || m_tblDirty || m_tlkDirty;
}

bool BlueprintEditorWidget::saveIfDirty()
{
    if (!hasUnsavedChanges()) {
        return true;
    }
    const int savedTab = m_tabs->currentIndex();
    m_suppressRefresh = true;
    if (m_creDirty) onSaveCre();
    if (m_itmDirty) onSaveItm();
    if (m_splDirty) onSaveSpl();
    if (m_stoDirty) onSaveSto();
    if (m_wmpDirty) onSaveWmpNode();
    if (m_tblDirty) onSaveTable();
    if (m_tlkDirty && m_selectedStrRef >= 0) onSaveTlkEntry();
    m_suppressRefresh = false;

    if (!hasUnsavedChanges()) {
        refreshAll();
        m_tabs->setCurrentIndex(savedTab);
        return true;
    }
    return false;
}

void BlueprintEditorWidget::setActiveArea(const QString& areaFile)
{
    m_activeArea = areaFile.trimmed();
}

void BlueprintEditorWidget::loadOverridePreview(QLabel* label, const QString& resref, const QString& fallbackText)
{
    const QString stem = resref.trimmed();
    if (stem.isEmpty()) {
        label->setPixmap(QPixmap());
        label->setText(fallbackText);
        return;
    }
    const QDir ovDir(m_bridge->rootDir() + QStringLiteral("/game/override"));
    const QStringList candidates = {
        stem + QStringLiteral(".png"),
        stem.toLower() + QStringLiteral(".png"),
        stem.toUpper() + QStringLiteral(".png"),
        stem + QStringLiteral(".bmp"),
        stem.toLower() + QStringLiteral(".bmp"),
        stem.toUpper() + QStringLiteral(".bmp"),
    };
    for (const QString& c : candidates) {
        const QString p = ovDir.filePath(c);
        if (QFileInfo::exists(p)) {
            QPixmap px(p);
            if (!px.isNull()) {
                label->setText(QString());
                label->setPixmap(px.scaled(label->size() - QSize(6, 6), Qt::KeepAspectRatio, Qt::SmoothTransformation));
                return;
            }
        }
    }
    label->setPixmap(QPixmap());
    label->setText(fallbackText);
}

void BlueprintEditorWidget::refreshAll()
{
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("bp_list"), {}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }

    m_areas.clear();
    for (const auto& v : res[QStringLiteral("areas")].toArray()) {
        m_areas << v.toString();
    }
    if (m_activeArea.isEmpty() && !m_areas.isEmpty()) {
        m_activeArea = m_areas.first();
    }

    // Creatures
    m_cres = res[QStringLiteral("creatures")].toArray();
    m_creList->clear();
    for (const auto& v : m_cres) {
        const QJsonObject c = v.toObject();
        m_creList->addItem(QStringLiteral("%1 (%2)").arg(c[QStringLiteral("file")].toString(), c[QStringLiteral("long_name")].toString()));
    }
    if (m_creList->count() > 0) {
        m_creList->setCurrentRow(0);
    }

    // Items
    m_itms = res[QStringLiteral("items")].toArray();
    m_itmList->clear();
    for (const auto& v : m_itms) {
        const QJsonObject it = v.toObject();
        const QString nm = it[QStringLiteral("name")].toString();
        m_itmList->addItem(nm.isEmpty() ? it[QStringLiteral("file")].toString() : QStringLiteral("%1 (%2)").arg(it[QStringLiteral("file")].toString(), nm));
    }
    if (m_itmList->count() > 0) {
        m_itmList->setCurrentRow(0);
    }

    // Spells
    m_spls = res[QStringLiteral("spells")].toArray();
    m_splList->clear();
    for (const auto& v : m_spls) {
        const QJsonObject sp = v.toObject();
        m_splList->addItem(QStringLiteral("%1 (%2)").arg(sp[QStringLiteral("file")].toString(), sp[QStringLiteral("name")].toString()));
    }
    if (m_splList->count() > 0) {
        m_splList->setCurrentRow(0);
    }

    // Stores
    m_stos = res[QStringLiteral("stores")].toArray();
    m_stoList->clear();
    for (const auto& v : m_stos) {
        const QJsonObject st = v.toObject();
        m_stoList->addItem(QStringLiteral("%1 (%2)").arg(st[QStringLiteral("file")].toString(), st[QStringLiteral("name")].toString()));
    }
    if (m_stoList->count() > 0) {
        m_stoList->setCurrentRow(0);
    }

    // Worldmap
    const QJsonObject wmp = res[QStringLiteral("worldmap")].toObject();
    m_wmpAreas = wmp[QStringLiteral("areas")].toArray();
    m_wmpList->clear();
    for (const auto& v : m_wmpAreas) {
        const QJsonObject a = v.toObject();
        m_wmpList->addItem(QStringLiteral("%1 — %2").arg(a[QStringLiteral("resref")].toString(), a[QStringLiteral("long_name")].toString()));
    }
    if (m_wmpList->count() > 0) {
        m_wmpList->setCurrentRow(0);
    }

    // Tables (categorized .2DA Rules vs .IDS Symbol Tables)
    const QString prevTbl = m_tblCombo->currentData(Qt::UserRole).toString();
    m_tblCombo->blockSignals(true);
    auto* tblModel = new QStandardItemModel(m_tblCombo);
    QStringList t2da, tids;
    for (const auto& v : res[QStringLiteral("tables")].toArray()) {
        const QString tn = v.toString();
        if (tn.endsWith(QStringLiteral(".ids"), Qt::CaseInsensitive)) tids << tn;
        else t2da << tn;
    }
    int tidx = -1;
    int firstValidTbl = -1;
    auto addTblSection = [&](const QString& hdrText, const QStringList& names) {
        if (names.isEmpty()) return;
        auto* hdr = new QStandardItem(QStringLiteral("── %1 ──").arg(hdrText));
        hdr->setFlags(Qt::NoItemFlags);
        QFont bf = hdr->font();
        bf.setBold(true);
        hdr->setFont(bf);
        hdr->setForeground(QBrush(QColor(143, 182, 232)));
        hdr->setBackground(QBrush(QColor(34, 41, 52)));
        tblModel->appendRow(hdr);
        for (const QString& n : names) {
            auto* it = new QStandardItem(QStringLiteral("  %1").arg(n));
            it->setData(n, Qt::UserRole);
            tblModel->appendRow(it);
            const int r = tblModel->rowCount() - 1;
            if (firstValidTbl < 0) firstValidTbl = r;
            if (!prevTbl.isEmpty() && n.compare(prevTbl, Qt::CaseInsensitive) == 0) tidx = r;
        }
    };
    addTblSection(QStringLiteral("Rules Tables (.2DA)"), t2da);
    addTblSection(QStringLiteral("Symbol Tables (.IDS)"), tids);
    m_tblCombo->setModel(tblModel);
    if (tidx < 0) tidx = firstValidTbl;
    if (tidx >= 0) m_tblCombo->setCurrentIndex(tidx);
    m_tblCombo->blockSignals(false);
    if (tidx >= 0) {
        onTableSelected(m_tblCombo->itemData(tidx, Qt::UserRole).toString());
    }

    onRefreshTlk();
}

void BlueprintEditorWidget::selectResource(const QString& category, const QString& filename)
{
    const QString c = category.toLower();
    const QString target = filename.toLower();
    if (c.contains(QStringLiteral("cre"))) {
        m_tabs->setCurrentIndex(0);
        for (int i = 0; i < m_cres.size(); ++i) {
            const QString f = m_cres[i].toObject()[QStringLiteral("file")].toString().toLower();
            if (f == target || f == target + QStringLiteral(".cre")) {
                m_creList->setCurrentRow(i);
                return;
            }
        }
    } else if (c.contains(QStringLiteral("itm")) || c.contains(QStringLiteral("item"))) {
        m_tabs->setCurrentIndex(1);
        for (int i = 0; i < m_itms.size(); ++i) {
            const QString f = m_itms[i].toObject()[QStringLiteral("file")].toString().toLower();
            if (f == target || f == target + QStringLiteral(".itm")) {
                m_itmList->setCurrentRow(i);
                return;
            }
        }
    } else if (c.contains(QStringLiteral("spl")) || c.contains(QStringLiteral("spell"))) {
        m_tabs->setCurrentIndex(2);
        for (int i = 0; i < m_spls.size(); ++i) {
            const QString f = m_spls[i].toObject()[QStringLiteral("file")].toString().toLower();
            if (f == target || f == target + QStringLiteral(".spl")) {
                m_splList->setCurrentRow(i);
                return;
            }
        }
    } else if (c.contains(QStringLiteral("sto")) || c.contains(QStringLiteral("store"))) {
        m_tabs->setCurrentIndex(3);
        for (int i = 0; i < m_stos.size(); ++i) {
            const QString f = m_stos[i].toObject()[QStringLiteral("file")].toString().toLower();
            if (f == target || f == target + QStringLiteral(".sto")) {
                m_stoList->setCurrentRow(i);
                return;
            }
        }
    } else if (c.contains(QStringLiteral("wmp")) || c.contains(QStringLiteral("world"))) {
        m_tabs->setCurrentIndex(4);
    } else if (c.contains(QStringLiteral("tlk"))) {
        m_tabs->setCurrentIndex(5);
        m_tlkSearch->setText(filename);
        onRefreshTlk();
    } else {
        m_tabs->setCurrentIndex(5);
        int idx = m_tblCombo->findData(filename, Qt::UserRole, Qt::MatchFixedString);
        if (idx >= 0) {
            m_tblCombo->setCurrentIndex(idx);
        }
    }
}

// =========================================================================
// Creatures
// =========================================================================

void BlueprintEditorWidget::onCreSelected(int row)
{
    if (row < 0 || row >= m_cres.size()) {
        return;
    }
    m_loading = true;
    const QJsonObject c = m_cres[row].toObject();
    m_creName->setText(c[QStringLiteral("long_name")].toString());
    m_creSName->setText(c[QStringLiteral("script_name")].toString());
    m_creDlg->setText(c[QStringLiteral("dialog")].toString());
    m_creScrOvr->setText(c[QStringLiteral("script_override")].toString());
    m_creScrCls->setText(c[QStringLiteral("script_class")].toString());
    m_creScrGen->setText(c[QStringLiteral("script_general")].toString());
    const QString port = c[QStringLiteral("portrait_small")].toString();
    m_crePort->setText(port);
    m_creAnimId->setText(c[QStringLiteral("anim_id")].toString());
    m_creEa->setValue(c[QStringLiteral("ea")].toInt(128));
    m_creHp->setValue(c[QStringLiteral("hp")].toInt(10));
    m_creAc->setValue(c[QStringLiteral("ac")].toInt(10));
    m_creThac0->setValue(c[QStringLiteral("thac0")].toInt(20));
    m_creLevel->setValue(c[QStringLiteral("level")].toInt(1));
    m_creGold->setValue(c[QStringLiteral("gold")].toInt(0));
    m_creXp->setValue(c[QStringLiteral("xp_val")].toInt(0));
    m_creStr->setValue(c[QStringLiteral("str")].toInt(10));
    m_creDex->setValue(c[QStringLiteral("dex")].toInt(10));
    m_creCon->setValue(c[QStringLiteral("con")].toInt(10));
    m_creInt->setValue(c[QStringLiteral("int")].toInt(10));
    m_creWis->setValue(c[QStringLiteral("wis")].toInt(10));
    m_creCha->setValue(c[QStringLiteral("cha")].toInt(10));

    QStringList eqNames;
    for (const auto& iv : c[QStringLiteral("items")].toArray()) {
        eqNames << iv.toObject()[QStringLiteral("resref")].toString();
    }
    m_creEquipLabel->setText(QStringLiteral("Items: ") + (eqNames.isEmpty() ? QStringLiteral("(none)") : eqNames.join(QStringLiteral(", "))));
    QStringList spNames;
    for (const auto& sv : c[QStringLiteral("spells")].toArray()) {
        spNames << sv.toObject()[QStringLiteral("resref")].toString();
    }
    m_creSpellsEdit->setText(spNames.join(QStringLiteral(", ")));
    loadOverridePreview(m_crePortrait, port, QStringLiteral("No Portrait\n(%1)").arg(port));
    m_creDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onSaveCre()
{
    const int row = m_creList->currentRow();
    if (row < 0 || row >= m_cres.size()) {
        return;
    }
    const QString file = m_cres[row].toObject()[QStringLiteral("file")].toString();
    const QJsonObject stats{
        {QStringLiteral("str"), m_creStr->value()},
        {QStringLiteral("dex"), m_creDex->value()},
        {QStringLiteral("con"), m_creCon->value()},
        {QStringLiteral("int"), m_creInt->value()},
        {QStringLiteral("wis"), m_creWis->value()},
        {QStringLiteral("cha"), m_creCha->value()},
    };
    QJsonArray spArr;
    for (const QString& part : m_creSpellsEdit->text().split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        const QString s = part.trimmed().toUpper();
        if (!s.isEmpty()) spArr.append(QJsonObject{{QStringLiteral("resref"), s}, {QStringLiteral("level"), 1}, {QStringLiteral("type"), 1}});
    }

    QString err;
    m_bridge->call(
        QStringLiteral("cre_save"),
        {{QStringLiteral("file"), file},
         {QStringLiteral("long_name"), m_creName->text()},
         {QStringLiteral("script_name"), m_creSName->text()},
         {QStringLiteral("dlg"), m_creDlg->text()},
         {QStringLiteral("script"), m_creScrOvr->text()},
         {QStringLiteral("script_class"), m_creScrCls->text()},
         {QStringLiteral("script_general"), m_creScrGen->text()},
         {QStringLiteral("portrait"), m_crePort->text()},
         {QStringLiteral("anim_id"), m_creAnimId->text()},
         {QStringLiteral("ea"), m_creEa->value()},
         {QStringLiteral("hp"), m_creHp->value()},
         {QStringLiteral("ac"), m_creAc->value()},
         {QStringLiteral("thac0"), m_creThac0->value()},
         {QStringLiteral("level"), m_creLevel->value()},
         {QStringLiteral("gold"), m_creGold->value()},
         {QStringLiteral("xp_val"), m_creXp->value()},
         {QStringLiteral("stats"), stats},
         {QStringLiteral("spells"), spArr}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_creDirty = false;
    if (!m_suppressRefresh) {
        refreshAll();
        selectResource(QStringLiteral("cre"), file);
    }
    emit statusMessage(QStringLiteral("Saved creature blueprint %1").arg(file));
}

void BlueprintEditorWidget::onNewCre()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Creature"), QStringLiteral("ResRef (max 8 chars, e.g. guard02):"),
        QLineEdit::Normal, QStringLiteral("npc01"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    const QString longName = QInputDialog::getText(
        this, QStringLiteral("Creature Name"), QStringLiteral("Display Name:"),
        QLineEdit::Normal, QStringLiteral("Town Guard"), &ok);
    if (!ok) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("cre_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("long_name"), longName.trimmed()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    selectResource(QStringLiteral("cre"), name.trimmed());
}

void BlueprintEditorWidget::onDupCre()
{
    const int row = m_creList->currentRow();
    if (row < 0 || row >= m_cres.size()) {
        return;
    }
    const QString src = m_cres[row].toObject()[QStringLiteral("file")].toString();
    bool ok = false;
    const QString dst = QInputDialog::getText(
        this, QStringLiteral("Duplicate Creature"), QStringLiteral("Target ResRef (max 8 chars):"),
        QLineEdit::Normal, src.section(QLatin1Char('.'), 0, 0).left(6) + QStringLiteral("_2"), &ok);
    if (!ok || dst.trimmed().isEmpty()) {
        return;
    }
    QString err;
    m_bridge->call(QStringLiteral("cre_dup"), {{QStringLiteral("src"), src}, {QStringLiteral("dst"), dst.trimmed()}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    selectResource(QStringLiteral("cre"), dst.trimmed());
}

void BlueprintEditorWidget::onDelCre()
{
    const int row = m_creList->currentRow();
    if (row < 0 || row >= m_cres.size()) {
        return;
    }
    const QString file = m_cres[row].toObject()[QStringLiteral("file")].toString();
    if (QMessageBox::question(this, QStringLiteral("Delete Creature"),
                              QStringLiteral("Delete creature blueprint %1 from override/?").arg(file)) != QMessageBox::Yes) {
        return;
    }
    QString err;
    m_bridge->call(QStringLiteral("cre_del"), {{QStringLiteral("file"), file}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    emit statusMessage(QStringLiteral("Deleted %1").arg(file));
}

void BlueprintEditorWidget::onPlaceCreInArea()
{
    const int row = m_creList->currentRow();
    if (row < 0 || row >= m_cres.size()) {
        return;
    }
    QString targetArea = m_activeArea;
    if (targetArea.isEmpty() && !m_areas.isEmpty()) {
        targetArea = m_areas.first();
    }
    if (targetArea.isEmpty()) {
        emit statusMessage(QStringLiteral("No area found in current project to place creature into."), true);
        return;
    }
    const QJsonObject c = m_cres[row].toObject();
    const QString creResRef = c[QStringLiteral("file")].toString().section(QLatin1Char('.'), 0, 0).toUpper();
    bool ok = false;
    const QString actorName = QInputDialog::getText(
        this, QStringLiteral("Place Actor in %1").arg(targetArea),
        QStringLiteral("Actor label:"), QLineEdit::Normal, c[QStringLiteral("long_name")].toString(), &ok);
    if (!ok || actorName.trimmed().isEmpty()) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("area_add_actor"),
        {{QStringLiteral("area"), targetArea},
         {QStringLiteral("name"), actorName.trimmed()},
         {QStringLiteral("cre"), creResRef},
         {QStringLiteral("x"), 520},
         {QStringLiteral("y"), 460},
         {QStringLiteral("dlg"), m_creDlg->text()},
         {QStringLiteral("script"), m_creScrOvr->text()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    emit areaModified();
    emit statusMessage(QStringLiteral("Placed %1 into %2 at (520, 460)").arg(creResRef, targetArea));
}

// =========================================================================
// Items
// =========================================================================

void BlueprintEditorWidget::onItmSelected(int row)
{
    if (row < 0 || row >= m_itms.size()) {
        return;
    }
    m_loading = true;
    const QJsonObject it = m_itms[row].toObject();
    m_itmName->setText(it[QStringLiteral("name")].toString());
    m_itmUnidName->setText(it[QStringLiteral("unid_name")].toString());
    m_itmDesc->setPlainText(it[QStringLiteral("desc")].toString());
    const QString icon = it[QStringLiteral("icon")].toString();
    m_itmIcon->setText(icon);
    m_itmType->setValue(it[QStringLiteral("type")].toInt(0));
    m_itmPrice->setValue(it[QStringLiteral("price")].toInt(0));
    m_itmWeight->setValue(it[QStringLiteral("weight")].toInt(1));
    m_itmMinStr->setValue(it[QStringLiteral("min_str")].toInt(0));
    m_itmLore->setValue(it[QStringLiteral("lore")].toInt(0));
    m_itmEnch->setValue(it[QStringLiteral("enchantment")].toInt(0));
    m_itmStack->setValue(it[QStringLiteral("max_stack")].toInt(1));
    const QJsonArray fxs = it[QStringLiteral("effects")].toArray();
    m_itmEffectsTable->setRowCount(fxs.size());
    for (int i = 0; i < fxs.size(); ++i) {
        const QJsonObject f = fxs[i].toObject();
        m_itmEffectsTable->setItem(i, 0, new QTableWidgetItem(QString::number(f[QStringLiteral("opcode")].toInt())));
        m_itmEffectsTable->setItem(i, 1, new QTableWidgetItem(QString::number(f[QStringLiteral("target")].toInt(1))));
        m_itmEffectsTable->setItem(i, 2, new QTableWidgetItem(QString::number(f[QStringLiteral("param1")].toInt())));
        m_itmEffectsTable->setItem(i, 3, new QTableWidgetItem(QString::number(f[QStringLiteral("param2")].toInt())));
        m_itmEffectsTable->setItem(i, 4, new QTableWidgetItem(QString::number(f[QStringLiteral("timing")].toInt(2))));
        m_itmEffectsTable->setItem(i, 5, new QTableWidgetItem(QString::number(f[QStringLiteral("duration")].toInt())));
        m_itmEffectsTable->setItem(i, 6, new QTableWidgetItem(f[QStringLiteral("resref")].toString()));
    }
    loadOverridePreview(m_itmIconPrev, icon, icon.isEmpty() ? QStringLiteral("Icon") : icon);
    m_itmDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onSaveItm()
{
    const int row = m_itmList->currentRow();
    if (row < 0 || row >= m_itms.size()) {
        return;
    }
    commitTableEditor(m_itmEffectsTable);
    const QString file = m_itms[row].toObject()[QStringLiteral("file")].toString();
    const QJsonArray fxArr = collectEffectsTable(m_itmEffectsTable);
    QString err;
    m_bridge->call(
        QStringLiteral("itm_save"),
        {{QStringLiteral("file"), file},
         {QStringLiteral("name"), m_itmName->text()},
         {QStringLiteral("unid_name"), m_itmUnidName->text()},
         {QStringLiteral("desc"), m_itmDesc->toPlainText()},
         {QStringLiteral("icon"), m_itmIcon->text()},
         {QStringLiteral("type"), m_itmType->value()},
         {QStringLiteral("price"), m_itmPrice->value()},
         {QStringLiteral("weight"), m_itmWeight->value()},
         {QStringLiteral("min_str"), m_itmMinStr->value()},
         {QStringLiteral("lore"), m_itmLore->value()},
         {QStringLiteral("enchantment"), m_itmEnch->value()},
         {QStringLiteral("max_stack"), m_itmStack->value()},
         {QStringLiteral("effects"), fxArr}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_itmDirty = false;
    if (!m_suppressRefresh) {
        refreshAll();
        selectResource(QStringLiteral("itm"), file);
    }
    emit statusMessage(QStringLiteral("Saved item %1").arg(file));
}

void BlueprintEditorWidget::onNewItm()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Item"), QStringLiteral("Item ResRef (max 8 chars, e.g. sword01):"),
        QLineEdit::Normal, QStringLiteral("itm01"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    const QString disp = QInputDialog::getText(
        this, QStringLiteral("Item Name"), QStringLiteral("Identified Name:"),
        QLineEdit::Normal, QStringLiteral("Iron Relic"), &ok);
    if (!ok) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("itm_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("item_name"), disp.trimmed()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    selectResource(QStringLiteral("itm"), name.trimmed());
}

void BlueprintEditorWidget::onDupItm()
{
    const int row = m_itmList->currentRow();
    if (row < 0 || row >= m_itms.size()) {
        return;
    }
    const QJsonObject src = m_itms[row].toObject();
    bool ok = false;
    const QString dst = QInputDialog::getText(
        this, QStringLiteral("Duplicate Item"), QStringLiteral("Target ResRef (max 8 chars):"),
        QLineEdit::Normal, src[QStringLiteral("file")].toString().section(QLatin1Char('.'), 0, 0).left(6) + QStringLiteral("_2"), &ok);
    if (!ok || dst.trimmed().isEmpty()) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("itm_new"),
        {{QStringLiteral("name"), dst.trimmed()}, {QStringLiteral("item_name"), m_itmName->text()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    const QString dstFile = dst.trimmed().toLower() + QStringLiteral(".itm");
    const QJsonArray fxArr = collectEffectsTable(m_itmEffectsTable);
    m_bridge->call(
        QStringLiteral("itm_save"),
        {{QStringLiteral("file"), dstFile},
         {QStringLiteral("name"), m_itmName->text()},
         {QStringLiteral("unid_name"), m_itmUnidName->text()},
         {QStringLiteral("desc"), m_itmDesc->toPlainText()},
         {QStringLiteral("icon"), m_itmIcon->text()},
         {QStringLiteral("type"), m_itmType->value()},
         {QStringLiteral("price"), m_itmPrice->value()},
         {QStringLiteral("weight"), m_itmWeight->value()},
         {QStringLiteral("min_str"), m_itmMinStr->value()},
         {QStringLiteral("lore"), m_itmLore->value()},
         {QStringLiteral("enchantment"), m_itmEnch->value()},
         {QStringLiteral("max_stack"), m_itmStack->value()},
         {QStringLiteral("effects"), fxArr}},
        &err);
    refreshAll();
    selectResource(QStringLiteral("itm"), dstFile);
}

void BlueprintEditorWidget::onDelItm()
{
    const int row = m_itmList->currentRow();
    if (row < 0 || row >= m_itms.size()) {
        return;
    }
    const QString file = m_itms[row].toObject()[QStringLiteral("file")].toString();
    if (QMessageBox::question(this, QStringLiteral("Delete Item"),
                              QStringLiteral("Delete item blueprint %1?").arg(file)) != QMessageBox::Yes) {
        return;
    }
    QString err;
    m_bridge->call(QStringLiteral("itm_del"), {{QStringLiteral("file"), file}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    emit statusMessage(QStringLiteral("Deleted %1").arg(file));
}

// =========================================================================
// Spells
// =========================================================================

void BlueprintEditorWidget::onSplSelected(int row)
{
    if (row < 0 || row >= m_spls.size()) {
        return;
    }
    m_loading = true;
    const QJsonObject sp = m_spls[row].toObject();
    m_splName->setText(sp[QStringLiteral("name")].toString());
    m_splDesc->setPlainText(sp[QStringLiteral("desc")].toString());
    int stIdx = m_splType->findData(sp[QStringLiteral("spell_type")].toInt(4));
    if (stIdx >= 0) {
        m_splType->setCurrentIndex(stIdx);
    }
    m_splLevel->setValue(sp[QStringLiteral("level")].toInt(1));
    const QString icon = sp[QStringLiteral("icon")].toString();
    m_splIcon->setText(icon);
    m_splTarget->setValue(sp[QStringLiteral("target")].toInt(5));
    m_splRange->setValue(sp[QStringLiteral("range")].toInt(30));
    m_splCastTime->setValue(sp[QStringLiteral("casting_time")].toInt(1));
    m_splOpcode->setValue(sp[QStringLiteral("opcode")].toInt(17));
    m_splParam1->setValue(sp[QStringLiteral("param1")].toInt(15));
    const QJsonArray fxs = sp[QStringLiteral("effects")].toArray();
    m_splEffectsTable->setRowCount(fxs.size());
    for (int i = 0; i < fxs.size(); ++i) {
        const QJsonObject f = fxs[i].toObject();
        m_splEffectsTable->setItem(i, 0, new QTableWidgetItem(QString::number(f[QStringLiteral("opcode")].toInt())));
        m_splEffectsTable->setItem(i, 1, new QTableWidgetItem(QString::number(f[QStringLiteral("target")].toInt(2))));
        m_splEffectsTable->setItem(i, 2, new QTableWidgetItem(QString::number(f[QStringLiteral("param1")].toInt())));
        m_splEffectsTable->setItem(i, 3, new QTableWidgetItem(QString::number(f[QStringLiteral("param2")].toInt())));
        m_splEffectsTable->setItem(i, 4, new QTableWidgetItem(QString::number(f[QStringLiteral("timing")].toInt(1))));
        m_splEffectsTable->setItem(i, 5, new QTableWidgetItem(QString::number(f[QStringLiteral("duration")].toInt())));
        m_splEffectsTable->setItem(i, 6, new QTableWidgetItem(f[QStringLiteral("resref")].toString()));
    }
    loadOverridePreview(m_splIconPrev, icon, icon.isEmpty() ? QStringLiteral("Icon") : icon);
    m_splDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onSaveSpl()
{
    const int row = m_splList->currentRow();
    if (row < 0 || row >= m_spls.size()) {
        return;
    }
    commitTableEditor(m_splEffectsTable);
    const QString file = m_spls[row].toObject()[QStringLiteral("file")].toString();
    QJsonArray fxArr = collectEffectsTable(m_splEffectsTable);
    if (fxArr.isEmpty()) {
        fxArr.append(QJsonObject{
            {QStringLiteral("opcode"), m_splOpcode->value()},
            {QStringLiteral("target"), 2},
            {QStringLiteral("param1"), m_splParam1->value()},
            {QStringLiteral("param2"), 0},
            {QStringLiteral("timing"), 1},
            {QStringLiteral("duration"), 0},
            {QStringLiteral("prob1"), 100},
            {QStringLiteral("resref"), QString()},
        });
    } else {
        QJsonObject firstFx = fxArr[0].toObject();
        firstFx[QStringLiteral("opcode")] = m_splOpcode->value();
        firstFx[QStringLiteral("param1")] = m_splParam1->value();
        fxArr[0] = firstFx;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("spl_save"),
        {{QStringLiteral("file"), file},
         {QStringLiteral("name"), m_splName->text()},
         {QStringLiteral("desc"), m_splDesc->toPlainText()},
         {QStringLiteral("spell_type"), m_splType->currentData().toInt()},
         {QStringLiteral("level"), m_splLevel->value()},
         {QStringLiteral("icon"), m_splIcon->text()},
         {QStringLiteral("target"), m_splTarget->value()},
         {QStringLiteral("range"), m_splRange->value()},
         {QStringLiteral("casting_time"), m_splCastTime->value()},
         {QStringLiteral("opcode"), m_splOpcode->value()},
         {QStringLiteral("param1"), m_splParam1->value()},
         {QStringLiteral("effects"), fxArr}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_splDirty = false;
    if (!m_suppressRefresh) {
        refreshAll();
        selectResource(QStringLiteral("spl"), file);
    }
    emit statusMessage(QStringLiteral("Saved spell %1").arg(file));
}

void BlueprintEditorWidget::onNewSpl()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Spell"), QStringLiteral("Spell ResRef (max 8 chars, e.g. spwi101):"),
        QLineEdit::Normal, QStringLiteral("spell01"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    const QString disp = QInputDialog::getText(
        this, QStringLiteral("Spell Name"), QStringLiteral("Display Name:"),
        QLineEdit::Normal, QStringLiteral("Arcane Bolt"), &ok);
    if (!ok) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("spl_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("spell_name"), disp.trimmed()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    selectResource(QStringLiteral("spl"), name.trimmed());
}

void BlueprintEditorWidget::onDelSpl()
{
    const int row = m_splList->currentRow();
    if (row < 0 || row >= m_spls.size()) {
        return;
    }
    const QString file = m_spls[row].toObject()[QStringLiteral("file")].toString();
    if (QMessageBox::question(this, QStringLiteral("Delete Spell"),
                              QStringLiteral("Delete spell %1?").arg(file)) != QMessageBox::Yes) {
        return;
    }
    QString err;
    m_bridge->call(QStringLiteral("spl_del"), {{QStringLiteral("file"), file}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    emit statusMessage(QStringLiteral("Deleted %1").arg(file));
}

// =========================================================================
// Stores
// =========================================================================

void BlueprintEditorWidget::onStoSelected(int row)
{
    if (row < 0 || row >= m_stos.size()) {
        return;
    }
    m_loading = true;
    const QJsonObject st = m_stos[row].toObject();
    m_stoName->setText(st[QStringLiteral("name")].toString());
    int idx = m_stoType->findData(st[QStringLiteral("type")].toInt(0));
    if (idx >= 0) {
        m_stoType->setCurrentIndex(idx);
    }
    m_stoSellMarkup->setValue(st[QStringLiteral("sell_markup")].toInt(120));
    m_stoBuyMarkup->setValue(st[QStringLiteral("buy_markup")].toInt(60));
    m_stoLore->setValue(st[QStringLiteral("lore")].toInt(10));
    m_stoIdPrice->setValue(st[QStringLiteral("id_price")].toInt(25));

    const QJsonArray items = st[QStringLiteral("items")].toArray();
    m_stoStockTable->setRowCount(items.size());
    for (int r = 0; r < items.size(); ++r) {
        const QJsonObject iv = items[r].toObject();
        m_stoStockTable->setItem(r, 0, new QTableWidgetItem(iv[QStringLiteral("resref")].toString()));
        m_stoStockTable->setItem(r, 1, new QTableWidgetItem(QString::number(iv[QStringLiteral("stock")].toInt(1))));
        auto* chk = new QTableWidgetItem();
        chk->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
        chk->setCheckState(iv[QStringLiteral("infinite")].toBool() ? Qt::Checked : Qt::Unchecked);
        m_stoStockTable->setItem(r, 2, chk);
    }
    m_stoDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onAddStoreStockRow()
{
    const int r = m_stoStockTable->rowCount();
    m_stoStockTable->insertRow(r);
    m_stoStockTable->setItem(r, 0, new QTableWidgetItem(QStringLiteral("RUBY")));
    m_stoStockTable->setItem(r, 1, new QTableWidgetItem(QStringLiteral("3")));
    auto* chk = new QTableWidgetItem();
    chk->setFlags(Qt::ItemIsUserCheckable | Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    chk->setCheckState(Qt::Unchecked);
    m_stoStockTable->setItem(r, 2, chk);
    m_stoDirty = true;
}

void BlueprintEditorWidget::onRemoveStoreStockRow()
{
    const int r = m_stoStockTable->currentRow();
    if (r >= 0) {
        m_stoStockTable->removeRow(r);
        m_stoDirty = true;
    }
}

void BlueprintEditorWidget::onSaveSto()
{
    const int row = m_stoList->currentRow();
    if (row < 0 || row >= m_stos.size()) {
        return;
    }
    commitTableEditor(m_stoStockTable);
    const QString file = m_stos[row].toObject()[QStringLiteral("file")].toString();
    QJsonArray items;
    for (int r = 0; r < m_stoStockTable->rowCount(); ++r) {
        const QString rr = m_stoStockTable->item(r, 0) ? m_stoStockTable->item(r, 0)->text().trimmed().toUpper() : QString();
        if (rr.isEmpty()) {
            continue;
        }
        const int qty = m_stoStockTable->item(r, 1) ? m_stoStockTable->item(r, 1)->text().toInt() : 1;
        const bool inf = m_stoStockTable->item(r, 2) && m_stoStockTable->item(r, 2)->checkState() == Qt::Checked;
        items.append(QJsonObject{
            {QStringLiteral("resref"), rr},
            {QStringLiteral("stock"), qMax(1, qty)},
            {QStringLiteral("infinite"), inf},
        });
    }

    QString err;
    m_bridge->call(
        QStringLiteral("sto_save"),
        {{QStringLiteral("file"), file},
         {QStringLiteral("name"), m_stoName->text()},
         {QStringLiteral("type"), m_stoType->currentData().toInt()},
         {QStringLiteral("sell_markup"), m_stoSellMarkup->value()},
         {QStringLiteral("buy_markup"), m_stoBuyMarkup->value()},
         {QStringLiteral("lore"), m_stoLore->value()},
         {QStringLiteral("id_price"), m_stoIdPrice->value()},
         {QStringLiteral("items"), items}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_stoDirty = false;
    if (!m_suppressRefresh) {
        refreshAll();
        selectResource(QStringLiteral("sto"), file);
    }
    emit statusMessage(QStringLiteral("Saved store %1").arg(file));
}

void BlueprintEditorWidget::onNewSto()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Store"), QStringLiteral("Store ResRef (max 8 chars, e.g. shop01):"),
        QLineEdit::Normal, QStringLiteral("shop01"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    const QString disp = QInputDialog::getText(
        this, QStringLiteral("Store Title"), QStringLiteral("Merchant / Store Name:"),
        QLineEdit::Normal, QStringLiteral("Village Supplies"), &ok);
    if (!ok) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("sto_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("store_name"), disp.trimmed()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    selectResource(QStringLiteral("sto"), name.trimmed());
}

void BlueprintEditorWidget::onDelSto()
{
    const int row = m_stoList->currentRow();
    if (row < 0 || row >= m_stos.size()) {
        return;
    }
    const QString file = m_stos[row].toObject()[QStringLiteral("file")].toString();
    if (QMessageBox::question(this, QStringLiteral("Delete Store"),
                              QStringLiteral("Delete store %1?").arg(file)) != QMessageBox::Yes) {
        return;
    }
    QString err;
    m_bridge->call(QStringLiteral("sto_del"), {{QStringLiteral("file"), file}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshAll();
    emit statusMessage(QStringLiteral("Deleted %1").arg(file));
}

// =========================================================================
// Worldmap
// =========================================================================

void BlueprintEditorWidget::onWmpNodeSelected(int row)
{
    if (row < 0 || row >= m_wmpAreas.size()) {
        return;
    }
    m_loading = true;
    const QJsonObject a = m_wmpAreas[row].toObject();
    m_wmpResRef->setText(a[QStringLiteral("resref")].toString());
    m_wmpLongName->setText(a[QStringLiteral("long_name")].toString());
    m_wmpCaption->setText(a[QStringLiteral("caption")].toString());
    m_wmpX->setValue(a[QStringLiteral("x")].toInt(100));
    m_wmpY->setValue(a[QStringLiteral("y")].toInt(100));
    m_wmpDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onSaveWmpNode()
{
    const int row = m_wmpList->currentRow();
    if (row < 0 || row >= m_wmpAreas.size()) {
        return;
    }
    const int idx = m_wmpAreas[row].toObject()[QStringLiteral("index")].toInt(row);
    QString err;
    m_bridge->call(
        QStringLiteral("wmp_save"),
        {{QStringLiteral("index"), idx},
         {QStringLiteral("resref"), m_wmpResRef->text().trimmed().toUpper()},
         {QStringLiteral("long_name"), m_wmpLongName->text()},
         {QStringLiteral("caption"), m_wmpCaption->text()},
         {QStringLiteral("x"), m_wmpX->value()},
         {QStringLiteral("y"), m_wmpY->value()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_wmpDirty = false;
    if (!m_suppressRefresh) {
        refreshAll();
        m_tabs->setCurrentIndex(4);
        m_wmpList->setCurrentRow(row);
    }
    emit statusMessage(QStringLiteral("Saved worldmap.wmp node %1 (%2)").arg(idx).arg(m_wmpResRef->text().trimmed().toUpper()));
}

// =========================================================================
// 2DA / IDS & TLK
// =========================================================================

void BlueprintEditorWidget::onTableSelected(const QString& name)
{
    const QString clean = name.trimmed();
    if (clean.isEmpty()) {
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("table_load"), {{QStringLiteral("name"), clean}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_loading = true;
    m_tblPath = res[QStringLiteral("path")].toString();
    m_tblHeader = res[QStringLiteral("header")].toArray();
    m_tblCols = res[QStringLiteral("cols")].toArray();
    const QJsonArray rows = res[QStringLiteral("rows")].toArray();

    QStringList headers{QStringLiteral("ROW / ID")};
    for (const auto& c : m_tblCols) {
        headers << c.toString();
    }
    m_tblGrid->clear();
    m_tblGrid->setColumnCount(headers.size());
    m_tblGrid->setHorizontalHeaderLabels(headers);
    m_tblGrid->setRowCount(rows.size());
    for (int r = 0; r < rows.size(); ++r) {
        const QJsonObject ro = rows[r].toObject();
        m_tblGrid->setItem(r, 0, new QTableWidgetItem(ro[QStringLiteral("name")].toString()));
        const QJsonArray vals = ro[QStringLiteral("vals")].toArray();
        for (int c = 0; c < m_tblCols.size(); ++c) {
            m_tblGrid->setItem(r, c + 1, new QTableWidgetItem(c < vals.size() ? vals[c].toString() : QString()));
        }
    }
    m_tblGrid->resizeColumnsToContents();
    m_tblDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onAddTableRow()
{
    if (m_tblGrid->columnCount() == 0) {
        return;
    }
    const int r = m_tblGrid->rowCount();
    m_tblGrid->insertRow(r);
    m_tblGrid->setItem(r, 0, new QTableWidgetItem(QString::number(r)));
    for (int c = 1; c < m_tblGrid->columnCount(); ++c) {
        m_tblGrid->setItem(r, c, new QTableWidgetItem(QStringLiteral("*")));
    }
    m_tblDirty = true;
}

void BlueprintEditorWidget::onRemoveTableRow()
{
    const int r = m_tblGrid->currentRow();
    if (r >= 0) {
        m_tblGrid->removeRow(r);
        m_tblDirty = true;
    }
}

void BlueprintEditorWidget::onSaveTable()
{
    if (m_tblPath.isEmpty()) {
        return;
    }
    commitTableEditor(m_tblGrid);
    const bool is2da = m_tblPath.endsWith(QStringLiteral(".2da"), Qt::CaseInsensitive);
    QJsonArray rows;
    for (int r = 0; r < m_tblGrid->rowCount(); ++r) {
        const QString rowName = m_tblGrid->item(r, 0) ? m_tblGrid->item(r, 0)->text().trimmed() : QString();
        if (rowName.isEmpty()) {
            continue;
        }
        QJsonArray vals;
        for (int c = 1; c < m_tblGrid->columnCount(); ++c) {
            QString v = m_tblGrid->item(r, c) ? m_tblGrid->item(r, c)->text().trimmed() : QString();
            if (is2da && v.isEmpty()) v = QStringLiteral("*");
            vals.append(v);
        }
        rows.append(QJsonObject{{QStringLiteral("name"), rowName}, {QStringLiteral("vals"), vals}});
    }

    QString err;
    m_bridge->call(
        QStringLiteral("table_save"),
        {{QStringLiteral("path"), m_tblPath},
         {QStringLiteral("header"), m_tblHeader},
         {QStringLiteral("cols"), m_tblCols},
         {QStringLiteral("rows"), rows}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_tblDirty = false;
    emit statusMessage(QStringLiteral("Saved table %1 & rebuilt chitin.key").arg(QFileInfo(m_tblPath).fileName()));
}

void BlueprintEditorWidget::onRefreshTlk()
{
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("tlk_list"), {{QStringLiteral("search"), m_tlkSearch->text().trimmed()}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    const QJsonArray entries = res[QStringLiteral("entries")].toArray();
    const int maxRows = qMin(entries.size(), 500);
    m_tlkTable->setRowCount(maxRows);
    for (int i = 0; i < maxRows; ++i) {
        const QJsonObject e = entries[i].toObject();
        auto* sr = new QTableWidgetItem(QString::number(e[QStringLiteral("strref")].toInt()));
        sr->setData(Qt::UserRole, e[QStringLiteral("strref")].toInt());
        m_tlkTable->setItem(i, 0, sr);
        m_tlkTable->setItem(i, 1, new QTableWidgetItem(e[QStringLiteral("text")].toString()));
    }
}

void BlueprintEditorWidget::onTlkRowSelected(int row)
{
    if (row < 0 || row >= m_tlkTable->rowCount()) {
        return;
    }
    m_loading = true;
    m_selectedStrRef = m_tlkTable->item(row, 0)->data(Qt::UserRole).toInt();
    m_tlkEdit->setText(m_tlkTable->item(row, 1)->text());
    m_tlkDirty = false;
    m_loading = false;
}

void BlueprintEditorWidget::onSaveTlkEntry()
{
    if (m_selectedStrRef < 0) {
        return;
    }
    QString err;
    m_bridge->call(
        QStringLiteral("tlk_set"),
        {{QStringLiteral("strref"), m_selectedStrRef}, {QStringLiteral("text"), m_tlkEdit->text()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_tlkDirty = false;
    if (!m_suppressRefresh) {
        onRefreshTlk();
    }
    emit statusMessage(QStringLiteral("Updated StrRef #%1 in dialog.tlk").arg(m_selectedStrRef));
}

void BlueprintEditorWidget::onAppendTlkEntry()
{
    if (m_tlkNew->text().isEmpty()) {
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("tlk_add"), {{QStringLiteral("text"), m_tlkNew->text()}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_tlkNew->clear();
    onRefreshTlk();
    emit statusMessage(QStringLiteral("Appended StrRef #%1 to dialog.tlk").arg(res[QStringLiteral("strref")].toInt()));
}
