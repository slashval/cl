/**
 * @file DialogEditorWidget.cpp
 * @brief Qt6 Visual Conversation Tree Editor with WeiDU .D Compiler & DIALOG VIEW Playtester.
 */

#include "DialogEditorWidget.h"

#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QTreeWidget>
#include <QVBoxLayout>

DialogEditorWidget::DialogEditorWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
{
    auto* rootLay = new QVBoxLayout(this);
    rootLay->setContentsMargins(6, 6, 6, 6);
    rootLay->setSpacing(6);

    // Top bar
    auto* topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel(QStringLiteral("Dialog:"), this));
    m_dlgCombo = new QComboBox(this);
    m_dlgCombo->setMinimumWidth(190);
    topBar->addWidget(m_dlgCombo);

    auto* addStateBtn = new QPushButton(QStringLiteral("+ State"), this);
    auto* addReplyBtn = new QPushButton(QStringLiteral("+ Reply"), this);
    auto* upBtn = new QPushButton(QStringLiteral("Move Up"), this);
    auto* downBtn = new QPushButton(QStringLiteral("Move Down"), this);
    auto* delBtn = new QPushButton(QStringLiteral("Delete Node"), this);
    auto* dSrcBtn = new QPushButton(QStringLiteral("View / Compile .D Source..."), this);
    auto* wizBtn = new QPushButton(QStringLiteral("Dialog Wizard..."), this);
    auto* newDlgBtn = new QPushButton(QStringLiteral("New Blank .DLG"), this);
    auto* saveBtn = new QPushButton(QStringLiteral("Save && Compile DLG"), this);

    topBar->addWidget(addStateBtn);
    topBar->addWidget(addReplyBtn);
    topBar->addWidget(upBtn);
    topBar->addWidget(downBtn);
    topBar->addWidget(delBtn);
    topBar->addWidget(dSrcBtn);
    topBar->addWidget(wizBtn);
    topBar->addWidget(newDlgBtn);
    topBar->addStretch(1);
    topBar->addWidget(saveBtn);
    rootLay->addLayout(topBar);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    // Left: Tree
    auto* treeBox = new QGroupBox(QStringLiteral("Conversation Tree"), splitter);
    auto* treeLay = new QVBoxLayout(treeBox);
    m_tree = new QTreeWidget(treeBox);
    m_tree->setHeaderLabel(QStringLiteral("States & Player Responses"));
    treeLay->addWidget(m_tree);

    // Center: Node Inspector
    auto* editBox = new QGroupBox(QStringLiteral("Node Inspector && Text Input"), splitter);
    auto* editLay = new QVBoxLayout(editBox);

    m_nodeTitle = new QLabel(QStringLiteral("Select a State or Reply node"), editBox);
    m_nodeTitle->setStyleSheet(QStringLiteral("font-weight: 600; color: #9fc2f0;"));
    editLay->addWidget(m_nodeTitle);

    editLay->addWidget(new QLabel(QStringLiteral("Dialog Text (stored in dialog.tlk):"), editBox));
    m_textEdit = new QPlainTextEdit(editBox);
    m_textEdit->setMinimumHeight(95);
    editLay->addWidget(m_textEdit);

    auto* form = new QFormLayout();
    m_condEdit = new QLineEdit(editBox);
    m_condEdit->setPlaceholderText(QStringLiteral("e.g. Global(\"QUEST_STEP\",\"GLOBAL\",0)"));
    m_actEdit = new QLineEdit(editBox);
    m_actEdit->setPlaceholderText(QStringLiteral("e.g. SetGlobal(\"QUEST_STEP\",\"GLOBAL\",1)"));
    m_soundEdit = new QLineEdit(editBox);
    m_soundEdit->setPlaceholderText(QStringLiteral("WAV ResRef"));
    m_soundEdit->setMaxLength(8);
    m_dlgPlateEdit = new QLineEdit(editBox);
    m_dlgPlateEdit->setPlaceholderText(QStringLiteral("Default Scene Plate for this .DLG"));
    m_dlgPlateEdit->setMaxLength(8);
    m_statePlateEdit = new QLineEdit(editBox);
    m_statePlateEdit->setPlaceholderText(QStringLiteral("Scene Plate override for this State"));
    m_statePlateEdit->setMaxLength(8);

    m_exitCheck = new QCheckBox(QStringLiteral("End Conversation on this choice"), editBox);
    m_nextDlgEdit = new QLineEdit(editBox);
    m_nextDlgEdit->setPlaceholderText(QStringLiteral("External DLG ResRef"));
    m_nextDlgEdit->setMaxLength(8);
    m_gotoSpin = new QSpinBox(editBox);
    m_gotoSpin->setRange(0, 999);

    form->addRow(QStringLiteral("Condition:"), m_condEdit);
    form->addRow(QStringLiteral("Action:"), m_actEdit);
    form->addRow(QStringLiteral("State Sound (.WAV):"), m_soundEdit);
    form->addRow(QStringLiteral("Dialog Scene Plate:"), m_dlgPlateEdit);
    form->addRow(QStringLiteral("State Scene Plate:"), m_statePlateEdit);
    form->addRow(QStringLiteral("Ends Conversation:"), m_exitCheck);
    form->addRow(QStringLiteral("Next Dialog (Extern):"), m_nextDlgEdit);
    form->addRow(QStringLiteral("Next State Index:"), m_gotoSpin);
    editLay->addLayout(form);

    editLay->addWidget(new QLabel(QStringLiteral("Journal Entry Text (optional, added on transition):"), editBox));
    m_journalEdit = new QPlainTextEdit(editBox);
    m_journalEdit->setMaximumHeight(72);
    m_journalEdit->setPlaceholderText(QStringLiteral("Optional quest journal update written to dialog.tlk..."));
    editLay->addWidget(m_journalEdit);

    auto* applyNodeBtn = new QPushButton(QStringLiteral("Apply Node && Compile DLG"), editBox);
    editLay->addWidget(applyNodeBtn);

    // Right: Playtester
    auto* playBox = new QGroupBox(QStringLiteral("Playtester"), splitter);
    auto* playLay = new QVBoxLayout(playBox);
    auto* playHdr = new QHBoxLayout();
    auto* resetBtn = new QPushButton(QStringLiteral("Restart State 0"), playBox);
    playHdr->addStretch(1);
    playHdr->addWidget(resetBtn);
    playLay->addLayout(playHdr);

    m_playPrompt = new QLabel(playBox);
    m_playPrompt->setWordWrap(true);
    m_playPrompt->setMinimumHeight(95);
    m_playPrompt->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_playPrompt->setStyleSheet(QStringLiteral(
        "background: #181818; border: 1px solid #3c3c3c; border-radius: 5px; padding: 10px; color: #ece4d2; font-size: 13px;"));
    playLay->addWidget(m_playPrompt);

    m_playMeta = new QLabel(playBox);
    m_playMeta->setWordWrap(true);
    m_playMeta->setStyleSheet(QStringLiteral("color: #8bb4e6; font-size: 11px; padding: 2px;"));
    playLay->addWidget(m_playMeta);

    playLay->addWidget(new QLabel(QStringLiteral("Player Replies (click to step):"), playBox));
    m_playReplies = new QListWidget(playBox);
    playLay->addWidget(m_playReplies, 1);

    splitter->addWidget(treeBox);
    splitter->addWidget(editBox);
    splitter->addWidget(playBox);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 3);
    splitter->setStretchFactor(2, 2);
    rootLay->addWidget(splitter, 1);

    connect(m_dlgCombo, &QComboBox::currentTextChanged, this, [this](const QString& txt) {
        if (!txt.isEmpty() && txt != m_currentName) {
            loadDialog(txt);
        }
    });
    connect(m_tree, &QTreeWidget::itemSelectionChanged, this, &DialogEditorWidget::onTreeSelectionChanged);
    connect(addStateBtn, &QPushButton::clicked, this, &DialogEditorWidget::onAddState);
    connect(addReplyBtn, &QPushButton::clicked, this, &DialogEditorWidget::onAddReply);
    connect(upBtn, &QPushButton::clicked, this, &DialogEditorWidget::onMoveUp);
    connect(downBtn, &QPushButton::clicked, this, &DialogEditorWidget::onMoveDown);
    connect(delBtn, &QPushButton::clicked, this, &DialogEditorWidget::onDeleteNode);
    connect(dSrcBtn, &QPushButton::clicked, this, &DialogEditorWidget::onOpenDSourceDialog);
    connect(wizBtn, &QPushButton::clicked, this, &DialogEditorWidget::dialogWizardRequested);
    connect(newDlgBtn, &QPushButton::clicked, this, &DialogEditorWidget::onNewDialog);
    connect(saveBtn, &QPushButton::clicked, this, &DialogEditorWidget::onApplyAndCompile);
    connect(applyNodeBtn, &QPushButton::clicked, this, &DialogEditorWidget::onApplyAndCompile);
    connect(resetBtn, &QPushButton::clicked, this, &DialogEditorWidget::onResetPlaytest);
    connect(m_playReplies, &QListWidget::itemClicked, this, [this](QListWidgetItem*) {
        onPlaytestChoiceClicked(m_playReplies->currentRow());
    });
}

void DialogEditorWidget::refreshList()
{
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("dialog_list"), {}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }

    const QString prev = m_currentName;
    m_dlgCombo->blockSignals(true);
    m_dlgCombo->clear();
    for (const auto& v : res[QStringLiteral("dialogs")].toArray()) {
        m_dlgCombo->addItem(v.toString());
    }
    if (!prev.isEmpty()) {
        int idx = m_dlgCombo->findText(prev, Qt::MatchFixedString);
        if (idx >= 0) {
            m_dlgCombo->setCurrentIndex(idx);
        }
    }
    m_dlgCombo->blockSignals(false);

    if (m_dlgCombo->count() > 0 && m_currentName.isEmpty()) {
        loadDialog(m_dlgCombo->itemText(0));
    } else if (!m_currentName.isEmpty() && m_dlgCombo->findText(m_currentName, Qt::MatchFixedString) >= 0) {
        loadDialog(m_dlgCombo->currentText());
    } else if (m_dlgCombo->count() > 0) {
        loadDialog(m_dlgCombo->itemText(0));
    } else {
        m_currentName.clear();
        m_dlg = QJsonObject();
        m_dSource.clear();
        rebuildTree();
    }
}

void DialogEditorWidget::loadDialog(const QString& name)
{
    QString norm = name.trimmed().toLower();
    if (!norm.endsWith(QStringLiteral(".dlg"))) {
        norm += QStringLiteral(".dlg");
    }

    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("dialog_load"), {{QStringLiteral("name"), norm}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }

    m_currentName = res[QStringLiteral("name")].toString();
    m_dlg = res[QStringLiteral("dlg")].toObject();
    m_dSource = res[QStringLiteral("d_source")].toString();
    m_dlgCombo->blockSignals(true);
    int idx = m_dlgCombo->findText(m_currentName, Qt::MatchFixedString);
    if (idx >= 0) {
        m_dlgCombo->setCurrentIndex(idx);
    }
    m_dlgCombo->blockSignals(false);

    m_selState = 0;
    m_selReply = -1;
    m_dlgPlateEdit->setText(m_dlg[QStringLiteral("scene_plate")].toString());
    rebuildTree();
    if (m_tree->topLevelItemCount() > 0) {
        m_tree->setCurrentItem(m_tree->topLevelItem(0));
    }
    updatePlaytester(0);
    emit statusMessage(QStringLiteral("Loaded dialog %1").arg(m_currentName));
}

void DialogEditorWidget::rebuildTree()
{
    m_tree->clear();
    const QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    for (int si = 0; si < states.size(); ++si) {
        const QJsonObject st = states[si].toObject();
        QString txt = st[QStringLiteral("text")].toString().simplified();
        if (txt.size() > 54) {
            txt = txt.left(51) + QStringLiteral("...");
        }
        auto* sItem = new QTreeWidgetItem(m_tree);
        const QString snd = st[QStringLiteral("sound")].toString();
        const QString sndTag = snd.isEmpty() ? QString() : QStringLiteral(" [%1]").arg(snd);
        sItem->setText(0, QStringLiteral("State %1%2: %3").arg(si).arg(sndTag, txt));
        sItem->setData(0, Qt::UserRole, si);
        sItem->setData(0, Qt::UserRole + 1, -1);

        const QJsonArray trans = st[QStringLiteral("transitions")].toArray();
        for (int ti = 0; ti < trans.size(); ++ti) {
            const QJsonObject tr = trans[ti].toObject();
            QString rTxt = tr[QStringLiteral("text")].toString().simplified();
            if (rTxt.isEmpty()) {
                rTxt = QStringLiteral("(Continue)");
            } else if (rTxt.size() > 44) {
                rTxt = rTxt.left(41) + QStringLiteral("...");
            }
            QString target;
            if (tr[QStringLiteral("exit")].toBool()) {
                target = QStringLiteral("EXIT");
            } else {
                const QString nxDlg = tr[QStringLiteral("next_dlg")].toString();
                target = nxDlg.isEmpty()
                    ? QStringLiteral("-> State %1").arg(tr[QStringLiteral("next_state")].toInt())
                    : QStringLiteral("-> %1:%2").arg(nxDlg).arg(tr[QStringLiteral("next_state")].toInt());
            }
            auto* rItem = new QTreeWidgetItem(sItem);
            rItem->setText(0, QStringLiteral("Reply %1 [%2]: %3").arg(ti).arg(target, rTxt));
            rItem->setData(0, Qt::UserRole, si);
            rItem->setData(0, Qt::UserRole + 1, ti);
        }
        sItem->setExpanded(true);
    }
}

void DialogEditorWidget::onTreeSelectionChanged()
{
    auto* item = m_tree->currentItem();
    if (!item) {
        return;
    }
    m_selState = item->data(0, Qt::UserRole).toInt();
    m_selReply = item->data(0, Qt::UserRole + 1).toInt();

    const QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState < 0 || m_selState >= states.size()) {
        return;
    }
    const QJsonObject st = states[m_selState].toObject();

    if (m_selReply < 0) {
        m_nodeTitle->setText(QStringLiteral("Editing NPC State %1").arg(m_selState));
        m_textEdit->setPlainText(st[QStringLiteral("text")].toString());
        m_condEdit->setText(st[QStringLiteral("condition")].toString());
        m_actEdit->clear();
        m_actEdit->setEnabled(false);
        m_soundEdit->setEnabled(true);
        m_soundEdit->setText(st[QStringLiteral("sound")].toString());
        m_statePlateEdit->setEnabled(true);
        m_statePlateEdit->setText(st[QStringLiteral("scene_plate")].toString());
        m_journalEdit->clear();
        m_journalEdit->setEnabled(false);
        m_nextDlgEdit->clear();
        m_nextDlgEdit->setEnabled(false);
        m_exitCheck->setEnabled(false);
        m_gotoSpin->setEnabled(false);
        updatePlaytester(m_selState);
    } else {
        const QJsonArray trans = st[QStringLiteral("transitions")].toArray();
        if (m_selReply >= trans.size()) {
            return;
        }
        const QJsonObject tr = trans[m_selReply].toObject();
        m_nodeTitle->setText(QStringLiteral("Editing State %1 -> Player Reply %2").arg(m_selState).arg(m_selReply));
        m_textEdit->setPlainText(tr[QStringLiteral("text")].toString());
        m_condEdit->setText(tr[QStringLiteral("condition")].toString());
        m_actEdit->setEnabled(true);
        m_actEdit->setText(tr[QStringLiteral("action")].toString());
        m_soundEdit->clear();
        m_soundEdit->setEnabled(false);
        m_statePlateEdit->clear();
        m_statePlateEdit->setEnabled(false);
        m_journalEdit->setEnabled(true);
        m_journalEdit->setPlainText(tr[QStringLiteral("journal_text")].toString());
        m_nextDlgEdit->setEnabled(true);
        m_nextDlgEdit->setText(tr[QStringLiteral("next_dlg")].toString());
        m_exitCheck->setEnabled(true);
        m_exitCheck->setChecked(tr[QStringLiteral("exit")].toBool());
        m_gotoSpin->setEnabled(true);
        m_gotoSpin->setValue(tr[QStringLiteral("next_state")].toInt());
    }
}

void DialogEditorWidget::onApplyAndCompile()
{
    if (m_currentName.isEmpty()) {
        return;
    }
    m_dlg[QStringLiteral("scene_plate")] = m_dlgPlateEdit->text().trimmed();
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState >= 0 && m_selState < states.size()) {
        QJsonObject st = states[m_selState].toObject();
        if (m_selReply < 0) {
            st[QStringLiteral("text")] = m_textEdit->toPlainText();
            st[QStringLiteral("condition")] = m_condEdit->text();
            st[QStringLiteral("sound")] = m_soundEdit->text().trimmed().toUpper();
            st[QStringLiteral("scene_plate")] = m_statePlateEdit->text().trimmed();
            states[m_selState] = st;
        } else {
            QJsonArray trans = st[QStringLiteral("transitions")].toArray();
            if (m_selReply < trans.size()) {
                QJsonObject tr = trans[m_selReply].toObject();
                tr[QStringLiteral("text")] = m_textEdit->toPlainText();
                tr[QStringLiteral("condition")] = m_condEdit->text();
                tr[QStringLiteral("action")] = m_actEdit->text();
                tr[QStringLiteral("journal_text")] = m_journalEdit->toPlainText();
                tr[QStringLiteral("next_dlg")] = m_nextDlgEdit->text().trimmed().toUpper();
                tr[QStringLiteral("exit")] = m_exitCheck->isChecked();
                tr[QStringLiteral("next_state")] = m_gotoSpin->value();
                trans[m_selReply] = tr;
                st[QStringLiteral("transitions")] = trans;
                states[m_selState] = st;
            }
        }
        m_dlg[QStringLiteral("states")] = states;
    }

    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("dialog_save"),
        {{QStringLiteral("name"), m_currentName}, {QStringLiteral("dlg"), m_dlg}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    const int savedS = m_selState;
    const int savedR = m_selReply;
    loadDialog(m_currentName);
    // Restore approximate selection
    if (savedS >= 0 && savedS < m_tree->topLevelItemCount()) {
        auto* sItem = m_tree->topLevelItem(savedS);
        if (savedR >= 0 && savedR < sItem->childCount()) {
            m_tree->setCurrentItem(sItem->child(savedR));
        } else {
            m_tree->setCurrentItem(sItem);
        }
    }
    emit statusMessage(QStringLiteral("Compiled %1 (chitin.key entries=%2)")
                           .arg(m_currentName)
                           .arg(res[QStringLiteral("key_count")].toInt()));
}

void DialogEditorWidget::onAddState()
{
    if (m_currentName.isEmpty()) {
        return;
    }
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    QJsonObject newReply;
    newReply[QStringLiteral("text")] = QStringLiteral("Farewell.");
    newReply[QStringLiteral("condition")] = QString();
    newReply[QStringLiteral("action")] = QString();
    newReply[QStringLiteral("journal_text")] = QString();
    newReply[QStringLiteral("next_dlg")] = QString();
    newReply[QStringLiteral("exit")] = true;
    newReply[QStringLiteral("next_state")] = 0;

    QJsonObject newSt;
    newSt[QStringLiteral("text")] = QStringLiteral("New dialog state.");
    newSt[QStringLiteral("condition")] = QString();
    newSt[QStringLiteral("sound")] = QString();
    newSt[QStringLiteral("transitions")] = QJsonArray{newReply};
    states.append(newSt);
    m_dlg[QStringLiteral("states")] = states;
    rebuildTree();
    const int lastIdx = m_tree->topLevelItemCount() - 1;
    if (lastIdx >= 0) {
        m_tree->setCurrentItem(m_tree->topLevelItem(lastIdx));
    }
    updatePlaytester(lastIdx >= 0 ? lastIdx : 0);
}

void DialogEditorWidget::onAddReply()
{
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState < 0 || m_selState >= states.size()) {
        return;
    }
    QJsonObject st = states[m_selState].toObject();
    QJsonArray trans = st[QStringLiteral("transitions")].toArray();

    QJsonObject newReply;
    newReply[QStringLiteral("text")] = QStringLiteral("Tell me more.");
    newReply[QStringLiteral("condition")] = QString();
    newReply[QStringLiteral("action")] = QString();
    newReply[QStringLiteral("journal_text")] = QString();
    newReply[QStringLiteral("next_dlg")] = QString();
    newReply[QStringLiteral("exit")] = true;
    newReply[QStringLiteral("next_state")] = 0;

    trans.append(newReply);
    st[QStringLiteral("transitions")] = trans;
    states[m_selState] = st;
    m_dlg[QStringLiteral("states")] = states;
    rebuildTree();
    if (m_selState < m_tree->topLevelItemCount()) {
        auto* sItem = m_tree->topLevelItem(m_selState);
        if (sItem->childCount() > 0) {
            m_tree->setCurrentItem(sItem->child(sItem->childCount() - 1));
        }
    }
}

void DialogEditorWidget::onMoveUp()
{
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState < 0 || m_selState >= states.size()) {
        return;
    }
    if (m_selReply < 0) {
        if (m_selState == 0) {
            return;
        }
        QJsonValue tmp = states[m_selState - 1];
        states[m_selState - 1] = states[m_selState];
        states[m_selState] = tmp;
        m_dlg[QStringLiteral("states")] = states;
        m_selState -= 1;
    } else {
        QJsonObject st = states[m_selState].toObject();
        QJsonArray trans = st[QStringLiteral("transitions")].toArray();
        if (m_selReply <= 0 || m_selReply >= trans.size()) {
            return;
        }
        QJsonValue tmp = trans[m_selReply - 1];
        trans[m_selReply - 1] = trans[m_selReply];
        trans[m_selReply] = tmp;
        st[QStringLiteral("transitions")] = trans;
        states[m_selState] = st;
        m_dlg[QStringLiteral("states")] = states;
        m_selReply -= 1;
    }
    rebuildTree();
    if (m_selState < m_tree->topLevelItemCount()) {
        auto* sItem = m_tree->topLevelItem(m_selState);
        m_tree->setCurrentItem(m_selReply >= 0 && m_selReply < sItem->childCount() ? sItem->child(m_selReply) : sItem);
    }
}

void DialogEditorWidget::onMoveDown()
{
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState < 0 || m_selState >= states.size()) {
        return;
    }
    if (m_selReply < 0) {
        if (m_selState + 1 >= states.size()) {
            return;
        }
        QJsonValue tmp = states[m_selState + 1];
        states[m_selState + 1] = states[m_selState];
        states[m_selState] = tmp;
        m_dlg[QStringLiteral("states")] = states;
        m_selState += 1;
    } else {
        QJsonObject st = states[m_selState].toObject();
        QJsonArray trans = st[QStringLiteral("transitions")].toArray();
        if (m_selReply < 0 || m_selReply + 1 >= trans.size()) {
            return;
        }
        QJsonValue tmp = trans[m_selReply + 1];
        trans[m_selReply + 1] = trans[m_selReply];
        trans[m_selReply] = tmp;
        st[QStringLiteral("transitions")] = trans;
        states[m_selState] = st;
        m_dlg[QStringLiteral("states")] = states;
        m_selReply += 1;
    }
    rebuildTree();
    if (m_selState < m_tree->topLevelItemCount()) {
        auto* sItem = m_tree->topLevelItem(m_selState);
        m_tree->setCurrentItem(m_selReply >= 0 && m_selReply < sItem->childCount() ? sItem->child(m_selReply) : sItem);
    }
}

void DialogEditorWidget::onDeleteNode()
{
    QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_selState < 0 || m_selState >= states.size()) {
        return;
    }
    if (m_selReply < 0) {
        if (states.size() <= 1) {
            emit statusMessage(QStringLiteral("A dialog must keep at least 1 state."), true);
            return;
        }
        states.removeAt(m_selState);
    } else {
        QJsonObject st = states[m_selState].toObject();
        QJsonArray trans = st[QStringLiteral("transitions")].toArray();
        if (m_selReply < trans.size()) {
            trans.removeAt(m_selReply);
        }
        st[QStringLiteral("transitions")] = trans;
        states[m_selState] = st;
    }
    m_dlg[QStringLiteral("states")] = states;
    m_selState = 0;
    m_selReply = -1;
    m_dlgPlateEdit->setText(m_dlg[QStringLiteral("scene_plate")].toString());
    rebuildTree();
    updatePlaytester(0);
}

void DialogEditorWidget::onOpenDSourceDialog()
{
    if (m_currentName.isEmpty()) {
        return;
    }
    QDialog dlg(this);
    dlg.setWindowTitle(QStringLiteral("WeiDU .D Source — %1").arg(m_currentName));
    dlg.resize(780, 560);
    auto* lay = new QVBoxLayout(&dlg);
    auto* hdr = new QLabel(QStringLiteral("Edit WeiDU .D source directly and compile to .DLG + dialog.tlk:"), &dlg);
    auto* edit = new QPlainTextEdit(&dlg);
    edit->setFont(QFont(QStringLiteral("Monospace"), 10));
    edit->setPlainText(m_dSource);
    auto* btns = new QDialogButtonBox(&dlg);
    auto* compileBtn = btns->addButton(QStringLiteral("Compile .D to .DLG"), QDialogButtonBox::AcceptRole);
    btns->addButton(QDialogButtonBox::Cancel);
    lay->addWidget(hdr);
    lay->addWidget(edit, 1);
    lay->addWidget(btns);

    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    connect(compileBtn, &QPushButton::clicked, &dlg, [&]() {
        QString err;
        const QJsonObject res = m_bridge->call(
            QStringLiteral("dialog_compile_d"),
            {{QStringLiteral("name"), m_currentName}, {QStringLiteral("text"), edit->toPlainText()}},
            &err);
        if (!err.isEmpty()) {
            QMessageBox::critical(&dlg, QStringLiteral("Compile .D Error"), err);
            return;
        }
        emit statusMessage(QStringLiteral("Compiled %1 from .D (%2 states, key=%3)")
                               .arg(m_currentName)
                               .arg(res[QStringLiteral("states")].toInt())
                               .arg(res[QStringLiteral("key_count")].toInt()));
        dlg.accept();
        loadDialog(m_currentName);
    });
    dlg.exec();
}

void DialogEditorWidget::onNewDialog()
{
    bool ok = false;
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Dialog"), QStringLiteral("Dialog ResRef (max 8 chars, e.g. guard02):"),
        QLineEdit::Normal, QStringLiteral("npc_dlg"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("dialog_new"), {{QStringLiteral("name"), name.trimmed()}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshList();
    loadDialog(res[QStringLiteral("file")].toString());
}

void DialogEditorWidget::onResetPlaytest()
{
    updatePlaytester(0, QStringLiteral("Playtest reset to State 0."));
}

void DialogEditorWidget::updatePlaytester(int stateIndex, const QString& note)
{
    m_playState = stateIndex;
    m_playReplies->clear();

    const QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (stateIndex < 0 || stateIndex >= states.size()) {
        m_playPrompt->setText(QStringLiteral("[End of conversation]"));
        m_playMeta->setText(note);
        return;
    }
    const QJsonObject st = states[stateIndex].toObject();
    const QString snd = st[QStringLiteral("sound")].toString();
    const QString sndLine = snd.isEmpty() ? QString() : QStringLiteral(" [Sound: %1.WAV]").arg(snd);
    m_playPrompt->setText(QStringLiteral("[State %1%2]\n\n%3")
                              .arg(stateIndex)
                              .arg(sndLine, st[QStringLiteral("text")].toString()));

    QStringList metaLines;
    if (!note.isEmpty()) {
        metaLines << note;
    }
    const QString stCond = st[QStringLiteral("condition")].toString().trimmed();
    if (!stCond.isEmpty()) {
        metaLines << QStringLiteral("State Condition: %1").arg(stCond);
    }
    m_playMeta->setText(metaLines.join(QStringLiteral("\n")));

    const QJsonArray trans = st[QStringLiteral("transitions")].toArray();
    for (int i = 0; i < trans.size(); ++i) {
        const QJsonObject tr = trans[i].toObject();
        QString label = tr[QStringLiteral("text")].toString().trimmed();
        if (label.isEmpty()) {
            label = QStringLiteral("(Continue)");
        }
        const QString cond = tr[QStringLiteral("condition")].toString().trimmed();
        const QString condTag = cond.isEmpty() ? QString() : QStringLiteral(" [if %1]").arg(cond);
        QString dest;
        if (tr[QStringLiteral("exit")].toBool()) {
            dest = QStringLiteral("[End Dialog]");
        } else if (!tr[QStringLiteral("next_dlg")].toString().isEmpty()) {
            dest = QStringLiteral("[%1 : %2]").arg(tr[QStringLiteral("next_dlg")].toString()).arg(tr[QStringLiteral("next_state")].toInt());
        } else {
            dest = QStringLiteral("[-> State %1]").arg(tr[QStringLiteral("next_state")].toInt());
        }
        m_playReplies->addItem(QStringLiteral("%1. %2%3  %4").arg(i + 1).arg(label, condTag, dest));
    }
}

void DialogEditorWidget::onPlaytestChoiceClicked(int idx)
{
    const QJsonArray states = m_dlg[QStringLiteral("states")].toArray();
    if (m_playState < 0 || m_playState >= states.size()) {
        return;
    }
    const QJsonArray trans = states[m_playState].toObject()[QStringLiteral("transitions")].toArray();
    if (idx < 0 || idx >= trans.size()) {
        return;
    }
    const QJsonObject tr = trans[idx].toObject();
    QStringList notes;
    const QString act = tr[QStringLiteral("action")].toString().trimmed();
    if (!act.isEmpty()) {
        notes << QStringLiteral("Triggered Action: %1").arg(act);
    }
    const QString jrn = tr[QStringLiteral("journal_text")].toString().trimmed();
    if (!jrn.isEmpty()) {
        notes << QStringLiteral("Journal Entry Added: %1").arg(jrn);
    }

    if (tr[QStringLiteral("exit")].toBool()) {
        m_playPrompt->setText(QStringLiteral("[Conversation Ended]\n\n(Click 'Restart State 0' or pick a state in the tree to test again.)"));
        m_playMeta->setText(notes.join(QStringLiteral("\n")));
        m_playReplies->clear();
        return;
    }

    const QString nextDlg = tr[QStringLiteral("next_dlg")].toString().trimmed();
    const int nextState = tr[QStringLiteral("next_state")].toInt();
    if (!nextDlg.isEmpty() && nextDlg.compare(m_currentName.section(QLatin1Char('.'), 0, 0), Qt::CaseInsensitive) != 0) {
        m_playPrompt->setText(QStringLiteral("[External Transition -> %1.DLG State %2]\n\nOpen %1.DLG from the Dialog dropdown to continue testing that file.")
                                  .arg(nextDlg)
                                  .arg(nextState));
        m_playMeta->setText(notes.join(QStringLiteral("\n")));
        m_playReplies->clear();
        return;
    }

    updatePlaytester(nextState, notes.join(QStringLiteral("\n")));
}
