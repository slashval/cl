/**
 * @file MapEditorWidget.cpp
 * @brief Full 8-category ARE V1.0 Visual Map & Walkmesh/Mask Editor.
 */

#include "MapEditorWidget.h"

#include <QAction>
#include <QBrush>
#include <QCheckBox>
#include <QComboBox>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QFormLayout>
#include <QGraphicsEllipseItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QImage>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMenu>
#include <QMessageBox>
#include <QMouseEvent>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QScrollBar>
#include <QSpinBox>
#include <QSplitter>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QTimer>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWheelEvent>

class MapEditorWidget::TokenItem : public QGraphicsEllipseItem {
  public:
    TokenItem(MapEditorWidget *owner, QString kind, int index,
              const QString &label, const QColor &color, qreal z,
              bool movable = true)
        : QGraphicsEllipseItem(-11, -11, 22, 22), m_owner(owner),
          m_kind(std::move(kind)), m_index(index) {
        setBrush(QBrush(color));
        setPen(QPen(Qt::white, 1.5));
        setZValue(z);
        if (movable) {
            setFlag(QGraphicsItem::ItemIsMovable, true);
            setFlag(QGraphicsItem::ItemSendsGeometryChanges, true);
        }
        setFlag(QGraphicsItem::ItemIsSelectable, true);

        auto *lbl = new QGraphicsSimpleTextItem(label, this);
        lbl->setBrush(QColor(240, 245, 252));
        lbl->setPos(14, -8);
        setToolTip(label);
    }

    QString kind() const { return m_kind; }
    int index() const { return m_index; }

  protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *ev) override {
        QGraphicsEllipseItem::mousePressEvent(ev);
        if (ev->button() == Qt::LeftButton) {
            m_owner->selectObject(m_kind, m_index);
        }
    }

    void mouseReleaseEvent(QGraphicsSceneMouseEvent *ev) override {
        QGraphicsEllipseItem::mouseReleaseEvent(ev);
        if (flags() & QGraphicsItem::ItemIsMovable) {
            m_owner->commitObjectMove(m_kind, m_index, qRound(pos().x()),
                                      qRound(pos().y()));
        }
    }

  private:
    MapEditorWidget *m_owner;
    QString m_kind;
    int m_index;
};

class MapEditorWidget::CanvasView : public QGraphicsView {
  public:
    CanvasView(MapEditorWidget *owner, QGraphicsScene *scene)
        : QGraphicsView(scene, owner), m_owner(owner) {
        setRenderHint(QPainter::Antialiasing, true);
        setRenderHint(QPainter::SmoothPixmapTransform, true);
        setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        setDragMode(QGraphicsView::NoDrag);
    }

    void resetInitialFit() { m_initialFitDone = false; }

    void setZoomLimit(double minZoom, double maxZoom) {
        if (minZoom <= 0.0 || maxZoom < minZoom)
            return;
        m_minZoom = minZoom;
        m_maxZoom = maxZoom;
    }

    void setZoomStep(double step) {
        if (step <= 1.0)
            return;
        m_zoomStep = step;
    }

    void zoomBy(double factor) {
        const double cur = transform().m11();
        const double next = cur * factor;
        if (next < m_minZoom) {
            factor = m_minZoom / cur;
        } else if (next > m_maxZoom) {
            factor = m_maxZoom / cur;
        }
        if (factor != 1.0) {
            scale(factor, factor);
        }
    }

    void zoomIn() { zoomBy(m_zoomStep); }
    void zoomOut() { zoomBy(1.0 / m_zoomStep); }

  protected:
    void resizeEvent(QResizeEvent *ev) override {
        QGraphicsView::resizeEvent(ev);
        if (!m_initialFitDone && viewport()->width() > 200 &&
            viewport()->height() > 200) {
            m_initialFitDone = true;
            m_owner->onFitView();
        }
    }

    void wheelEvent(QWheelEvent *ev) override {
        zoomBy(ev->angleDelta().y() > 0 ? m_zoomStep : (1.0 / m_zoomStep));
        ev->accept();
    }

    void mousePressEvent(QMouseEvent *ev) override {
        if (ev->button() == Qt::MiddleButton ||
            ev->button() == Qt::RightButton) {
            m_panning = true;
            m_panMoved = false;
            m_pressPos = ev->pos();
            m_lastPos = ev->pos();
            if (ev->button() == Qt::MiddleButton) {
                setCursor(Qt::ClosedHandCursor);
            }
            ev->accept();
            return;
        }
        if (ev->button() == Qt::LeftButton &&
            m_owner->m_mode != ToolMode::SelectMove) {
            m_painting = true;
            m_owner->handleCanvasClick(mapToScene(ev->pos()));
            ev->accept();
            return;
        }
        QGraphicsView::mousePressEvent(ev);
    }

    void mouseMoveEvent(QMouseEvent *ev) override {
        if (m_panning) {
            if (!m_panMoved && (ev->pos() - m_pressPos).manhattanLength() > 5) {
                m_panMoved = true;
                setCursor(Qt::ClosedHandCursor);
            }
            if (m_panMoved) {
                const QPoint delta = ev->pos() - m_lastPos;
                m_lastPos = ev->pos();
                horizontalScrollBar()->setValue(horizontalScrollBar()->value() -
                                                delta.x());
                verticalScrollBar()->setValue(verticalScrollBar()->value() -
                                              delta.y());
            }
            ev->accept();
            return;
        }
        if (m_painting) {
            m_owner->handleCanvasDrag(mapToScene(ev->pos()));
            ev->accept();
            return;
        }
        QGraphicsView::mouseMoveEvent(ev);
    }

    void mouseReleaseEvent(QMouseEvent *ev) override {
        if (m_panning && (ev->button() == Qt::MiddleButton ||
                          ev->button() == Qt::RightButton)) {
            const bool openMenu =
                (ev->button() == Qt::RightButton && !m_panMoved);
            m_panning = false;
            setCursor(Qt::ArrowCursor);
            ev->accept();
            if (openMenu) {
                QString hitKind;
                int hitIndex = -1;
                QGraphicsItem *gi = itemAt(ev->pos());
                while (gi) {
                    if (auto *tok = dynamic_cast<TokenItem *>(gi)) {
                        hitKind = tok->kind();
                        hitIndex = tok->index();
                        break;
                    }
                    gi = gi->parentItem();
                }
                m_owner->showCanvasContextMenu(ev->pos(), mapToScene(ev->pos()),
                                               hitKind, hitIndex);
            }
            return;
        }
        if (m_painting && ev->button() == Qt::LeftButton) {
            m_painting = false;
            m_owner->handleCanvasRelease();
            ev->accept();
            return;
        }
        QGraphicsView::mouseReleaseEvent(ev);
    }

  private:
    MapEditorWidget *m_owner;
    bool m_panning = false;
    bool m_panMoved = false;
    bool m_painting = false;
    bool m_initialFitDone = false;
    double m_minZoom = 0.25;
    double m_maxZoom = 4.00;
    double m_zoomStep = 1.15;
    QPoint m_pressPos;
    QPoint m_lastPos;
};

MapEditorWidget::MapEditorWidget(CliBridge *bridge, QWidget *parent)
    : QWidget(parent), m_bridge(bridge) {
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(6, 6, 6, 6);
    root->setSpacing(6);

    // Compact top strip (fits cleanly inside < 720px on small laptops)
    auto *topBar = new QHBoxLayout();
    topBar->setSpacing(4);
    m_areaCombo = new QComboBox(this);
    m_areaCombo->setMinimumWidth(95);
    m_areaCombo->setMaximumWidth(125);
    auto *newAreaBtn = new QPushButton(QStringLiteral("+ Area"), this);
    newAreaBtn->setToolTip(QStringLiteral("Create a new Area via Wizard"));

    m_modeCombo = new QComboBox(this);
    m_modeCombo->setMinimumWidth(145);
    m_modeCombo->setMaximumWidth(185);
    m_modeCombo->setMaxVisibleItems(24);
    auto *modeModel = new QStandardItemModel(m_modeCombo);
    auto addModeHdr = [&](const QString &title) {
        auto *hdr = new QStandardItem(QStringLiteral("── %1 ──").arg(title));
        hdr->setFlags(Qt::NoItemFlags);
        QFont bf = hdr->font();
        bf.setBold(true);
        hdr->setFont(bf);
        hdr->setForeground(QBrush(QColor(143, 182, 232)));
        hdr->setBackground(QBrush(QColor(34, 41, 52)));
        modeModel->appendRow(hdr);
    };
    auto addModeOpt = [&](const QString &label, ToolMode tm) {
        auto *it = new QStandardItem(QStringLiteral("  %1").arg(label));
        it->setData(static_cast<int>(tm), Qt::UserRole);
        modeModel->appendRow(it);
    };
    addModeHdr(QStringLiteral("Selection"));
    addModeOpt(QStringLiteral("Select / Drag Objects"), ToolMode::SelectMove);
    addModeHdr(QStringLiteral("Entities & Characters"));
    addModeOpt(QStringLiteral("Place Party Start"), ToolMode::PlacePartyStart);
    addModeOpt(QStringLiteral("Place Actor"), ToolMode::PlaceActor);
    addModeOpt(QStringLiteral("Place Spawn Point"), ToolMode::PlaceSpawn);
    addModeOpt(QStringLiteral("Place Entrance"), ToolMode::PlaceEntrance);
    addModeHdr(QStringLiteral("Regions & Triggers"));
    addModeOpt(QStringLiteral("Place Script Trigger"), ToolMode::PlaceScriptTrigger);
    addModeOpt(QStringLiteral("Place Trap Trigger"), ToolMode::PlaceTrapTrigger);
    addModeOpt(QStringLiteral("Place Travel Exit"), ToolMode::PlaceTravelExit);
    addModeOpt(QStringLiteral("Place Info / Examine"), ToolMode::PlaceRegion);
    addModeHdr(QStringLiteral("Props, Audio & Map Notes"));
    addModeOpt(QStringLiteral("Place Container"), ToolMode::PlaceContainer);
    addModeOpt(QStringLiteral("Place Door"), ToolMode::PlaceDoor);
    addModeOpt(QStringLiteral("Place Sound Emitter"), ToolMode::PlaceAmbient);
    addModeOpt(QStringLiteral("Place FX Emitter (BAM)"), ToolMode::PlaceAnimation);
    addModeOpt(QStringLiteral("Place Automap Note"), ToolMode::PlaceNote);
    addModeHdr(QStringLiteral("Paint Area Masks"));
    addModeOpt(QStringLiteral("Paint Walkable (SR)"), ToolMode::PaintWalkable);
    addModeOpt(QStringLiteral("Paint Blocked (SR)"), ToolMode::PaintBlocked);
    addModeOpt(QStringLiteral("Paint Lightmap (LM)"), ToolMode::PaintLightmap);
    addModeOpt(QStringLiteral("Paint Heightmap (HT)"), ToolMode::PaintHeightmap);
    m_modeCombo->setModel(modeModel);
    m_modeCombo->setCurrentIndex(1);

    m_creCombo = new QComboBox(this);
    m_creCombo->setMinimumWidth(85);
    m_creCombo->setMaximumWidth(120);
    m_brushSpin = new QSpinBox(this);
    m_brushSpin->setRange(1, 8);
    m_brushSpin->setValue(2);
    m_brushSpin->setMaximumWidth(80);
    m_brushSpin->setPrefix(QStringLiteral("Brush "));

    auto *layersBtn = new QToolButton(this);
    layersBtn->setText(QStringLiteral("Layers"));
    layersBtn->setPopupMode(QToolButton::InstantPopup);
    auto *layersMenu = new QMenu(layersBtn);
    m_chkGrid = layersMenu->addAction(QStringLiteral("Grid"));
    m_chkGrid->setCheckable(true);
    m_chkGrid->setChecked(true);
    m_chkWalkmesh = layersMenu->addAction(QStringLiteral("Walkmesh (SR)"));
    m_chkWalkmesh->setCheckable(true);
    m_chkLightmap = layersMenu->addAction(QStringLiteral("Lightmap (LM)"));
    m_chkLightmap->setCheckable(true);
    layersMenu->addSeparator();
    m_chkActors = layersMenu->addAction(QStringLiteral("Actors & Spawns"));
    m_chkActors->setCheckable(true);
    m_chkActors->setChecked(true);
    m_chkRegions = layersMenu->addAction(QStringLiteral("Regions & Triggers"));
    m_chkRegions->setCheckable(true);
    m_chkRegions->setChecked(true);
    m_chkContainersDoors = layersMenu->addAction(QStringLiteral("Containers & Doors"));
    m_chkContainersDoors->setCheckable(true);
    m_chkContainersDoors->setChecked(true);
    m_chkEntrancesNotes = layersMenu->addAction(QStringLiteral("Entrances & Notes"));
    m_chkEntrancesNotes->setCheckable(true);
    m_chkEntrancesNotes->setChecked(true);
    layersBtn->setMenu(layersMenu);

    auto *viewBtn = new QToolButton(this);
    viewBtn->setText(QStringLiteral("View"));
    viewBtn->setPopupMode(QToolButton::InstantPopup);
    auto *viewMenu = new QMenu(viewBtn);
    auto *actFit = viewMenu->addAction(QStringLiteral("Fit Area to View"));
    auto *actResetZoom = viewMenu->addAction(QStringLiteral("Reset Zoom (100%)"));
    auto *actZoomIn = viewMenu->addAction(QStringLiteral("Zoom In"));
    auto *actZoomOut = viewMenu->addAction(QStringLiteral("Zoom Out"));
    viewBtn->setMenu(viewMenu);

    topBar->addWidget(new QLabel(QStringLiteral("Area:"), this));
    topBar->addWidget(m_areaCombo);
    topBar->addWidget(newAreaBtn);
    topBar->addWidget(new QLabel(QStringLiteral("Tool:"), this));
    topBar->addWidget(m_modeCombo);
    topBar->addWidget(m_creCombo);
    topBar->addWidget(m_brushSpin);
    topBar->addWidget(layersBtn);
    topBar->addStretch();
    topBar->addWidget(viewBtn);
    root->addLayout(topBar);

    auto *splitter = new QSplitter(Qt::Horizontal, this);
    m_scene = new QGraphicsScene(this);
    m_view = new CanvasView(this, m_scene);
    m_view->setMinimumWidth(220);
    m_view->setBackgroundBrush(QColor(22, 22, 22));
    splitter->addWidget(m_view);

    // Right inspector
    auto *inspScroll = new QScrollArea(this);
    inspScroll->setWidgetResizable(true);
    inspScroll->setMinimumWidth(210);
    auto *inspBody = new QWidget(inspScroll);
    auto *inspLay = new QVBoxLayout(inspBody);
    inspLay->setContentsMargins(6, 0, 4, 0);

    auto *areaGrp = new QGroupBox(QStringLiteral("Area Properties"), inspBody);
    auto *areaForm = new QFormLayout(areaGrp);
    m_areaScriptEdit = new QLineEdit(areaGrp);
    auto *saveScrBtn =
        new QPushButton(QStringLiteral("Apply Area Script"), areaGrp);
    m_startAreaLabel = new QLabel(QStringLiteral("No"), areaGrp);
    m_setStartBtn =
        new QPushButton(QStringLiteral("Set as Starting Area"), areaGrp);
    areaForm->addRow(QStringLiteral("Script (.bcs):"), m_areaScriptEdit);
    areaForm->addRow(saveScrBtn);
    areaForm->addRow(QStringLiteral("Starting Area:"), m_startAreaLabel);
    areaForm->addRow(m_setStartBtn);
    inspLay->addWidget(areaGrp);

    auto *objGrp =
        new QGroupBox(QStringLiteral("Selected Area Object"), inspBody);
    auto *objForm = new QFormLayout(objGrp);
    m_selKindLabel = new QLabel(QStringLiteral("None"), objGrp);
    m_objNameEdit = new QLineEdit(objGrp);
    m_objXSpin = new QSpinBox(objGrp);
    m_objXSpin->setRange(0, 8192);
    m_objYSpin = new QSpinBox(objGrp);
    m_objYSpin->setRange(0, 8192);

    m_fld1Edit = new QLineEdit(objGrp);
    m_fld2Edit = new QLineEdit(objGrp);
    m_fld3Edit = new QLineEdit(objGrp);
    m_fld4Edit = new QLineEdit(objGrp);
    m_fld5Edit = new QLineEdit(objGrp);
    m_fld1Lbl = new QLabel(QStringLiteral("Field 1:"), objGrp);
    m_fld2Lbl = new QLabel(QStringLiteral("Field 2:"), objGrp);
    m_fld3Lbl = new QLabel(QStringLiteral("Field 3:"), objGrp);
    m_fld4Lbl = new QLabel(QStringLiteral("Field 4:"), objGrp);
    m_fld5Lbl = new QLabel(QStringLiteral("Field 5:"), objGrp);
    m_num1Spin = new QSpinBox(objGrp);
    m_num1Spin->setRange(0, 9999);
    m_num2Spin = new QSpinBox(objGrp);
    m_num2Spin->setRange(0, 9999);
    m_num1Lbl = new QLabel(QStringLiteral("Num 1:"), objGrp);
    m_num2Lbl = new QLabel(QStringLiteral("Num 2:"), objGrp);
    m_flagCheck = new QCheckBox(QStringLiteral("Locked / Enabled"), objGrp);

    objForm->addRow(QStringLiteral("Type:"), m_selKindLabel);
    objForm->addRow(QStringLiteral("Name:"), m_objNameEdit);
    objForm->addRow(QStringLiteral("World X:"), m_objXSpin);
    objForm->addRow(QStringLiteral("World Y:"), m_objYSpin);
    objForm->addRow(m_fld1Lbl, m_fld1Edit);
    objForm->addRow(m_fld2Lbl, m_fld2Edit);
    objForm->addRow(m_fld3Lbl, m_fld3Edit);
    objForm->addRow(m_fld4Lbl, m_fld4Edit);
    objForm->addRow(m_fld5Lbl, m_fld5Edit);
    objForm->addRow(m_num1Lbl, m_num1Spin);
    objForm->addRow(m_num2Lbl, m_num2Spin);
    objForm->addRow(QStringLiteral("Flag:"), m_flagCheck);

    auto *btnRow = new QHBoxLayout();
    m_saveObjBtn = new QPushButton(QStringLiteral("Save Object"), objGrp);
    m_delObjBtn = new QPushButton(QStringLiteral("Delete"), objGrp);
    btnRow->addWidget(m_saveObjBtn);
    btnRow->addWidget(m_delObjBtn);
    objForm->addRow(btnRow);

    auto *jumpRow = new QHBoxLayout();
    m_openDlgBtn = new QPushButton(QStringLiteral("Edit Dialog"), objGrp);
    m_openScrBtn = new QPushButton(QStringLiteral("Edit Script"), objGrp);
    m_buildEventBtn = new QPushButton(QStringLiteral("Build Event..."), objGrp);
    jumpRow->addWidget(m_openDlgBtn);
    jumpRow->addWidget(m_openScrBtn);
    jumpRow->addWidget(m_buildEventBtn);
    objForm->addRow(jumpRow);
    inspLay->addWidget(objGrp);

    // Container Inventory sub-editor
    m_itemsGroup =
        new QGroupBox(QStringLiteral("Container Inventory Items"), inspBody);
    auto *cLay = new QVBoxLayout(m_itemsGroup);
    m_contItemsList = new QListWidget(m_itemsGroup);
    m_contItemsList->setMaximumHeight(95);
    auto *cAddRow = new QHBoxLayout();
    m_itemAddCombo = new QComboBox(m_itemsGroup);
    auto *addItemBtn =
        new QPushButton(QStringLiteral("Add Item"), m_itemsGroup);
    auto *remItemBtn = new QPushButton(QStringLiteral("Remove"), m_itemsGroup);
    cAddRow->addWidget(m_itemAddCombo, 1);
    cAddRow->addWidget(addItemBtn);
    cAddRow->addWidget(remItemBtn);
    cLay->addWidget(m_contItemsList);
    cLay->addLayout(cAddRow);
    m_itemsGroup->setVisible(false);
    inspLay->addWidget(m_itemsGroup);

    // Background & Masks
    auto *gfxGrp =
        new QGroupBox(QStringLiteral("Background && Masks"), inspBody);
    auto *gfxLay = new QVBoxLayout(gfxGrp);
    auto *importBgBtn =
        new QPushButton(QStringLiteral("Import Background Image..."), gfxGrp);
    auto *resizeBgBtn =
        new QPushButton(QStringLiteral("Resize Background..."), gfxGrp);
    auto *editMapBtn =
        new QPushButton(QStringLiteral("Open Map PNG in GIMP"), gfxGrp);
    auto *editSrBtn =
        new QPushButton(QStringLiteral("Open Walkmesh SR in GIMP"), gfxGrp);
    auto *editLmBtn =
        new QPushButton(QStringLiteral("Open Lightmap LM in GIMP"), gfxGrp);
    auto *editHtBtn =
        new QPushButton(QStringLiteral("Open Heightmap HT in GIMP"), gfxGrp);
    auto *syncBtn = new QPushButton(
        QStringLiteral("Sync Area PNG -> TIS + MOS + WED"), gfxGrp);
    gfxLay->addWidget(importBgBtn);
    gfxLay->addWidget(resizeBgBtn);
    gfxLay->addWidget(editMapBtn);
    gfxLay->addWidget(editSrBtn);
    gfxLay->addWidget(editLmBtn);
    gfxLay->addWidget(editHtBtn);
    gfxLay->addWidget(syncBtn);
    inspLay->addWidget(gfxGrp);
    inspLay->addStretch();

    inspScroll->setWidget(inspBody);
    splitter->addWidget(inspScroll);
    splitter->setStretchFactor(0, 4);
    splitter->setStretchFactor(1, 1);
    root->addWidget(splitter, 1);

    connect(m_areaCombo, &QComboBox::currentTextChanged, this,
            [this](const QString &txt) {
                if (!txt.isEmpty() && txt != m_areaName) {
                    saveIfDirty();
                    loadArea(txt);
                }
            });
    connect(newAreaBtn, &QPushButton::clicked, this,
            &MapEditorWidget::newAreaWizardRequested);
    connect(m_modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MapEditorWidget::onModeChanged);
    for (auto *chk :
         {m_chkGrid, m_chkWalkmesh, m_chkLightmap, m_chkActors, m_chkRegions,
          m_chkContainersDoors, m_chkEntrancesNotes}) {
        connect(chk, &QAction::toggled, this,
                &MapEditorWidget::onLayerToggled);
    }
    connect(actFit, &QAction::triggered, this, &MapEditorWidget::onFitView);
    connect(actResetZoom, &QAction::triggered, this,
            [this]() { m_view->resetTransform(); });
    connect(actZoomIn, &QAction::triggered, this, [this]() { m_view->zoomIn(); });
    connect(actZoomOut, &QAction::triggered, this, [this]() { m_view->zoomOut(); });
    connect(m_areaScriptEdit, &QLineEdit::textEdited, this, [this]() {
        if (!m_loadingUi && !m_areaName.isEmpty())
            m_areaScriptDirty = true;
    });
    auto markObjDirty = [this]() {
        if (!m_loadingUi && !m_selectedKind.isEmpty())
            m_objDirty = true;
    };
    for (auto *le : {m_objNameEdit, m_fld1Edit, m_fld2Edit, m_fld3Edit,
                     m_fld4Edit, m_fld5Edit}) {
        connect(le, &QLineEdit::textEdited, this, markObjDirty);
    }
    for (auto *sp : {m_objXSpin, m_objYSpin, m_num1Spin, m_num2Spin}) {
        connect(sp, QOverload<int>::of(&QSpinBox::valueChanged), this,
                markObjDirty);
    }
    connect(m_flagCheck, &QCheckBox::toggled, this, markObjDirty);
    m_contItemsList->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_contItemsList, &QListWidget::customContextMenuRequested, this,
            [this](const QPoint &pos) {
                if (!m_contItemsList->itemAt(pos))
                    return;
                QMenu menu(this);
                menu.addAction(QStringLiteral("Remove Container Item"), this,
                               &MapEditorWidget::onRemoveContainerItem);
                menu.exec(m_contItemsList->viewport()->mapToGlobal(pos));
            });
    connect(saveScrBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onSaveAreaScript);
    connect(m_setStartBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onSetStartingArea);
    connect(m_saveObjBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onSaveSelectedObject);
    connect(m_delObjBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onDeleteSelectedObject);
    connect(addItemBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onAddContainerItem);
    connect(remItemBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onRemoveContainerItem);
    connect(importBgBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onImportAreaBg);
    connect(resizeBgBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onResizeAreaBg);
    connect(syncBtn, &QPushButton::clicked, this,
            &MapEditorWidget::onSyncAreaGfx);
    connect(m_openDlgBtn, &QPushButton::clicked, this, [this]() {
        const QString d = m_fld2Edit->text().trimmed();
        if (!d.isEmpty())
            emit openDialogRequested(d);
    });
    connect(m_openScrBtn, &QPushButton::clicked, this, [this]() {
        const QString s = (m_selectedKind == QStringLiteral("actor"))
                              ? m_fld3Edit->text().trimmed()
                              : m_fld5Edit->text().trimmed();
        if (!s.isEmpty())
            emit openScriptRequested(s);
    });
    connect(m_buildEventBtn, &QPushButton::clicked, this, [this]() {
        QLineEdit *scrEdit = (m_selectedKind == QStringLiteral("actor"))
                                 ? m_fld3Edit
                                 : m_fld5Edit;
        QString s = scrEdit->text().trimmed();
        if (s.isEmpty() && !m_objNameEdit->text().trimmed().isEmpty()) {
            s = m_objNameEdit->text().trimmed().toUpper().left(8);
            scrEdit->setText(s);
            onSaveSelectedObject();
        }
        if (!s.isEmpty())
            emit buildScriptEventRequested(s);
    });
    connect(editMapBtn, &QPushButton::clicked, this, [this]() {
        const QString wed = m_areaData.value(QStringLiteral("area"))
                                .toObject()
                                .value(QStringLiteral("wed"))
                                .toString()
                                .toLower();
        if (!wed.isEmpty())
            emit openGimpRequested(wed + QStringLiteral(".png"));
    });
    connect(editSrBtn, &QPushButton::clicked, this, [this]() {
        const QString wed = m_areaData.value(QStringLiteral("area"))
                                .toObject()
                                .value(QStringLiteral("wed"))
                                .toString();
        if (!wed.isEmpty())
            emit openGimpRequested(wed + QStringLiteral("SR.BMP"));
    });
    connect(editLmBtn, &QPushButton::clicked, this, [this]() {
        const QString wed = m_areaData.value(QStringLiteral("area"))
                                .toObject()
                                .value(QStringLiteral("wed"))
                                .toString();
        if (!wed.isEmpty())
            emit openGimpRequested(wed + QStringLiteral("LM.BMP"));
    });
    connect(editHtBtn, &QPushButton::clicked, this, [this]() {
        const QString wed = m_areaData.value(QStringLiteral("area"))
                                .toObject()
                                .value(QStringLiteral("wed"))
                                .toString();
        if (!wed.isEmpty())
            emit openGimpRequested(wed + QStringLiteral("HT.BMP"));
    });

    loadArea(QString());
}

void MapEditorWidget::loadArea(const QString &areaName) {
    QString err;
    const QJsonObject res =
        m_bridge->call(QStringLiteral("area_load"),
                       {{QStringLiteral("name"), areaName}}, &err);
    if (!err.isEmpty() || res.isEmpty()) {
        emit statusMessage(
            err.isEmpty() ? QStringLiteral("Failed to load area.") : err, true);
        return;
    }

    m_areaData = res;
    m_areaName = res.value(QStringLiteral("area"))
                     .toObject()
                     .value(QStringLiteral("file"))
                     .toString(areaName);
    m_worldW = res.value(QStringLiteral("world_w")).toInt(1280);
    m_worldH = res.value(QStringLiteral("world_h")).toInt(960);

    m_areaCombo->blockSignals(true);
    m_areaCombo->clear();
    for (const QJsonValue &v : res.value(QStringLiteral("areas")).toArray())
        m_areaCombo->addItem(v.toString());
    m_areaCombo->setCurrentText(m_areaName);
    m_areaCombo->blockSignals(false);

    m_creCombo->clear();
    for (const QJsonValue &v : res.value(QStringLiteral("creatures")).toArray())
        m_creCombo->addItem(v.toString());
    m_itemAddCombo->clear();
    for (const QJsonValue &v : res.value(QStringLiteral("items")).toArray())
        m_itemAddCombo->addItem(v.toString().toUpper());

    m_loadingUi = true;
    m_areaScriptEdit->setText(res.value(QStringLiteral("area"))
                                  .toObject()
                                  .value(QStringLiteral("script"))
                                  .toString());
    m_areaScriptDirty = false;
    m_objDirty = false;
    m_loadingUi = false;
    const bool isStart = res.value(QStringLiteral("is_start_area")).toBool();
    m_startAreaLabel->setText(isStart ? QStringLiteral("Yes")
                                      : QStringLiteral("No"));
    m_setStartBtn->setEnabled(!isStart);
    rebuildScene();
    m_view->resetInitialFit();
    QTimer::singleShot(0, this, &MapEditorWidget::onFitView);

    const QJsonObject a = res.value(QStringLiteral("area")).toObject();
    if (!a.value(QStringLiteral("actors")).toArray().isEmpty()) {
        selectObject(QStringLiteral("actor"), 0);
    } else if (!a.value(QStringLiteral("containers")).toArray().isEmpty()) {
        selectObject(QStringLiteral("container"), 0);
    } else if (!a.value(QStringLiteral("entrances")).toArray().isEmpty()) {
        selectObject(QStringLiteral("entrance"), 0);
    } else {
        m_selectedKind.clear();
        m_selectedIndex = -1;
        updateInspectorVisibility();
    }
}

void MapEditorWidget::refreshTextures() { loadArea(m_areaName); }

void MapEditorWidget::rebuildScene() {
    m_scene->clear();
    m_scene->setSceneRect(0, 0, m_worldW, m_worldH);
    m_bgItem = m_srItem = m_lmItem = nullptr;

    const QString mapImg =
        m_areaData.value(QStringLiteral("map_image")).toString();
    if (!mapImg.isEmpty()) {
        QPixmap pm(mapImg);
        if (!pm.isNull()) {
            m_bgItem = m_scene->addPixmap(pm);
            m_bgItem->setZValue(0);
        }
    }

    const QString srPath =
        m_areaData.value(QStringLiteral("sr_image")).toString();
    if (!srPath.isEmpty()) {
        QImage sr(srPath);
        if (!sr.isNull()) {
            QImage rgba(sr.size(), QImage::Format_RGBA8888);
            for (int y = 0; y < sr.height(); ++y) {
                for (int x = 0; x < sr.width(); ++x) {
                    const int idx = sr.format() == QImage::Format_Indexed8
                                        ? sr.pixelIndex(x, y)
                                        : qGray(sr.pixel(x, y));
                    const bool pass = (idx >= 1 && idx <= 7) || idx == 9 ||
                                      idx == 14 || idx == 15;
                    rgba.setPixelColor(x, y,
                                       pass ? QColor(60, 200, 120, 75)
                                            : QColor(220, 70, 70, 115));
                }
            }
            m_srItem = m_scene->addPixmap(
                QPixmap::fromImage(rgba.scaled(m_worldW, m_worldH)));
            m_srItem->setZValue(2);
            m_srItem->setVisible(m_chkWalkmesh->isChecked());
        }
    }

    const QString lmPath =
        m_areaData.value(QStringLiteral("lm_image")).toString();
    if (!lmPath.isEmpty()) {
        QPixmap lm(lmPath);
        if (!lm.isNull()) {
            m_lmItem = m_scene->addPixmap(lm.scaled(m_worldW, m_worldH));
            m_lmItem->setOpacity(0.42);
            m_lmItem->setZValue(3);
            m_lmItem->setVisible(m_chkLightmap->isChecked());
        }
    }

    if (m_chkGrid->isChecked()) {
        QPen gridPen(QColor(130, 160, 195, 50), 1);
        for (int x = 0; x <= m_worldW; x += 64)
            m_scene->addLine(x, 0, x, m_worldH, gridPen)->setZValue(4);
        for (int y = 0; y <= m_worldH; y += 64)
            m_scene->addLine(0, y, m_worldW, y, gridPen)->setZValue(4);
    }

    const QJsonObject area =
        m_areaData.value(QStringLiteral("area")).toObject();

    if (m_chkRegions->isChecked()) {
        for (const QJsonValue &rv :
             area.value(QStringLiteral("regions")).toArray()) {
            const QJsonObject r = rv.toObject();
            const QJsonArray bb = r.value(QStringLiteral("bbox")).toArray();
            if (bb.size() == 4) {
                const int x0 = bb[0].toInt(), y0 = bb[1].toInt(),
                          x1 = bb[2].toInt(), y1 = bb[3].toInt();
                const QColor col = r.value(QStringLiteral("type")).toString() ==
                                           QStringLiteral("Travel")
                                       ? QColor(175, 130, 235)
                                       : QColor(95, 175, 225);
                m_scene
                    ->addRect(x0, y0, qMax(12, x1 - x0), qMax(12, y1 - y0),
                              QPen(col, 1.5))
                    ->setZValue(6);
                auto *tok = new TokenItem(
                    this, QStringLiteral("region"),
                    r.value(QStringLiteral("index")).toInt(),
                    QStringLiteral("[R] %1").arg(
                        r.value(QStringLiteral("name")).toString()),
                    col, 8);
                tok->setPos(r.value(QStringLiteral("cx")).toInt(),
                            r.value(QStringLiteral("cy")).toInt());
                m_scene->addItem(tok);
            }
        }
    }

    if (m_chkContainersDoors->isChecked()) {
        for (const QJsonValue &cv :
             area.value(QStringLiteral("containers")).toArray()) {
            const QJsonObject c = cv.toObject();
            const QJsonArray bb = c.value(QStringLiteral("bbox")).toArray();
            if (bb.size() == 4) {
                m_scene
                    ->addRect(bb[0].toInt(), bb[1].toInt(),
                              qMax(16, bb[2].toInt() - bb[0].toInt()),
                              qMax(16, bb[3].toInt() - bb[1].toInt()),
                              QPen(QColor(70, 210, 200), 1.5))
                    ->setZValue(6);
            }
            auto *tok =
                new TokenItem(this, QStringLiteral("container"),
                              c.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("[C] %1").arg(
                                  c.value(QStringLiteral("name")).toString()),
                              QColor(65, 205, 195), 9);
            tok->setPos(c.value(QStringLiteral("x")).toInt(),
                        c.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &dv :
             area.value(QStringLiteral("doors")).toArray()) {
            const QJsonObject d = dv.toObject();
            const QJsonArray bb = d.value(QStringLiteral("bbox")).toArray();
            if (bb.size() == 4) {
                m_scene
                    ->addRect(bb[0].toInt(), bb[1].toInt(),
                              qMax(16, bb[2].toInt() - bb[0].toInt()),
                              qMax(16, bb[3].toInt() - bb[1].toInt()),
                              QPen(QColor(245, 155, 70), 2.0))
                    ->setZValue(6);
            }
            auto *tok =
                new TokenItem(this, QStringLiteral("door"),
                              d.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("[D] %1").arg(
                                  d.value(QStringLiteral("name")).toString()),
                              QColor(245, 155, 70), 9);
            tok->setPos(d.value(QStringLiteral("x")).toInt(),
                        d.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
    }

    if (m_chkEntrancesNotes->isChecked()) {
        for (const QJsonValue &ev :
             area.value(QStringLiteral("entrances")).toArray()) {
            const QJsonObject e = ev.toObject();
            auto *tok =
                new TokenItem(this, QStringLiteral("entrance"),
                              e.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("[E] %1").arg(
                                  e.value(QStringLiteral("name")).toString()),
                              QColor(85, 225, 130), 9);
            tok->setPos(e.value(QStringLiteral("x")).toInt(),
                        e.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &av :
             area.value(QStringLiteral("ambients")).toArray()) {
            const QJsonObject a = av.toObject();
            auto *tok = new TokenItem(
                this, QStringLiteral("ambient"),
                a.value(QStringLiteral("index")).toInt(),
                QStringLiteral("[SND] %1")
                    .arg(a.value(QStringLiteral("name")).toString()),
                QColor(175, 120, 240), 9);
            tok->setPos(a.value(QStringLiteral("x")).toInt(),
                        a.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &anv :
             area.value(QStringLiteral("animations")).toArray()) {
            const QJsonObject a = anv.toObject();
            auto *tok = new TokenItem(
                this, QStringLiteral("animation"),
                a.value(QStringLiteral("index")).toInt(),
                QStringLiteral("[ANI] %1")
                    .arg(a.value(QStringLiteral("name")).toString()),
                QColor(235, 120, 185), 9);
            tok->setPos(a.value(QStringLiteral("x")).toInt(),
                        a.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &nv :
             area.value(QStringLiteral("notes")).toArray()) {
            const QJsonObject n = nv.toObject();
            auto *tok =
                new TokenItem(this, QStringLiteral("note"),
                              n.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("[N] %1").arg(
                                  n.value(QStringLiteral("name")).toString()),
                              QColor(220, 230, 250), 9);
            tok->setPos(n.value(QStringLiteral("x")).toInt(),
                        n.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
    }

    if (m_chkActors->isChecked()) {
        for (const QJsonValue &sv :
             m_areaData.value(QStringLiteral("party_spawns")).toArray()) {
            const QJsonObject s = sv.toObject();
            auto *tok = new TokenItem(
                this, QStringLiteral("party_spawn"),
                s.value(QStringLiteral("index")).toInt(),
                QStringLiteral("[Party] %1")
                    .arg(s.value(QStringLiteral("label")).toString()),
                QColor(90, 215, 145), 11);
            tok->setPos(s.value(QStringLiteral("x")).toInt(),
                        s.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &spv :
             area.value(QStringLiteral("spawns")).toArray()) {
            const QJsonObject sp = spv.toObject();
            auto *tok =
                new TokenItem(this, QStringLiteral("spawn"),
                              sp.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("[SP] %1").arg(
                                  sp.value(QStringLiteral("name")).toString()),
                              QColor(240, 225, 90), 10);
            tok->setPos(sp.value(QStringLiteral("x")).toInt(),
                        sp.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
        for (const QJsonValue &av :
             area.value(QStringLiteral("actors")).toArray()) {
            const QJsonObject a = av.toObject();
            auto *tok =
                new TokenItem(this, QStringLiteral("actor"),
                              a.value(QStringLiteral("index")).toInt(),
                              QStringLiteral("%1 [%2]").arg(
                                  a.value(QStringLiteral("name")).toString(),
                                  a.value(QStringLiteral("cre")).toString()),
                              QColor(235, 180, 75), 12);
            tok->setPos(a.value(QStringLiteral("x")).toInt(),
                        a.value(QStringLiteral("y")).toInt());
            m_scene->addItem(tok);
        }
    }
}

void MapEditorWidget::updateInspectorVisibility() {
    auto setRowVis = [](QLabel *l, QWidget *w, const QString &cap) {
        const bool vis = !cap.isEmpty();
        l->setVisible(vis);
        w->setVisible(vis);
        if (vis)
            l->setText(cap);
    };

    const QString k = m_selectedKind;
    m_selKindLabel->setText(k.isEmpty() ? QStringLiteral("None") : k.toUpper());
    m_itemsGroup->setVisible(k == QStringLiteral("container"));
    m_openDlgBtn->setEnabled(k == QStringLiteral("actor") &&
                             !m_fld2Edit->text().trimmed().isEmpty());
    m_openScrBtn->setEnabled(
        (k == QStringLiteral("actor") &&
         !m_fld3Edit->text().trimmed().isEmpty()) ||
        ((k == QStringLiteral("region") || k == QStringLiteral("container") ||
          k == QStringLiteral("door")) &&
         !m_fld5Edit->text().trimmed().isEmpty()));
    m_delObjBtn->setEnabled(!k.isEmpty() && k != QStringLiteral("party_spawn"));

    if (k == QStringLiteral("actor")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("CRE ResRef:"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QStringLiteral("Dialog (.dlg):"));
        setRowVis(m_fld3Lbl, m_fld3Edit, QStringLiteral("Override Script:"));
        setRowVis(m_fld4Lbl, m_fld4Edit, QString());
        setRowVis(m_fld5Lbl, m_fld5Edit, QString());
        setRowVis(m_num1Lbl, m_num1Spin, QStringLiteral("Orientation (0-15):"));
        setRowVis(m_num2Lbl, m_num2Spin, QString());
        m_flagCheck->setVisible(false);
    } else if (k == QStringLiteral("region")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("Dest Area (.are):"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QStringLiteral("Dest Entrance:"));
        setRowVis(m_fld3Lbl, m_fld3Edit, QStringLiteral("Info Text:"));
        setRowVis(m_fld4Lbl, m_fld4Edit, QStringLiteral("Key Item:"));
        setRowVis(m_fld5Lbl, m_fld5Edit, QStringLiteral("Region Script:"));
        setRowVis(m_num1Lbl, m_num1Spin,
                  QStringLiteral("Type (0=Prox,1=Info,2=Trvl):"));
        setRowVis(m_num2Lbl, m_num2Spin, QStringLiteral("Trap Detect %:"));
        m_flagCheck->setText(QStringLiteral("Trapped"));
        m_flagCheck->setVisible(true);
    } else if (k == QStringLiteral("container")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QString());
        setRowVis(m_fld2Lbl, m_fld2Edit, QString());
        setRowVis(m_fld3Lbl, m_fld3Edit, QString());
        setRowVis(m_fld4Lbl, m_fld4Edit, QStringLiteral("Key Item:"));
        setRowVis(m_fld5Lbl, m_fld5Edit, QStringLiteral("Script (.bcs):"));
        setRowVis(m_num1Lbl, m_num1Spin, QStringLiteral("Lock Difficulty:"));
        setRowVis(m_num2Lbl, m_num2Spin, QStringLiteral("Container Type:"));
        m_flagCheck->setText(QStringLiteral("Locked"));
        m_flagCheck->setVisible(true);
    } else if (k == QStringLiteral("door")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("Door ID:"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QStringLiteral("Open Sound:"));
        setRowVis(m_fld3Lbl, m_fld3Edit, QStringLiteral("Close Sound:"));
        setRowVis(m_fld4Lbl, m_fld4Edit, QStringLiteral("Key Item:"));
        setRowVis(m_fld5Lbl, m_fld5Edit, QStringLiteral("Door Script:"));
        setRowVis(m_num1Lbl, m_num1Spin, QStringLiteral("Lock Difficulty:"));
        setRowVis(m_num2Lbl, m_num2Spin, QString());
        m_flagCheck->setText(QStringLiteral("Locked"));
        m_flagCheck->setVisible(true);
    } else if (k == QStringLiteral("spawn")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("Creatures (comma):"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QString());
        setRowVis(m_fld3Lbl, m_fld3Edit, QString());
        setRowVis(m_fld4Lbl, m_fld4Edit, QString());
        setRowVis(m_fld5Lbl, m_fld5Edit, QString());
        setRowVis(m_num1Lbl, m_num1Spin, QStringLiteral("Frequency:"));
        setRowVis(m_num2Lbl, m_num2Spin, QStringLiteral("Max Count:"));
        m_flagCheck->setText(QStringLiteral("Spawn Enabled"));
        m_flagCheck->setVisible(true);
    } else if (k == QStringLiteral("ambient")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("Sound WAV:"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QString());
        setRowVis(m_fld3Lbl, m_fld3Edit, QString());
        setRowVis(m_fld4Lbl, m_fld4Edit, QString());
        setRowVis(m_fld5Lbl, m_fld5Edit, QString());
        setRowVis(m_num1Lbl, m_num1Spin, QStringLiteral("Radius:"));
        setRowVis(m_num2Lbl, m_num2Spin, QStringLiteral("Volume %:"));
        m_flagCheck->setVisible(false);
    } else if (k == QStringLiteral("animation")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QStringLiteral("BAM ResRef:"));
        setRowVis(m_fld2Lbl, m_fld2Edit, QString());
        setRowVis(m_fld3Lbl, m_fld3Edit, QString());
        setRowVis(m_fld4Lbl, m_fld4Edit, QString());
        setRowVis(m_fld5Lbl, m_fld5Edit, QString());
        setRowVis(m_num1Lbl, m_num1Spin, QString());
        setRowVis(m_num2Lbl, m_num2Spin, QString());
        m_flagCheck->setVisible(false);
    } else if (k == QStringLiteral("entrance") || k == QStringLiteral("note")) {
        setRowVis(m_fld1Lbl, m_fld1Edit, QString());
        setRowVis(m_fld2Lbl, m_fld2Edit, QString());
        setRowVis(m_fld3Lbl, m_fld3Edit, QString());
        setRowVis(m_fld4Lbl, m_fld4Edit, QString());
        setRowVis(m_fld5Lbl, m_fld5Edit, QString());
        setRowVis(m_num1Lbl, m_num1Spin,
                  k == QStringLiteral("entrance")
                      ? QStringLiteral("Face (0-15):")
                      : QStringLiteral("Color (0-7):"));
        setRowVis(m_num2Lbl, m_num2Spin, QString());
        m_flagCheck->setVisible(false);
    } else {
        for (auto *l : {m_fld1Lbl, m_fld2Lbl, m_fld3Lbl, m_fld4Lbl, m_fld5Lbl,
                        m_num1Lbl, m_num2Lbl})
            l->setVisible(false);
        for (QWidget *w : {static_cast<QWidget *>(m_fld1Edit),
                           static_cast<QWidget *>(m_fld2Edit),
                           static_cast<QWidget *>(m_fld3Edit),
                           static_cast<QWidget *>(m_fld4Edit),
                           static_cast<QWidget *>(m_fld5Edit),
                           static_cast<QWidget *>(m_num1Spin),
                           static_cast<QWidget *>(m_num2Spin),
                           static_cast<QWidget *>(m_flagCheck)}) {
            w->setVisible(false);
        }
    }
}

void MapEditorWidget::selectObject(const QString &kind, int index) {
    m_loadingUi = true;
    m_selectedKind = kind;
    m_selectedIndex = index;
    const QJsonObject area =
        m_areaData.value(QStringLiteral("area")).toObject();

    auto findByIdx = [&](const QString &key) -> QJsonObject {
        for (const QJsonValue &v : area.value(key).toArray()) {
            const QJsonObject o = v.toObject();
            if (o.value(QStringLiteral("index")).toInt() == index)
                return o;
        }
        return {};
    };

    if (kind == QStringLiteral("party_spawn")) {
        for (const QJsonValue &v :
             m_areaData.value(QStringLiteral("party_spawns")).toArray()) {
            const QJsonObject s = v.toObject();
            if (s.value(QStringLiteral("index")).toInt() == index) {
                m_objNameEdit->setText(
                    QStringLiteral("Party: %1")
                        .arg(s.value(QStringLiteral("label")).toString()));
                m_objXSpin->setValue(s.value(QStringLiteral("x")).toInt());
                m_objYSpin->setValue(s.value(QStringLiteral("y")).toInt());
                break;
            }
        }
    } else if (kind == QStringLiteral("actor")) {
        const QJsonObject a = findByIdx(QStringLiteral("actors"));
        m_objNameEdit->setText(a.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(a.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(a.value(QStringLiteral("y")).toInt());
        m_fld1Edit->setText(a.value(QStringLiteral("cre")).toString());
        m_fld2Edit->setText(a.value(QStringLiteral("dialog")).toString());
        m_fld3Edit->setText(
            a.value(QStringLiteral("script_override")).toString());
        m_num1Spin->setValue(a.value(QStringLiteral("orientation")).toInt());
    } else if (kind == QStringLiteral("region")) {
        const QJsonObject r = findByIdx(QStringLiteral("regions"));
        m_objNameEdit->setText(r.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(r.value(QStringLiteral("cx")).toInt());
        m_objYSpin->setValue(r.value(QStringLiteral("cy")).toInt());
        m_fld1Edit->setText(r.value(QStringLiteral("dest")).toString());
        m_fld2Edit->setText(r.value(QStringLiteral("entrance")).toString());
        m_fld3Edit->setText(r.value(QStringLiteral("info_text")).toString());
        m_fld4Edit->setText(r.value(QStringLiteral("key")).toString());
        m_fld5Edit->setText(r.value(QStringLiteral("script")).toString());
        m_num1Spin->setValue(r.value(QStringLiteral("type_id")).toInt());
        m_num2Spin->setValue(r.value(QStringLiteral("trap_detect")).toInt());
        m_flagCheck->setChecked(r.value(QStringLiteral("trapped")).toBool());
    } else if (kind == QStringLiteral("container")) {
        const QJsonObject c = findByIdx(QStringLiteral("containers"));
        m_objNameEdit->setText(c.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(c.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(c.value(QStringLiteral("y")).toInt());
        m_fld4Edit->setText(c.value(QStringLiteral("key")).toString());
        m_fld5Edit->setText(c.value(QStringLiteral("script")).toString());
        m_num1Spin->setValue(c.value(QStringLiteral("lock_diff")).toInt());
        m_num2Spin->setValue(c.value(QStringLiteral("type_id")).toInt(2));
        m_flagCheck->setChecked(c.value(QStringLiteral("locked")).toBool());
        m_contItemsList->clear();
        for (const QJsonValue &iv :
             c.value(QStringLiteral("items")).toArray()) {
            const QJsonObject it = iv.toObject();
            auto *row = new QListWidgetItem(
                QStringLiteral("%1 x%2")
                    .arg(it.value(QStringLiteral("resref")).toString())
                    .arg(it.value(QStringLiteral("charges")).toInt(1)));
            row->setData(Qt::UserRole, it);
            m_contItemsList->addItem(row);
        }
    } else if (kind == QStringLiteral("door")) {
        const QJsonObject d = findByIdx(QStringLiteral("doors"));
        m_objNameEdit->setText(d.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(d.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(d.value(QStringLiteral("y")).toInt());
        m_fld1Edit->setText(d.value(QStringLiteral("door_id")).toString());
        m_fld2Edit->setText(d.value(QStringLiteral("open_sound")).toString());
        m_fld3Edit->setText(d.value(QStringLiteral("close_sound")).toString());
        m_fld4Edit->setText(d.value(QStringLiteral("key")).toString());
        m_fld5Edit->setText(d.value(QStringLiteral("script")).toString());
        m_num1Spin->setValue(d.value(QStringLiteral("lock_diff")).toInt());
        m_flagCheck->setChecked(d.value(QStringLiteral("locked")).toBool());
    } else if (kind == QStringLiteral("entrance")) {
        const QJsonObject e = findByIdx(QStringLiteral("entrances"));
        m_objNameEdit->setText(e.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(e.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(e.value(QStringLiteral("y")).toInt());
        m_num1Spin->setValue(e.value(QStringLiteral("face")).toInt());
    } else if (kind == QStringLiteral("spawn")) {
        const QJsonObject sp = findByIdx(QStringLiteral("spawns"));
        m_objNameEdit->setText(sp.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(sp.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(sp.value(QStringLiteral("y")).toInt());
        QStringList cres;
        for (const QJsonValue &cv :
             sp.value(QStringLiteral("creatures")).toArray())
            cres << cv.toString();
        m_fld1Edit->setText(cres.join(QStringLiteral(", ")));
        m_num1Spin->setValue(sp.value(QStringLiteral("frequency")).toInt(30));
        m_num2Spin->setValue(
            sp.value(QStringLiteral("max_creatures")).toInt(1));
        m_flagCheck->setChecked(
            sp.value(QStringLiteral("enabled")).toBool(true));
    } else if (kind == QStringLiteral("ambient")) {
        const QJsonObject a = findByIdx(QStringLiteral("ambients"));
        m_objNameEdit->setText(a.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(a.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(a.value(QStringLiteral("y")).toInt());
        m_fld1Edit->setText(a.value(QStringLiteral("wav")).toString());
        m_num1Spin->setValue(a.value(QStringLiteral("radius")).toInt(320));
        m_num2Spin->setValue(a.value(QStringLiteral("volume")).toInt(80));
    } else if (kind == QStringLiteral("animation")) {
        const QJsonObject a = findByIdx(QStringLiteral("animations"));
        m_objNameEdit->setText(a.value(QStringLiteral("name")).toString());
        m_objXSpin->setValue(a.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(a.value(QStringLiteral("y")).toInt());
        m_fld1Edit->setText(a.value(QStringLiteral("bam")).toString());
    } else if (kind == QStringLiteral("note")) {
        const QJsonObject n = findByIdx(QStringLiteral("notes"));
        m_objNameEdit->setText(n.value(QStringLiteral("text")).toString());
        m_objXSpin->setValue(n.value(QStringLiteral("x")).toInt());
        m_objYSpin->setValue(n.value(QStringLiteral("y")).toInt());
        m_num1Spin->setValue(n.value(QStringLiteral("color")).toInt());
    }
    updateInspectorVisibility();
    m_objDirty = false;
    m_loadingUi = false;
}

bool MapEditorWidget::saveIfDirty() {
    if (m_areaName.isEmpty())
        return true;
    if (m_areaScriptDirty)
        onSaveAreaScript();
    if (m_objDirty && !m_selectedKind.isEmpty() && m_selectedIndex >= 0)
        onSaveSelectedObject();
    return !hasUnsavedChanges();
}

void MapEditorWidget::showCanvasContextMenu(const QPoint &viewPos,
                                            const QPointF &scenePos,
                                            const QString &hitKind,
                                            int hitIndex) {
    QMenu menu(this);
    if (!hitKind.isEmpty() && hitIndex >= 0) {
        selectObject(hitKind, hitIndex);
        QAction *hdr = menu.addAction(
            QStringLiteral("%1: %2")
                .arg(hitKind.toUpper(), m_objNameEdit->text().trimmed()));
        hdr->setEnabled(false);
        if (hitKind == QStringLiteral("actor") &&
            !m_fld2Edit->text().trimmed().isEmpty()) {
            const QString dlgName = m_fld2Edit->text().trimmed();
            menu.addAction(QStringLiteral("Edit Dialog (%1)").arg(dlgName),
                           this,
                           [this, dlgName]() { emit openDialogRequested(dlgName); });
        }
        const QString scrName = (hitKind == QStringLiteral("actor"))
                                    ? m_fld3Edit->text().trimmed()
                                    : m_fld5Edit->text().trimmed();
        if (!scrName.isEmpty()) {
            menu.addAction(
                QStringLiteral("Edit Script (%1)").arg(scrName), this,
                [this, scrName]() { emit openScriptRequested(scrName); });
        }
        if (hitKind != QStringLiteral("party_spawn")) {
            menu.addAction(QStringLiteral("Build Visual Event..."), this,
                           [this]() { m_buildEventBtn->click(); });
            menu.addAction(QStringLiteral("Delete %1").arg(hitKind), this,
                           &MapEditorWidget::onDeleteSelectedObject);
        }
        menu.addSeparator();
    }

    auto *placeMenu = menu.addMenu(QStringLiteral("Place Here"));
    const QList<QPair<QString, ToolMode>> quickPlace = {
        {QStringLiteral("Party Start"), ToolMode::PlacePartyStart},
        {QStringLiteral("Actor (%1)").arg(m_creCombo->currentText().isEmpty()
                                              ? QStringLiteral("protagon")
                                              : m_creCombo->currentText()),
         ToolMode::PlaceActor},
        {QStringLiteral("Script Trigger"), ToolMode::PlaceScriptTrigger},
        {QStringLiteral("Trap Trigger"), ToolMode::PlaceTrapTrigger},
        {QStringLiteral("Travel Exit"), ToolMode::PlaceTravelExit},
        {QStringLiteral("Container"), ToolMode::PlaceContainer},
        {QStringLiteral("Door"), ToolMode::PlaceDoor},
        {QStringLiteral("Automap Note"), ToolMode::PlaceNote},
    };
    for (const auto &qp : quickPlace) {
        placeMenu->addAction(qp.first, this,
                             [this, tm = qp.second, scenePos]() {
                                 placeToolAt(tm, scenePos);
                             });
    }

    menu.addAction(QStringLiteral("Select / Drag Tool"), this, [this]() {
        const int selIdx =
            m_modeCombo->findData(static_cast<int>(ToolMode::SelectMove));
        if (selIdx >= 0)
            m_modeCombo->setCurrentIndex(selIdx);
    });

    auto *zoomMenu = menu.addMenu(QStringLiteral("Zoom && View"));
    zoomMenu->addAction(QStringLiteral("Fit Area to View"), this,
                        &MapEditorWidget::onFitView);
    zoomMenu->addAction(QStringLiteral("Reset Zoom (100%)"), this,
                        [this]() { m_view->resetTransform(); });
    zoomMenu->addAction(QStringLiteral("Zoom In"), this,
                        [this]() { m_view->zoomIn(); });
    zoomMenu->addAction(QStringLiteral("Zoom Out"), this,
                        [this]() { m_view->zoomOut(); });

    menu.addSeparator();
    menu.addAction(QStringLiteral("Open Map PNG in GIMP"), this, [this]() {
        const QString wed = m_areaData.value(QStringLiteral("area"))
                                .toObject()
                                .value(QStringLiteral("wed"))
                                .toString()
                                .toLower();
        if (!wed.isEmpty())
            emit openGimpRequested(wed + QStringLiteral(".png"));
    });
    menu.addAction(QStringLiteral("Sync Graphics (TIS + MOS + WED)"), this,
                   &MapEditorWidget::onSyncAreaGfx);
    menu.exec(m_view->viewport()->mapToGlobal(viewPos));
}

void MapEditorWidget::handleCanvasClick(const QPointF &scenePos) {
    const int x = qBound(0, qRound(scenePos.x()), m_worldW - 1);
    const int y = qBound(0, qRound(scenePos.y()), m_worldH - 1);

    if (m_mode >= ToolMode::PaintWalkable) {
        m_paintPoints.clear();
        m_paintPoints.append(QPointF(x, y));
        m_scene
            ->addEllipse(x - 4, y - 4, 8, 8, Qt::NoPen,
                         QBrush(QColor(255, 215, 90, 150)))
            ->setZValue(15);
        return;
    }

    placeToolAt(m_mode, scenePos);
}

void MapEditorWidget::placeToolAt(ToolMode mode, const QPointF &scenePos) {
    const int x = qBound(0, qRound(scenePos.x()), m_worldW - 1);
    const int y = qBound(0, qRound(scenePos.y()), m_worldH - 1);

    if (mode == ToolMode::PlacePartyStart) {
        QString err;
        m_bridge->call(QStringLiteral("area_place_party_start"),
                       {
                           {QStringLiteral("area"), m_areaName},
                           {QStringLiteral("x"), x},
                           {QStringLiteral("y"), y},
                           {QStringLiteral("world_w"), m_worldW},
                           {QStringLiteral("world_h"), m_worldH},
                       },
                       &err);
        if (!err.isEmpty())
            emit statusMessage(err, true);
        else {
            loadArea(m_areaName);
            emit areaModified();
            emit statusMessage(
                QStringLiteral("Placed party start at (%1, %2) in %3")
                    .arg(x)
                    .arg(y)
                    .arg(m_areaName));
        }
        return;
    }

    QString kind;
    QJsonObject obj{{QStringLiteral("x"), x}, {QStringLiteral("y"), y}};
    switch (mode) {
    case ToolMode::PlaceActor: {
        kind = QStringLiteral("actor");
        const QString cre = m_creCombo->currentText().isEmpty()
                                ? QStringLiteral("protagon")
                                : m_creCombo->currentText();
        obj[QStringLiteral("name")] = QStringLiteral("Actor_%1").arg(cre);
        obj[QStringLiteral("cre")] = cre;
        break;
    }
    case ToolMode::PlaceScriptTrigger:
        kind = QStringLiteral("region");
        obj[QStringLiteral("name")] =
            QStringLiteral("Event_%1_%2").arg(x).arg(y);
        obj[QStringLiteral("type_id")] = 0;
        obj[QStringLiteral("w")] = 64;
        obj[QStringLiteral("h")] = 64;
        obj[QStringLiteral("script")] = QStringLiteral("TRIG_%1").arg(x % 1000);
        break;
    case ToolMode::PlaceTrapTrigger:
        kind = QStringLiteral("region");
        obj[QStringLiteral("name")] =
            QStringLiteral("Trap_%1_%2").arg(x).arg(y);
        obj[QStringLiteral("type_id")] = 0;
        obj[QStringLiteral("w")] = 48;
        obj[QStringLiteral("h")] = 48;
        obj[QStringLiteral("trapped")] = true;
        obj[QStringLiteral("trap_detect")] = 25;
        obj[QStringLiteral("trap_disarm")] = 25;
        obj[QStringLiteral("script")] = QStringLiteral("TRAP_%1").arg(x % 1000);
        break;
    case ToolMode::PlaceTravelExit:
        kind = QStringLiteral("region");
        obj[QStringLiteral("name")] =
            QStringLiteral("Exit_%1_%2").arg(x).arg(y);
        obj[QStringLiteral("type_id")] = 2;
        obj[QStringLiteral("w")] = 64;
        obj[QStringLiteral("h")] = 64;
        obj[QStringLiteral("entrance")] = QStringLiteral("START_ENTRANCE");
        break;
    case ToolMode::PlaceRegion:
        kind = QStringLiteral("region");
        obj[QStringLiteral("name")] = QStringLiteral("Info_%1").arg(x);
        obj[QStringLiteral("type_id")] = 1;
        obj[QStringLiteral("info_text")] = QStringLiteral("Point of Interest");
        break;
    case ToolMode::PlaceContainer:
        kind = QStringLiteral("container");
        obj[QStringLiteral("name")] = QStringLiteral("Chest_%1").arg(x);
        obj[QStringLiteral("type_id")] = 2;
        break;
    case ToolMode::PlaceDoor:
        kind = QStringLiteral("door");
        obj[QStringLiteral("name")] = QStringLiteral("Door_%1").arg(x);
        obj[QStringLiteral("door_id")] = QStringLiteral("DR%1").arg(x % 999);
        break;
    case ToolMode::PlaceEntrance:
        kind = QStringLiteral("entrance");
        obj[QStringLiteral("name")] = QStringLiteral("ENT_%1").arg(x);
        break;
    case ToolMode::PlaceSpawn:
        kind = QStringLiteral("spawn");
        obj[QStringLiteral("name")] = QStringLiteral("Spawn_%1").arg(x);
        obj[QStringLiteral("creatures")] = QJsonArray{
            m_creCombo->currentText().isEmpty() ? QStringLiteral("protagon")
                                                : m_creCombo->currentText()};
        break;
    case ToolMode::PlaceAmbient:
        kind = QStringLiteral("ambient");
        obj[QStringLiteral("name")] = QStringLiteral("Sound_%1").arg(x);
        obj[QStringLiteral("wav")] = QStringLiteral("AMB_D18");
        break;
    case ToolMode::PlaceAnimation:
        kind = QStringLiteral("animation");
        obj[QStringLiteral("name")] = QStringLiteral("Anim_%1").arg(x);
        obj[QStringLiteral("bam")] = QStringLiteral("SWIRL");
        break;
    case ToolMode::PlaceNote:
        kind = QStringLiteral("note");
        obj[QStringLiteral("text")] =
            QStringLiteral("Automap Note (%1, %2)").arg(x).arg(y);
        break;
    default:
        return;
    }

    QString err;
    m_bridge->call(QStringLiteral("area_add_obj"),
                   {{QStringLiteral("area"), m_areaName},
                    {QStringLiteral("kind"), kind},
                    {QStringLiteral("obj"), obj}},
                   &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
    } else {
        loadArea(m_areaName);
        emit areaModified();
        emit statusMessage(
            QStringLiteral("Placed %1 at (%2, %3)").arg(kind).arg(x).arg(y));
    }
}

void MapEditorWidget::handleCanvasDrag(const QPointF &scenePos) {
    if (m_mode >= ToolMode::PaintWalkable) {
        const int x = qBound(0, qRound(scenePos.x()), m_worldW - 1);
        const int y = qBound(0, qRound(scenePos.y()), m_worldH - 1);
        m_paintPoints.append(QPointF(x, y));
        m_scene
            ->addEllipse(x - 4, y - 4, 8, 8, Qt::NoPen,
                         QBrush(QColor(255, 215, 90, 150)))
            ->setZValue(15);
    }
}

void MapEditorWidget::handleCanvasRelease() {
    if (m_mode < ToolMode::PaintWalkable || m_paintPoints.isEmpty())
        return;
    QJsonArray pts;
    for (const QPointF &p : m_paintPoints)
        pts.append(QJsonArray{qRound(p.x()), qRound(p.y())});
    m_paintPoints.clear();

    const QString wed = m_areaData.value(QStringLiteral("area"))
                            .toObject()
                            .value(QStringLiteral("wed"))
                            .toString();
    QString mask = QStringLiteral("sr");
    int val = 1;
    if (m_mode == ToolMode::PaintBlocked)
        val = 0;
    else if (m_mode == ToolMode::PaintLightmap) {
        mask = QStringLiteral("lm");
        val = 3;
    } else if (m_mode == ToolMode::PaintHeightmap) {
        mask = QStringLiteral("ht");
        val = 2;
    }

    QString err;
    m_bridge->call(QStringLiteral("area_paint_mask"),
                   {
                       {QStringLiteral("wed"), wed},
                       {QStringLiteral("mask"), mask},
                       {QStringLiteral("world_w"), m_worldW},
                       {QStringLiteral("world_h"), m_worldH},
                       {QStringLiteral("value"), val},
                       {QStringLiteral("brush"), m_brushSpin->value()},
                       {QStringLiteral("points"), pts},
                   },
                   &err);
    if (!err.isEmpty())
        emit statusMessage(err, true);
    else {
        loadArea(m_areaName);
        emit statusMessage(
            QStringLiteral("Updated %1 mask.").arg(mask.toUpper()));
    }
}

void MapEditorWidget::commitObjectMove(const QString &kind, int index, int x,
                                       int y) {
    x = qBound(0, x, m_worldW - 1);
    y = qBound(0, y, m_worldH - 1);
    QString err;
    if (kind == QStringLiteral("party_spawn")) {
        m_bridge->call(QStringLiteral("area_save_spawn"),
                       {{QStringLiteral("index"), index},
                        {QStringLiteral("x"), x},
                        {QStringLiteral("y"), y}},
                       &err);
    } else {
        m_bridge->call(
            QStringLiteral("area_save_obj"),
            {
                {QStringLiteral("area"), m_areaName},
                {QStringLiteral("kind"), kind},
                {QStringLiteral("index"), index},
                {QStringLiteral("obj"), QJsonObject{{QStringLiteral("x"), x},
                                                    {QStringLiteral("y"), y}}},
            },
            &err);
    }
    if (!err.isEmpty())
        emit statusMessage(err, true);
    else {
        m_objXSpin->setValue(x);
        m_objYSpin->setValue(y);
        emit statusMessage(
            QStringLiteral("Moved %1 to (%2, %3)").arg(kind).arg(x).arg(y));
    }
}

void MapEditorWidget::onSaveSelectedObject() {
    if (m_selectedKind.isEmpty() || m_selectedIndex < 0)
        return;
    if (m_selectedKind == QStringLiteral("party_spawn")) {
        commitObjectMove(m_selectedKind, m_selectedIndex, m_objXSpin->value(),
                         m_objYSpin->value());
        loadArea(m_areaName);
        return;
    }
    QJsonObject obj{
        {QStringLiteral("x"), m_objXSpin->value()},
        {QStringLiteral("y"), m_objYSpin->value()},
    };
    if (m_selectedKind == QStringLiteral("note")) {
        obj[QStringLiteral("text")] = m_objNameEdit->text().trimmed();
        obj[QStringLiteral("color")] = m_num1Spin->value();
    } else {
        obj[QStringLiteral("name")] = m_objNameEdit->text().trimmed();
    }

    if (m_selectedKind == QStringLiteral("actor")) {
        obj[QStringLiteral("cre")] = m_fld1Edit->text().trimmed();
        obj[QStringLiteral("dialog")] = m_fld2Edit->text().trimmed();
        obj[QStringLiteral("script_override")] = m_fld3Edit->text().trimmed();
        obj[QStringLiteral("orientation")] = m_num1Spin->value();
    } else if (m_selectedKind == QStringLiteral("region")) {
        obj[QStringLiteral("dest")] = m_fld1Edit->text().trimmed();
        obj[QStringLiteral("entrance")] = m_fld2Edit->text().trimmed();
        obj[QStringLiteral("info_text")] = m_fld3Edit->text().trimmed();
        obj[QStringLiteral("key")] = m_fld4Edit->text().trimmed();
        obj[QStringLiteral("script")] = m_fld5Edit->text().trimmed();
        obj[QStringLiteral("type_id")] = m_num1Spin->value();
        obj[QStringLiteral("trap_detect")] = m_num2Spin->value();
        obj[QStringLiteral("trapped")] = m_flagCheck->isChecked();
    } else if (m_selectedKind == QStringLiteral("container")) {
        obj[QStringLiteral("key")] = m_fld4Edit->text().trimmed();
        obj[QStringLiteral("script")] = m_fld5Edit->text().trimmed();
        obj[QStringLiteral("lock_diff")] = m_num1Spin->value();
        obj[QStringLiteral("type_id")] = m_num2Spin->value();
        obj[QStringLiteral("locked")] = m_flagCheck->isChecked();
        QJsonArray items;
        for (int i = 0; i < m_contItemsList->count(); ++i)
            items.append(
                m_contItemsList->item(i)->data(Qt::UserRole).toJsonObject());
        obj[QStringLiteral("items")] = items;
    } else if (m_selectedKind == QStringLiteral("door")) {
        obj[QStringLiteral("door_id")] = m_fld1Edit->text().trimmed();
        obj[QStringLiteral("open_sound")] = m_fld2Edit->text().trimmed();
        obj[QStringLiteral("close_sound")] = m_fld3Edit->text().trimmed();
        obj[QStringLiteral("key")] = m_fld4Edit->text().trimmed();
        obj[QStringLiteral("script")] = m_fld5Edit->text().trimmed();
        obj[QStringLiteral("lock_diff")] = m_num1Spin->value();
        obj[QStringLiteral("locked")] = m_flagCheck->isChecked();
    } else if (m_selectedKind == QStringLiteral("spawn")) {
        QJsonArray cres;
        for (const QString &s :
             m_fld1Edit->text().split(QLatin1Char(','), Qt::SkipEmptyParts))
            cres.append(s.trimmed().toUpper());
        obj[QStringLiteral("creatures")] = cres;
        obj[QStringLiteral("frequency")] = m_num1Spin->value();
        obj[QStringLiteral("max_creatures")] = m_num2Spin->value();
        obj[QStringLiteral("enabled")] = m_flagCheck->isChecked();
    } else if (m_selectedKind == QStringLiteral("ambient")) {
        obj[QStringLiteral("wav")] = m_fld1Edit->text().trimmed();
        obj[QStringLiteral("radius")] = m_num1Spin->value();
        obj[QStringLiteral("volume")] = m_num2Spin->value();
    } else if (m_selectedKind == QStringLiteral("animation")) {
        obj[QStringLiteral("bam")] = m_fld1Edit->text().trimmed();
    } else if (m_selectedKind == QStringLiteral("entrance")) {
        obj[QStringLiteral("face")] = m_num1Spin->value();
    }

    QString err;
    m_bridge->call(QStringLiteral("area_save_obj"),
                   {
                       {QStringLiteral("area"), m_areaName},
                       {QStringLiteral("kind"), m_selectedKind},
                       {QStringLiteral("index"), m_selectedIndex},
                       {QStringLiteral("obj"), obj},
                   },
                   &err);
    if (!err.isEmpty())
        emit statusMessage(err, true);
    else {
        m_objDirty = false;
        const QString keepK = m_selectedKind;
        const int keepI = m_selectedIndex;
        loadArea(m_areaName);
        selectObject(keepK, keepI);
        emit areaModified();
        emit statusMessage(
            QStringLiteral("Saved %1 to %2").arg(keepK, m_areaName));
    }
}

void MapEditorWidget::onDeleteSelectedObject() {
    if (m_selectedKind.isEmpty() || m_selectedIndex < 0 ||
        m_selectedKind == QStringLiteral("party_spawn"))
        return;
    QString err;
    m_bridge->call(QStringLiteral("area_delete_obj"),
                   {
                       {QStringLiteral("area"), m_areaName},
                       {QStringLiteral("kind"), m_selectedKind},
                       {QStringLiteral("index"), m_selectedIndex},
                   },
                   &err);
    if (!err.isEmpty())
        emit statusMessage(err, true);
    else {
        m_selectedKind.clear();
        m_selectedIndex = -1;
        loadArea(m_areaName);
        emit areaModified();
        emit statusMessage(
            QStringLiteral("Deleted object from %1").arg(m_areaName));
    }
}

void MapEditorWidget::onAddContainerItem() {
    const QString res = m_itemAddCombo->currentText().trimmed().toUpper();
    if (res.isEmpty())
        return;
    const QJsonObject obj{{QStringLiteral("resref"), res},
                          {QStringLiteral("charges"), 1},
                          {QStringLiteral("flags"), 1}};
    auto *item = new QListWidgetItem(QStringLiteral("%1 x1").arg(res));
    item->setData(Qt::UserRole, obj);
    m_contItemsList->addItem(item);
    m_objDirty = true;
}

void MapEditorWidget::onRemoveContainerItem() {
    delete m_contItemsList->takeItem(m_contItemsList->currentRow());
    m_objDirty = true;
}

void MapEditorWidget::onModeChanged(int idx) {
    const QVariant data = m_modeCombo->itemData(idx, Qt::UserRole);
    if (!data.isValid())
        return;
    m_mode = static_cast<ToolMode>(data.toInt());
    if (m_mode == ToolMode::PaintWalkable || m_mode == ToolMode::PaintBlocked)
        m_chkWalkmesh->setChecked(true);
    else if (m_mode == ToolMode::PaintLightmap)
        m_chkLightmap->setChecked(true);
}

void MapEditorWidget::onLayerToggled() { rebuildScene(); }

void MapEditorWidget::onSaveAreaScript() {
    QString err;
    m_bridge->call(
        QStringLiteral("area_set_script"),
        {{QStringLiteral("area"), m_areaName},
         {QStringLiteral("script"), m_areaScriptEdit->text().trimmed()}},
        &err);
    if (err.isEmpty())
        m_areaScriptDirty = false;
    emit statusMessage(err.isEmpty() ? QStringLiteral("Updated area script.")
                                     : err,
                       !err.isEmpty());
}

void MapEditorWidget::onSetStartingArea() {
    QString err;
    m_bridge->call(QStringLiteral("area_set_start"),
                   {
                       {QStringLiteral("area"), m_areaName},
                       {QStringLiteral("world_w"), m_worldW},
                       {QStringLiteral("world_h"), m_worldH},
                   },
                   &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    loadArea(m_areaName);
    emit areaModified();
    emit statusMessage(
        QStringLiteral("Set %1 as starting area.").arg(m_areaName));
}

void MapEditorWidget::onSyncAreaGfx() {
    const QString stem = m_areaData.value(QStringLiteral("area"))
                             .toObject()
                             .value(QStringLiteral("wed"))
                             .toString()
                             .toLower();
    QString err;
    m_bridge->call(QStringLiteral("area_sync_gfx"),
                   {{QStringLiteral("stem"), stem}}, &err);
    if (!err.isEmpty())
        emit statusMessage(err, true);
    else {
        loadArea(m_areaName);
        emit areaModified();
        emit statusMessage(
            QStringLiteral("Synced %1.png to %1.tis, %1.mos, WED, and masks")
                .arg(stem));
    }
}

void MapEditorWidget::onResizeAreaBg() {
    const QString stem = m_areaData.value(QStringLiteral("area"))
                             .toObject()
                             .value(QStringLiteral("wed"))
                             .toString()
                             .toLower();
    if (stem.isEmpty())
        return;

    const int curCols = qMax(1, m_worldW / 64);
    const int curRows = qMax(1, m_worldH / 64);

    QDialog dlg(this);
    dlg.setWindowTitle(QStringLiteral("Resize Area Background"));
    auto *lay = new QVBoxLayout(&dlg);
    auto *form = new QFormLayout();

    auto *curLbl = new QLabel(QStringLiteral("%1 x %2 px (%3 x %4 tiles)")
                                  .arg(m_worldW)
                                  .arg(m_worldH)
                                  .arg(curCols)
                                  .arg(curRows),
                              &dlg);
    auto *colsSpin = new QSpinBox(&dlg);
    colsSpin->setRange(1, 128);
    colsSpin->setValue(curCols);
    auto *rowsSpin = new QSpinBox(&dlg);
    rowsSpin->setRange(1, 128);
    rowsSpin->setValue(curRows);
    auto *pxLbl = new QLabel(
        QStringLiteral("%1 x %2 px").arg(curCols * 64).arg(curRows * 64), &dlg);
    auto *modeCombo = new QComboBox(&dlg);
    modeCombo->addItem(QStringLiteral("Crop / Pad Canvas (Keep 1:1 Scale)"),
                       QStringLiteral("pad"));
    modeCombo->addItem(QStringLiteral("Scale Image to Fit"),
                       QStringLiteral("scale"));

    auto updatePx = [pxLbl, colsSpin, rowsSpin]() {
        pxLbl->setText(QStringLiteral("%1 x %2 px")
                           .arg(colsSpin->value() * 64)
                           .arg(rowsSpin->value() * 64));
    };
    connect(colsSpin, QOverload<int>::of(&QSpinBox::valueChanged), &dlg,
            updatePx);
    connect(rowsSpin, QOverload<int>::of(&QSpinBox::valueChanged), &dlg,
            updatePx);

    form->addRow(QStringLiteral("Current Size:"), curLbl);
    form->addRow(QStringLiteral("Width (64px tiles):"), colsSpin);
    form->addRow(QStringLiteral("Height (64px tiles):"), rowsSpin);
    form->addRow(QStringLiteral("New Size:"), pxLbl);
    form->addRow(QStringLiteral("Mode:"), modeCombo);
    lay->addLayout(form);

    auto *btns = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dlg);
    connect(btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    lay->addWidget(btns);

    if (dlg.exec() != QDialog::Accepted)
        return;

    QString err;
    m_bridge->call(
        QStringLiteral("area_resize_bg"),
        {
            {QStringLiteral("stem"), stem},
            {QStringLiteral("cols"), colsSpin->value()},
            {QStringLiteral("rows"), rowsSpin->value()},
            {QStringLiteral("mode"), modeCombo->currentData().toString()},
        },
        &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    loadArea(m_areaName);
    emit areaModified();
    emit statusMessage(QStringLiteral("Resized %1 background to %2x%3 px")
                           .arg(stem)
                           .arg(colsSpin->value() * 64)
                           .arg(rowsSpin->value() * 64));
}

void MapEditorWidget::onImportAreaBg() {
    const QString stem = m_areaData.value(QStringLiteral("area"))
                             .toObject()
                             .value(QStringLiteral("wed"))
                             .toString()
                             .toLower();
    if (stem.isEmpty())
        return;

    const QString srcPath = QFileDialog::getOpenFileName(
        this, QStringLiteral("Import Area Background Image"), QString(),
        QStringLiteral(
            "Images (*.png *.bmp *.jpg *.jpeg *.tga *.webp);;All Files (*)"));
    if (srcPath.isEmpty())
        return;

    QJsonObject params{{QStringLiteral("stem"), stem},
                       {QStringLiteral("src"), srcPath}};
    QImage probe(srcPath);
    if (!probe.isNull() &&
        (probe.width() != m_worldW || probe.height() != m_worldH)) {
        QMessageBox box(this);
        box.setWindowTitle(QStringLiteral("Import Background Image"));
        box.setText(QStringLiteral(
                        "Imported image is %1x%2 px (current map is %3x%4 px).")
                        .arg(probe.width())
                        .arg(probe.height())
                        .arg(m_worldW)
                        .arg(m_worldH));
        auto *keepBtn = box.addButton(QStringLiteral("Resize Map to Image"),
                                      QMessageBox::AcceptRole);
        auto *fitBtn =
            box.addButton(QStringLiteral("Scale Image to Current Map"),
                          QMessageBox::ActionRole);
        box.addButton(QMessageBox::Cancel);
        box.exec();
        if (box.clickedButton() == fitBtn) {
            params[QStringLiteral("target_cols")] = qMax(1, m_worldW / 64);
            params[QStringLiteral("target_rows")] = qMax(1, m_worldH / 64);
        } else if (box.clickedButton() != keepBtn) {
            return;
        }
    }

    QString err;
    m_bridge->call(QStringLiteral("area_import_bg"), params, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    loadArea(m_areaName);
    emit areaModified();
    emit statusMessage(
        QStringLiteral("Imported background image for %1").arg(stem));
}

void MapEditorWidget::onFitView() {
    if (m_scene && !m_scene->sceneRect().isEmpty()) {
        m_view->fitInView(m_scene->sceneRect(), Qt::KeepAspectRatio);
    }
}
