/**
 * @file HelpDialog.h
 * @brief Native Qt6 Help & Keyboard Shortcuts viewer loading @c docs/HELP.md.
 */

#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QTextBrowser;

/**
 * @class HelpDialog
 * @brief Displays the Chrome Tools user guide, keyboard shortcut tables, and Doxygen docs link.
 */
class HelpDialog : public QDialog {
    Q_OBJECT

public:
    /**
     * @brief Constructs the help dialog rooted at @p rootDir.
     * @param rootDir Workspace root containing @c docs/HELP.md and @c docs/html/index.html.
     * @param parent Optional parent widget.
     */
    explicit HelpDialog(QString rootDir, QWidget* parent = nullptr);

private slots:
    void findNextText();
    void openDoxygenDocs();

private:
    QString m_rootDir;
    QLineEdit* m_searchEdit = nullptr;
    QTextBrowser* m_browser = nullptr;
};
