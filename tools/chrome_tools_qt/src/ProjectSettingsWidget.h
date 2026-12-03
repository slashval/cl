#pragma once

#include "CliBridge.h"
#include <QJsonObject>
#include <QWidget>

class QCheckBox;
class QComboBox;
class QLineEdit;
class QPlainTextEdit;
class QSpinBox;
class QTableWidget;

/**
 * @brief Modular Project Settings (.clproj) Editor Workspace.
 *
 * Configures game title, resolution, starting area/coordinates, Title Screen,
 * Options Menu defaults, starting Party Roster, and tracked global Variables.
 */
class ProjectSettingsWidget : public QWidget {
    Q_OBJECT

public:
    explicit ProjectSettingsWidget(CliBridge* bridge, QWidget* parent = nullptr);

    /** @brief Reloads active .clproj settings from disk. */
    void refresh();

    /** @brief Saves edits back to the active .clproj and project_config.json. */
    bool saveProject();

    bool hasUnsavedChanges() const { return m_dirty; }
    bool saveIfDirty();

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void projectChanged(const QString& title, const QString& path);
    void openNewProjectWizardRequested();

private slots:
    void onSaveClicked();
    void onAddPartyRow();
    void onRemovePartyRow();
    void onAddVarRow();
    void onRemoveVarRow();

private:
    CliBridge* m_bridge;
    QJsonObject m_proj;
    QString m_projPath;
    bool m_dirty = false;
    bool m_loading = false;

    QLineEdit* m_idEdit = nullptr;
    QLineEdit* m_titleEdit = nullptr;
    QLineEdit* m_subtitleEdit = nullptr;
    QLineEdit* m_authorEdit = nullptr;
    QLineEdit* m_versionEdit = nullptr;

    QSpinBox* m_widthSpin = nullptr;
    QSpinBox* m_heightSpin = nullptr;
    QCheckBox* m_fullscreenCheck = nullptr;
    QCheckBox* m_skipTitleCheck = nullptr;
    QComboBox* m_dialogModeCombo = nullptr;
    QComboBox* m_startAreaCombo = nullptr;
    QSpinBox* m_startXSpin = nullptr;
    QSpinBox* m_startYSpin = nullptr;
    QLineEdit* m_musicEdit = nullptr;

    QLineEdit* m_newGameLblEdit = nullptr;
    QLineEdit* m_defNameEdit = nullptr;
    QCheckBox* m_customNameCheck = nullptr;
    QLineEdit* m_guideTitleEdit = nullptr;
    QPlainTextEdit* m_guideTextEdit = nullptr;

    QTableWidget* m_partyTable = nullptr;
    QTableWidget* m_varsTable = nullptr;
};
