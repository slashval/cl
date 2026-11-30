#pragma once

#include "CliBridge.h"
#include <QJsonObject>
#include <QWidget>

class QCheckBox;
class QComboBox;
class QGraphicsPixmapItem;
class QGraphicsScene;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QSpinBox;

/**
 * @brief Qt6 2D Area Map, Walkmesh/Lightmap/Heightmap, and All-8 ARE Object Editor.
 */
class MapEditorWidget : public QWidget {
    Q_OBJECT

public:
    enum class ToolMode {
        SelectMove,
        PlacePartyStart,
        PlaceActor,
        PlaceScriptTrigger,
        PlaceTrapTrigger,
        PlaceTravelExit,
        PlaceRegion,
        PlaceContainer,
        PlaceDoor,
        PlaceEntrance,
        PlaceSpawn,
        PlaceAmbient,
        PlaceAnimation,
        PlaceNote,
        PaintWalkable,
        PaintBlocked,
        PaintLightmap,
        PaintHeightmap
    };

    explicit MapEditorWidget(CliBridge* bridge, QWidget* parent = nullptr);

    void loadArea(const QString& areaName);
    void refreshTextures();
    QString currentArea() const { return m_areaName; }

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void openDialogRequested(const QString& dlgName);
    void openScriptRequested(const QString& scriptName);
    void buildScriptEventRequested(const QString& scriptName);
    void openGimpRequested(const QString& assetName);
    void newAreaWizardRequested();
    void areaModified();

private slots:
    void onModeChanged(int idx);
    void onLayerToggled();
    void onSaveAreaScript();
    void onSetStartingArea();
    void onSaveSelectedObject();
    void onDeleteSelectedObject();
    void onAddContainerItem();
    void onRemoveContainerItem();
    void onSyncAreaGfx();
    void onResizeAreaBg();
    void onImportAreaBg();
    void onFitView();

private:
    class CanvasView;
    class TokenItem;

    void rebuildScene();
    void selectObject(const QString& kind, int index);
    void updateInspectorVisibility();
    void handleCanvasClick(const QPointF& scenePos);
    void handleCanvasDrag(const QPointF& scenePos);
    void handleCanvasRelease();
    void commitObjectMove(const QString& kind, int index, int x, int y);

    CliBridge* m_bridge;
    QString m_areaName;
    QJsonObject m_areaData;
    int m_worldW = 1280;
    int m_worldH = 960;
    ToolMode m_mode = ToolMode::SelectMove;

    QString m_selectedKind;
    int m_selectedIndex = -1;
    QList<QPointF> m_paintPoints;

    CanvasView* m_view = nullptr;
    QGraphicsScene* m_scene = nullptr;
    QGraphicsPixmapItem* m_bgItem = nullptr;
    QGraphicsPixmapItem* m_srItem = nullptr;
    QGraphicsPixmapItem* m_lmItem = nullptr;

    QComboBox* m_areaCombo = nullptr;
    QComboBox* m_modeCombo = nullptr;
    QComboBox* m_creCombo = nullptr;
    QSpinBox* m_brushSpin = nullptr;

    QCheckBox* m_chkGrid = nullptr;
    QCheckBox* m_chkWalkmesh = nullptr;
    QCheckBox* m_chkLightmap = nullptr;
    QCheckBox* m_chkActors = nullptr;
    QCheckBox* m_chkRegions = nullptr;
    QCheckBox* m_chkContainersDoors = nullptr;
    QCheckBox* m_chkEntrancesNotes = nullptr;

    QLineEdit* m_areaScriptEdit = nullptr;
    QLabel* m_startAreaLabel = nullptr;
    QPushButton* m_setStartBtn = nullptr;

    // Shared & context-sensitive object inspector fields
    QLabel* m_selKindLabel = nullptr;
    QLineEdit* m_objNameEdit = nullptr;
    QSpinBox* m_objXSpin = nullptr;
    QSpinBox* m_objYSpin = nullptr;

    QLineEdit* m_fld1Edit = nullptr;
    QLineEdit* m_fld2Edit = nullptr;
    QLineEdit* m_fld3Edit = nullptr;
    QLineEdit* m_fld4Edit = nullptr;
    QLineEdit* m_fld5Edit = nullptr;
    QLabel* m_fld1Lbl = nullptr;
    QLabel* m_fld2Lbl = nullptr;
    QLabel* m_fld3Lbl = nullptr;
    QLabel* m_fld4Lbl = nullptr;
    QLabel* m_fld5Lbl = nullptr;
    QSpinBox* m_num1Spin = nullptr;
    QSpinBox* m_num2Spin = nullptr;
    QLabel* m_num1Lbl = nullptr;
    QLabel* m_num2Lbl = nullptr;
    QCheckBox* m_flagCheck = nullptr;

    // Container Inventory sub-editor
    QWidget* m_itemsGroup = nullptr;
    QListWidget* m_contItemsList = nullptr;
    QComboBox* m_itemAddCombo = nullptr;

    QPushButton* m_openDlgBtn = nullptr;
    QPushButton* m_openScrBtn = nullptr;
    QPushButton* m_buildEventBtn = nullptr;
    QPushButton* m_saveObjBtn = nullptr;
    QPushButton* m_delObjBtn = nullptr;
};
