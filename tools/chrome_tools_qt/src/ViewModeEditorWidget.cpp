/**
 * @file ViewModeEditorWidget.cpp
 * @brief World View, Scene Plate, Options, and Interactive WYSIWYG GUI Layout workspace.
 */

#include "ViewModeEditorWidget.h"

#include <QApplication>
#include <QCheckBox>
#include <QColorDialog>
#include <QComboBox>
#include <QFormLayout>
#include <QFrame>
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsScene>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSimpleTextItem>
#include <QGraphicsView>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QJsonArray>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QPixmap>
#include <QPushButton>
#include <QResizeEvent>
#include <QScrollArea>
#include <QShowEvent>
#include <QSpinBox>
#include <QSplitter>
#include <QTabWidget>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>

namespace {

QJsonObject defaultUiLayout()
{
    return QJsonObject{
        {QStringLiteral("world_hud"), QJsonObject{
            {QStringLiteral("cluster"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("x"), 10}, {QStringLiteral("y"), 248}, {QStringLiteral("w"), 240}, {QStringLiteral("h"), 104}, {QStringLiteral("bg_r"), 16}, {QStringLiteral("bg_g"), 20}, {QStringLiteral("bg_b"), 28}, {QStringLiteral("bg_a"), 225}}},
            {QStringLiteral("portrait"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("x"), 6}, {QStringLiteral("y"), 8}, {QStringLiteral("w"), 56}, {QStringLiteral("h"), 88}}},
            {QStringLiteral("label"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("x"), 68}, {QStringLiteral("y"), 10}, {QStringLiteral("w"), 166}, {QStringLiteral("h"), 84}, {QStringLiteral("text_r"), 230}, {QStringLiteral("text_g"), 242}, {QStringLiteral("text_b"), 255}, {QStringLiteral("name_mode"), QStringLiteral("selected")}, {QStringLiteral("custom_text"), QString()}, {QStringLiteral("max_gauges"), 2}}},
            {QStringLiteral("strip"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("x"), 22}, {QStringLiteral("y"), 194}, {QStringLiteral("w"), 520}, {QStringLiteral("h"), 28}, {QStringLiteral("text_r"), 240}, {QStringLiteral("text_g"), 225}, {QStringLiteral("text_b"), 155}}},
            {QStringLiteral("options_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("Options")}, {QStringLiteral("x"), 560}, {QStringLiteral("y"), 192}, {QStringLiteral("w"), 106}, {QStringLiteral("h"), 30}, {QStringLiteral("bg_r"), 32}, {QStringLiteral("bg_g"), 42}, {QStringLiteral("bg_b"), 56}, {QStringLiteral("text_r"), 225}, {QStringLiteral("text_g"), 240}, {QStringLiteral("text_b"), 255}}},
            {QStringLiteral("guide_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("Guide")}, {QStringLiteral("x"), 672}, {QStringLiteral("y"), 192}, {QStringLiteral("w"), 108}, {QStringLiteral("h"), 30}, {QStringLiteral("bg_r"), 32}, {QStringLiteral("bg_g"), 42}, {QStringLiteral("bg_b"), 56}, {QStringLiteral("text_r"), 225}, {QStringLiteral("text_g"), 240}, {QStringLiteral("text_b"), 255}}},
        }},
        {QStringLiteral("scene_plate"), QJsonObject{
            {QStringLiteral("portrait_box"), QJsonObject{{QStringLiteral("w"), 64}, {QStringLiteral("h"), 84}}},
            {QStringLiteral("plate_box"), QJsonObject{{QStringLiteral("h"), 284}}},
            {QStringLiteral("choice_btn"), QJsonObject{{QStringLiteral("h"), 24}, {QStringLiteral("gap"), 28}, {QStringLiteral("bg_r"), 28}, {QStringLiteral("bg_g"), 36}, {QStringLiteral("bg_b"), 48}, {QStringLiteral("text_r"), 230}, {QStringLiteral("text_g"), 240}, {QStringLiteral("text_b"), 250}}},
            {QStringLiteral("continue_btn"), QJsonObject{{QStringLiteral("label"), QStringLiteral("Continue")}, {QStringLiteral("bg_r"), 38}, {QStringLiteral("bg_g"), 54}, {QStringLiteral("bg_b"), 74}, {QStringLiteral("text_r"), 235}, {QStringLiteral("text_g"), 245}, {QStringLiteral("text_b"), 255}}},
            {QStringLiteral("end_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("End Conversation")}, {QStringLiteral("w"), 200}, {QStringLiteral("h"), 24}, {QStringLiteral("bg_r"), 65}, {QStringLiteral("bg_g"), 32}, {QStringLiteral("bg_b"), 36}, {QStringLiteral("text_r"), 255}, {QStringLiteral("text_g"), 210}, {QStringLiteral("text_b"), 210}}},
        }},
        {QStringLiteral("title_screen"), QJsonObject{
            {QStringLiteral("subtitle_banner"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("text"), QString()}, {QStringLiteral("x"), 40}, {QStringLiteral("y"), 128}, {QStringLiteral("w"), 720}, {QStringLiteral("h"), 24}, {QStringLiteral("text_r"), 165}, {QStringLiteral("text_g"), 225}, {QStringLiteral("text_b"), 255}}},
            {QStringLiteral("new_game_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QString()}}},
            {QStringLiteral("guide_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("Tutorial Guide")}, {QStringLiteral("x"), 40}, {QStringLiteral("y"), 470}, {QStringLiteral("w"), 180}, {QStringLiteral("h"), 32}, {QStringLiteral("bg_r"), 32}, {QStringLiteral("bg_g"), 42}, {QStringLiteral("bg_b"), 56}, {QStringLiteral("text_r"), 225}, {QStringLiteral("text_g"), 240}, {QStringLiteral("text_b"), 255}}},
            {QStringLiteral("options_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("Options Menu")}, {QStringLiteral("x"), 232}, {QStringLiteral("y"), 470}, {QStringLiteral("w"), 180}, {QStringLiteral("h"), 32}, {QStringLiteral("bg_r"), 32}, {QStringLiteral("bg_g"), 42}, {QStringLiteral("bg_b"), 56}, {QStringLiteral("text_r"), 225}, {QStringLiteral("text_g"), 240}, {QStringLiteral("text_b"), 255}}},
            {QStringLiteral("quit_btn"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("label"), QStringLiteral("Quit")}}},
            {QStringLiteral("version_label"), QJsonObject{{QStringLiteral("visible"), true}, {QStringLiteral("text"), QString()}}},
        }},
    };
}

} // namespace

class ViewModeEditorWidget::LayoutBoxItem : public QGraphicsRectItem {
public:
    LayoutBoxItem(ViewModeEditorWidget* owner, QString scope, QString key,
                  const QRectF& rect, QPointF originOffset,
                  const QString& caption, QColor fillCol, QColor borderCol, QColor textCol,
                  bool movable, bool selected)
        : QGraphicsRectItem(0, 0, rect.width(), rect.height())
        , m_owner(owner)
        , m_scope(std::move(scope))
        , m_key(std::move(key))
        , m_originOffset(originOffset)
        , m_movable(movable)
    {
        setPos(rect.topLeft());
        setBrush(QBrush(fillCol));
        setPen(QPen(selected ? QColor(255, 215, 90) : borderCol, selected ? 2.5 : 1.5));
        setFlag(QGraphicsItem::ItemIsSelectable, true);
        setFlag(QGraphicsItem::ItemIsMovable, movable);
        setCursor(movable ? Qt::SizeAllCursor : Qt::PointingHandCursor);
        setZValue(selected ? 25 : 15);

        auto* lbl = new QGraphicsSimpleTextItem(caption, this);
        lbl->setBrush(textCol);
        QFont f = lbl->font();
        f.setPointSize(9);
        lbl->setFont(f);
        lbl->setPos(6, 4);

        if (selected && movable) {
            auto* handle = new QGraphicsRectItem(rect.width() - 8, rect.height() - 8, 8, 8, this);
            handle->setBrush(QColor(255, 215, 90));
            handle->setPen(Qt::NoPen);
        }
    }

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* ev) override
    {
        m_owner->selectWidget(m_scope, m_key);
        setPen(QPen(QColor(255, 215, 90), 2.5));
        if (m_movable && ev->pos().x() >= rect().width() - 12 && ev->pos().y() >= rect().height() - 12) {
            m_resizing = true;
            m_pressPos = ev->scenePos();
            m_origSize = rect().size();
            ev->accept();
            return;
        }
        m_resizing = false;
        QGraphicsRectItem::mousePressEvent(ev);
    }

    void mouseMoveEvent(QGraphicsSceneMouseEvent* ev) override
    {
        if (m_resizing) {
            const QPointF d = ev->scenePos() - m_pressPos;
            const qreal nw = qMax<qreal>(24, m_origSize.width() + d.x());
            const qreal nh = qMax<qreal>(16, m_origSize.height() + d.y());
            setRect(0, 0, nw, nh);
            ev->accept();
            return;
        }
        QGraphicsRectItem::mouseMoveEvent(ev);
    }

    void mouseReleaseEvent(QGraphicsSceneMouseEvent* ev) override
    {
        const bool wasResizing = m_resizing;
        m_resizing = false;
        if (wasResizing) {
            ev->accept();
        } else {
            QGraphicsRectItem::mouseReleaseEvent(ev);
        }
        ViewModeEditorWidget* owner = m_owner;
        if (wasResizing || m_movable) {
            const QString scope = m_scope;
            const QString key = m_key;
            const QPointF rel = pos() - m_originOffset;
            const QRectF r = rect();
            QTimer::singleShot(0, owner, [owner, scope, key, rel, r]() {
                owner->updateWidgetBoundsFromDrag(scope, key, qRound(rel.x()), qRound(rel.y()), qRound(r.width()), qRound(r.height()));
            });
        } else {
            QTimer::singleShot(0, owner, &ViewModeEditorWidget::rebuildCanvas);
        }
    }

private:
    ViewModeEditorWidget* m_owner;
    QString m_scope;
    QString m_key;
    QPointF m_originOffset;
    bool m_movable = true;
    bool m_resizing = false;
    QPointF m_pressPos;
    QSizeF m_origSize;
};

ViewModeEditorWidget::ViewModeEditorWidget(CliBridge* bridge, QWidget* parent)
    : QWidget(parent)
    , m_bridge(bridge)
    , m_autoSaveTimer(new QTimer(this))
{
    m_autoSaveTimer->setSingleShot(true);
    m_autoSaveTimer->setInterval(400);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &ViewModeEditorWidget::onSave);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(6);

    auto* topBar = new QHBoxLayout();
    topBar->addWidget(new QLabel(QStringLiteral("View Modes & WYSIWYG GUI Builder"), this));
    topBar->addStretch();
    auto* resetBtn = new QPushButton(QStringLiteral("Reset Screen Layout"), this);
    auto* saveBtn = new QPushButton(QStringLiteral("Save Now"), this);
    topBar->addWidget(resetBtn);
    topBar->addWidget(saveBtn);
    root->addLayout(topBar);

    auto* split = new QSplitter(Qt::Horizontal, this);

    // Left: Tabbed Settings (World / Title&Options / Scene Plate / Rules)
    auto* leftTabs = new QTabWidget(split);
    leftTabs->setMinimumWidth(220);

    // Tab 1: World View & Title Options
    auto* tabWorld = new QWidget(leftTabs);
    auto* wvScroll = new QScrollArea(tabWorld);
    wvScroll->setWidgetResizable(true);
    wvScroll->setFrameShape(QFrame::NoFrame);
    auto* wvBody = new QWidget(wvScroll);
    auto* wvLay = new QVBoxLayout(wvBody);

    auto* wvGroup = new QGroupBox(QStringLiteral("World View"), wvBody);
    auto* wvForm = new QFormLayout(wvGroup);
    m_wvBanner = new QLineEdit(wvGroup);
    m_wvHudPlate = new QLineEdit(wvGroup);
    m_wvPortrait = new QLineEdit(wvGroup);
    m_wvGauges = new QLineEdit(wvGroup);
    m_wvGauges->setPlaceholderText(QStringLiteral("Comma-separated Variable IDs"));
    wvForm->addRow(QStringLiteral("Banner:"), m_wvBanner);
    wvForm->addRow(QStringLiteral("HUD Plate:"), m_wvHudPlate);
    wvForm->addRow(QStringLiteral("Portrait:"), m_wvPortrait);
    wvForm->addRow(QStringLiteral("Gauges:"), m_wvGauges);

    auto* gimpWvRow = new QHBoxLayout();
    auto* editHudBtn = new QPushButton(QStringLiteral("HUD Plate..."), wvGroup);
    auto* editPortBtn = new QPushButton(QStringLiteral("Portrait..."), wvGroup);
    auto* editTitleBtn = new QPushButton(QStringLiteral("Title Plate..."), wvGroup);
    gimpWvRow->addWidget(editHudBtn);
    gimpWvRow->addWidget(editPortBtn);
    gimpWvRow->addWidget(editTitleBtn);
    wvForm->addRow(gimpWvRow);
    wvLay->addWidget(wvGroup);

    auto* optGroup = new QGroupBox(QStringLiteral("Title && Options"), wvBody);
    auto* optForm = new QFormLayout(optGroup);
    m_tsBg = new QLineEdit(optGroup);
    m_optDiff = new QSpinBox(optGroup);
    m_optDiff->setRange(1, 5);
    m_optSubs = new QCheckBox(QStringLiteral("Subtitles Enabled"), optGroup);
    m_optScroll = new QSpinBox(optGroup);
    m_optScroll->setRange(10, 80);
    m_optTooltip = new QSpinBox(optGroup);
    m_optTooltip->setRange(0, 2000);
    m_optBright = new QSpinBox(optGroup);
    m_optBright->setRange(0, 40);
    optForm->addRow(QStringLiteral("Title Plate:"), m_tsBg);
    optForm->addRow(QStringLiteral("Difficulty:"), m_optDiff);
    optForm->addRow(QStringLiteral("Subtitles:"), m_optSubs);
    optForm->addRow(QStringLiteral("Scroll Speed:"), m_optScroll);
    optForm->addRow(QStringLiteral("Tooltip Delay (ms):"), m_optTooltip);
    optForm->addRow(QStringLiteral("Brightness:"), m_optBright);
    wvLay->addWidget(optGroup);
    wvLay->addStretch();
    wvScroll->setWidget(wvBody);
    auto* tabWorldLay = new QVBoxLayout(tabWorld);
    tabWorldLay->setContentsMargins(0, 0, 0, 0);
    tabWorldLay->addWidget(wvScroll);
    leftTabs->addTab(tabWorld, QStringLiteral("World && Options"));

    // Tab 2: Scene Plate & 2DA Rules (scrollable for small screens)
    auto* tabScene = new QWidget(leftTabs);
    auto* dvScroll = new QScrollArea(tabScene);
    dvScroll->setWidgetResizable(true);
    dvScroll->setFrameShape(QFrame::NoFrame);
    auto* dvBody = new QWidget(dvScroll);
    auto* dvLay = new QVBoxLayout(dvBody);

    auto* modeForm = new QFormLayout();
    m_dvModeCombo = new QComboBox(dvBody);
    m_dvModeCombo->addItem(QStringLiteral("Classic"), QStringLiteral("classic"));
    m_dvModeCombo->addItem(QStringLiteral("Cinematic"), QStringLiteral("cinematic"));
    modeForm->addRow(QStringLiteral("Display Mode:"), m_dvModeCombo);
    dvLay->addLayout(modeForm);

    auto* flagsBox = new QGroupBox(QStringLiteral("Window Flags"), dvBody);
    auto* flagsGrid = new QGridLayout(flagsBox);
    m_dvCenterCheck = new QCheckBox(QStringLiteral("Center Screen"), flagsBox);
    m_dvShowPlateCheck = new QCheckBox(QStringLiteral("Show Plate"), flagsBox);
    m_dvShowPortCheck = new QCheckBox(QStringLiteral("Show Portrait"), flagsBox);
    m_dvShowSpeakerCheck = new QCheckBox(QStringLiteral("Show Speaker"), flagsBox);
    m_dvShowGaugesCheck = new QCheckBox(QStringLiteral("Show Gauges"), flagsBox);
    m_dvDimBgCheck = new QCheckBox(QStringLiteral("Dim Background"), flagsBox);
    m_dvAllowEscCheck = new QCheckBox(QStringLiteral("Allow ESC to Close"), flagsBox);
    flagsGrid->addWidget(m_dvCenterCheck, 0, 0);
    flagsGrid->addWidget(m_dvShowPlateCheck, 0, 1);
    flagsGrid->addWidget(m_dvShowPortCheck, 1, 0);
    flagsGrid->addWidget(m_dvShowSpeakerCheck, 1, 1);
    flagsGrid->addWidget(m_dvShowGaugesCheck, 2, 0);
    flagsGrid->addWidget(m_dvDimBgCheck, 2, 1);
    flagsGrid->addWidget(m_dvAllowEscCheck, 3, 0, 1, 2);
    dvLay->addWidget(flagsBox);

    auto* geomBox = new QGroupBox(QStringLiteral("Frame"), dvBody);
    auto* geomForm = new QFormLayout(geomBox);
    m_dvTitle = new QLineEdit(geomBox);
    m_dvScenePlate = new QLineEdit(geomBox);
    geomForm->addRow(QStringLiteral("Title:"), m_dvTitle);
    geomForm->addRow(QStringLiteral("Default Plate:"), m_dvScenePlate);
    auto* xyGrid = new QGridLayout();
    m_dvXSpin = new QSpinBox(geomBox);
    m_dvXSpin->setRange(0, 4096);
    m_dvYSpin = new QSpinBox(geomBox);
    m_dvYSpin->setRange(0, 4096);
    m_dvWSpin = new QSpinBox(geomBox);
    m_dvWSpin->setRange(480, 4096);
    m_dvHSpin = new QSpinBox(geomBox);
    m_dvHSpin->setRange(320, 4096);
    m_dvAlphaSpin = new QSpinBox(geomBox);
    m_dvAlphaSpin->setRange(0, 255);
    xyGrid->addWidget(new QLabel(QStringLiteral("X:"), geomBox), 0, 0);
    xyGrid->addWidget(m_dvXSpin, 0, 1);
    xyGrid->addWidget(new QLabel(QStringLiteral("Y:"), geomBox), 0, 2);
    xyGrid->addWidget(m_dvYSpin, 0, 3);
    xyGrid->addWidget(new QLabel(QStringLiteral("W:"), geomBox), 1, 0);
    xyGrid->addWidget(m_dvWSpin, 1, 1);
    xyGrid->addWidget(new QLabel(QStringLiteral("H:"), geomBox), 1, 2);
    xyGrid->addWidget(m_dvHSpin, 1, 3);
    xyGrid->addWidget(new QLabel(QStringLiteral("Alpha:"), geomBox), 2, 0);
    xyGrid->addWidget(m_dvAlphaSpin, 2, 1);
    geomForm->addRow(QStringLiteral("Bounds:"), xyGrid);
    dvLay->addWidget(geomBox);

    auto* rulesBox = new QGroupBox(QStringLiteral("Scene Plate Rules (sceneplt.2da)"), dvBody);
    auto* rulesLay = new QVBoxLayout(rulesBox);
    m_dvRulesTable = new QTableWidget(0, 4, rulesBox);
    m_dvRulesTable->setMinimumHeight(130);
    m_dvRulesTable->setContextMenuPolicy(Qt::CustomContextMenu);
    m_dvRulesTable->setHorizontalHeaderLabels({
        QStringLiteral("Type"),
        QStringLiteral("ID / Key"),
        QStringLiteral("State"),
        QStringLiteral("Plate")});
    m_dvRulesTable->setToolTip(QStringLiteral("Rule types: DIALOG, CHARACTER, STATE, or VAR (SCENE_PLATE_ID)"));
    m_dvRulesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    rulesLay->addWidget(m_dvRulesTable, 1);

    auto* dvBtnRow = new QHBoxLayout();
    auto* addRuleBtn = new QPushButton(QStringLiteral("Add Rule"), rulesBox);
    auto* remRuleBtn = new QPushButton(QStringLiteral("Remove Rule"), rulesBox);
    auto* gimpSceneBtn = new QPushButton(QStringLiteral("GIMP Plate..."), rulesBox);
    dvBtnRow->addWidget(addRuleBtn);
    dvBtnRow->addWidget(remRuleBtn);
    dvBtnRow->addStretch();
    dvBtnRow->addWidget(gimpSceneBtn);
    rulesLay->addLayout(dvBtnRow);
    dvLay->addWidget(rulesBox, 1);
    dvScroll->setWidget(dvBody);
    auto* tabSceneLay = new QVBoxLayout(tabScene);
    tabSceneLay->setContentsMargins(0, 0, 0, 0);
    tabSceneLay->addWidget(dvScroll);
    leftTabs->addTab(tabScene, QStringLiteral("Scene Plate && Rules"));

    split->addWidget(leftTabs);

    // Right: Interactive WYSIWYG GUI Canvas + Widget Inspector
    auto* wysiwygBox = new QGroupBox(QStringLiteral("WYSIWYG Screen Layout Canvas (Drag & Resize Widgets)"), split);
    auto* wyLay = new QVBoxLayout(wysiwygBox);

    auto* wyTop = new QHBoxLayout();
    m_screenCombo = new QComboBox(wysiwygBox);
    m_screenCombo->addItem(QStringLiteral("World View HUD"), QStringLiteral("world_hud"));
    m_screenCombo->addItem(QStringLiteral("Scene Plate Overlay"), QStringLiteral("scene_plate"));
    m_screenCombo->addItem(QStringLiteral("Title Screen"), QStringLiteral("title_screen"));
    m_widgetCombo = new QComboBox(wysiwygBox);
    wyTop->addWidget(new QLabel(QStringLiteral("Screen:"), wysiwygBox));
    wyTop->addWidget(m_screenCombo);
    wyTop->addWidget(new QLabel(QStringLiteral("Widget:"), wysiwygBox));
    wyTop->addWidget(m_widgetCombo, 1);
    wyLay->addLayout(wyTop);

    m_canvasScene = new QGraphicsScene(this);
    m_canvasView = new QGraphicsView(m_canvasScene, wysiwygBox);
    m_canvasView->setRenderHint(QPainter::Antialiasing, true);
    m_canvasView->setBackgroundBrush(QColor(16, 18, 22));
    m_canvasView->setMinimumSize(260, 200);
    m_canvasView->setContextMenuPolicy(Qt::CustomContextMenu);
    wyLay->addWidget(m_canvasView, 1);

    auto* inspBox = new QGroupBox(QStringLiteral("Selected Widget Properties"), wysiwygBox);
    auto* inspGrid = new QGridLayout(inspBox);
    m_wVisCheck = new QCheckBox(QStringLiteral("Visible"), inspBox);
    m_wLabelEdit = new QLineEdit(inspBox);
    m_wNameModeCombo = new QComboBox(inspBox);
    m_wNameModeCombo->addItem(QStringLiteral("Selected Character Name"), QStringLiteral("selected"));
    m_wNameModeCombo->addItem(QStringLiteral("All Party Members"), QStringLiteral("party"));
    m_wNameModeCombo->addItem(QStringLiteral("Custom Text"), QStringLiteral("custom"));
    m_wMaxGaugesSpin = new QSpinBox(inspBox);
    m_wMaxGaugesSpin->setRange(0, 6);

    m_wXSpin = new QSpinBox(inspBox);
    m_wXSpin->setRange(-200, 4096);
    m_wYSpin = new QSpinBox(inspBox);
    m_wYSpin->setRange(-200, 4096);
    m_wWSpin = new QSpinBox(inspBox);
    m_wWSpin->setRange(16, 4096);
    m_wHSpin = new QSpinBox(inspBox);
    m_wHSpin->setRange(12, 4096);
    m_wBgColorBtn = new QPushButton(QStringLiteral("BG Color"), inspBox);
    m_wTextColorBtn = new QPushButton(QStringLiteral("Text Color"), inspBox);

    inspGrid->addWidget(m_wVisCheck, 0, 0);
    inspGrid->addWidget(new QLabel(QStringLiteral("Label:"), inspBox), 0, 1);
    inspGrid->addWidget(m_wLabelEdit, 0, 2, 1, 2);

    inspGrid->addWidget(new QLabel(QStringLiteral("X:"), inspBox), 1, 0);
    inspGrid->addWidget(m_wXSpin, 1, 1);
    inspGrid->addWidget(new QLabel(QStringLiteral("Y:"), inspBox), 1, 2);
    inspGrid->addWidget(m_wYSpin, 1, 3);

    inspGrid->addWidget(new QLabel(QStringLiteral("W:"), inspBox), 2, 0);
    inspGrid->addWidget(m_wWSpin, 2, 1);
    inspGrid->addWidget(new QLabel(QStringLiteral("H:"), inspBox), 2, 2);
    inspGrid->addWidget(m_wHSpin, 2, 3);

    inspGrid->addWidget(m_wBgColorBtn, 3, 0);
    inspGrid->addWidget(m_wTextColorBtn, 3, 1);
    inspGrid->addWidget(new QLabel(QStringLiteral("Gauge Lines:"), inspBox), 3, 2);
    inspGrid->addWidget(m_wMaxGaugesSpin, 3, 3);

    inspGrid->addWidget(new QLabel(QStringLiteral("HUD Name:"), inspBox), 4, 0);
    inspGrid->addWidget(m_wNameModeCombo, 4, 1, 1, 3);

    wyLay->addWidget(inspBox);
    split->addWidget(wysiwygBox);
    split->setStretchFactor(0, 2);
    split->setStretchFactor(1, 3);
    root->addWidget(split, 1);

    // Connections
    connect(m_dvCenterCheck, &QCheckBox::toggled, this, [this](bool centered) {
        m_dvXSpin->setEnabled(!centered);
        m_dvYSpin->setEnabled(!centered);
    });
    connect(saveBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onSave);
    connect(resetBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onResetScreenDefaults);
    connect(addRuleBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onAddRule);
    connect(remRuleBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onRemoveRule);
    connect(editHudBtn, &QPushButton::clicked, this, [this]() {
        emit openGimpRequested(m_wvHudPlate->text().trimmed() + QStringLiteral(".png"));
    });
    connect(editPortBtn, &QPushButton::clicked, this, [this]() {
        emit openGimpRequested(m_wvPortrait->text().trimmed() + QStringLiteral(".png"));
    });
    connect(editTitleBtn, &QPushButton::clicked, this, [this]() {
        emit openGimpRequested(m_tsBg->text().trimmed() + QStringLiteral(".png"));
    });
    connect(gimpSceneBtn, &QPushButton::clicked, this, [this]() {
        emit openGimpRequested(m_dvScenePlate->text().trimmed() + QStringLiteral(".png"));
    });

    connect(m_screenCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViewModeEditorWidget::onScreenChanged);
    connect(m_widgetCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViewModeEditorWidget::onWidgetComboChanged);

    for (auto* w : {m_wvBanner, m_wvHudPlate, m_wvPortrait, m_wvGauges, m_dvTitle, m_dvScenePlate, m_tsBg}) {
        connect(w, &QLineEdit::textEdited, this, &ViewModeEditorWidget::scheduleAutoSave);
        connect(w, &QLineEdit::editingFinished, this, &ViewModeEditorWidget::scheduleAutoSave);
    }
    for (auto* s : {m_dvXSpin, m_dvYSpin, m_dvWSpin, m_dvHSpin, m_dvAlphaSpin, m_optDiff, m_optScroll, m_optTooltip, m_optBright}) {
        connect(s, QOverload<int>::of(&QSpinBox::valueChanged), this, [this]() {
            if (m_loading) return;
            if (m_selScope == QStringLiteral("scene_plate")) rebuildCanvas();
            scheduleAutoSave();
        });
    }
    for (auto* c : {m_dvCenterCheck, m_dvShowPlateCheck, m_dvShowPortCheck, m_dvShowSpeakerCheck, m_dvShowGaugesCheck, m_dvDimBgCheck, m_dvAllowEscCheck, m_optSubs}) {
        connect(c, &QCheckBox::toggled, this, [this]() {
            if (m_loading) return;
            if (m_selScope == QStringLiteral("scene_plate")) rebuildCanvas();
            scheduleAutoSave();
        });
    }
    connect(m_dvModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this]() {
        if (!m_loading) scheduleAutoSave();
    });
    connect(m_dvRulesTable, &QTableWidget::cellChanged, this, [this]() {
        if (!m_loading) scheduleAutoSave();
    });
    connect(m_dvRulesTable, &QTableWidget::customContextMenuRequested, this, [this](const QPoint& pos) {
        QMenu menu(this);
        menu.addAction(QStringLiteral("Add Scene Plate Rule"), this, &ViewModeEditorWidget::onAddRule);
        QTableWidgetItem* clicked = m_dvRulesTable->itemAt(pos);
        if (clicked) {
            m_dvRulesTable->setCurrentCell(clicked->row(), clicked->column());
            menu.addAction(QStringLiteral("Remove Selected Rule"), this, &ViewModeEditorWidget::onRemoveRule);
            if (auto* plateItem = m_dvRulesTable->item(clicked->row(), 3)) {
                const QString plate = plateItem->text().trimmed();
                if (!plate.isEmpty()) {
                    menu.addAction(QStringLiteral("Open %1 in GIMP").arg(plate), this, [this, plate]() {
                        emit openGimpRequested(plate + QStringLiteral(".png"));
                    });
                }
            }
        }
        menu.addSeparator();
        menu.addAction(QStringLiteral("Save View Modes Now"), this, &ViewModeEditorWidget::onSave);
        menu.exec(m_dvRulesTable->viewport()->mapToGlobal(pos));
    });
    connect(m_canvasView, &QGraphicsView::customContextMenuRequested, this, [this](const QPoint& pos) {
        QMenu menu(this);
        if (!m_selKey.isEmpty()) {
            menu.addAction(
                m_wVisCheck->isChecked() ? QStringLiteral("Hide Selected Widget (%1)").arg(m_selKey)
                                         : QStringLiteral("Show Selected Widget (%1)").arg(m_selKey),
                this, [this]() { m_wVisCheck->toggle(); });
        }
        menu.addAction(QStringLiteral("Reset Current Screen Layout to Defaults"), this, &ViewModeEditorWidget::onResetScreenDefaults);
        menu.addSeparator();
        menu.addAction(QStringLiteral("Save View Modes Now"), this, &ViewModeEditorWidget::onSave);
        menu.exec(m_canvasView->viewport()->mapToGlobal(pos));
    });

    connect(m_wVisCheck, &QCheckBox::toggled, this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wLabelEdit, &QLineEdit::textEdited, this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wNameModeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wMaxGaugesSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wXSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wYSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wWSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wHSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, &ViewModeEditorWidget::onInspectorEdited);
    connect(m_wBgColorBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onPickBgColor);
    connect(m_wTextColorBtn, &QPushButton::clicked, this, &ViewModeEditorWidget::onPickTextColor);

    refresh();
}

void ViewModeEditorWidget::setAutoSaveEnabled(bool enabled) { m_autoSave = enabled; }

void ViewModeEditorWidget::resizeEvent(QResizeEvent* ev)
{
    QWidget::resizeEvent(ev);
    if (m_canvasView && m_canvasScene && !m_canvasScene->sceneRect().isEmpty()) {
        m_canvasView->fitInView(m_canvasScene->sceneRect().adjusted(-12, -12, 12, 12), Qt::KeepAspectRatio);
    }
}

void ViewModeEditorWidget::showEvent(QShowEvent* ev)
{
    QWidget::showEvent(ev);
    QTimer::singleShot(0, this, [this]() {
        if (m_canvasView && m_canvasScene && !m_canvasScene->sceneRect().isEmpty()) {
            m_canvasView->fitInView(m_canvasScene->sceneRect().adjusted(-12, -12, 12, 12), Qt::KeepAspectRatio);
        }
    });
}

void ViewModeEditorWidget::scheduleAutoSave()
{
    if (m_loading) return;
    m_dirty = true;
    if (m_autoSave) {
        m_autoSaveTimer->start();
    }
}

void ViewModeEditorWidget::flushPendingEdits()
{
    m_autoSaveTimer->stop();
    if (m_dirty) {
        onSave();
    }
}

bool ViewModeEditorWidget::saveIfDirty()
{
    m_autoSaveTimer->stop();
    if (m_dirty) {
        onSave();
    }
    return !m_dirty;
}

void ViewModeEditorWidget::normalizeUiLayout()
{
    const QJsonObject defs = defaultUiLayout();
    QJsonObject merged;
    for (auto it = defs.begin(); it != defs.end(); ++it) {
        QJsonObject secDef = it.value().toObject();
        QJsonObject secRaw = m_uiLayout.value(it.key()).toObject();
        QJsonObject secOut;
        for (auto wit = secDef.begin(); wit != secDef.end(); ++wit) {
            QJsonObject wDef = wit.value().toObject();
            QJsonObject wRaw = secRaw.value(wit.key()).toObject();
            for (auto fit = wRaw.begin(); fit != wRaw.end(); ++fit) {
                wDef[fit.key()] = fit.value();
            }
            secOut[wit.key()] = wDef;
        }
        merged[it.key()] = secOut;
    }
    m_uiLayout = merged;
}

void ViewModeEditorWidget::refresh()
{
    m_loading = true;
    QString err;
    m_data = m_bridge->call(QStringLiteral("view_mode_get"), {}, &err);
    if (!err.isEmpty()) {
        m_loading = false;
        emit statusMessage(err, true);
        return;
    }

    m_uiLayout = m_data.value(QStringLiteral("ui_layout")).toObject();
    normalizeUiLayout();

    const QJsonObject wv = m_data.value(QStringLiteral("world_view")).toObject();
    m_wvBanner->setText(wv.value(QStringLiteral("banner")).toString());
    m_wvHudPlate->setText(wv.value(QStringLiteral("hud_plate")).toString(QStringLiteral("purple")));
    m_wvPortrait->setText(wv.value(QStringLiteral("primary_portrait")).toString(QStringLiteral("portr1L")));
    QStringList gauges;
    for (const QJsonValue& g : wv.value(QStringLiteral("gauges")).toArray()) {
        gauges << g.toString();
    }
    m_wvGauges->setText(gauges.join(QStringLiteral(", ")));

    const QJsonObject dv = m_data.value(QStringLiteral("dialog_view")).toObject();
    const QJsonObject flags = dv.value(QStringLiteral("flags")).toObject();
    const QJsonObject win = dv.value(QStringLiteral("window")).toObject();
    const QString dvModeRaw = dv.value(QStringLiteral("dialog_mode")).toString().toLower();
    const QString normMode = dvModeRaw.startsWith(QStringLiteral("cinematic"))
        ? QStringLiteral("cinematic")
        : QStringLiteral("classic");
    const int dmIdx = m_dvModeCombo->findData(normMode);
    m_dvModeCombo->setCurrentIndex(dmIdx >= 0 ? dmIdx : 0);

    const bool centered = win.value(QStringLiteral("center_on_screen")).toBool(true);
    m_dvCenterCheck->setChecked(centered);
    m_dvXSpin->setEnabled(!centered);
    m_dvYSpin->setEnabled(!centered);

    m_dvShowPlateCheck->setChecked(flags.value(QStringLiteral("show_scene_plate")).toBool(true));
    m_dvShowPortCheck->setChecked(flags.value(QStringLiteral("show_npc_portrait")).toBool(true));
    m_dvShowSpeakerCheck->setChecked(flags.value(QStringLiteral("show_speaker_name")).toBool(true));
    m_dvShowGaugesCheck->setChecked(flags.value(QStringLiteral("show_hud_gauges")).toBool(true));
    m_dvDimBgCheck->setChecked(flags.value(QStringLiteral("dim_background")).toBool(true));
    m_dvAllowEscCheck->setChecked(flags.value(QStringLiteral("allow_esc_close")).toBool(true));

    m_dvTitle->setText(dv.value(QStringLiteral("title")).toString(QStringLiteral("Scene Plate")));
    m_dvScenePlate->setText(dv.value(QStringLiteral("scene_plate")).toString(QStringLiteral("dlgscene")));
    m_dvXSpin->setValue(win.value(QStringLiteral("x")).toInt(60));
    m_dvYSpin->setValue(win.value(QStringLiteral("y")).toInt(16));
    m_dvWSpin->setValue(win.value(QStringLiteral("w")).toInt(720));
    m_dvHSpin->setValue(win.value(QStringLiteral("h")).toInt(420));
    m_dvAlphaSpin->setValue(win.value(QStringLiteral("bg_a")).toInt(244));

    const QJsonArray rules = m_data.value(QStringLiteral("scene_plates")).toArray();
    m_dvRulesTable->setRowCount(rules.size());
    for (int i = 0; i < rules.size(); ++i) {
        const QJsonObject r = rules[i].toObject();
        m_dvRulesTable->setItem(i, 0, new QTableWidgetItem(r.value(QStringLiteral("type")).toString(QStringLiteral("DIALOG"))));
        m_dvRulesTable->setItem(i, 1, new QTableWidgetItem(r.value(QStringLiteral("key")).toString()));
        m_dvRulesTable->setItem(i, 2, new QTableWidgetItem(r.value(QStringLiteral("state")).toString(QStringLiteral("*"))));
        m_dvRulesTable->setItem(i, 3, new QTableWidgetItem(r.value(QStringLiteral("plate")).toString()));
    }

    const QJsonObject opt = m_data.value(QStringLiteral("options_defaults")).toObject();
    m_tsBg->setText(m_data.value(QStringLiteral("title_screen")).toObject().value(QStringLiteral("background")).toString(QStringLiteral("startwin")));
    m_optDiff->setValue(opt.value(QStringLiteral("difficulty")).toInt(2));
    m_optSubs->setChecked(opt.value(QStringLiteral("subtitles")).toBool(true));
    m_optScroll->setValue(opt.value(QStringLiteral("mouse_scroll")).toInt(36));
    m_optTooltip->setValue(opt.value(QStringLiteral("tooltip_delay")).toInt(500));
    m_optBright->setValue(opt.value(QStringLiteral("brightness")).toInt(20));

    m_dirty = false;
    m_loading = false;
    onScreenChanged();
}

void ViewModeEditorWidget::onScreenChanged()
{
    m_selScope = m_screenCombo->currentData().toString();
    m_widgetCombo->blockSignals(true);
    m_widgetCombo->clear();
    if (m_selScope == QStringLiteral("world_hud")) {
        m_widgetCombo->addItem(QStringLiteral("Floating HUD Cluster"), QStringLiteral("cluster"));
        m_widgetCombo->addItem(QStringLiteral("Character Portrait Box"), QStringLiteral("portrait"));
        m_widgetCombo->addItem(QStringLiteral("HUD Name & Gauges Label"), QStringLiteral("label"));
        m_widgetCombo->addItem(QStringLiteral("Bottom Status Strip"), QStringLiteral("strip"));
        m_widgetCombo->addItem(QStringLiteral("Options Button"), QStringLiteral("options_btn"));
        m_widgetCombo->addItem(QStringLiteral("Guide Button"), QStringLiteral("guide_btn"));
    } else if (m_selScope == QStringLiteral("scene_plate")) {
        m_widgetCombo->addItem(QStringLiteral("Portrait Box"), QStringLiteral("portrait_box"));
        m_widgetCombo->addItem(QStringLiteral("Scene Plate Image"), QStringLiteral("plate_box"));
        m_widgetCombo->addItem(QStringLiteral("Choice Buttons"), QStringLiteral("choice_btn"));
        m_widgetCombo->addItem(QStringLiteral("Continue Button"), QStringLiteral("continue_btn"));
        m_widgetCombo->addItem(QStringLiteral("End Conversation Button"), QStringLiteral("end_btn"));
    } else {
        m_widgetCombo->addItem(QStringLiteral("Subtitle Banner"), QStringLiteral("subtitle_banner"));
        m_widgetCombo->addItem(QStringLiteral("Guide Button"), QStringLiteral("guide_btn"));
        m_widgetCombo->addItem(QStringLiteral("Options Button"), QStringLiteral("options_btn"));
        m_widgetCombo->addItem(QStringLiteral("New Game Button"), QStringLiteral("new_game_btn"));
        m_widgetCombo->addItem(QStringLiteral("Quit Button"), QStringLiteral("quit_btn"));
        m_widgetCombo->addItem(QStringLiteral("Version Label"), QStringLiteral("version_label"));
    }
    m_widgetCombo->blockSignals(false);
    m_selKey = m_widgetCombo->currentData().toString();
    rebuildCanvas();
    updateWidgetInspector();
}

void ViewModeEditorWidget::onWidgetComboChanged()
{
    m_selKey = m_widgetCombo->currentData().toString();
    rebuildCanvas();
    updateWidgetInspector();
}

void ViewModeEditorWidget::selectWidget(const QString& scope, const QString& key)
{
    m_selScope = scope;
    m_selKey = key;
    const int idx = m_widgetCombo->findData(key);
    if (idx >= 0) {
        m_widgetCombo->blockSignals(true);
        m_widgetCombo->setCurrentIndex(idx);
        m_widgetCombo->blockSignals(false);
    }
    updateWidgetInspector();
}

QJsonObject ViewModeEditorWidget::currentWidgetObj() const
{
    return m_uiLayout.value(m_selScope).toObject().value(m_selKey).toObject();
}

void ViewModeEditorWidget::setCurrentWidgetObj(const QJsonObject& obj)
{
    QJsonObject sec = m_uiLayout.value(m_selScope).toObject();
    sec[m_selKey] = obj;
    m_uiLayout[m_selScope] = sec;
}

void ViewModeEditorWidget::updateWidgetInspector()
{
    const bool prevLoad = m_loading;
    m_loading = true;
    const QJsonObject o = currentWidgetObj();
    m_wVisCheck->setEnabled(o.contains(QStringLiteral("visible")));
    m_wVisCheck->setChecked(o.value(QStringLiteral("visible")).toBool(true));

    const bool hasLabel = o.contains(QStringLiteral("label"));
    const bool hasText = o.contains(QStringLiteral("text"));
    const bool hasCustom = o.contains(QStringLiteral("custom_text"));
    m_wLabelEdit->setEnabled(hasLabel || hasText || hasCustom);
    if (hasLabel) m_wLabelEdit->setText(o.value(QStringLiteral("label")).toString());
    else if (hasText) m_wLabelEdit->setText(o.value(QStringLiteral("text")).toString());
    else if (hasCustom) m_wLabelEdit->setText(o.value(QStringLiteral("custom_text")).toString());
    else m_wLabelEdit->clear();

    const bool isHudLabel = (m_selScope == QStringLiteral("world_hud") && m_selKey == QStringLiteral("label"));
    m_wNameModeCombo->setEnabled(isHudLabel);
    m_wMaxGaugesSpin->setEnabled(isHudLabel);
    if (isHudLabel) {
        const int nidx = m_wNameModeCombo->findData(o.value(QStringLiteral("name_mode")).toString(QStringLiteral("selected")));
        m_wNameModeCombo->setCurrentIndex(nidx >= 0 ? nidx : 0);
        m_wMaxGaugesSpin->setValue(o.value(QStringLiteral("max_gauges")).toInt(2));
    }

    m_wXSpin->setEnabled(o.contains(QStringLiteral("x")));
    m_wYSpin->setEnabled(o.contains(QStringLiteral("y")));
    m_wWSpin->setEnabled(o.contains(QStringLiteral("w")));
    m_wHSpin->setEnabled(o.contains(QStringLiteral("h")));
    m_wXSpin->setValue(o.value(QStringLiteral("x")).toInt(0));
    m_wYSpin->setValue(o.value(QStringLiteral("y")).toInt(0));
    m_wWSpin->setValue(o.value(QStringLiteral("w")).toInt(100));
    m_wHSpin->setValue(o.value(QStringLiteral("h")).toInt(24));
    m_wBgColorBtn->setEnabled(o.contains(QStringLiteral("bg_r")));
    m_wTextColorBtn->setEnabled(o.contains(QStringLiteral("text_r")));
    m_loading = prevLoad;
}

void ViewModeEditorWidget::updateWidgetBoundsFromDrag(const QString& scope, const QString& key, int x, int y, int w, int h)
{
    QJsonObject sec = m_uiLayout.value(scope).toObject();
    QJsonObject o = sec.value(key).toObject();
    if (o.contains(QStringLiteral("x"))) o[QStringLiteral("x")] = x;
    if (o.contains(QStringLiteral("y"))) o[QStringLiteral("y")] = y;
    if (o.contains(QStringLiteral("w"))) o[QStringLiteral("w")] = w;
    if (o.contains(QStringLiteral("h"))) o[QStringLiteral("h")] = h;
    sec[key] = o;
    m_uiLayout[scope] = sec;
    updateWidgetInspector();
    rebuildCanvas();
    scheduleAutoSave();
}

void ViewModeEditorWidget::onInspectorEdited()
{
    if (m_loading) return;
    QJsonObject o = currentWidgetObj();
    if (o.contains(QStringLiteral("visible"))) o[QStringLiteral("visible")] = m_wVisCheck->isChecked();
    if (o.contains(QStringLiteral("label"))) o[QStringLiteral("label")] = m_wLabelEdit->text();
    else if (o.contains(QStringLiteral("text"))) o[QStringLiteral("text")] = m_wLabelEdit->text();
    else if (o.contains(QStringLiteral("custom_text"))) o[QStringLiteral("custom_text")] = m_wLabelEdit->text();
    if (o.contains(QStringLiteral("name_mode"))) {
        o[QStringLiteral("name_mode")] = m_wNameModeCombo->currentData().toString();
        o[QStringLiteral("max_gauges")] = m_wMaxGaugesSpin->value();
    }
    if (o.contains(QStringLiteral("x"))) o[QStringLiteral("x")] = m_wXSpin->value();
    if (o.contains(QStringLiteral("y"))) o[QStringLiteral("y")] = m_wYSpin->value();
    if (o.contains(QStringLiteral("w"))) o[QStringLiteral("w")] = m_wWSpin->value();
    if (o.contains(QStringLiteral("h"))) o[QStringLiteral("h")] = m_wHSpin->value();
    setCurrentWidgetObj(o);
    rebuildCanvas();
    scheduleAutoSave();
}

void ViewModeEditorWidget::onPickBgColor()
{
    QJsonObject o = currentWidgetObj();
    QColor cur(o.value(QStringLiteral("bg_r")).toInt(32), o.value(QStringLiteral("bg_g")).toInt(42), o.value(QStringLiteral("bg_b")).toInt(56));
    QColor picked = QColorDialog::getColor(cur, this, QStringLiteral("Widget Background Color"));
    if (!picked.isValid()) return;
    o[QStringLiteral("bg_r")] = picked.red();
    o[QStringLiteral("bg_g")] = picked.green();
    o[QStringLiteral("bg_b")] = picked.blue();
    setCurrentWidgetObj(o);
    rebuildCanvas();
    scheduleAutoSave();
}

void ViewModeEditorWidget::onPickTextColor()
{
    QJsonObject o = currentWidgetObj();
    QColor cur(o.value(QStringLiteral("text_r")).toInt(230), o.value(QStringLiteral("text_g")).toInt(240), o.value(QStringLiteral("text_b")).toInt(250));
    QColor picked = QColorDialog::getColor(cur, this, QStringLiteral("Widget Text Color"));
    if (!picked.isValid()) return;
    o[QStringLiteral("text_r")] = picked.red();
    o[QStringLiteral("text_g")] = picked.green();
    o[QStringLiteral("text_b")] = picked.blue();
    setCurrentWidgetObj(o);
    rebuildCanvas();
    scheduleAutoSave();
}

void ViewModeEditorWidget::onResetScreenDefaults()
{
    const QJsonObject defs = defaultUiLayout();
    m_uiLayout[m_selScope] = defs.value(m_selScope).toObject();
    rebuildCanvas();
    updateWidgetInspector();
    scheduleAutoSave();
}

void ViewModeEditorWidget::rebuildCanvas()
{
    m_canvasScene->clear();
    const QJsonObject eng = m_data.value(QStringLiteral("project")).toObject().value(QStringLiteral("engine")).toObject();
    const int sw = qMax(640, eng.value(QStringLiteral("width")).toInt(800));
    const int sh = qMax(480, eng.value(QStringLiteral("height")).toInt(600));
    m_canvasScene->setSceneRect(0, 0, sw, sh);
    m_canvasScene->addRect(0, 0, sw, sh, QPen(QColor(80, 95, 115), 1.5), QBrush(QColor(22, 26, 34)))->setZValue(0);

    auto addPlate = [&](const QString& path, int x, int y, int w, int h, qreal z) {
        QPixmap pm(path);
        if (!pm.isNull()) {
            auto* it = m_canvasScene->addPixmap(pm.scaled(w, h, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
            it->setPos(x, y);
            it->setZValue(z);
        }
    };

    if (m_selScope == QStringLiteral("world_hud")) {
        const QJsonObject wh = m_uiLayout.value(QStringLiteral("world_hud")).toObject();
        const int barY = sh - 230;
        m_canvasScene->addRect(0, barY, sw, 230, QPen(QColor(70, 80, 95), 1, Qt::DashLine), QBrush(QColor(28, 32, 40)))->setZValue(1);
        addPlate(m_data.value(QStringLiteral("hud_plate_file")).toString(), 0, barY, sw, 230, 2);

        const QJsonObject cl = wh.value(QStringLiteral("cluster")).toObject();
        const int clX = cl.value(QStringLiteral("x")).toInt(10), clY = cl.value(QStringLiteral("y")).toInt(248);
        const int clW = cl.value(QStringLiteral("w")).toInt(240), clH = cl.value(QStringLiteral("h")).toInt(104);
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("world_hud"), QStringLiteral("cluster"),
            QRectF(clX, clY, clW, clH), QPointF(0, 0),
            cl.value(QStringLiteral("visible")).toBool(true) ? QStringLiteral("HUD Cluster") : QStringLiteral("HUD Cluster (Hidden)"),
            QColor(cl.value(QStringLiteral("bg_r")).toInt(16), cl.value(QStringLiteral("bg_g")).toInt(20), cl.value(QStringLiteral("bg_b")).toInt(28), 210),
            QColor(95, 175, 225), Qt::white, true, m_selKey == QStringLiteral("cluster")));

        const QJsonObject pt = wh.value(QStringLiteral("portrait")).toObject();
        const int ptX = clX + pt.value(QStringLiteral("x")).toInt(6), ptY = clY + pt.value(QStringLiteral("y")).toInt(8);
        const int ptW = pt.value(QStringLiteral("w")).toInt(56), ptH = pt.value(QStringLiteral("h")).toInt(88);
        addPlate(m_data.value(QStringLiteral("portrait_file")).toString(), ptX, ptY, ptW, ptH, 14);
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("world_hud"), QStringLiteral("portrait"),
            QRectF(ptX, ptY, ptW, ptH), QPointF(clX, clY), QString(),
            Qt::transparent, QColor(120, 215, 165), Qt::white, true, m_selKey == QStringLiteral("portrait")));

        const QJsonObject lb = wh.value(QStringLiteral("label")).toObject();
        const QString nmode = lb.value(QStringLiteral("name_mode")).toString(QStringLiteral("selected"));
        const QString previewName = nmode == QStringLiteral("party") ? QStringLiteral("Party Names\nGauge 1\nGauge 2")
            : (nmode == QStringLiteral("custom") && !lb.value(QStringLiteral("custom_text")).toString().isEmpty()
                ? lb.value(QStringLiteral("custom_text")).toString() + QStringLiteral("\nGauge 1")
                : QStringLiteral("[Selected PC]\nGauge 1\nGauge 2"));
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("world_hud"), QStringLiteral("label"),
            QRectF(clX + lb.value(QStringLiteral("x")).toInt(68), clY + lb.value(QStringLiteral("y")).toInt(10), lb.value(QStringLiteral("w")).toInt(166), lb.value(QStringLiteral("h")).toInt(84)),
            QPointF(clX, clY), previewName, QColor(0, 0, 0, 40), QColor(150, 200, 240),
            QColor(lb.value(QStringLiteral("text_r")).toInt(230), lb.value(QStringLiteral("text_g")).toInt(242), lb.value(QStringLiteral("text_b")).toInt(255)),
            true, m_selKey == QStringLiteral("label")));

        const QJsonObject st = wh.value(QStringLiteral("strip")).toObject();
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("world_hud"), QStringLiteral("strip"),
            QRectF(st.value(QStringLiteral("x")).toInt(22), barY + st.value(QStringLiteral("y")).toInt(194), st.value(QStringLiteral("w")).toInt(520), st.value(QStringLiteral("h")).toInt(28)),
            QPointF(0, barY), QStringLiteral("Status Strip: ") + m_wvGauges->text(),
            QColor(18, 22, 30, 180), QColor(225, 195, 115),
            QColor(st.value(QStringLiteral("text_r")).toInt(240), st.value(QStringLiteral("text_g")).toInt(225), st.value(QStringLiteral("text_b")).toInt(155)),
            true, m_selKey == QStringLiteral("strip")));

        for (const QString& bkey : {QStringLiteral("options_btn"), QStringLiteral("guide_btn")}) {
            const QJsonObject b = wh.value(bkey).toObject();
            m_canvasScene->addItem(new LayoutBoxItem(
                this, QStringLiteral("world_hud"), bkey,
                QRectF(b.value(QStringLiteral("x")).toInt(), barY + b.value(QStringLiteral("y")).toInt(), b.value(QStringLiteral("w")).toInt(), b.value(QStringLiteral("h")).toInt()),
                QPointF(0, barY), b.value(QStringLiteral("label")).toString(),
                QColor(b.value(QStringLiteral("bg_r")).toInt(32), b.value(QStringLiteral("bg_g")).toInt(42), b.value(QStringLiteral("bg_b")).toInt(56), 230),
                QColor(110, 155, 200),
                QColor(b.value(QStringLiteral("text_r")).toInt(225), b.value(QStringLiteral("text_g")).toInt(240), b.value(QStringLiteral("text_b")).toInt(255)),
                true, m_selKey == bkey));
        }
    } else if (m_selScope == QStringLiteral("scene_plate")) {
        const QJsonObject sp = m_uiLayout.value(QStringLiteral("scene_plate")).toObject();
        const int fw = m_dvWSpin->value(), fh = m_dvHSpin->value();
        const int fx = m_dvCenterCheck->isChecked() ? (sw - fw) / 2 : m_dvXSpin->value();
        const int fy = m_dvCenterCheck->isChecked() ? (sh - fh) / 2 : m_dvYSpin->value();
        m_canvasScene->addRect(fx, fy, fw, fh, QPen(QColor(95, 175, 225), 2), QBrush(QColor(12, 16, 22, m_dvAlphaSpin->value())))->setZValue(2);

        const int pad = 12;
        int pboxW = sp.value(QStringLiteral("portrait_box")).toObject().value(QStringLiteral("w")).toInt(64);
        pboxW = qBound(54, pboxW, 76);
        int sboxH = sp.value(QStringLiteral("plate_box")).toObject().value(QStringLiteral("h")).toInt(284);
        if (sboxH <= 140) sboxH = 284;
        const int maxPlateH = qMax(180, fh - pad - 82 - 64 - 38 - 14);
        sboxH = qMin(sboxH, maxPlateH);

        if (m_dvShowPlateCheck->isChecked()) {
            const int plateW = fw - pad * 2;
            addPlate(m_data.value(QStringLiteral("scene_plate_file")).toString(), fx + pad, fy + pad, plateW, sboxH, 10);
            m_canvasScene->addItem(new LayoutBoxItem(
                this, QStringLiteral("scene_plate"), QStringLiteral("plate_box"),
                QRectF(fx + pad, fy + pad, plateW, sboxH), QPointF(fx + pad, fy + pad), QStringLiteral("Scene Plate (Full Cinematic Viewport)"),
                Qt::transparent, QColor(95, 175, 225), Qt::white, false, m_selKey == QStringLiteral("plate_box")));
        }
        const int bandY = m_dvShowPlateCheck->isChecked() ? (fy + pad + sboxH + 8) : (fy + pad);
        if (m_dvShowPortCheck->isChecked()) {
            addPlate(m_data.value(QStringLiteral("portrait_file")).toString(), fx + pad, bandY, pboxW, 78, 10);
            m_canvasScene->addItem(new LayoutBoxItem(
                this, QStringLiteral("scene_plate"), QStringLiteral("portrait_box"),
                QRectF(fx + pad, bandY, pboxW, 78), QPointF(fx + pad, bandY), QStringLiteral("Portrait"),
                Qt::transparent, QColor(120, 215, 165), Qt::white, false, m_selKey == QStringLiteral("portrait_box")));
        }

        const QJsonObject cb = sp.value(QStringLiteral("choice_btn")).toObject();
        const QJsonObject eb = sp.value(QStringLiteral("end_btn")).toObject();
        const int chH = cb.value(QStringLiteral("h")).toInt(24);
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("scene_plate"), QStringLiteral("choice_btn"),
            QRectF(fx + pad, fy + fh - 108, fw - pad * 2, chH), QPointF(0, 0), QStringLiteral("1. Dialog Choice Option"),
            QColor(cb.value(QStringLiteral("bg_r")).toInt(28), cb.value(QStringLiteral("bg_g")).toInt(36), cb.value(QStringLiteral("bg_b")).toInt(48), 230),
            QColor(110, 155, 200),
            QColor(cb.value(QStringLiteral("text_r")).toInt(230), cb.value(QStringLiteral("text_g")).toInt(240), cb.value(QStringLiteral("text_b")).toInt(250)),
            false, m_selKey == QStringLiteral("choice_btn")));

        const int ew = eb.value(QStringLiteral("w")).toInt(200), eh = eb.value(QStringLiteral("h")).toInt(24);
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("scene_plate"), QStringLiteral("end_btn"),
            QRectF(fx + (fw - ew) / 2, fy + fh - eh - 8, ew, eh), QPointF(0, 0), eb.value(QStringLiteral("label")).toString(QStringLiteral("End Conversation")),
            QColor(eb.value(QStringLiteral("bg_r")).toInt(65), eb.value(QStringLiteral("bg_g")).toInt(32), eb.value(QStringLiteral("bg_b")).toInt(36), 235),
            QColor(225, 120, 120),
            QColor(eb.value(QStringLiteral("text_r")).toInt(255), eb.value(QStringLiteral("text_g")).toInt(210), eb.value(QStringLiteral("text_b")).toInt(210)),
            false, m_selKey == QStringLiteral("end_btn")));
    } else {
        addPlate(m_data.value(QStringLiteral("title_plate_file")).toString(), 0, 0, sw, sh, 1);
        const QJsonObject tsUi = m_uiLayout.value(QStringLiteral("title_screen")).toObject();
        const QJsonObject ts = m_data.value(QStringLiteral("title_screen")).toObject();

        const QJsonObject sub = tsUi.value(QStringLiteral("subtitle_banner")).toObject();
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("title_screen"), QStringLiteral("subtitle_banner"),
            QRectF(sub.value(QStringLiteral("x")).toInt(40), sub.value(QStringLiteral("y")).toInt(128), sub.value(QStringLiteral("w")).toInt(720), sub.value(QStringLiteral("h")).toInt(24)),
            QPointF(0, 0), sub.value(QStringLiteral("text")).toString().isEmpty() ? m_data.value(QStringLiteral("project")).toObject().value(QStringLiteral("title")).toString() : sub.value(QStringLiteral("text")).toString(),
            QColor(12, 16, 22, 150), QColor(110, 160, 210),
            QColor(sub.value(QStringLiteral("text_r")).toInt(165), sub.value(QStringLiteral("text_g")).toInt(225), sub.value(QStringLiteral("text_b")).toInt(255)),
            true, m_selKey == QStringLiteral("subtitle_banner")));

        const QJsonObject ng = tsUi.value(QStringLiteral("new_game_btn")).toObject();
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("title_screen"), QStringLiteral("new_game_btn"),
            QRectF(40, 424, 180, 34), QPointF(0, 0),
            ng.value(QStringLiteral("label")).toString().isEmpty() ? ts.value(QStringLiteral("new_game_label")).toString(QStringLiteral("New Game")) : ng.value(QStringLiteral("label")).toString(),
            QColor(35, 50, 68, 230), QColor(140, 195, 240), Qt::white, false, m_selKey == QStringLiteral("new_game_btn")));

        for (const QString& bkey : {QStringLiteral("guide_btn"), QStringLiteral("options_btn")}) {
            const QJsonObject b = tsUi.value(bkey).toObject();
            m_canvasScene->addItem(new LayoutBoxItem(
                this, QStringLiteral("title_screen"), bkey,
                QRectF(b.value(QStringLiteral("x")).toInt(), b.value(QStringLiteral("y")).toInt(), b.value(QStringLiteral("w")).toInt(180), b.value(QStringLiteral("h")).toInt(32)),
                QPointF(0, 0), b.value(QStringLiteral("label")).toString(),
                QColor(b.value(QStringLiteral("bg_r")).toInt(32), b.value(QStringLiteral("bg_g")).toInt(42), b.value(QStringLiteral("bg_b")).toInt(56), 230),
                QColor(110, 155, 200),
                QColor(b.value(QStringLiteral("text_r")).toInt(225), b.value(QStringLiteral("text_g")).toInt(240), b.value(QStringLiteral("text_b")).toInt(255)),
                true, m_selKey == bkey));
        }

        const QJsonObject qb = tsUi.value(QStringLiteral("quit_btn")).toObject();
        m_canvasScene->addItem(new LayoutBoxItem(
            this, QStringLiteral("title_screen"), QStringLiteral("quit_btn"),
            QRectF(232, 424, 180, 34), QPointF(0, 0), qb.value(QStringLiteral("label")).toString(QStringLiteral("Quit")),
            QColor(56, 32, 36, 230), QColor(200, 110, 110), Qt::white, false, m_selKey == QStringLiteral("quit_btn")));
    }

    m_canvasView->fitInView(m_canvasScene->sceneRect().adjusted(-12, -12, 12, 12), Qt::KeepAspectRatio);
}

void ViewModeEditorWidget::onAddRule()
{
    const int r = m_dvRulesTable->rowCount();
    m_dvRulesTable->insertRow(r);
    m_dvRulesTable->setItem(r, 0, new QTableWidgetItem(QStringLiteral("CHARACTER")));
    m_dvRulesTable->setItem(r, 1, new QTableWidgetItem(QStringLiteral("npc01")));
    m_dvRulesTable->setItem(r, 2, new QTableWidgetItem(QStringLiteral("*")));
    m_dvRulesTable->setItem(r, 3, new QTableWidgetItem(QStringLiteral("dlgscene")));
    scheduleAutoSave();
}

void ViewModeEditorWidget::onRemoveRule()
{
    const int r = m_dvRulesTable->currentRow();
    if (r >= 0) {
        m_dvRulesTable->removeRow(r);
        scheduleAutoSave();
    }
}

void ViewModeEditorWidget::onSave()
{
    m_autoSaveTimer->stop();
    if (QWidget* fw = QApplication::focusWidget()) {
        if (m_dvRulesTable && m_dvRulesTable->isAncestorOf(fw)) {
            fw->clearFocus();
        }
    }
    QJsonArray gauges;
    for (const QString& part : m_wvGauges->text().split(QLatin1Char(','), Qt::SkipEmptyParts)) {
        const QString p = part.trimmed().toUpper();
        if (!p.isEmpty()) gauges.append(p);
    }
    const QJsonObject wv{
        {QStringLiteral("banner"), m_wvBanner->text().trimmed()},
        {QStringLiteral("hud_plate"), m_wvHudPlate->text().trimmed()},
        {QStringLiteral("primary_portrait"), m_wvPortrait->text().trimmed()},
        {QStringLiteral("gauges"), gauges},
    };

    QJsonObject dv = m_data.value(QStringLiteral("dialog_view")).toObject();
    dv.remove(QStringLiteral("nodes"));
    dv.remove(QStringLiteral("speaker"));
    dv[QStringLiteral("dialog_mode")] = m_dvModeCombo->currentData().toString();
    dv[QStringLiteral("title")] = m_dvTitle->text().trimmed();
    dv[QStringLiteral("scene_plate")] = m_dvScenePlate->text().trimmed();

    QJsonObject win = dv.value(QStringLiteral("window")).toObject();
    win[QStringLiteral("center_on_screen")] = m_dvCenterCheck->isChecked();
    win[QStringLiteral("x")] = m_dvXSpin->value();
    win[QStringLiteral("y")] = m_dvYSpin->value();
    win[QStringLiteral("w")] = m_dvWSpin->value();
    win[QStringLiteral("h")] = m_dvHSpin->value();
    win[QStringLiteral("bg_a")] = m_dvAlphaSpin->value();
    if (!win.contains(QStringLiteral("bg_r"))) {
        win[QStringLiteral("bg_r")] = 12;
        win[QStringLiteral("bg_g")] = 16;
        win[QStringLiteral("bg_b")] = 22;
        win[QStringLiteral("speaker_r")] = 255;
        win[QStringLiteral("speaker_g")] = 220;
        win[QStringLiteral("speaker_b")] = 120;
        win[QStringLiteral("text_r")] = 232;
        win[QStringLiteral("text_g")] = 238;
        win[QStringLiteral("text_b")] = 246;
    }
    dv[QStringLiteral("window")] = win;

    dv[QStringLiteral("flags")] = QJsonObject{
        {QStringLiteral("show_scene_plate"), m_dvShowPlateCheck->isChecked()},
        {QStringLiteral("show_npc_portrait"), m_dvShowPortCheck->isChecked()},
        {QStringLiteral("show_speaker_name"), m_dvShowSpeakerCheck->isChecked()},
        {QStringLiteral("show_hud_gauges"), m_dvShowGaugesCheck->isChecked()},
        {QStringLiteral("dim_background"), m_dvDimBgCheck->isChecked()},
        {QStringLiteral("allow_esc_close"), m_dvAllowEscCheck->isChecked()},
    };

    QJsonArray rules;
    for (int r = 0; r < m_dvRulesTable->rowCount(); ++r) {
        auto cell = [&](int c) { return m_dvRulesTable->item(r, c) ? m_dvRulesTable->item(r, c)->text().trimmed() : QString(); };
        if (cell(1).isEmpty() || cell(3).isEmpty()) continue;
        rules.append(QJsonObject{
            {QStringLiteral("type"), cell(0).isEmpty() ? QStringLiteral("DIALOG") : cell(0).toUpper()},
            {QStringLiteral("key"), cell(1)},
            {QStringLiteral("state"), cell(2).isEmpty() ? QStringLiteral("*") : cell(2)},
            {QStringLiteral("plate"), cell(3)},
        });
    }

    QJsonObject ts = m_data.value(QStringLiteral("title_screen")).toObject();
    ts[QStringLiteral("background")] = m_tsBg->text().trimmed();

    QJsonObject opt = m_data.value(QStringLiteral("options_defaults")).toObject();
    opt[QStringLiteral("difficulty")] = m_optDiff->value();
    opt[QStringLiteral("subtitles")] = m_optSubs->isChecked();
    opt[QStringLiteral("mouse_scroll")] = m_optScroll->value();
    opt[QStringLiteral("tooltip_delay")] = m_optTooltip->value();
    opt[QStringLiteral("brightness")] = m_optBright->value();

    QString err;
    m_bridge->call(QStringLiteral("view_mode_set"), {
        {QStringLiteral("world_view"), wv},
        {QStringLiteral("dialog_view"), dv},
        {QStringLiteral("scene_plates"), rules},
        {QStringLiteral("title_screen"), ts},
        {QStringLiteral("options_defaults"), opt},
        {QStringLiteral("ui_layout"), m_uiLayout},
    }, &err);
    if (!err.isEmpty()) {
        emit statusMessage(err, true);
        return;
    }
    m_dirty = false;
    emit statusMessage(QStringLiteral("Saved View Modes, UI Layout & sceneplt.2da."));
}
