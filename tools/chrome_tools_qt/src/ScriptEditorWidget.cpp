/**
 * @file ScriptEditorWidget.cpp
 * @brief Qt6 BAF/BCS GameScript & Python GUIScript Editor with Live Autocomplete, Calltips, and Visual Event Builder.
 */

#include "ScriptEditorWidget.h"

#include <QAbstractItemView>
#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QCompleter>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFont>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QInputDialog>
#include <QJsonArray>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QRegularExpression>
#include <QScrollBar>
#include <QSizePolicy>
#include <QSpinBox>
#include <QSplitter>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QStringListModel>
#include <QTextBrowser>
#include <QTextCharFormat>
#include <QTextCursor>
#include <QTimer>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>

#include <functional>

ScriptHighlighter::ScriptHighlighter(QTextDocument* doc)
    : QSyntaxHighlighter(doc)
{
}

void ScriptHighlighter::highlightBlock(const QString& text)
{
    QTextCharFormat kwFmt;
    kwFmt.setForeground(QColor(115, 175, 245));
    kwFmt.setFontWeight(QFont::Bold);

    static const QRegularExpression kwRx(
        QStringLiteral("\\b(IF|THEN|END|RESPONSE|def|import|from|return|if|elif|else|for|in|while|try|except|GemRB|ScenePlate|ProjectConfig|UIControls|Btn|Lbl|build_buttons_from_array|build_labels_from_array|True|False|None)\\b"));
    auto it = kwRx.globalMatch(text);
    while (it.hasNext()) {
        auto m = it.next();
        setFormat(m.capturedStart(), m.capturedLength(), kwFmt);
    }

    QTextCharFormat strFmt;
    strFmt.setForeground(QColor(168, 214, 134));
    static const QRegularExpression strRx(QStringLiteral("\"[^\"]*\"|'[^']*'"));
    auto sit = strRx.globalMatch(text);
    while (sit.hasNext()) {
        auto m = sit.next();
        setFormat(m.capturedStart(), m.capturedLength(), strFmt);
    }

    QTextCharFormat numFmt;
    numFmt.setForeground(QColor(235, 185, 115));
    static const QRegularExpression numRx(QStringLiteral("\\b(0x[0-9a-fA-F]+|\\d+)\\b"));
    auto nit = numRx.globalMatch(text);
    while (nit.hasNext()) {
        auto m = nit.next();
        setFormat(m.capturedStart(), m.capturedLength(), numFmt);
    }

    QTextCharFormat comFmt;
    comFmt.setForeground(QColor(118, 128, 145));
    comFmt.setFontItalic(true);
    static const QRegularExpression comRx(QStringLiteral("(//|#).*$"));
    auto cm = comRx.match(text);
    if (cm.hasMatch()) {
        setFormat(cm.capturedStart(), cm.capturedLength(), comFmt);
    }
}

class ScriptEditorWidget::CodeEditor : public QPlainTextEdit {
public:
    explicit CodeEditor(ScriptEditorWidget* owner, QWidget* parent = nullptr)
        : QPlainTextEdit(parent)
        , m_owner(owner)
    {
    }

    void setCompleter(QCompleter* comp)
    {
        if (m_comp) {
            disconnect(m_comp, nullptr, this, nullptr);
        }
        m_comp = comp;
        if (!m_comp) return;
        m_comp->setWidget(this);
        m_comp->setCompletionMode(QCompleter::PopupCompletion);
        m_comp->setCaseSensitivity(Qt::CaseInsensitive);
        connect(m_comp, QOverload<const QString&>::of(&QCompleter::activated), this, [this](const QString& completion) {
            insertCompletion(completion);
        });
    }

protected:
    void contextMenuEvent(QContextMenuEvent* ev) override
    {
        QMenu* menu = createStandardContextMenu();
        menu->addSeparator();
        QAction* jumpAct = menu->addAction(QStringLiteral("Open Symbol in Editor"));
        connect(jumpAct, &QAction::triggered, m_owner, &ScriptEditorWidget::onOpenSymbolAtCursor);
        QAction* evAct = menu->addAction(QStringLiteral("Visual Event Builder..."));
        connect(evAct, &QAction::triggered, m_owner, [this]() { m_owner->openVisualEventBuilder(); });
        menu->exec(ev->globalPos());
        delete menu;
    }

    void keyPressEvent(QKeyEvent* ev) override
    {
        if (m_comp && m_comp->popup()->isVisible()) {
            switch (ev->key()) {
            case Qt::Key_Enter:
            case Qt::Key_Return:
            case Qt::Key_Escape:
            case Qt::Key_Tab:
            case Qt::Key_Backtab:
                ev->ignore();
                return;
            default:
                break;
            }
        }

        const bool isShortcut = (ev->modifiers().testFlag(Qt::ControlModifier) && ev->key() == Qt::Key_Space);
        if (!isShortcut) {
            QPlainTextEdit::keyPressEvent(ev);
        }

        const bool ctrlOrShift = ev->modifiers().testFlag(Qt::ControlModifier) || ev->modifiers().testFlag(Qt::ShiftModifier);
        if (!m_comp || (ctrlOrShift && ev->text().isEmpty() && !isShortcut)) {
            return;
        }

        QTextCursor tc = textCursor();
        const QString lineLeft = tc.block().text().left(tc.positionInBlock());
        static const QRegularExpression wordRx(QStringLiteral("([A-Za-z_\\.][A-Za-z0-9_\\.]*|[A-Za-z0-9_]*)$"));
        const QRegularExpressionMatch wm = wordRx.match(lineLeft);
        const QString prefix = wm.hasMatch() ? wm.captured(1) : QString();

        const bool triggerQuote = (ev->text() == QStringLiteral("\""));
        const bool triggerDot = (ev->text() == QStringLiteral("."));
        if (!isShortcut && !triggerQuote && !triggerDot && prefix.length() < 2) {
            m_comp->popup()->hide();
            return;
        }

        QStringList custom = m_owner->contextCompletionsForPrefix(lineLeft, prefix);
        if (!custom.isEmpty()) {
            if (auto* model = qobject_cast<QStringListModel*>(m_comp->model())) {
                model->setStringList(custom);
            }
            m_comp->setCompletionPrefix(lineLeft.endsWith(QLatin1Char('"')) ? QString() : prefix);
        } else {
            m_owner->rebuildCompleterWords();
            m_comp->setCompletionPrefix(prefix);
        }

        if (m_comp->completionCount() == 0) {
            m_comp->popup()->hide();
            return;
        }

        m_comp->popup()->setCurrentIndex(m_comp->completionModel()->index(0, 0));
        QRect cr = cursorRect();
        cr.setWidth(m_comp->popup()->sizeHintForColumn(0) + m_comp->popup()->verticalScrollBar()->sizeHint().width() + 24);
        m_comp->complete(cr);
    }

private:
    void insertCompletion(const QString& completion)
    {
        if (!m_comp || m_comp->widget() != this) return;
        QTextCursor tc = textCursor();
        QString text = completion;
        // Strip annotation tag like " [Variable]" if present
        const int spIdx = text.indexOf(QStringLiteral("  ["));
        if (spIdx > 0) text = text.left(spIdx);
        const int extra = text.length() - m_comp->completionPrefix().length();
        tc.movePosition(QTextCursor::Left);
        tc.movePosition(QTextCursor::EndOfWord);
        if (m_comp->completionPrefix().contains(QLatin1Char('.'))) {
            const int dotPos = text.indexOf(QLatin1Char('.'));
            if (dotPos >= 0 && m_comp->completionPrefix().startsWith(text.left(dotPos + 1), Qt::CaseInsensitive)) {
                tc = textCursor();
                tc.movePosition(QTextCursor::Left, QTextCursor::KeepAnchor, m_comp->completionPrefix().length());
                tc.removeSelectedText();
                tc.insertText(text);
                setTextCursor(tc);
                return;
            }
        }
        if (m_comp->completionPrefix().isEmpty()) {
            tc = textCursor();
            tc.insertText(text);
        } else if (extra > 0) {
            tc.insertText(text.right(extra));
        } else {
            tc = textCursor();
            tc.movePosition(QTextCursor::StartOfWord, QTextCursor::MoveAnchor);
            tc.movePosition(QTextCursor::EndOfWord, QTextCursor::KeepAnchor);
            tc.insertText(text);
        }
        setTextCursor(tc);
    }

    ScriptEditorWidget* m_owner;
    QCompleter* m_comp = nullptr;
};

ScriptEditorWidget::ScriptEditorWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
    , m_autoSaveTimer(new QTimer(this))
{
    m_autoSaveTimer->setSingleShot(true);
    m_autoSaveTimer->setInterval(550);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &ScriptEditorWidget::saveAndCompile);

    auto* rootLay = new QVBoxLayout(this);
    rootLay->setContentsMargins(6, 6, 6, 6);
    rootLay->setSpacing(6);

    auto* bar = new QHBoxLayout();
    bar->setSpacing(4);
    bar->addWidget(new QLabel(QStringLiteral("Script:"), this));
    m_scriptCombo = new QComboBox(this);
    m_scriptCombo->setMinimumWidth(145);
    m_scriptCombo->setMaximumWidth(250);
    m_scriptCombo->setMaxVisibleItems(24);
    m_scriptCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    bar->addWidget(m_scriptCombo);

    auto* newMenuBtn = new QToolButton(this);
    newMenuBtn->setText(QStringLiteral("New"));
    newMenuBtn->setPopupMode(QToolButton::InstantPopup);
    auto* newMenu = new QMenu(newMenuBtn);
    auto* actNewBaf = newMenu->addAction(QStringLiteral("New BAF GameScript..."));
    auto* actNewGui = newMenu->addAction(QStringLiteral("New Python GUIScript..."));
    auto* actWiz = newMenu->addAction(QStringLiteral("Script Wizard..."));
    newMenuBtn->setMenu(newMenu);

    auto* evBtn = new QPushButton(QStringLiteral("Event Builder..."), this);
    auto* scriptToolsBtn = new QToolButton(this);
    scriptToolsBtn->setText(QStringLiteral("Tools"));
    scriptToolsBtn->setPopupMode(QToolButton::InstantPopup);
    auto* scriptToolsMenu = new QMenu(scriptToolsBtn);
    auto* actOpenSym = scriptToolsMenu->addAction(QStringLiteral("Open Symbol at Cursor"));
    auto* actVal = scriptToolsMenu->addAction(QStringLiteral("Validate Syntax"));
    scriptToolsBtn->setMenu(scriptToolsMenu);

    auto* saveBtn = new QPushButton(QStringLiteral("Save && Compile"), this);

    m_validationLabel = new QLabel(QStringLiteral("Ready"), this);
    m_validationLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_validationLabel->setStyleSheet(QStringLiteral("color: #a0a0a0; padding: 0 6px;"));

    bar->addWidget(newMenuBtn);
    bar->addWidget(evBtn);
    bar->addWidget(scriptToolsBtn);
    bar->addWidget(m_validationLabel, 1);
    bar->addWidget(saveBtn);
    rootLay->addLayout(bar);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    auto* codeBox = new QGroupBox(QStringLiteral("Script Source (Ctrl+Space for Autocomplete)"), splitter);
    codeBox->setMinimumWidth(200);
    auto* codeLay = new QVBoxLayout(codeBox);

    m_calltipLabel = new QLabel(codeBox);
    m_calltipLabel->setWordWrap(true);
    m_calltipLabel->setVisible(false);
    m_calltipLabel->setStyleSheet(QStringLiteral("background:#1e2430; color:#b8d4f4; padding:4px 8px; border:1px solid #354155; border-radius:3px; font-family:monospace; font-size:11px;"));
    codeLay->addWidget(m_calltipLabel);

    m_editor = new CodeEditor(this, codeBox);
    QFont mono(QStringLiteral("Monospace"), 10);
    mono.setStyleHint(QFont::TypeWriter);
    m_editor->setFont(mono);
    m_editor->setTabStopDistance(28);
    new ScriptHighlighter(m_editor->document());

    m_compModel = new QStringListModel(this);
    m_completer = new QCompleter(m_compModel, this);
    m_editor->setCompleter(m_completer);

    codeLay->addWidget(m_editor, 1);

    auto* refBox = new QGroupBox(QStringLiteral("IDS / Effect / GemRB API && Symbols Reference"), splitter);
    refBox->setMinimumWidth(180);
    auto* refLay = new QVBoxLayout(refBox);

    auto* filterRow = new QHBoxLayout();
    m_catCombo = new QComboBox(refBox);
    m_catCombo->addItem(QStringLiteral("All Categories"), QStringLiteral("All"));
    m_catCombo->addItem(QStringLiteral("BAF Action"), QStringLiteral("BAF Action"));
    m_catCombo->addItem(QStringLiteral("BAF Trigger"), QStringLiteral("BAF Trigger"));
    m_catCombo->addItem(QStringLiteral("Object Specifier"), QStringLiteral("Object Specifier"));
    m_catCombo->addItem(QStringLiteral("Effect Opcode"), QStringLiteral("Effect Opcode"));
    m_catCombo->addItem(QStringLiteral("GemRB Python API"), QStringLiteral("GemRB Python API"));

    m_idsSearch = new QLineEdit(refBox);
    m_idsSearch->setPlaceholderText(QStringLiteral("Search function, opcode, param, or description..."));
    filterRow->addWidget(m_catCombo);
    filterRow->addWidget(m_idsSearch, 1);
    refLay->addLayout(filterRow);

    auto* refSplit = new QSplitter(Qt::Vertical, refBox);

    m_idsTree = new QTreeWidget(refSplit);
    m_idsTree->setColumnCount(3);
    m_idsTree->setHeaderLabels({QStringLiteral("Symbol / Prototype"), QStringLiteral("Category"), QStringLiteral("Opcode / ID")});
    m_idsTree->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_idsTree->header()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_idsTree->header()->setSectionResizeMode(2, QHeaderView::ResizeToContents);

    auto* docWidget = new QWidget(refSplit);
    auto* docLay = new QVBoxLayout(docWidget);
    docLay->setContentsMargins(0, 4, 0, 0);
    auto* docHdr = new QHBoxLayout();
    docHdr->addWidget(new QLabel(QStringLiteral("Function & Signature Documentation Inspector"), docWidget), 1);
    auto* insertBtn = new QPushButton(QStringLiteral("Insert at Cursor"), docWidget);
    docHdr->addWidget(insertBtn);
    docLay->addLayout(docHdr);

    m_docView = new QTextBrowser(docWidget);
    m_docView->setMinimumHeight(90);
    m_docView->setHtml(QStringLiteral(
        "<p style='color:#a0a0a0'>Select any BAF Action, Trigger, Object Specifier, Effect Opcode, "
        "or GemRB Python API call above to view its full prototype, parameters, flags, and documentation. "
        "Double-click any entry or click <b>Insert at Cursor</b> to paste its call template.</p>"));
    docLay->addWidget(m_docView, 1);

    refSplit->addWidget(m_idsTree);
    refSplit->addWidget(docWidget);
    refSplit->setStretchFactor(0, 3);
    refSplit->setStretchFactor(1, 2);
    refLay->addWidget(refSplit, 1);

    splitter->addWidget(codeBox);
    splitter->addWidget(refBox);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);
    rootLay->addWidget(splitter, 1);

    connect(m_scriptCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ScriptEditorWidget::onScriptSelected);
    connect(actNewBaf, &QAction::triggered, this, [this]() { onNewScript(QStringLiteral("baf")); });
    connect(actNewGui, &QAction::triggered, this, [this]() { onNewScript(QStringLiteral("gui")); });
    connect(evBtn, &QPushButton::clicked, this, [this]() { openVisualEventBuilder(); });
    connect(actWiz, &QAction::triggered, this, &ScriptEditorWidget::scriptWizardRequested);
    connect(actOpenSym, &QAction::triggered, this, &ScriptEditorWidget::onOpenSymbolAtCursor);
    connect(actVal, &QAction::triggered, this, &ScriptEditorWidget::validateSyntax);
    connect(saveBtn, &QPushButton::clicked, this, &ScriptEditorWidget::saveAndCompile);

    connect(m_editor, &QPlainTextEdit::cursorPositionChanged, this, &ScriptEditorWidget::onCursorMoved);
    connect(m_editor, &QPlainTextEdit::textChanged, this, &ScriptEditorWidget::scheduleAutoSave);

    connect(m_catCombo, &QComboBox::currentIndexChanged, this, &ScriptEditorWidget::onFilterCatalog);
    connect(m_idsSearch, &QLineEdit::textChanged, this, &ScriptEditorWidget::onFilterCatalog);
    connect(m_idsTree, &QTreeWidget::itemSelectionChanged, this, &ScriptEditorWidget::onCatalogSelectionChanged);
    connect(m_idsTree, &QTreeWidget::itemDoubleClicked, this, &ScriptEditorWidget::onInsertSelectedCatalogEntry);
    connect(insertBtn, &QPushButton::clicked, this, &ScriptEditorWidget::onInsertSelectedCatalogEntry);
}

void ScriptEditorWidget::setAutoSaveEnabled(bool enabled) { m_autoSave = enabled; }

void ScriptEditorWidget::scheduleAutoSave()
{
    if (m_loading || m_currentPath.isEmpty()) return;
    m_dirty = true;
    if (m_autoSave) {
        m_autoSaveTimer->start();
    }
}

void ScriptEditorWidget::flushPendingEdits()
{
    m_autoSaveTimer->stop();
    if (m_dirty && !m_currentPath.isEmpty()) {
        saveAndCompile();
    }
}

bool ScriptEditorWidget::saveIfDirty()
{
    flushPendingEdits();
    return !m_dirty;
}

void ScriptEditorWidget::refreshList()
{
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("script_list"), {}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }

    const QString prevPath = m_currentPath;
    m_scriptCombo->blockSignals(true);
    auto* model = new QStandardItemModel(m_scriptCombo);
    int restoreIdx = -1;
    int firstValidIdx = -1;
    QString lastGroup;
    const QJsonArray scripts = res[QStringLiteral("scripts")].toArray();
    for (int i = 0; i < scripts.size(); ++i) {
        const QJsonObject sc = scripts[i].toObject();
        const QString grp = sc[QStringLiteral("group")].toString(QStringLiteral("Scripts"));
        if (grp != lastGroup) {
            lastGroup = grp;
            auto* hdr = new QStandardItem(QStringLiteral("── %1 ──").arg(grp));
            hdr->setFlags(Qt::NoItemFlags);
            QFont bf = hdr->font();
            bf.setBold(true);
            hdr->setFont(bf);
            hdr->setForeground(QBrush(QColor(143, 182, 232)));
            hdr->setBackground(QBrush(QColor(34, 41, 52)));
            model->appendRow(hdr);
        }
        auto* item = new QStandardItem(QStringLiteral("  %1").arg(sc[QStringLiteral("label")].toString()));
        item->setData(sc, Qt::UserRole);
        model->appendRow(item);
        const int rowIdx = model->rowCount() - 1;
        if (firstValidIdx < 0) {
            firstValidIdx = rowIdx;
        }
        if (!prevPath.isEmpty() && sc[QStringLiteral("path")].toString() == prevPath) {
            restoreIdx = rowIdx;
        }
    }
    m_scriptCombo->setModel(model);
    m_scriptCombo->blockSignals(false);

    m_projectSymbols = res[QStringLiteral("project_symbols")].toObject();
    m_catalogEntries.clear();
    m_symbolIndex.clear();
    const QJsonObject cat = res[QStringLiteral("catalog")].toObject();
    for (const QString& key : {QStringLiteral("actions"), QStringLiteral("triggers"),
                               QStringLiteral("objects"), QStringLiteral("effects"),
                               QStringLiteral("gemrb_api")}) {
        const QJsonArray arr = cat[key].toArray();
        m_catalogEntries.reserve(m_catalogEntries.size() + arr.size());
        for (const auto& v : arr) {
            QJsonObject e = v.toObject();
            const int idx = m_catalogEntries.size();
            m_catalogEntries.append(e);
            const QString nm = e[QStringLiteral("name")].toString().toLower();
            if (!nm.isEmpty() && !m_symbolIndex.contains(nm)) {
                m_symbolIndex[nm] = idx;
            }
        }
    }
    rebuildCatalogList();
    rebuildCompleterWords();

    if (m_scriptCombo->count() > 0) {
        const int targetIdx = restoreIdx >= 0 ? restoreIdx : firstValidIdx;
        if (targetIdx >= 0) {
            m_scriptCombo->setCurrentIndex(targetIdx);
            onScriptSelected(targetIdx);
        }
    }
}

void ScriptEditorWidget::rebuildCompleterWords()
{
    QStringList words;
    words.reserve(m_catalogEntries.size() + 160);
    for (const QJsonObject& e : m_catalogEntries) {
        const QString nm = e[QStringLiteral("name")].toString();
        if (!nm.isEmpty()) words << nm;
    }
    words << QStringLiteral("ScenePlate.SetPlate") << QStringLiteral("ScenePlate.ClearPlate")
          << QStringLiteral("ScenePlate.IsCinematicEnabled") << QStringLiteral("ProjectConfig.load_project_config")
          << QStringLiteral("ProjectConfig.get_ui_layout") << QStringLiteral("ProjectConfig.OpenOptionsWindow")
          << QStringLiteral("ProjectConfig.OpenGuideWindow")
          << QStringLiteral("Btn.SetVisible") << QStringLiteral("Btn.SetText") << QStringLiteral("Btn.SetDisabled")
          << QStringLiteral("Btn.OnPress") << QStringLiteral("Btn.Focus")
          << QStringLiteral("Btn.SetVisible.Guide") << QStringLiteral("Btn.SetVisible.Options")
          << QStringLiteral("Btn.SetVisible.Pause") << QStringLiteral("Btn.SetVisible.Map")
          << QStringLiteral("Btn.SetVisible.Center") << QStringLiteral("Btn.SetVisible.Inventory")
          << QStringLiteral("Btn.SetVisible.NewGame") << QStringLiteral("Btn.SetVisible.Quit")
          << QStringLiteral("Btn.SetVisible.Continue") << QStringLiteral("Btn.SetVisible.EndConversation")
          << QStringLiteral("Lbl.SetVisible") << QStringLiteral("Lbl.SetText")
          << QStringLiteral("Lbl.SetText.WorldHudStrip") << QStringLiteral("Lbl.SetText.SceneSpeaker")
          << QStringLiteral("Lbl.SetText.SceneGauges")
          << QStringLiteral("UIControls.Btn") << QStringLiteral("UIControls.Lbl")
          << QStringLiteral("UIControls.build_buttons_from_array") << QStringLiteral("UIControls.build_labels_from_array");

    auto addSyms = [&](const QString& key, const QString& tag) {
        for (const QJsonValue& v : m_projectSymbols.value(key).toArray()) {
            const QString s = v.toString();
            if (!s.isEmpty()) words << QStringLiteral("%1  [%2]").arg(s, tag);
        }
    };
    addSyms(QStringLiteral("areas"), QStringLiteral("Area"));
    addSyms(QStringLiteral("dialogs"), QStringLiteral("Dialog"));
    addSyms(QStringLiteral("creatures"), QStringLiteral("Creature"));
    addSyms(QStringLiteral("items"), QStringLiteral("Item"));
    addSyms(QStringLiteral("spells"), QStringLiteral("Spell"));
    addSyms(QStringLiteral("variables"), QStringLiteral("Variable"));
    addSyms(QStringLiteral("scene_plates"), QStringLiteral("ScenePlate"));
    words.removeDuplicates();
    m_compModel->setStringList(words);
}

QStringList ScriptEditorWidget::contextCompletionsForPrefix(const QString& lineLeft, const QString& prefix) const
{
    QStringList out;
    auto listTag = [&](const QString& key, const QString& tag) {
        for (const QJsonValue& v : m_projectSymbols.value(key).toArray()) {
            out << QStringLiteral("%1  [%2]").arg(v.toString(), tag);
        }
    };
    if (lineLeft.endsWith(QLatin1Char('"'))) {
        const QString low = lineLeft.toLower();
        if (low.contains(QStringLiteral("global(\"")) || low.contains(QStringLiteral("getvar(\"")) || low.contains(QStringLiteral("setvar(\""))) {
            listTag(QStringLiteral("variables"), QStringLiteral("Variable"));
        } else if (low.contains(QStringLiteral("startdialog")) || low.contains(QStringLiteral("dialogue("))) {
            listTag(QStringLiteral("dialogs"), QStringLiteral("Dialog"));
        } else if (low.contains(QStringLiteral("actionoverride(\"")) || low.contains(QStringLiteral("createcreature(\"")) || low.contains(QStringLiteral("dead(\""))) {
            listTag(QStringLiteral("creatures"), QStringLiteral("Creature"));
        } else if (low.contains(QStringLiteral("item")) || low.contains(QStringLiteral("giveitem"))) {
            listTag(QStringLiteral("items"), QStringLiteral("Item"));
        } else if (low.contains(QStringLiteral("spell")) || low.contains(QStringLiteral("forcespell"))) {
            listTag(QStringLiteral("spells"), QStringLiteral("Spell"));
        } else if (low.contains(QStringLiteral("area")) || low.contains(QStringLiteral("movebetween"))) {
            listTag(QStringLiteral("areas"), QStringLiteral("Area"));
        } else if (low.contains(QStringLiteral("setplate(\""))) {
            listTag(QStringLiteral("scene_plates"), QStringLiteral("ScenePlate"));
        }
    } else if (prefix.startsWith(QStringLiteral("GemRB."), Qt::CaseInsensitive)) {
        for (const QJsonObject& e : m_catalogEntries) {
            if (e[QStringLiteral("category")].toString() == QStringLiteral("GemRB Python API")) {
                out << e[QStringLiteral("name")].toString();
            }
        }
    } else if (prefix.startsWith(QStringLiteral("ScenePlate."), Qt::CaseInsensitive)) {
        out << QStringLiteral("ScenePlate.SetPlate") << QStringLiteral("ScenePlate.ClearPlate")
            << QStringLiteral("ScenePlate.ResolveScenePlate") << QStringLiteral("ScenePlate.IsCinematicEnabled");
    } else if (prefix.startsWith(QStringLiteral("Btn."), Qt::CaseInsensitive)) {
        static const QStringList btnMethods = {
            QStringLiteral("SetVisible"), QStringLiteral("SetText"), QStringLiteral("SetDisabled"),
            QStringLiteral("OnPress"), QStringLiteral("Focus")
        };
        static const QStringList btnKeys = {
            QStringLiteral("Guide"), QStringLiteral("Options"), QStringLiteral("Pause"),
            QStringLiteral("Map"), QStringLiteral("Center"), QStringLiteral("Inventory"),
            QStringLiteral("NewGame"), QStringLiteral("Quit"), QStringLiteral("Continue"),
            QStringLiteral("EndConversation")
        };
        const QStringList parts = prefix.split(QLatin1Char('.'));
        if (parts.size() >= 3) {
            const QString method = parts[1];
            for (const QString& key : btnKeys) {
                out << QStringLiteral("Btn.%1.%2").arg(method, key);
            }
        } else {
            for (const QString& m : btnMethods) {
                out << QStringLiteral("Btn.%1").arg(m);
                out << QStringLiteral("Btn.%1.Guide").arg(m);
            }
        }
    } else if (prefix.startsWith(QStringLiteral("Lbl."), Qt::CaseInsensitive)) {
        static const QStringList lblKeys = {
            QStringLiteral("WorldHudStrip"), QStringLiteral("SceneSpeaker"), QStringLiteral("SceneGauges"),
            QStringLiteral("TitleBadge"), QStringLiteral("TitleHeadline"), QStringLiteral("TitleSubtitle")
        };
        if (prefix.count(QLatin1Char('.')) >= 2) {
            const QString method = prefix.section(QLatin1Char('.'), 1, 1);
            for (const QString& key : lblKeys) {
                out << QStringLiteral("Lbl.%1.%2").arg(method, key);
            }
        } else {
            out << QStringLiteral("Lbl.SetText") << QStringLiteral("Lbl.SetVisible")
                << QStringLiteral("Lbl.SetText.WorldHudStrip") << QStringLiteral("Lbl.SetText.SceneSpeaker");
        }
    } else if (prefix.startsWith(QStringLiteral("UIControls."), Qt::CaseInsensitive)) {
        out << QStringLiteral("UIControls.Btn") << QStringLiteral("UIControls.Lbl")
            << QStringLiteral("UIControls.build_buttons_from_array")
            << QStringLiteral("UIControls.build_labels_from_array")
            << QStringLiteral("UIControls.apply_button_style");
    }
    return out;
}

void ScriptEditorWidget::onCursorMoved()
{
    QTextCursor tc = m_editor->textCursor();
    const QString line = tc.block().text();
    const int col = tc.positionInBlock();
    // Extract identifier under cursor
    int start = col;
    while (start > 0 && (line[start - 1].isLetterOrNumber() || line[start - 1] == QLatin1Char('_') || line[start - 1] == QLatin1Char('.'))) {
        --start;
    }
    int end = col;
    while (end < line.length() && (line[end].isLetterOrNumber() || line[end] == QLatin1Char('_') || line[end] == QLatin1Char('.'))) {
        ++end;
    }
    const QString sym = line.mid(start, end - start).trimmed();
    if (sym.isEmpty()) {
        m_calltipLabel->setVisible(false);
        return;
    }
    const QString low = sym.toLower();
    if (m_symbolIndex.contains(low)) {
        const QJsonObject& e = m_catalogEntries[m_symbolIndex[low]];
        const QString sig = e[QStringLiteral("signature")].toString(sym);
        const QString cat = e[QStringLiteral("category")].toString();
        const QString desc = e[QStringLiteral("description")].toString();
        m_calltipLabel->setText(QStringLiteral("[%1] %2 — %3").arg(cat, sig, desc));
        m_calltipLabel->setVisible(true);
        return;
    }
    if (low.startsWith(QStringLiteral("sceneplate."))) {
        m_calltipLabel->setText(QStringLiteral("[ScenePlate] SetPlate(resref) / ClearPlate() / IsCinematicEnabled() / ResolveScenePlate(info)"));
        m_calltipLabel->setVisible(true);
        return;
    }
    if (low.startsWith(QStringLiteral("btn.")) || low.startsWith(QStringLiteral("lbl."))) {
        m_calltipLabel->setText(QStringLiteral("[UIControls] Btn.<Method>.<ControlKey>(...) — e.g. Btn.SetVisible.Guide(False), Btn.SetText.Pause(\"PAUSE\")"));
        m_calltipLabel->setVisible(true);
        return;
    }
    const QString up = sym.toUpper();
    auto hasIn = [&](const QString& key) {
        for (const QJsonValue& v : m_projectSymbols.value(key).toArray()) {
            if (v.toString().compare(sym, Qt::CaseInsensitive) == 0) return true;
        }
        return false;
    };
    if (hasIn(QStringLiteral("areas"))) {
        m_calltipLabel->setText(QStringLiteral("[Project Area] %1.ARE").arg(up));
        m_calltipLabel->setVisible(true);
    } else if (hasIn(QStringLiteral("dialogs"))) {
        m_calltipLabel->setText(QStringLiteral("[Project Dialog] %1.DLG").arg(up));
        m_calltipLabel->setVisible(true);
    } else if (hasIn(QStringLiteral("creatures"))) {
        m_calltipLabel->setText(QStringLiteral("[Project Creature] %1").arg(sym));
        m_calltipLabel->setVisible(true);
    } else if (hasIn(QStringLiteral("items"))) {
        m_calltipLabel->setText(QStringLiteral("[Project Item] %1.ITM").arg(up));
        m_calltipLabel->setVisible(true);
    } else if (hasIn(QStringLiteral("spells"))) {
        m_calltipLabel->setText(QStringLiteral("[Project Spell] %1.SPL").arg(up));
        m_calltipLabel->setVisible(true);
    } else if (hasIn(QStringLiteral("variables"))) {
        m_calltipLabel->setText(QStringLiteral("[Global Variable] %1").arg(up));
        m_calltipLabel->setVisible(true);
    } else {
        m_calltipLabel->setVisible(false);
    }
}

void ScriptEditorWidget::onOpenSymbolAtCursor()
{
    QTextCursor tc = m_editor->textCursor();
    const QString line = tc.block().text();
    const int col = tc.positionInBlock();
    int start = col;
    while (start > 0 && (line[start - 1].isLetterOrNumber() || line[start - 1] == QLatin1Char('_'))) --start;
    int end = col;
    while (end < line.length() && (line[end].isLetterOrNumber() || line[end] == QLatin1Char('_'))) ++end;
    const QString sym = line.mid(start, end - start).trimmed();
    if (sym.isEmpty()) return;

    auto findMatch = [&](const QString& key) -> QString {
        for (const QJsonValue& v : m_projectSymbols.value(key).toArray()) {
            if (v.toString().compare(sym, Qt::CaseInsensitive) == 0) return v.toString();
        }
        return QString();
    };
    if (!findMatch(QStringLiteral("areas")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("area"), sym.toLower() + QStringLiteral(".are")); return; }
    if (!findMatch(QStringLiteral("dialogs")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("dialog"), sym.toLower() + QStringLiteral(".dlg")); return; }
    if (!findMatch(QStringLiteral("creatures")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("cre"), sym.toLower() + QStringLiteral(".cre")); return; }
    if (!findMatch(QStringLiteral("items")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("itm"), sym.toLower() + QStringLiteral(".itm")); return; }
    if (!findMatch(QStringLiteral("spells")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("spl"), sym.toLower() + QStringLiteral(".spl")); return; }
    if (!findMatch(QStringLiteral("scene_plates")).isEmpty()) { emit jumpToResourceRequested(QStringLiteral("asset"), sym.toLower() + QStringLiteral(".png")); return; }
    emit statusMessage(QStringLiteral("No matching Area, Dialog, Blueprint, or Asset found for '%1'.").arg(sym), true);
}

void ScriptEditorWidget::openVisualEventBuilder(const QString& targetScript)
{
    if (!targetScript.trimmed().isEmpty()) {
        const QString stem = targetScript.trimmed().toLower();
        bool found = false;
        for (int i = 0; i < m_scriptCombo->count(); ++i) {
            const QJsonObject sc = m_scriptCombo->itemData(i, Qt::UserRole).toJsonObject();
            if (sc.isEmpty()) continue;
            const QString lbl = sc[QStringLiteral("label")].toString().toLower();
            if (lbl == stem || lbl == stem + QStringLiteral(".baf") || lbl == stem + QStringLiteral(".bcs")) {
                m_scriptCombo->setCurrentIndex(i);
                found = true;
                break;
            }
        }
        if (!found) {
            QString err;
            m_bridge->call(QStringLiteral("script_new"), {{QStringLiteral("name"), stem}, {QStringLiteral("type"), QStringLiteral("baf")}}, &err);
            refreshList();
            loadByName(stem);
        }
    }

    QDialog dlg(this);
    dlg.setWindowTitle(QStringLiteral("Visual Condition -> Action Event Builder"));
    dlg.resize(620, 440);
    auto* lay = new QVBoxLayout(&dlg);
    auto* form = new QFormLayout();

    auto* condCombo = new QComboBox(&dlg);
    condCombo->addItem(QStringLiteral("Party Enters Trigger  [Entered([ANYONE])]"), QStringLiteral("entered"));
    condCombo->addItem(QStringLiteral("Object / Trigger Clicked  [Clicked([ANYONE])]"), QStringLiteral("clicked"));
    condCombo->addItem(QStringLiteral("Global Variable == Value  [Global(VAR,GLOBAL,N)]"), QStringLiteral("global_eq"));
    condCombo->addItem(QStringLiteral("Global Variable >= Value  [GlobalGT(VAR,GLOBAL,N-1)]"), QStringLiteral("global_ge"));
    condCombo->addItem(QStringLiteral("Party Has Item  [PartyHasItem(ITM)]"), QStringLiteral("has_item"));
    condCombo->addItem(QStringLiteral("On Area Creation  [OnCreation()]"), QStringLiteral("on_create"));
    condCombo->addItem(QStringLiteral("Creature Dead  [Dead(CRE)]"), QStringLiteral("dead"));
    condCombo->addItem(QStringLiteral("Always True  [True()]"), QStringLiteral("true"));

    auto* condArgCombo = new QComboBox(&dlg);
    condArgCombo->setEditable(true);
    auto* condValSpin = new QSpinBox(&dlg);
    condValSpin->setRange(-9999, 9999);
    condValSpin->setValue(1);

    auto* actCombo = new QComboBox(&dlg);
    actCombo->addItem(QStringLiteral("Start Dialog with NPC"), QStringLiteral("start_dlg"));
    actCombo->addItem(QStringLiteral("Set Global Variable"), QStringLiteral("set_global"));
    actCombo->addItem(QStringLiteral("Switch Scene Plate (SCENE_PLATE_ID)"), QStringLiteral("set_plate"));
    actCombo->addItem(QStringLiteral("Give Item to Player"), QStringLiteral("give_item"));
    actCombo->addItem(QStringLiteral("Spawn Creature at Point"), QStringLiteral("spawn_cre"));
    actCombo->addItem(QStringLiteral("Teleport Party to Area"), QStringLiteral("teleport"));
    actCombo->addItem(QStringLiteral("Display Floating Text"), QStringLiteral("float_txt"));
    actCombo->addItem(QStringLiteral("Award Experience (XP)"), QStringLiteral("add_xp"));

    auto* actTargetCombo = new QComboBox(&dlg);
    actTargetCombo->setEditable(true);
    auto* actExtraEdit = new QLineEdit(&dlg);
    actExtraEdit->setPlaceholderText(QStringLiteral("Dialog / Coordinates [400.300] / Text..."));
    auto* actValSpin = new QSpinBox(&dlg);
    actValSpin->setRange(-99999, 99999);
    actValSpin->setValue(1);

    auto* preview = new QPlainTextEdit(&dlg);
    preview->setReadOnly(true);
    preview->setMaximumHeight(130);

    auto populateArgs = [&]() {
        const QString c = condCombo->currentData().toString();
        condArgCombo->clear();
        if (c.startsWith(QStringLiteral("global"))) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("variables")).toArray()) condArgCombo->addItem(v.toString());
        } else if (c == QStringLiteral("has_item")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("items")).toArray()) condArgCombo->addItem(v.toString());
        } else if (c == QStringLiteral("dead")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("creatures")).toArray()) condArgCombo->addItem(v.toString());
        }

        const QString a = actCombo->currentData().toString();
        actTargetCombo->clear();
        if (a == QStringLiteral("start_dlg") || a == QStringLiteral("spawn_cre")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("creatures")).toArray()) actTargetCombo->addItem(v.toString());
            if (a == QStringLiteral("start_dlg")) {
                const QJsonArray dlgs = m_projectSymbols.value(QStringLiteral("dialogs")).toArray();
                if (!dlgs.isEmpty() && actExtraEdit->text().isEmpty()) actExtraEdit->setText(dlgs[0].toString());
            } else if (actExtraEdit->text().isEmpty()) {
                actExtraEdit->setText(QStringLiteral("[400.300]"));
            }
        } else if (a == QStringLiteral("set_global")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("variables")).toArray()) actTargetCombo->addItem(v.toString());
        } else if (a == QStringLiteral("give_item")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("items")).toArray()) actTargetCombo->addItem(v.toString());
        } else if (a == QStringLiteral("teleport")) {
            for (const QJsonValue& v : m_projectSymbols.value(QStringLiteral("areas")).toArray()) actTargetCombo->addItem(v.toString());
            if (actExtraEdit->text().isEmpty()) actExtraEdit->setText(QStringLiteral("[400.300]"));
        }
    };

    auto updatePreview = [&]() {
        const QString c = condCombo->currentData().toString();
        const QString carg = condArgCombo->currentText().trimmed();
        const int cval = condValSpin->value();
        QString condLine = QStringLiteral("  True()");
        if (c == QStringLiteral("entered")) condLine = QStringLiteral("  Entered([ANYONE])");
        else if (c == QStringLiteral("clicked")) condLine = QStringLiteral("  Clicked([ANYONE])");
        else if (c == QStringLiteral("global_eq")) condLine = QStringLiteral("  Global(\"%1\",\"GLOBAL\",%2)").arg(carg.isEmpty() ? QStringLiteral("EVENT_DONE") : carg).arg(cval);
        else if (c == QStringLiteral("global_ge")) condLine = QStringLiteral("  GlobalGT(\"%1\",\"GLOBAL\",%2)").arg(carg.isEmpty() ? QStringLiteral("EVENT_DONE") : carg).arg(cval - 1);
        else if (c == QStringLiteral("has_item")) condLine = QStringLiteral("  PartyHasItem(\"%1\")").arg(carg);
        else if (c == QStringLiteral("on_create")) condLine = QStringLiteral("  OnCreation()");
        else if (c == QStringLiteral("dead")) condLine = QStringLiteral("  Dead(\"%1\")").arg(carg);

        const QString a = actCombo->currentData().toString();
        const QString targ = actTargetCombo->currentText().trimmed();
        const QString extra = actExtraEdit->text().trimmed();
        const int aval = actValSpin->value();
        QString actLine;
        if (a == QStringLiteral("start_dlg")) {
            const QString dlgR = extra.isEmpty() ? targ.toUpper() : extra.toUpper();
            actLine = QStringLiteral("    ActionOverride(\"%1\",StartDialogOverride(\"%2\",Player1,0,0,0))").arg(targ.isEmpty() ? QStringLiteral("npc01") : targ, dlgR);
        } else if (a == QStringLiteral("set_global")) {
            actLine = QStringLiteral("    SetGlobal(\"%1\",\"GLOBAL\",%2)").arg(targ.isEmpty() ? QStringLiteral("EVENT_DONE") : targ.toUpper()).arg(aval);
        } else if (a == QStringLiteral("set_plate")) {
            actLine = QStringLiteral("    SetGlobal(\"SCENE_PLATE_ID\",\"GLOBAL\",%1)").arg(aval);
        } else if (a == QStringLiteral("give_item")) {
            actLine = QStringLiteral("    GiveItemCreate(\"%1\",Player1,%2,0,0)").arg(targ.toUpper()).arg(qMax(1, aval));
        } else if (a == QStringLiteral("spawn_cre")) {
            actLine = QStringLiteral("    CreateCreature(\"%1\",%2,0)").arg(targ.toUpper(), extra.isEmpty() ? QStringLiteral("[400.300]") : extra);
        } else if (a == QStringLiteral("teleport")) {
            actLine = QStringLiteral("    MoveBetweenAreas(\"%1\",%2,0)").arg(targ.toUpper(), extra.isEmpty() ? QStringLiteral("[400.300]") : extra);
        } else if (a == QStringLiteral("float_txt")) {
            actLine = QStringLiteral("    DisplayStringHead(Myself,\"%1\")").arg(extra.isEmpty() ? QStringLiteral("Something happens...") : extra);
        } else if (a == QStringLiteral("add_xp")) {
            actLine = QStringLiteral("    AddXPObject(Player1,%1)").arg(qMax(1, aval));
        }

        preview->setPlainText(QStringLiteral("IF\n%1\nTHEN\n  RESPONSE #100\n%2\nEND\n").arg(condLine, actLine));
    };

    form->addRow(QStringLiteral("When (Trigger):"), condCombo);
    form->addRow(QStringLiteral("Trigger Target / Var:"), condArgCombo);
    form->addRow(QStringLiteral("Trigger Value:"), condValSpin);
    form->addRow(QStringLiteral("Then (Action):"), actCombo);
    form->addRow(QStringLiteral("Action Target / Var:"), actTargetCombo);
    form->addRow(QStringLiteral("Action Extra / Dialog:"), actExtraEdit);
    form->addRow(QStringLiteral("Action Number / ID:"), actValSpin);
    lay->addLayout(form);
    lay->addWidget(new QLabel(QStringLiteral("Generated BAF Script Block:"), &dlg));
    lay->addWidget(preview, 1);

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    btns->button(QDialogButtonBox::Ok)->setText(QStringLiteral("Insert && Compile"));
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    lay->addWidget(btns);

    connect(condCombo, &QComboBox::currentIndexChanged, &dlg, [&]() { populateArgs(); updatePreview(); });
    connect(actCombo, &QComboBox::currentIndexChanged, &dlg, [&]() { populateArgs(); updatePreview(); });
    connect(condArgCombo, &QComboBox::currentTextChanged, &dlg, updatePreview);
    connect(actTargetCombo, &QComboBox::currentTextChanged, &dlg, updatePreview);
    connect(actExtraEdit, &QLineEdit::textChanged, &dlg, updatePreview);
    connect(condValSpin, QOverload<int>::of(&QSpinBox::valueChanged), &dlg, updatePreview);
    connect(actValSpin, QOverload<int>::of(&QSpinBox::valueChanged), &dlg, updatePreview);

    populateArgs();
    updatePreview();

    if (dlg.exec() == QDialog::Accepted) {
        if (m_currentKind != QStringLiteral("baf") && m_currentKind != QStringLiteral("bcs")) {
            emit statusMessage(QStringLiteral("Select or create a .BAF script before inserting a BAF event block."), true);
            return;
        }
        const QString cur = m_editor->toPlainText();
        const QString block = preview->toPlainText();
        m_editor->setPlainText(cur.trimmed().isEmpty() ? block : (cur.trimmed() + QStringLiteral("\n\n") + block));
        saveAndCompile();
    }
}

void ScriptEditorWidget::rebuildCatalogList()
{
    const QString catFilter = m_catCombo->currentData().toString();
    const QString needle = m_idsSearch->text().trimmed().toLower();

    m_idsTree->setUpdatesEnabled(false);
    m_idsTree->clear();

    QList<QTreeWidgetItem*> batch;
    for (int i = 0; i < m_catalogEntries.size(); ++i) {
        const QJsonObject& e = m_catalogEntries[i];
        const QString cat = e[QStringLiteral("category")].toString();
        if (catFilter != QStringLiteral("All") && cat != catFilter) continue;
        const QString name = e[QStringLiteral("name")].toString();
        const QString sig = e[QStringLiteral("signature")].toString();
        const QString op = e[QStringLiteral("opcode")].toString();
        const QString desc = e[QStringLiteral("description")].toString();
        if (!needle.isEmpty() &&
            !name.toLower().contains(needle) &&
            !sig.toLower().contains(needle) &&
            !op.toLower().contains(needle) &&
            !desc.toLower().contains(needle)) {
            continue;
        }
        auto* item = new QTreeWidgetItem();
        item->setText(0, sig.isEmpty() ? name : sig);
        item->setText(1, cat);
        item->setText(2, op);
        item->setData(0, Qt::UserRole, i);
        batch.append(item);
    }
    m_idsTree->addTopLevelItems(batch);
    m_idsTree->setUpdatesEnabled(true);
}

void ScriptEditorWidget::loadByName(const QString& name)
{
    const QString key = name.trimmed().toLower();
    for (int i = 0; i < m_scriptCombo->count(); ++i) {
        const QJsonObject sc = m_scriptCombo->itemData(i, Qt::UserRole).toJsonObject();
        if (sc.isEmpty()) continue;
        const QString lbl = sc[QStringLiteral("label")].toString().toLower();
        if (lbl == key || lbl == (key + QStringLiteral(".baf")) ||
            lbl == (key + QStringLiteral(".bcs")) || lbl == (key + QStringLiteral(".py"))) {
            m_scriptCombo->setCurrentIndex(i);
            return;
        }
    }
    emit statusMessage(QStringLiteral("Script '%1' not found in list.").arg(name), true);
}

void ScriptEditorWidget::onScriptSelected(int idx)
{
    if (idx < 0) return;
    const QJsonObject sc = m_scriptCombo->itemData(idx, Qt::UserRole).toJsonObject();
    if (sc.isEmpty()) return;
    const QString targetPath = sc[QStringLiteral("path")].toString();
    if (m_dirty && !m_loading && !m_currentPath.isEmpty() && targetPath != m_currentPath) {
        saveAndCompile();
    }
    m_loading = true;
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("script_load"),
        {{QStringLiteral("kind"), sc[QStringLiteral("kind")].toString()},
         {QStringLiteral("path"), targetPath}},
        &err);
    if (!err.isEmpty()) {
        m_loading = false;
        emit statusMessage(err, true);
        return;
    }
    m_currentKind = res[QStringLiteral("kind")].toString();
    m_currentPath = res[QStringLiteral("path")].toString();
    m_editor->setPlainText(res[QStringLiteral("text")].toString());
    m_dirty = false;
    m_loading = false;
    m_validationLabel->setText(QStringLiteral("Loaded %1 (%2)").arg(sc[QStringLiteral("label")].toString(), m_currentKind.toUpper()));
    m_validationLabel->setStyleSheet(QStringLiteral("color: #a0a0a0; padding: 0 6px;"));
}

void ScriptEditorWidget::validateSyntax()
{
    if (m_currentPath.isEmpty()) return;
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("script_validate"),
        {{QStringLiteral("kind"), m_currentKind},
         {QStringLiteral("path"), m_currentPath},
         {QStringLiteral("text"), m_editor->toPlainText()}},
        &err);
    if (!err.isEmpty()) {
        m_validationLabel->setText(QStringLiteral("Syntax Error"));
        m_validationLabel->setStyleSheet(QStringLiteral("color: #f07b7b; font-weight: 600; padding: 0 8px;"));
        emit statusMessage(err, true);
        return;
    }
    const QString msg = res[QStringLiteral("msg")].toString();
    m_validationLabel->setText(msg);
    m_validationLabel->setStyleSheet(QStringLiteral("color: #8fd18b; font-weight: 600; padding: 0 8px;"));
    emit statusMessage(msg);
}

void ScriptEditorWidget::saveAndCompile()
{
    m_autoSaveTimer->stop();
    if (m_currentPath.isEmpty()) {
        m_dirty = false;
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("script_save"),
        {{QStringLiteral("kind"), m_currentKind},
         {QStringLiteral("path"), m_currentPath},
         {QStringLiteral("text"), m_editor->toPlainText()}},
        &err);
    if (!err.isEmpty()) {
        m_validationLabel->setText(QStringLiteral("Compile Failed"));
        m_validationLabel->setStyleSheet(QStringLiteral("color: #f07b7b; font-weight: 600; padding: 0 6px;"));
        emit statusMessage(err, true);
        return;
    }
    m_dirty = false;
    const QString msg = res[QStringLiteral("msg")].toString();
    m_validationLabel->setText(msg);
    m_validationLabel->setStyleSheet(QStringLiteral("color: #8fd18b; font-weight: 600; padding: 0 6px;"));
    emit statusMessage(msg);
}

void ScriptEditorWidget::onNewScript(const QString& type)
{
    bool ok = false;
    const QString label = (type == QStringLiteral("gui"))
        ? QStringLiteral("New GUIScript name (e.g. CustomHud):")
        : QStringLiteral("New BAF Script ResRef (max 8 chars, e.g. guard02):");
    const QString name = QInputDialog::getText(
        this, QStringLiteral("New Script"), label, QLineEdit::Normal,
        (type == QStringLiteral("gui")) ? QStringLiteral("CustomHud") : QStringLiteral("newscr"), &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("script_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("type"), type}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshList();
    loadByName(res[QStringLiteral("label")].toString());
}

void ScriptEditorWidget::onFilterCatalog() { rebuildCatalogList(); }

void ScriptEditorWidget::onCatalogSelectionChanged()
{
    auto* item = m_idsTree->currentItem();
    if (!item) return;
    const int idx = item->data(0, Qt::UserRole).toInt();
    if (idx < 0 || idx >= m_catalogEntries.size()) return;
    const QJsonObject& e = m_catalogEntries[idx];
    const QString name = e[QStringLiteral("name")].toString().toHtmlEscaped();
    const QString cat = e[QStringLiteral("category")].toString().toHtmlEscaped();
    const QString opcode = e[QStringLiteral("opcode")].toString().toHtmlEscaped();
    const QString flags = e[QStringLiteral("flags")].toString().toHtmlEscaped();
    const QString sig = e[QStringLiteral("signature")].toString().toHtmlEscaped();
    const QString ret = e[QStringLiteral("returns")].toString().toHtmlEscaped();
    const QString desc = e[QStringLiteral("description")].toString().toHtmlEscaped();

    QString paramsHtml;
    const QJsonValue pv = e[QStringLiteral("params")];
    if (pv.isArray()) {
        const QJsonArray arr = pv.toArray();
        if (arr.isEmpty()) paramsHtml = QStringLiteral("<i>None</i>");
        else {
            QStringList items;
            for (const auto& p : arr) items << QStringLiteral("<li><code>%1</code></li>").arg(p.toString().toHtmlEscaped());
            paramsHtml = QStringLiteral("<ul style='margin:2px 0;'>%1</ul>").arg(items.join(QString()));
        }
    } else {
        const QString ps = pv.toString().trimmed();
        paramsHtml = ps.isEmpty() ? QStringLiteral("<i>None</i>") : QStringLiteral("<pre style='margin:2px 0; color:#d4d4d4;'>%1</pre>").arg(ps.toHtmlEscaped());
    }

    QString extraDoc = e[QStringLiteral("full_doc")].toString().trimmed();
    QString extraHtml = extraDoc.isEmpty() ? QString() : QStringLiteral("<hr><pre style='white-space:pre-wrap; color:#b8b8b8;'>%1</pre>").arg(extraDoc.toHtmlEscaped());

    const QString html = QStringLiteral(
        "<div style='color:#e4e4e4; font-family:sans-serif;'>"
        "<h3 style='margin:0 0 4px 0; color:#8fc1ff;'>%1</h3>"
        "<p style='margin:2px 0;'><b>Category:</b> %2 &nbsp;|&nbsp; <b>ID/Opcode:</b> %3%4</p>"
        "<p style='margin:4px 0;'><b>Prototype:</b> <code>%5</code></p>"
        "<p style='margin:4px 0;'><b>Returns:</b> %6</p>"
        "<p style='margin:4px 0;'><b>Parameters:</b></p>%7"
        "<p style='margin:6px 0;'><b>Description:</b> %8</p>"
        "%9</div>")
        .arg(name, cat, opcode,
             flags.isEmpty() ? QString() : QStringLiteral(" &nbsp;|&nbsp; <b>Flags:</b> %1").arg(flags),
             sig, ret.isEmpty() ? QStringLiteral("None") : ret, paramsHtml, desc, extraHtml);
    m_docView->setHtml(html);
}

void ScriptEditorWidget::onInsertSelectedCatalogEntry()
{
    auto* item = m_idsTree->currentItem();
    if (!item) return;
    const int idx = item->data(0, Qt::UserRole).toInt();
    if (idx < 0 || idx >= m_catalogEntries.size()) return;
    const QJsonObject& e = m_catalogEntries[idx];
    QString tmpl = e[QStringLiteral("insert_template")].toString();
    if (tmpl.isEmpty()) tmpl = e[QStringLiteral("signature")].toString();
    m_editor->insertPlainText(tmpl);
    m_editor->setFocus();
}
