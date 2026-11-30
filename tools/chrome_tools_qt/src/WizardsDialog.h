#pragma once

#include "CliBridge.h"
#include <QDialog>
#include <QString>

class QLineEdit;
class QTableWidget;

/**
 * @brief Guided Creation Wizards (Project, Area, NPC, Dialog, Script, Item/Store/Spell).
 */
namespace Wizards {
bool runNewProjectWizard(CliBridge* bridge, QWidget* parent, QString* outPath, QString* outError);
bool runNewAreaWizard(CliBridge* bridge, QWidget* parent, QString* outAreaFile, QString* outError);
bool runNewNpcWizard(CliBridge* bridge, CliBridge* unused, QWidget* parent, const QString& activeArea, QString* outCre, QString* outError);
bool runNewDialogWizard(CliBridge* bridge, QWidget* parent, QString* outDlg, QString* outError);
bool runNewScriptWizard(CliBridge* bridge, QWidget* parent, QString* outScript, QString* outError);
bool runNewBlueprintWizard(CliBridge* bridge, QWidget* parent, QString* outKind, QString* outFile, QString* outError);
}

/**
 * @brief Module Consistency Validator & Cross-Reference Check Dialog.
 */
class ModuleValidatorDialog : public QDialog {
    Q_OBJECT

public:
    explicit ModuleValidatorDialog(CliBridge* bridge, QWidget* parent = nullptr);

private slots:
    void runValidation();

private:
    CliBridge* m_bridge;
    QTableWidget* m_table = nullptr;
};

/**
 * @brief Global Module Search & Jump Dialog across Scripts, Dialogs, Areas, Blueprints & TLK.
 */
class GlobalSearchDialog : public QDialog {
    Q_OBJECT

public:
    explicit GlobalSearchDialog(CliBridge* bridge, QWidget* parent = nullptr);

signals:
    void jumpRequested(const QString& category, const QString& target);

private slots:
    void runSearch();
    void onActivateRow(int row);

private:
    CliBridge* m_bridge;
    QLineEdit* m_queryEdit = nullptr;
    QTableWidget* m_table = nullptr;
};
