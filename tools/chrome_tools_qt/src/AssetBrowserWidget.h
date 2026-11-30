/**
 * @file AssetBrowserWidget.h
 * @brief Qt6 Asset & Texture Studio with BAM cycle playback, 256-color palette swatches & GIMP integration.
 */

#pragma once

#include "CliBridge.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QPixmap>
#include <QWidget>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPlainTextEdit;
class QPushButton;
class QSpinBox;
class QTimer;

/**
 * @class AssetBrowserWidget
 * @brief Browses @c .png, @c .bmp, @c .tis, @c .mos, @c .bam, audio, and @c .chu assets with GIMP hooks.
 */
class AssetBrowserWidget : public QWidget {
    Q_OBJECT

public:
    explicit AssetBrowserWidget(CliBridge* bridge, QWidget* parent = nullptr);

    /** @brief Refreshes the asset list from @c game/override/. */
    void refreshList();

    /** @brief Selects an asset by filename. */
    void selectAsset(const QString& filename);

    /** @brief Returns the currently selected asset filename. */
    QString currentAsset() const;

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void openGimpRequested(const QString& assetName);

private slots:
    void onFilterChanged();
    void onAssetSelected(int row);
    void onBamTick();
    void onTogglePlay();
    void onCycleChanged(int cycle);
    void onExportPng();
    void onImportPng();
    void onNewGraphic();
    void onSourceChanged();
    void onImportEngineAsset();
    void onSeedStarterAssets();

private:
    void updatePreviewFrame();
    void renderPaletteSwatches(const QJsonArray& paletteHex);

    CliBridge* m_bridge;
    QJsonArray m_allAssets;
    QString m_currentFile;
    QPixmap m_sheetPixmap;
    QJsonObject m_bamMeta;
    int m_bamFrame = 0;

    QComboBox* m_sourceCombo = nullptr;
    QComboBox* m_profileCombo = nullptr;
    QComboBox* m_typeCombo = nullptr;
    QLineEdit* m_searchEdit = nullptr;
    QListWidget* m_list = nullptr;
    QLabel* m_previewLabel = nullptr;
    QPlainTextEdit* m_textPreview = nullptr;
    QPushButton* m_importSourceBtn = nullptr;
    QPushButton* m_seedStarterBtn = nullptr;
    QLabel* m_metaLabel = nullptr;
    QLabel* m_paletteLabel = nullptr;
    QWidget* m_bamControls = nullptr;
    QPushButton* m_playBtn = nullptr;
    QSpinBox* m_cycleSpin = nullptr;
    QSpinBox* m_fpsSpin = nullptr;
    QLabel* m_frameLabel = nullptr;
    QTimer* m_timer = nullptr;
};
