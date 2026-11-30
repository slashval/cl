/**
 * @file HelpDialog.cpp
 * @brief Implementation of the HelpDialog Markdown & documentation browser.
 */

#include "HelpDialog.h"

#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextBrowser>
#include <QTextDocument>
#include <QUrl>
#include <QVBoxLayout>

HelpDialog::HelpDialog(QString rootDir, QWidget* parent)
    : QDialog(parent)
    , m_rootDir(std::move(rootDir))
{
    setWindowTitle(QStringLiteral("Chrome Tools — User Guide & Keyboard Shortcuts"));
    resize(780, 560);

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(10);

    auto* topBar = new QHBoxLayout();
    auto* lbl = new QLabel(QStringLiteral("Search Help:"), this);
    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Type a shortcut or topic (e.g. GIMP, F5, Walkmesh)..."));
    auto* findBtn = new QPushButton(QStringLiteral("Find Next"), this);
    auto* doxyBtn = new QPushButton(QStringLiteral("Open Doxygen Reference"), this);

    topBar->addWidget(lbl);
    topBar->addWidget(m_searchEdit, 1);
    topBar->addWidget(findBtn);
    topBar->addWidget(doxyBtn);
    layout->addLayout(topBar);

    m_browser = new QTextBrowser(this);
    m_browser->setOpenExternalLinks(true);
    m_browser->document()->setDocumentMargin(12);
    layout->addWidget(m_browser, 1);

    const QString helpPath = QDir(m_rootDir).filePath(QStringLiteral("docs/HELP.md"));
    QFile file(helpPath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString md = QString::fromUtf8(file.readAll());
        md.remove(QRegularExpression(QStringLiteral("\\s*\\{#[A-Za-z0-9_]+\\}")));
        m_browser->setMarkdown(md);
    } else {
        m_browser->setPlainText(QStringLiteral("Help file not found at: %1").arg(helpPath));
    }

    auto* bottomBar = new QHBoxLayout();
    bottomBar->addStretch();
    auto* closeBtn = new QPushButton(QStringLiteral("Close"), this);
    bottomBar->addWidget(closeBtn);
    layout->addLayout(bottomBar);

    connect(findBtn, &QPushButton::clicked, this, &HelpDialog::findNextText);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &HelpDialog::findNextText);
    connect(doxyBtn, &QPushButton::clicked, this, &HelpDialog::openDoxygenDocs);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
}

void HelpDialog::findNextText()
{
    const QString q = m_searchEdit->text().trimmed();
    if (q.isEmpty()) return;
    if (!m_browser->find(q)) {
        m_browser->moveCursor(QTextCursor::Start);
        m_browser->find(q);
    }
}

void HelpDialog::openDoxygenDocs()
{
    const QString indexPath = QDir(m_rootDir).filePath(QStringLiteral("docs/html/index.html"));
    if (!QFile::exists(indexPath)) {
        QMessageBox::information(this,
                                 QStringLiteral("Doxygen Documentation"),
                                 QStringLiteral("Run 'doxygen Doxyfile' in the workspace root to generate:\n%1").arg(indexPath));
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(indexPath));
}
