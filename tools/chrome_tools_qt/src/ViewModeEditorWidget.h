#pragma once

#include "CliBridge.h"
#include <QColor>
#include <QJsonObject>
#include <QMap>
#include <QWidget>

class QCheckBox;
class QComboBox;
class QGraphicsRectItem;
class QGraphicsScene;
class QGraphicsView;
class QLabel;
class QLineEdit;
class QPushButton;
class QSpinBox;
class QTableWidget;
class QTimer;

/**
 * @brief Modular World View, Scene Plate, Options, and Interactive WYSIWYG GUI Layout workspace.
 */
class ViewModeEditorWidget : public QWidget {
    Q_OBJECT

public:
    explicit ViewModeEditorWidget(CliBridge* bridge, QWidget* parent = nullptr);

    void refresh();
    void setAutoSaveEnabled(bool enabled);
    void flushPendingEdits();
    bool hasUnsavedChanges() const { return m_dirty; }
    bool saveIfDirty();

protected:
    void resizeEvent(QResizeEvent* ev) override;
    void showEvent(QShowEvent* ev) override;

signals:
    void statusMessage(const QString& msg, bool isError = false);
    void openGimpRequested(const QString& assetName);

private slots:
    void onSave();
    void onAddRule();
    void onRemoveRule();
    void onScreenChanged();
    void onWidgetComboChanged();
    void onInspectorEdited();
    void onPickBgColor();
    void onPickTextColor();
    void onResetScreenDefaults();

private:
    class LayoutBoxItem;
    void scheduleAutoSave();
    void normalizeUiLayout();
    void rebuildCanvas();
    void selectWidget(const QString& scope, const QString& key);
    void updateWidgetInspector();
    void updateWidgetBoundsFromDrag(const QString& scope, const QString& key, int x, int y, int w, int h);
    QJsonObject currentWidgetObj() const;
    void setCurrentWidgetObj(const QJsonObject& obj);

    CliBridge* m_bridge;
    QJsonObject m_data;
    QJsonObject m_uiLayout;
    bool m_loading = false;
    bool m_dirty = false;
    bool m_autoSave = true;
    QTimer* m_autoSaveTimer = nullptr;

    // World View
    QLineEdit* m_wvBanner = nullptr;
    QLineEdit* m_wvHudPlate = nullptr;
    QLineEdit* m_wvPortrait = nullptr;
    QLineEdit* m_wvGauges = nullptr;

    // Scene Plate
    QComboBox* m_dvModeCombo = nullptr;
    QCheckBox* m_dvCenterCheck = nullptr;
    QCheckBox* m_dvShowPlateCheck = nullptr;
    QCheckBox* m_dvShowPortCheck = nullptr;
    QCheckBox* m_dvShowSpeakerCheck = nullptr;
    QCheckBox* m_dvShowGaugesCheck = nullptr;
    QCheckBox* m_dvDimBgCheck = nullptr;
    QCheckBox* m_dvAllowEscCheck = nullptr;

    QLineEdit* m_dvTitle = nullptr;
    QLineEdit* m_dvScenePlate = nullptr;
    QSpinBox* m_dvXSpin = nullptr;
    QSpinBox* m_dvYSpin = nullptr;
    QSpinBox* m_dvWSpin = nullptr;
    QSpinBox* m_dvHSpin = nullptr;
    QSpinBox* m_dvAlphaSpin = nullptr;
    QTableWidget* m_dvRulesTable = nullptr;

    // Title & Options
    QSpinBox* m_optDiff = nullptr;
    QCheckBox* m_optSubs = nullptr;
    QSpinBox* m_optScroll = nullptr;
    QSpinBox* m_optTooltip = nullptr;
    QSpinBox* m_optBright = nullptr;
    QLineEdit* m_tsBg = nullptr;

    // WYSIWYG GUI Canvas
    QComboBox* m_screenCombo = nullptr;
    QComboBox* m_widgetCombo = nullptr;
    QGraphicsScene* m_canvasScene = nullptr;
    QGraphicsView* m_canvasView = nullptr;
    QString m_selScope = QStringLiteral("world_hud");
    QString m_selKey = QStringLiteral("cluster");

    // Selected Widget Inspector
    QCheckBox* m_wVisCheck = nullptr;
    QLineEdit* m_wLabelEdit = nullptr;
    QComboBox* m_wNameModeCombo = nullptr;
    QSpinBox* m_wMaxGaugesSpin = nullptr;
    QSpinBox* m_wXSpin = nullptr;
    QSpinBox* m_wYSpin = nullptr;
    QSpinBox* m_wWSpin = nullptr;
    QSpinBox* m_wHSpin = nullptr;
    QPushButton* m_wBgColorBtn = nullptr;
    QPushButton* m_wTextColorBtn = nullptr;
};
