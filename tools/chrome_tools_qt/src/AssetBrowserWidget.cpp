/**
 * @file AssetBrowserWidget.cpp
 * @brief Qt6 Asset & Texture Studio with BAM cycle playback, 256-color palette swatches & GIMP integration.
 */

#include "AssetBrowserWidget.h"

#include <QApplication>
#include <QClipboard>
#include <QColor>
#include <QComboBox>
#include <QFileDialog>
#include <QGroupBox>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QPainter>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QSplitter>
#include <QTimer>
#include <QVBoxLayout>

AssetBrowserWidget::AssetBrowserWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
{
    auto* rootLay = new QVBoxLayout(this);
    rootLay->setContentsMargins(6, 6, 6, 6);
    rootLay->setSpacing(6);

    // Compact 2-row filter + actions bar (fits narrow laptop screens)
    auto* filterBar = new QHBoxLayout();
    filterBar->setSpacing(4);
    m_sourceCombo = new QComboBox(this);
    m_sourceCombo->setMaximumWidth(185);
    m_sourceCombo->addItem(QStringLiteral("Project Override"), QStringLiteral("project"));
    m_sourceCombo->addItem(QStringLiteral("Engine Source Library (gemrb_data)"), QStringLiteral("source"));
    filterBar->addWidget(new QLabel(QStringLiteral("Source:"), this));
    filterBar->addWidget(m_sourceCombo);

    m_profileCombo = new QComboBox(this);
    m_profileCombo->addItems({
        QStringLiteral("All"),
        QStringLiteral("shared"),
        QStringLiteral("bg2"),
        QStringLiteral("bg1"),
        QStringLiteral("iwd"),
        QStringLiteral("iwd2"),
        QStringLiteral("pst")});
    m_profileCombo->setVisible(false);
    filterBar->addWidget(m_profileCombo);

    filterBar->addWidget(new QLabel(QStringLiteral("Type:"), this));
    m_typeCombo = new QComboBox(this);
    m_typeCombo->setMaximumWidth(85);
    m_typeCombo->addItems({
        QStringLiteral("All"),
        QStringLiteral("PNG"),
        QStringLiteral("BMP"),
        QStringLiteral("TIS"),
        QStringLiteral("MOS"),
        QStringLiteral("BAM"),
        QStringLiteral("WAV"),
        QStringLiteral("OGG"),
        QStringLiteral("MUS"),
        QStringLiteral("CHU"),
        QStringLiteral("SPL"),
        QStringLiteral("PRO"),
        QStringLiteral("VVC"),
        QStringLiteral("2DA"),
        QStringLiteral("IDS"),
        QStringLiteral("EFF"),
        QStringLiteral("PY"),
        QStringLiteral("INI")});
    filterBar->addWidget(m_typeCombo);

    m_searchEdit = new QLineEdit(this);
    m_searchEdit->setPlaceholderText(QStringLiteral("Filter assets by filename..."));
    filterBar->addWidget(m_searchEdit, 1);
    rootLay->addLayout(filterBar);

    auto* actionBar = new QHBoxLayout();
    actionBar->setSpacing(4);
    m_importSourceBtn = new QPushButton(QStringLiteral("Import to Project"), this);
    m_seedStarterBtn = new QPushButton(QStringLiteral("Seed Starter IE Pack"), this);
    m_importSourceBtn->setVisible(false);
    m_seedStarterBtn->setVisible(false);

    auto* gimpBtn = new QPushButton(QStringLiteral("Edit in GIMP"), this);
    auto* exportBtn = new QPushButton(QStringLiteral("Export PNG"), this);
    auto* importBtn = new QPushButton(QStringLiteral("Import PNG..."), this);
    auto* newGfxBtn = new QPushButton(QStringLiteral("New Graphic..."), this);
    actionBar->addWidget(m_importSourceBtn);
    actionBar->addWidget(m_seedStarterBtn);
    actionBar->addWidget(gimpBtn);
    actionBar->addWidget(exportBtn);
    actionBar->addWidget(importBtn);
    actionBar->addWidget(newGfxBtn);
    actionBar->addStretch(1);
    rootLay->addLayout(actionBar);

    auto* splitter = new QSplitter(Qt::Horizontal, this);

    // Left: Asset list
    auto* listBox = new QGroupBox(QStringLiteral("Project Assets (override/ && sounds/)"), splitter);
    listBox->setMinimumWidth(145);
    auto* listLay = new QVBoxLayout(listBox);
    m_list = new QListWidget(listBox);
    m_list->setContextMenuPolicy(Qt::CustomContextMenu);
    listLay->addWidget(m_list);

    // Right: Preview + Metadata + Palette + BAM Player
    auto* prevBox = new QGroupBox(QStringLiteral("Preview && Inspector"), splitter);
    prevBox->setMinimumWidth(250);
    auto* prevLay = new QVBoxLayout(prevBox);

    m_previewLabel = new QLabel(QStringLiteral("Select an asset to inspect"), prevBox);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setMinimumSize(240, 200);
    m_previewLabel->setStyleSheet(QStringLiteral("background: #181818; border: 1px solid #3c3c3c; border-radius: 4px;"));
    prevLay->addWidget(m_previewLabel, 1);

    m_textPreview = new QPlainTextEdit(prevBox);
    m_textPreview->setReadOnly(true);
    m_textPreview->setVisible(false);
    m_textPreview->setStyleSheet(QStringLiteral("background: #16181e; color: #dcdcdc; font-family: monospace; font-size: 11px;"));
    prevLay->addWidget(m_textPreview, 1);

    m_bamControls = new QWidget(prevBox);
    auto* bamLay = new QHBoxLayout(m_bamControls);
    bamLay->setContentsMargins(0, 0, 0, 0);
    m_playBtn = new QPushButton(QStringLiteral("Pause"), m_bamControls);
    m_cycleSpin = new QSpinBox(m_bamControls);
    m_cycleSpin->setRange(-1, 0);
    m_cycleSpin->setSpecialValueText(QStringLiteral("All"));
    m_fpsSpin = new QSpinBox(m_bamControls);
    m_fpsSpin->setRange(1, 30);
    m_fpsSpin->setValue(8);
    m_frameLabel = new QLabel(QStringLiteral("Frame 0/0"), m_bamControls);
    bamLay->addWidget(m_playBtn);
    bamLay->addWidget(new QLabel(QStringLiteral("Cycle:"), m_bamControls));
    bamLay->addWidget(m_cycleSpin);
    bamLay->addWidget(new QLabel(QStringLiteral("FPS:"), m_bamControls));
    bamLay->addWidget(m_fpsSpin);
    bamLay->addWidget(m_frameLabel);
    bamLay->addStretch(1);
    m_bamControls->setVisible(false);
    prevLay->addWidget(m_bamControls);

    m_metaLabel = new QLabel(prevBox);
    m_metaLabel->setWordWrap(true);
    m_metaLabel->setStyleSheet(QStringLiteral(
        "color: #c8c8c8; padding: 6px; background: #1e1e1e; border: 1px solid #3c3c3c; border-radius: 4px;"));
    prevLay->addWidget(m_metaLabel);

    auto* palHdr = new QLabel(QStringLiteral("Indexed Color Palette Swatches (up to 256 colors):"), prevBox);
    palHdr->setStyleSheet(QStringLiteral("color: #a0a0a0; font-size: 11px; margin-top: 2px;"));
    prevLay->addWidget(palHdr);

    m_paletteLabel = new QLabel(prevBox);
    m_paletteLabel->setMinimumHeight(42);
    m_paletteLabel->setMaximumHeight(54);
    m_paletteLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_paletteLabel->setStyleSheet(QStringLiteral("background: #181818; border: 1px solid #3c3c3c; border-radius: 4px; padding: 3px;"));
    prevLay->addWidget(m_paletteLabel);

    splitter->addWidget(listBox);
    splitter->addWidget(prevBox);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 3);
    rootLay->addWidget(splitter, 1);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &AssetBrowserWidget::onBamTick);

    connect(m_sourceCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AssetBrowserWidget::onSourceChanged);
    connect(m_profileCombo, &QComboBox::currentTextChanged, this, &AssetBrowserWidget::onSourceChanged);
    connect(m_typeCombo, &QComboBox::currentTextChanged, this, &AssetBrowserWidget::onFilterChanged);
    connect(m_searchEdit, &QLineEdit::textChanged, this, &AssetBrowserWidget::onFilterChanged);
    connect(m_importSourceBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onImportEngineAsset);
    connect(m_seedStarterBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onSeedStarterAssets);
    connect(m_list, &QListWidget::currentRowChanged, this, &AssetBrowserWidget::onAssetSelected);
    connect(m_list, &QListWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        if (auto* it = m_list->itemAt(pos)) {
            m_list->setCurrentItem(it);
        }
        const bool isSrc = (m_sourceCombo->currentData().toString() == QStringLiteral("source"));
        QMenu menu(this);
        if (!m_currentFile.isEmpty()) {
            if (isSrc) {
                menu.addAction(QStringLiteral("Import %1 into Project Override").arg(m_currentFile), this, &AssetBrowserWidget::onImportEngineAsset);
            } else {
                menu.addAction(QStringLiteral("Open %1 in GIMP").arg(m_currentFile), this, [this]() {
                    emit openGimpRequested(m_currentFile);
                });
                menu.addAction(QStringLiteral("Export %1 as PNG...").arg(m_currentFile), this, &AssetBrowserWidget::onExportPng);
                menu.addAction(QStringLiteral("Replace / Import PNG into Project..."), this, &AssetBrowserWidget::onImportPng);
            }
            menu.addAction(QStringLiteral("Copy Filename"), this, [this]() {
                if (auto* cb = QGuiApplication::clipboard()) {
                    cb->setText(m_currentFile);
                }
            });
            menu.addSeparator();
        }
        if (!isSrc) {
            menu.addAction(QStringLiteral("New Blank Graphic..."), this, &AssetBrowserWidget::onNewGraphic);
        }
        menu.addAction(QStringLiteral("Refresh Asset List"), this, &AssetBrowserWidget::refreshList);
        menu.exec(m_list->viewport()->mapToGlobal(pos));
    });
    connect(m_playBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onTogglePlay);
    connect(m_cycleSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &AssetBrowserWidget::onCycleChanged);
    connect(m_fpsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int fps) {
        if (m_timer->isActive()) {
            m_timer->start(1000 / qMax(1, fps));
        }
    });
    connect(gimpBtn, &QPushButton::clicked, this, [this]() {
        if (!m_currentFile.isEmpty()) {
            emit openGimpRequested(m_currentFile);
        }
    });
    connect(exportBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onExportPng);
    connect(importBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onImportPng);
    connect(newGfxBtn, &QPushButton::clicked, this, &AssetBrowserWidget::onNewGraphic);
}

QString AssetBrowserWidget::currentAsset() const
{
    return m_currentFile;
}

void AssetBrowserWidget::onSourceChanged()
{
    const bool isSrc = (m_sourceCombo->currentData().toString() == QStringLiteral("source"));
    m_profileCombo->setVisible(isSrc);
    m_importSourceBtn->setVisible(isSrc);
    m_seedStarterBtn->setVisible(isSrc);
    m_previewLabel->setVisible(!isSrc);
    m_textPreview->setVisible(isSrc);
    m_currentFile.clear();
    refreshList();
}

void AssetBrowserWidget::refreshList()
{
    QString err;
    const bool isSrc = (m_sourceCombo->currentData().toString() == QStringLiteral("source"));
    QJsonObject res;
    if (isSrc) {
        res = m_bridge->call(QStringLiteral("source_lib_list"), {
            {QStringLiteral("profile"), m_profileCombo->currentText().toLower()},
            {QStringLiteral("ext"), m_typeCombo->currentText().toLower()},
            {QStringLiteral("query"), m_searchEdit->text().trimmed()},
        }, &err);
    } else {
        res = m_bridge->call(QStringLiteral("asset_list"), {}, &err);
    }
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_allAssets = res[QStringLiteral("assets")].toArray();
    onFilterChanged();
}

void AssetBrowserWidget::selectAsset(const QString& filename)
{
    for (int i = 0; i < m_list->count(); ++i) {
        if (m_list->item(i)->data(Qt::UserRole).toString().compare(filename, Qt::CaseInsensitive) == 0) {
            m_list->setCurrentRow(i);
            return;
        }
    }
}

void AssetBrowserWidget::onFilterChanged()
{
    const bool isSrc = (m_sourceCombo->currentData().toString() == QStringLiteral("source"));
    const QString typeF = m_typeCombo->currentText().toUpper();
    const QString needle = m_searchEdit->text().trimmed().toLower();
    m_list->clear();

    for (const auto& v : m_allAssets) {
        const QJsonObject a = v.toObject();
        const QString file = isSrc ? a[QStringLiteral("name")].toString() : a[QStringLiteral("file")].toString();
        const QString key = isSrc ? a[QStringLiteral("rel_path")].toString() : file;
        const QString ext = a[QStringLiteral("ext")].toString().toUpper();
        const qint64 bytes = a[QStringLiteral("bytes")].toVariant().toLongLong();

        if (typeF != QStringLiteral("ALL") && ext != typeF) continue;
        if (!needle.isEmpty() && !file.toLower().contains(needle) && !key.toLower().contains(needle)) continue;

        const QString disp = isSrc
            ? QStringLiteral("%1  [%2 / %3, %4 B]").arg(file, a[QStringLiteral("profile")].toString(), ext).arg(bytes)
            : QStringLiteral("%1  [%2, %3 KB]").arg(file, ext).arg((bytes + 512) / 1024);
        auto* item = new QListWidgetItem(disp);
        item->setData(Qt::UserRole, key);
        m_list->addItem(item);
    }

    if (m_list->count() > 0 && m_currentFile.isEmpty()) {
        m_list->setCurrentRow(0);
    }
}

void AssetBrowserWidget::onAssetSelected(int row)
{
    m_timer->stop();
    m_bamControls->setVisible(false);
    if (row < 0) return;
    const QString key = m_list->item(row)->data(Qt::UserRole).toString();
    m_currentFile = key;

    const bool isSrc = (m_sourceCombo->currentData().toString() == QStringLiteral("source"));
    if (isSrc) {
        QString err;
        QJsonObject res = m_bridge->call(QStringLiteral("source_lib_inspect"), {{QStringLiteral("rel_path"), key}}, &err);
        if (!err.isEmpty()) {
            emit statusMessage(err, true);
            return;
        }
        m_previewLabel->setVisible(false);
        m_textPreview->setVisible(true);
        m_metaLabel->setText(res[QStringLiteral("summary")].toString());
        const QString txt = res[QStringLiteral("text_preview")].toString();
        m_textPreview->setPlainText(txt.isEmpty() ? res[QStringLiteral("summary")].toString() : txt);
        renderPaletteSwatches(QJsonArray());
        return;
    }
    m_previewLabel->setVisible(true);
    m_textPreview->setVisible(false);
    const QString file = key;

    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("asset_preview"), {{QStringLiteral("name"), file}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }

    const QJsonObject info = res[QStringLiteral("info")].toObject();
    QStringList lines;
    lines << QStringLiteral("File: %1  |  Format: %2  |  Size: %3 bytes")
                 .arg(info[QStringLiteral("file")].toString(),
                      info[QStringLiteral("format")].toString())
                 .arg(info[QStringLiteral("bytes")].toVariant().toLongLong());
    if (info.contains(QStringLiteral("dimensions"))) {
        lines << QStringLiteral("Dimensions: %1  |  Mode: %2")
                     .arg(info[QStringLiteral("dimensions")].toString(),
                          info[QStringLiteral("mode")].toString());
    }
    if (info.contains(QStringLiteral("frames"))) {
        lines << QStringLiteral("Frames: %1  |  Cycles: %2  |  Transparent Index: %3")
                     .arg(info[QStringLiteral("frames")].toInt())
                     .arg(info[QStringLiteral("cycles")].toInt())
                     .arg(info[QStringLiteral("transparent_index")].toInt());
    }
    m_metaLabel->setText(lines.join(QStringLiteral("\n")));

    renderPaletteSwatches(res[QStringLiteral("palette")].toArray());

    const QString prevPath = res[QStringLiteral("preview")].toString();
    if (!prevPath.isEmpty()) {
        m_sheetPixmap.load(prevPath);
    } else {
        m_sheetPixmap = QPixmap();
    }

    m_bamMeta = res[QStringLiteral("meta")].toObject();
    const QJsonArray frames = m_bamMeta[QStringLiteral("frames")].toArray();
    const QJsonArray cycles = m_bamMeta[QStringLiteral("cycles")].toArray();

    if (!frames.isEmpty() && !m_sheetPixmap.isNull()) {
        m_bamControls->setVisible(true);
        m_cycleSpin->blockSignals(true);
        m_cycleSpin->setRange(-1, qMax(0, cycles.size() - 1));
        m_cycleSpin->setValue(cycles.isEmpty() ? -1 : 0);
        m_cycleSpin->blockSignals(false);

        int firstIdx = 0;
        if (!cycles.isEmpty()) {
            firstIdx = cycles[0].toObject()[QStringLiteral("first")].toInt();
        }
        m_bamFrame = firstIdx;
        m_playBtn->setText(QStringLiteral("Pause"));
        updatePreviewFrame();
        m_timer->start(1000 / qMax(1, m_fpsSpin->value()));
    } else if (!m_sheetPixmap.isNull()) {
        m_previewLabel->setPixmap(m_sheetPixmap.scaled(
            m_previewLabel->size() - QSize(16, 16), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    } else {
        m_previewLabel->setPixmap(QPixmap());
        const QString fmt = info[QStringLiteral("format")].toString();
        m_previewLabel->setText(QStringLiteral("[%1 Resource]\n\n%2\n\n(No bitmap preview for %1; edit raw source or trigger in scripts/audio player.)")
                                    .arg(fmt, file));
    }
}

void AssetBrowserWidget::renderPaletteSwatches(const QJsonArray& paletteHex)
{
    if (paletteHex.isEmpty()) {
        m_paletteLabel->setPixmap(QPixmap());
        m_paletteLabel->setText(QStringLiteral("(24/32-bit Truecolor or non-indexed asset — no fixed 256-color CLUT)"));
        return;
    }
    const int n = paletteHex.size();
    const int cols = 64;
    const int sw = 8;
    const int rows = (n + cols - 1) / cols;
    QPixmap palPix(cols * sw, qMax(1, rows) * sw);
    palPix.fill(QColor(24, 24, 24));
    QPainter p(&palPix);
    for (int i = 0; i < n; ++i) {
        const int r = i / cols;
        const int c = i % cols;
        p.fillRect(c * sw, r * sw, sw - 1, sw - 1, QColor(paletteHex[i].toString()));
    }
    m_paletteLabel->setText(QString());
    m_paletteLabel->setPixmap(palPix);
}

void AssetBrowserWidget::onCycleChanged(int cycle)
{
    const QJsonArray cycles = m_bamMeta[QStringLiteral("cycles")].toArray();
    if (cycle >= 0 && cycle < cycles.size()) {
        m_bamFrame = cycles[cycle].toObject()[QStringLiteral("first")].toInt();
    } else {
        m_bamFrame = 0;
    }
    updatePreviewFrame();
}

void AssetBrowserWidget::onBamTick()
{
    const QJsonArray frames = m_bamMeta[QStringLiteral("frames")].toArray();
    if (frames.isEmpty()) {
        return;
    }
    const QJsonArray cycles = m_bamMeta[QStringLiteral("cycles")].toArray();
    const int cycle = m_cycleSpin->value();
    if (cycle >= 0 && cycle < cycles.size()) {
        const QJsonObject cyc = cycles[cycle].toObject();
        const int first = cyc[QStringLiteral("first")].toInt();
        const int count = qMax(1, cyc[QStringLiteral("count")].toInt());
        int rel = (m_bamFrame - first + 1) % count;
        m_bamFrame = first + rel;
    } else {
        m_bamFrame = (m_bamFrame + 1) % frames.size();
    }
    updatePreviewFrame();
}

void AssetBrowserWidget::updatePreviewFrame()
{
    const QJsonArray frames = m_bamMeta[QStringLiteral("frames")].toArray();
    if (frames.isEmpty() || m_sheetPixmap.isNull()) {
        return;
    }
    const int cellW = m_bamMeta[QStringLiteral("cell_w")].toInt();
    const int cellH = m_bamMeta[QStringLiteral("cell_h")].toInt();
    const int cols = qMax(1, m_bamMeta[QStringLiteral("cols")].toInt());
    const int idx = m_bamFrame % frames.size();
    const int c = idx % cols;
    const int r = idx / cols;

    QPixmap framePix = m_sheetPixmap.copy(c * cellW, r * cellH, cellW, cellH);
    const int scale = qMax(2, qMin(5, 220 / qMax(1, qMax(cellW, cellH))));
    m_previewLabel->setPixmap(framePix.scaled(cellW * scale, cellH * scale, Qt::KeepAspectRatio, Qt::FastTransformation));
    m_frameLabel->setText(QStringLiteral("Frame %1/%2").arg(idx + 1).arg(frames.size()));
}

void AssetBrowserWidget::onTogglePlay()
{
    if (m_timer->isActive()) {
        m_timer->stop();
        m_playBtn->setText(QStringLiteral("Play"));
    } else {
        m_timer->start(1000 / qMax(1, m_fpsSpin->value()));
        m_playBtn->setText(QStringLiteral("Pause"));
    }
}

void AssetBrowserWidget::onExportPng()
{
    if (m_currentFile.isEmpty()) {
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("asset_gimp_prep"), {{QStringLiteral("name"), m_currentFile}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    emit statusMessage(QStringLiteral("Exported editable PNG: %1").arg(res[QStringLiteral("edit_file")].toString()));
}

void AssetBrowserWidget::onImportPng()
{
    const QString pngPath = QFileDialog::getOpenFileName(
        this, QStringLiteral("Import PNG to IE Asset"), m_bridge->rootDir(), QStringLiteral("PNG Images (*.png)"));
    if (pngPath.isEmpty()) {
        return;
    }
    const QStringList kinds = {QStringLiteral("PNG (UI)"), QStringLiteral("MOS"), QStringLiteral("TIS"), QStringLiteral("BAM"), QStringLiteral("BMP")};
    bool ok = false;
    const QString kind = QInputDialog::getItem(this, QStringLiteral("Target IE Format"), QStringLiteral("Convert to:"), kinds, 0, false, &ok);
    if (!ok) {
        return;
    }
    const QString targetName = QInputDialog::getText(
        this, QStringLiteral("Target ResRef"), QStringLiteral("ResRef (max 8 chars):"), QLineEdit::Normal, QStringLiteral("custom01"), &ok);
    if (!ok || targetName.trimmed().isEmpty()) {
        return;
    }
    QString typeKey = QStringLiteral("png");
    if (kind == QStringLiteral("MOS")) typeKey = QStringLiteral("mos");
    else if (kind == QStringLiteral("TIS")) typeKey = QStringLiteral("tis");
    else if (kind == QStringLiteral("BAM")) typeKey = QStringLiteral("bam");
    else if (kind == QStringLiteral("BMP")) typeKey = QStringLiteral("bmp");

    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("asset_import"),
        {{QStringLiteral("png"), pngPath}, {QStringLiteral("target"), targetName.trimmed()}, {QStringLiteral("type"), typeKey}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshList();
    selectAsset(res[QStringLiteral("file")].toString());
    emit statusMessage(QStringLiteral("Imported %1 cleanly.").arg(res[QStringLiteral("file")].toString()));
}

void AssetBrowserWidget::onNewGraphic()
{
    const QStringList kinds = {QStringLiteral("TIS"), QStringLiteral("MOS"), QStringLiteral("BAM"), QStringLiteral("BMP"), QStringLiteral("PNG")};
    bool ok = false;
    const QString kind = QInputDialog::getItem(this, QStringLiteral("New Graphic"), QStringLiteral("Asset Format:"), kinds, 0, false, &ok);
    if (!ok) {
        return;
    }
    const QString name = QInputDialog::getText(
        this, QStringLiteral("Asset ResRef"), QStringLiteral("Filename (e.g. ar0300):"), QLineEdit::Normal, QStringLiteral("newgfx"), &ok);
    if (!ok || name.trimmed().isEmpty()) {
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(
        QStringLiteral("asset_new"),
        {{QStringLiteral("name"), name.trimmed()}, {QStringLiteral("type"), kind.toLower()}},
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    refreshList();
    selectAsset(res[QStringLiteral("file")].toString());
    emit statusMessage(QStringLiteral("Created %1").arg(res[QStringLiteral("file")].toString()));
}

void AssetBrowserWidget::onImportEngineAsset()
{
    if (m_currentFile.isEmpty() || !m_currentFile.contains(QLatin1Char('/'))) {
        emit statusMessage(QStringLiteral("Select an Engine Source Library asset first."), true);
        return;
    }
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("source_lib_import"), {{QStringLiteral("rel_path"), m_currentFile}}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    emit statusMessage(QStringLiteral("Imported %1 into active project override.").arg(res[QStringLiteral("file")].toString()));
}

void AssetBrowserWidget::onSeedStarterAssets()
{
    QString err;
    QJsonObject res = m_bridge->call(QStringLiteral("source_lib_seed"), {}, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    emit statusMessage(QStringLiteral("Seeded %1 starter Infinity Engine assets into base & template override.").arg(res[QStringLiteral("seeded_files")].toInt()));
}
