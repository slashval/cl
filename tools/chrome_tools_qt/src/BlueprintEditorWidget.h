/**
 * @file BlueprintEditorWidget.h
 * @brief Qt6 Blueprints (.cre, .itm, .spl, .sto, .wmp), 2DA/IDS Spreadsheet, and dialog.tlk Studio.
 */

#pragma once

#include "CliBridge.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QStringList>
#include <QWidget>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QSpinBox;
class QTabWidget;
class QTableWidget;

/**
 * @class BlueprintEditorWidget
 * @brief Six-tab Aurora-style editor for Creatures, Items, Spells, Stores, Worldmap, Tables, and dialog.tlk.
 */
class BlueprintEditorWidget : public QWidget {
    Q_OBJECT

public:
    explicit BlueprintEditorWidget(CliBridge* bridge, QWidget* parent = nullptr);

    /** @brief Reloads creatures, items, spells, stores, worldmap, 2DA/IDS tables, and TLK strings. */
    void refreshAll();

    /** @brief Sets the currently active Area filename for "Place in Active Area". */
    void setActiveArea(const QString& areaFile);

    /** @brief Selects a specific sub-tab and resource by category and filename. */
    void selectResource(const QString& category, const QString& filename);

    bool hasUnsavedChanges() const;
    bool saveIfDirty();

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void areaModified();
    void blueprintWizardRequested();

private slots:
    // Creatures
    void onCreSelected(int row);
    void onSaveCre();
    void onNewCre();
    void onDupCre();
    void onDelCre();
    void onPlaceCreInArea();

    // Items
    void onItmSelected(int row);
    void onSaveItm();
    void onNewItm();
    void onDupItm();
    void onDelItm();

    // Spells
    void onSplSelected(int row);
    void onSaveSpl();
    void onNewSpl();
    void onDelSpl();

    // Stores
    void onStoSelected(int row);
    void onSaveSto();
    void onNewSto();
    void onDelSto();
    void onAddStoreStockRow();
    void onRemoveStoreStockRow();

    // Worldmap
    void onWmpNodeSelected(int row);
    void onSaveWmpNode();

    // 2DA / IDS + TLK
    void onTableSelected(const QString& name);
    void onAddTableRow();
    void onRemoveTableRow();
    void onSaveTable();

    void onRefreshTlk();
    void onTlkRowSelected(int row);
    void onSaveTlkEntry();
    void onAppendTlkEntry();

private:
    void loadOverridePreview(QLabel* label, const QString& resref, const QString& fallbackText);
    QJsonArray collectEffectsTable(QTableWidget* table) const;
    void commitTableEditor(QTableWidget* table);

    CliBridge* m_bridge;
    QTabWidget* m_tabs = nullptr;
    QString m_activeArea;
    QStringList m_areas;
    bool m_loading = false;
    bool m_suppressRefresh = false;
    bool m_creDirty = false;
    bool m_itmDirty = false;
    bool m_splDirty = false;
    bool m_stoDirty = false;
    bool m_wmpDirty = false;
    bool m_tblDirty = false;
    bool m_tlkDirty = false;

    // 1. Creatures
    QJsonArray m_cres;
    QListWidget* m_creList = nullptr;
    QLabel* m_crePortrait = nullptr;
    QLabel* m_creEquipLabel = nullptr;
    QLineEdit* m_creName = nullptr;
    QLineEdit* m_creDlg = nullptr;
    QLineEdit* m_creScrOvr = nullptr;
    QLineEdit* m_creScrCls = nullptr;
    QLineEdit* m_creScrGen = nullptr;
    QLineEdit* m_crePort = nullptr;
    QLineEdit* m_creSName = nullptr;
    QLineEdit* m_creAnimId = nullptr;
    QSpinBox* m_creEa = nullptr;
    QSpinBox* m_creHp = nullptr;
    QSpinBox* m_creAc = nullptr;
    QSpinBox* m_creThac0 = nullptr;
    QSpinBox* m_creLevel = nullptr;
    QSpinBox* m_creGold = nullptr;
    QSpinBox* m_creXp = nullptr;
    QSpinBox* m_creStr = nullptr;
    QSpinBox* m_creDex = nullptr;
    QSpinBox* m_creCon = nullptr;
    QSpinBox* m_creInt = nullptr;
    QSpinBox* m_creWis = nullptr;
    QSpinBox* m_creCha = nullptr;
    QLineEdit* m_creSpellsEdit = nullptr;

    // 2. Items
    QJsonArray m_itms;
    QListWidget* m_itmList = nullptr;
    QLabel* m_itmIconPrev = nullptr;
    QLineEdit* m_itmName = nullptr;
    QLineEdit* m_itmUnidName = nullptr;
    QPlainTextEdit* m_itmDesc = nullptr;
    QLineEdit* m_itmIcon = nullptr;
    QSpinBox* m_itmType = nullptr;
    QSpinBox* m_itmPrice = nullptr;
    QSpinBox* m_itmWeight = nullptr;
    QSpinBox* m_itmMinStr = nullptr;
    QSpinBox* m_itmLore = nullptr;
    QSpinBox* m_itmEnch = nullptr;
    QSpinBox* m_itmStack = nullptr;
    QTableWidget* m_itmEffectsTable = nullptr;

    // 3. Spells
    QJsonArray m_spls;
    QListWidget* m_splList = nullptr;
    QLabel* m_splIconPrev = nullptr;
    QLineEdit* m_splName = nullptr;
    QPlainTextEdit* m_splDesc = nullptr;
    QComboBox* m_splType = nullptr;
    QSpinBox* m_splLevel = nullptr;
    QLineEdit* m_splIcon = nullptr;
    QSpinBox* m_splTarget = nullptr;
    QSpinBox* m_splRange = nullptr;
    QSpinBox* m_splCastTime = nullptr;
    QSpinBox* m_splOpcode = nullptr;
    QSpinBox* m_splParam1 = nullptr;
    QTableWidget* m_splEffectsTable = nullptr;

    // 4. Stores
    QJsonArray m_stos;
    QListWidget* m_stoList = nullptr;
    QLineEdit* m_stoName = nullptr;
    QComboBox* m_stoType = nullptr;
    QSpinBox* m_stoSellMarkup = nullptr;
    QSpinBox* m_stoBuyMarkup = nullptr;
    QSpinBox* m_stoLore = nullptr;
    QSpinBox* m_stoIdPrice = nullptr;
    QTableWidget* m_stoStockTable = nullptr;

    // 5. Worldmap
    QJsonArray m_wmpAreas;
    QListWidget* m_wmpList = nullptr;
    QLineEdit* m_wmpResRef = nullptr;
    QLineEdit* m_wmpLongName = nullptr;
    QLineEdit* m_wmpCaption = nullptr;
    QSpinBox* m_wmpX = nullptr;
    QSpinBox* m_wmpY = nullptr;

    // 6. 2DA / IDS & TLK
    QComboBox* m_tblCombo = nullptr;
    QTableWidget* m_tblGrid = nullptr;
    QString m_tblPath;
    QJsonArray m_tblHeader;
    QJsonArray m_tblCols;

    QLineEdit* m_tlkSearch = nullptr;
    QTableWidget* m_tlkTable = nullptr;
    QLineEdit* m_tlkEdit = nullptr;
    QLineEdit* m_tlkNew = nullptr;
    int m_selectedStrRef = -1;
};
