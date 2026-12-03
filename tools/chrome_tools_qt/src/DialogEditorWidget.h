/**
 * @file DialogEditorWidget.h
 * @brief Qt6 Visual Conversation Tree Editor with WeiDU .D Compiler & DIALOG VIEW Playtester.
 */

#pragma once

#include "CliBridge.h"

#include <QJsonObject>
#include <QWidget>

class QCheckBox;
class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;
class QTreeWidget;

/**
 * @class DialogEditorWidget
 * @brief Tree-based editor for @c .dlg conversation files, WeiDU @c .d source, and DIALOG VIEW testing.
 */
class DialogEditorWidget : public QWidget {
    Q_OBJECT

public:
    explicit DialogEditorWidget(CliBridge* bridge, QWidget* parent = nullptr);

    /** @brief Refreshes the list of available @c .dlg resources. */
    void refreshList();

    /** @brief Loads @p name (with or without @c .dlg extension) into the tree editor. */
    void loadDialog(const QString& name);

    /** @brief Returns true if there are uncompiled/unsaved tree or node edits. */
    bool hasUnsavedChanges() const { return m_dirty; }

    /** @brief Commits and compiles the current dialog if dirty. */
    bool saveIfDirty();

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void dialogWizardRequested();

private slots:
    void onTreeSelectionChanged();
    void onTreeContextMenu(const QPoint& pos);
    void onApplyAndCompile();
    void onAddState();
    void onAddReply();
    void onDuplicateNode();
    void onDeleteNode();
    void onMoveUp();
    void onMoveDown();
    void onOpenDSourceDialog();
    void onNewDialog();
    void onPlaytestChoiceClicked(int idx);
    void onResetPlaytest();

private:
    void rebuildTree();
    void commitCurrentNodeToModel();
    void markDirty();
    void updatePlaytester(int stateIndex, const QString& note = QString());

    CliBridge* m_bridge;
    QString m_currentName;
    QJsonObject m_dlg;
    QString m_dSource;

    int m_selState = 0;
    int m_selReply = -1;
    int m_playState = 0;
    bool m_dirty = false;
    bool m_loadingUi = false;

    QComboBox* m_dlgCombo = nullptr;
    QTreeWidget* m_tree = nullptr;
    QLabel* m_nodeTitle = nullptr;
    QPlainTextEdit* m_textEdit = nullptr;
    QLineEdit* m_condEdit = nullptr;
    QLineEdit* m_actEdit = nullptr;
    QLineEdit* m_soundEdit = nullptr;
    QLineEdit* m_dlgPlateEdit = nullptr;
    QLineEdit* m_statePlateEdit = nullptr;
    QPlainTextEdit* m_journalEdit = nullptr;
    QLineEdit* m_nextDlgEdit = nullptr;
    QCheckBox* m_exitCheck = nullptr;
    QSpinBox* m_gotoSpin = nullptr;

    QLabel* m_playPrompt = nullptr;
    QLabel* m_playMeta = nullptr;
    QListWidget* m_playReplies = nullptr;
};
