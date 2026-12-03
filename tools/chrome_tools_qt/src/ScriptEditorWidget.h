/**
 * @file ScriptEditorWidget.h
 * @brief Qt6 BAF/BCS GameScript & Python GUIScript Editor with Live Autocomplete, Calltips, and Visual Event Builder.
 */

#pragma once

#include "CliBridge.h"

#include <QJsonObject>
#include <QMap>
#include <QSyntaxHighlighter>
#include <QVector>
#include <QWidget>

class QComboBox;
class QCompleter;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QTextBrowser;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;
class QStringListModel;

/**
 * @class ScriptHighlighter
 * @brief Syntax highlighter for Infinity Engine BAF scripts and Python GUIScripts.
 */
class ScriptHighlighter : public QSyntaxHighlighter {
    Q_OBJECT

public:
    explicit ScriptHighlighter(QTextDocument* doc);

protected:
    void highlightBlock(const QString& text) override;
};

/**
 * @class ScriptEditorWidget
 * @brief Studio script editor with live QCompleter autocomplete, calltips, symbol jump, and Visual Event Builder.
 */
class ScriptEditorWidget : public QWidget {
    Q_OBJECT

public:
    explicit ScriptEditorWidget(CliBridge* bridge, QWidget* parent = nullptr);

    /** @brief Refreshes available scripts, project symbols, and the complete API/IDS catalog. */
    void refreshList();

    /** @brief Opens a script by ResRef or filename (creating BAF if requested when opening Event Builder). */
    void loadByName(const QString& name);

    /** @brief Opens the Visual Condition -> Action Event Builder, optionally targeting a specific script. */
    void openVisualEventBuilder(const QString& targetScript = QString());

    void setAutoSaveEnabled(bool enabled);
    void flushPendingEdits();
    bool hasUnsavedChanges() const { return m_dirty; }
    bool saveIfDirty();

public slots:
    void saveAndCompile();
    void validateSyntax();

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void scriptWizardRequested();
    void jumpToResourceRequested(const QString& category, const QString& target);

private slots:
    void onScriptSelected(int idx);
    void onNewScript(const QString& type);
    void onFilterCatalog();
    void onCatalogSelectionChanged();
    void onInsertSelectedCatalogEntry();
    void onCursorMoved();
    void onOpenSymbolAtCursor();

private:
    class CodeEditor;
    void rebuildCatalogList();
    void rebuildCompleterWords();
    void scheduleAutoSave();
    QStringList contextCompletionsForPrefix(const QString& lineLeft, const QString& prefix) const;

    CliBridge* m_bridge;
    QVector<QJsonObject> m_catalogEntries;
    QMap<QString, int> m_symbolIndex;
    QJsonObject m_projectSymbols;
    QString m_currentKind;
    QString m_currentPath;
    bool m_loading = false;
    bool m_dirty = false;
    bool m_autoSave = true;
    QTimer* m_autoSaveTimer = nullptr;

    QComboBox* m_scriptCombo = nullptr;
    QLabel* m_validationLabel = nullptr;
    QLabel* m_calltipLabel = nullptr;
    CodeEditor* m_editor = nullptr;
    QCompleter* m_completer = nullptr;
    QStringListModel* m_compModel = nullptr;
    QComboBox* m_catCombo = nullptr;
    QLineEdit* m_idsSearch = nullptr;
    QTreeWidget* m_idsTree = nullptr;
    QTextBrowser* m_docView = nullptr;
};
