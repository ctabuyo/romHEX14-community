/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "uiicons.h"
#include "map3dsimwidget.h"
#include "mapvaluecodec.h"
#include <QPainter>
#include <QPainterPath>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <cmath>
#include <algorithm>
#include <limits>
#include <utility>

static constexpr double PI = 3.14159265358979323846;
static constexpr int kCompactCanvasWidth = 720;
static constexpr int kMiniMargin = 10;
static constexpr int kMiniYLabelWidth = 14;
static constexpr int kMiniMinValueWidth = 92;
static constexpr int kShortPlotHeight = 128;
static constexpr int kShortMiniSide = 42;
static constexpr int kMiniValueGap = 8;
static constexpr int kMaxSimulationSide = 256;

struct SimulationColors {
    QColor x;
    QColor y;
    QColor z;
    QColor cursor;
};

static SimulationColors simulationColors()
{
    if (AppConfig::instance().colors.uiBg.lightness() > 128)
        return {QColor("#225f86"), QColor("#62478d"), QColor("#1c674a"), QColor("#985d18")};
    return {QColor("#8fc9ef"), QColor("#c7b5f3"), QColor("#93dfbf"), QColor("#ffd58b")};
}

static QColor tinted(QColor color, int alpha)
{
    color.setAlpha(alpha);
    return color;
}

static int miniSideLimit(int canvasWidth)
{
    return qBound(24, canvasWidth / 6, 120);
}

Map3DSimWidget::Map3DSimWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumSize(400, 184);
    setMouseTracking(true);
    setFocusPolicy(Qt::StrongFocus);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addStretch(1);

    m_unavailablePanel = new QWidget(this);
    m_unavailablePanel->setObjectName(QStringLiteral("mapSimUnavailable"));
    m_unavailablePanel->setMinimumWidth(370);
    m_unavailablePanel->setMaximumWidth(460);
    auto *emptyLayout = new QVBoxLayout(m_unavailablePanel);
    emptyLayout->setContentsMargins(16, 8, 16, 8);
    emptyLayout->setSpacing(Theme::spaceS);
    m_unavailableTitle = UI::makeSectionHeader({}, m_unavailablePanel);
    m_unavailableTitle->setAlignment(Qt::AlignHCenter);
    emptyLayout->addWidget(m_unavailableTitle);
    m_unavailableDetail = UI::makeHelpLabel({}, m_unavailablePanel);
    m_unavailableDetail->setObjectName(QStringLiteral("mapSimUnavailableDetail"));
    m_unavailableDetail->setAlignment(Qt::AlignHCenter);
    emptyLayout->addWidget(m_unavailableDetail);
    m_returnToTable = UI::makeSecondaryButton({}, m_unavailablePanel);
    m_returnToTable->setObjectName(QStringLiteral("mapSimBackToTable"));
    emptyLayout->addWidget(m_returnToTable, 0, Qt::AlignHCenter);
    connect(m_returnToTable, &QPushButton::clicked, this, &Map3DSimWidget::returnToTableRequested);
    layout->addWidget(m_unavailablePanel, 0, Qt::AlignHCenter);
    layout->addStretch(1);

    // Bottom control bar
    m_controlBar = new QWidget(this);
    m_controlBar->setObjectName("controlBar");
    Theme::setLocalStyleSheet(m_controlBar, "QWidget#controlBar{background:${uiPanel};"
                                          "border-top:1px solid ${uiBorder}}");
    m_controlBar->installEventFilter(this);
    layout->addWidget(m_controlBar);

    auto *cLay = new QVBoxLayout(m_controlBar);
    cLay->setContentsMargins(10, 4, 10, 4);
    cLay->setSpacing(3);
    auto *axesRow = new QHBoxLayout();
    axesRow->setSpacing(12);

    auto *xRow = new QHBoxLayout();
    m_labelX = new QLabel(QStringLiteral("X:"));
    m_labelX->setMinimumWidth(22);
    m_sliderX = new QSlider(Qt::Horizontal);
    m_sliderX->setObjectName(QStringLiteral("mapSimulationX"));
    m_sliderX->setRange(0, 1000);
    m_sliderX->setValue(500);
    m_labelX->setBuddy(m_sliderX);
    xRow->addWidget(m_labelX);
    xRow->addWidget(m_sliderX, 1);
    axesRow->addLayout(xRow, 1);

    auto *yRow = new QHBoxLayout();
    m_labelY = new QLabel(QStringLiteral("Y:"));
    m_labelY->setMinimumWidth(22);
    m_sliderY = new QSlider(Qt::Horizontal);
    m_sliderY->setObjectName(QStringLiteral("mapSimulationY"));
    m_sliderY->setRange(0, 1000);
    m_sliderY->setValue(500);
    m_labelY->setBuddy(m_sliderY);
    yRow->addWidget(m_labelY);
    yRow->addWidget(m_sliderY, 1);
    axesRow->addLayout(yRow, 1);
    cLay->addLayout(axesRow);

    m_labelValue = new QLabel(QString::fromUtf8("\xe2\x80\x94")); // —
    m_labelValue->setObjectName(QStringLiteral("mapSimReadout"));
    m_labelValue->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_labelValue->setTextFormat(Qt::RichText);
    m_labelValue->setWordWrap(true);
    Theme::setLocalStyleSheet(m_labelValue,
        "color:${uiTextDim};font-size:9pt;"
        "background:${uiBg};border:1px solid ${uiBorder};border-radius:5px;padding:3px 8px");
    cLay->addWidget(m_labelValue);

    m_readoutHelp = new QLabel(m_controlBar);
    m_readoutHelp->setObjectName(QStringLiteral("mapSimReadoutHelp"));
    m_readoutHelp->setTextFormat(Qt::PlainText);
    m_readoutHelp->setWordWrap(true);
    Theme::setLocalStyleSheet(m_readoutHelp, "color:${uiTextDim};font-size:9pt;padding:0 1px 1px");
    cLay->addWidget(m_readoutHelp);
    retranslateReadout();

    auto applyAxisColors = [this] {
        const auto axis = simulationColors();
        const auto &colors = AppConfig::instance().colors;
        const QColor track = colors.uiBg.lightness() > 128 ? QColor("#8193a4") : QColor("#536a83");
        auto styleSlider = [&](QLabel *label, QSlider *slider, const QColor &color) {
            label->setStyleSheet(QStringLiteral("color:%1;font-size:9pt;font-weight:bold").arg(color.name()));
            Theme::setLocalStyleSheet(slider, QStringLiteral(
                "QSlider::groove:horizontal{height:4px;background:%2;border-radius:2px}"
                "QSlider::handle:horizontal{width:14px;margin:-5px 0;background:%1;"
                "border-radius:7px;border:2px solid ${uiPanel}}"
                "QSlider::handle:horizontal:hover,QSlider::handle:horizontal:focus{border-color:${uiText}}"
                "QSlider::sub-page:horizontal{background:%1;border-radius:2px}").arg(color.name(), track.name()));
        };
        styleSlider(m_labelX, m_sliderX, axis.x);
        styleSlider(m_labelY, m_sliderY, axis.y);
        updateValueLabel(false);
        update();
    };
    applyAxisColors();
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, applyAxisColors);

    connect(m_sliderX, &QSlider::valueChanged, this, [this](int v) {
        if (!m_hasData) return;
        const int column = cursorCol();
        m_crossX = v / 1000.0;
        update();
        updateValueLabel();
        if (cursorCol() != column)
            emit sliderReadoutChanged(Qt::Horizontal);
    });
    connect(m_sliderY, &QSlider::valueChanged, this, [this](int v) {
        if (!m_hasData) return;
        const int row = cursorRow();
        m_crossY = v / 1000.0;
        update();
        updateValueLabel();
        if (cursorRow() != row)
            emit sliderReadoutChanged(Qt::Vertical);
    });
}

void Map3DSimWidget::retranslateReadout()
{
    const auto labelAxis = [this](QLabel *label, QSlider *slider, const AxisInfo &axis, bool horizontal) {
        const QString letter = horizontal ? QStringLiteral("X") : QStringLiteral("Y");
        const QString name = axis.inputName.trimmed();
        const QString unit = axis.scaling.unit.trimmed();
        const bool isRpm = name.compare(QStringLiteral("RPM"), Qt::CaseInsensitive) == 0;
        const bool isLoad = name.compare(QStringLiteral("LOAD"), Qt::CaseInsensitive) == 0;
        QString detail = horizontal ? tr("X selects the column. The readout uses a column number if a breakpoint is unavailable.")
                                    : tr("Y selects the row. The readout uses a row number if a breakpoint is unavailable.");
        if (isRpm)
            detail += QStringLiteral("\n") + tr("RPM means engine revolutions per minute.");
        else if (isLoad)
            detail += QStringLiteral("\n") + tr("LOAD means engine load. Its scale and unit come from the map definition.");
        else if (!name.isEmpty() && name != QStringLiteral("NO_INPUT_QUANTITY"))
            detail += QStringLiteral("\n") + tr("Axis parameter: %1").arg(name);
        if (!unit.isEmpty()) detail += QStringLiteral("\n") + tr("Axis unit: %1").arg(unit);

        QString suffix;
        if (isRpm) suffix = tr("RPM speed");
        else if (isLoad) suffix = tr("LOAD");
        else if (unit.size() <= 8) suffix = unit;
        label->setText(suffix.isEmpty() ? letter : letter + QStringLiteral(" · ") + suffix);
        slider->setAccessibleName(horizontal ? tr("X-axis preview position") : tr("Y-axis preview position"));
        UI::setFieldHelp(label, detail);
        UI::setFieldHelp(slider, detail);
    };
    labelAxis(m_labelX, m_sliderX, m_map.xAxis, true);
    labelAxis(m_labelY, m_sliderY, m_map.yAxis, false);
    const QString details = tr(
        "Rows and columns are numbered from zero. "
        "The hex address is the position of this cell’s first byte in the ROM file. $ marks hexadecimal. "
        "Raw shows the stored bits as an unsigned number, including for floating-point cells. "
        "The converted value applies the map’s sign and conversion rules and shows the unit when defined. "
        "The readout shows the nearest stored cell. The surface between cells is drawn by interpolation.");
    m_readoutHelp->setText(tr(
        "Rows and columns start at 0. $ marks the cell’s first-byte offset in ROM. "
        "Raw is the unsigned stored value. Z applies map conversion and shows defined units."));
    UI::setFieldHelp(m_readoutHelp, details);
    UI::setFieldHelp(m_labelValue, details);
    updateAvailability();
    updateValueLabel(false);
}

QString Map3DSimWidget::unavailableReason() const
{
    if (m_hasData)
        return {};
    const int columns = m_map.dimensions.x;
    const int rows = m_map.dimensions.y;
    switch (m_unavailable) {
    case Unavailable::NoMap:
        return tr("Open a table with at least two rows and two columns to view the 3D simulation.");
    case Unavailable::TooFewCells:
        return tr("The table has %1 columns and %2 rows. 3D simulation needs at least 2 columns and 2 rows.")
            .arg(columns).arg(rows);
    case Unavailable::TooLarge:
        return tr("The table has %1 columns and %2 rows. 3D simulation supports up to %3 rows and %3 columns.")
            .arg(columns).arg(rows).arg(kMaxSimulationSide);
    case Unavailable::CellOutsideFile:
        return tr("Row %1, column %2 points beyond the ROM data. Check the map address and cell width in the table.")
            .arg(m_failedRow + 1).arg(m_failedColumn + 1);
    case Unavailable::InvalidCell:
        return tr("Row %1, column %2 cannot be converted to a finite value. Check the cell type and conversion in the table.")
            .arg(m_failedRow + 1).arg(m_failedColumn + 1);
    case Unavailable::ValueRange:
        return tr("The converted values span too large a range for the 3D surface. Inspect the values and conversion in the table.");
    }
    return {};
}

void Map3DSimWidget::updateAvailability()
{
    m_sliderX->setEnabled(m_hasData);
    m_sliderY->setEnabled(m_hasData);
    m_controlBar->setVisible(m_hasData);
    m_unavailablePanel->setVisible(!m_hasData);
    if (!m_hasData) {
        m_unavailableTitle->setText(tr("3D simulation unavailable"));
        m_unavailableDetail->setText(unavailableReason());
        const auto margins = m_unavailablePanel->layout()->contentsMargins();
        const int detailWidth = m_unavailablePanel->minimumWidth() - margins.left() - margins.right();
        m_unavailableDetail->setMinimumHeight(qMax(0, m_unavailableDetail->heightForWidth(detailWidth)));
        m_returnToTable->setText(tr("Back to table"));
    }
}

void Map3DSimWidget::updateValueLabel(bool notify)
{
    if (!m_hasData || m_cols < 1 || m_rows < 1) return;
    int col = cursorCol();
    int row = cursorRow();
    double val = m_grid[row][col];
    const QString &xL = m_xAxis.at(col);
    const QString &yL = m_yAxis.at(row);

    // Shared status line: (row, col) · address · raw · scaled · unit (#22)
    const auto off = MapValueCodec::cellOffset(m_map, row, col);
    QString addr = QStringLiteral("$%1").arg(
        QString::number(off, 16).toUpper());
    const auto value = MapValueCodec::decode(m_data, uint32_t(off), m_map, m_byteOrder);

    const QString rowText = QString::number(row);
    const QString colText = QString::number(col);
    const QString rawText = QString::number(value.rawBits);
    const QString zText = formatZ(row, col);
    const QString unit = m_map.scaling.unit.isEmpty() ? QString() : QStringLiteral(" ") + m_map.scaling.unit;
    const QString format = tr("Row %1, col %2 · ROM offset %3 · Raw %4  |  Converted Z %5%6 · X %7 / Y %8");
    m_labelValue->setAccessibleName(format.arg(rowText, colText, addr, rawText, zText, unit, xL, yL));

    const auto axis = simulationColors();
    const auto &colors = AppConfig::instance().colors;
    const auto number = [](const QString &text, const QColor &ink, int size = 9) {
        return QStringLiteral("<span style=\"font-family:monospace;font-weight:600;color:%1;font-size:%2pt\">%3</span>")
            .arg(ink.name(), QString::number(size), text.toHtmlEscaped());
    };
    QString displayFormat = format.toHtmlEscaped();
    displayFormat.replace(QStringLiteral(" %7"), QStringLiteral("&nbsp;%7"));
    displayFormat.replace(QStringLiteral(" %8"), QStringLiteral("&nbsp;%8"));
    m_labelValue->setText(displayFormat.arg(
        number(rowText, colors.uiText), number(colText, colors.uiText), number(addr, colors.uiText),
        number(rawText, colors.uiText), number(zText, axis.cursor, 10), unit.toHtmlEscaped(),
        number(xL, axis.x), number(yL, axis.y)));
    if (notify)
        emit cellHovered(row, col, val);
}

QString Map3DSimWidget::formatZ(int row, int column) const
{
    CodecResult value;
    value.physicalValue = m_grid.at(row).at(column);
    return MapValueCodec::formatPhysical(value, m_map);
}

int Map3DSimWidget::cursorCol() const
{
    return qBound(0, (int)(m_crossX * (m_cols - 1) + 0.5), m_cols - 1);
}

int Map3DSimWidget::cursorRow() const
{
    return qBound(0, (int)(m_crossY * (m_rows - 1) + 0.5), m_rows - 1);
}

void Map3DSimWidget::setCursorNorm(double normX, double normY)
{
    if (!m_hasData || m_cols < 1 || m_rows < 1) return;
    m_crossX = qBound(0.0, normX, 1.0);
    m_crossY = qBound(0.0, normY, 1.0);
    if (m_sliderX) {
        QSignalBlocker bx(m_sliderX);
        m_sliderX->setValue((int)(m_crossX * 1000 + 0.5));
    }
    if (m_sliderY) {
        QSignalBlocker by(m_sliderY);
        m_sliderY->setValue((int)(m_crossY * 1000 + 0.5));
    }
    update();
    updateValueLabel();
}

void Map3DSimWidget::setCursorCell(int row, int col)
{
    if (!m_hasData || m_cols < 1 || m_rows < 1) return;
    row = qBound(0, row, m_rows - 1);
    col = qBound(0, col, m_cols - 1);
    setCursorNorm((m_cols > 1) ? (double)col / (m_cols - 1) : 0.5,
                  (m_rows > 1) ? (double)row / (m_rows - 1) : 0.5);
}

QPointF Map3DSimWidget::crosshairScreenPos() const
{
    double cx = -1.0 + 2.0 * m_crossX;
    double cy = -1.0 + 2.0 * m_crossY;
    Pt2 top = project(cx, cy, interpZ(m_crossX, m_crossY));
    return QPointF(top.x, top.y);
}

// Invert the bilinear patch P(u,v) = mix of the quad corners for screen
// point p — a few Newton steps converge for the near-parallelogram faces
// the projection produces.
static void invBilinear(const QPointF &p, const QPointF &a, const QPointF &b,
                        const QPointF &c, const QPointF &d, double *u, double *v)
{
    double uu = 0.5, vv = 0.5;
    for (int i = 0; i < 8; i++) {
        QPointF P = (1-uu)*(1-vv)*a + uu*(1-vv)*b + uu*vv*c + (1-uu)*vv*d;
        QPointF r = P - p;
        QPointF Pu = (1-vv)*(b-a) + vv*(c-d);
        QPointF Pv = (1-uu)*(d-a) + uu*(c-b);
        const double det = Pu.x()*Pv.y() - Pu.y()*Pv.x();
        if (qAbs(det) < 1e-9) break;
        uu -= ( r.x()*Pv.y() - r.y()*Pv.x()) / det;
        vv -= (-r.x()*Pu.y() + r.y()*Pu.x()) / det;
    }
    *u = qBound(0.0, uu, 1.0);
    *v = qBound(0.0, vv, 1.0);
}

const QVector<QPointF> &Map3DSimWidget::projectedVertices() const
{
    if (m_projDirty) {
        const double range = m_maxVal - m_minVal;
        m_projCache.resize(m_rows * m_cols);
        for (int r = 0; r < m_rows; r++) {
            for (int c = 0; c < m_cols; c++) {
                double x = -1.0 + 2.0 * c / (m_cols - 1);
                double y = -1.0 + 2.0 * r / (m_rows - 1);
                double z = (m_grid[r][c] - m_minVal) / range * kZScale;
                Pt2 pt = project(x, y, z);
                m_projCache[r * m_cols + c] = QPointF(pt.x, pt.y);
            }
        }
        m_projDirty = false;
    }
    return m_projCache;
}

// Map a screen position to a continuous (normX, normY) on the surface.
// Hit-tests the projected faces (front-most wins, same depth rule as the
// painter's back-to-front sort), then inverts the face's bilinear patch so
// the result tracks the mouse exactly — this is what makes dragging the
// crosshair dot feel glued to the pointer.
bool Map3DSimWidget::pickSurfacePos(const QPoint &pos, double *normX, double *normY) const
{
    if (!m_hasData || m_cols < 2 || m_rows < 2 || !surfaceRect().contains(pos)) return false;
    const QPointF fp(pos);
    const QVector<QPointF> &proj = projectedVertices();
    if (proj.size() != m_rows * m_cols) return false;

    double bestDepth = -1e18;
    bool foundFace = false;
    int fr = 0, fc = 0;
    for (int r = 0; r < m_rows - 1; r++) {
        for (int c = 0; c < m_cols - 1; c++) {
            const QPointF &p00 = proj[r * m_cols + c];
            const QPointF &p10 = proj[r * m_cols + c + 1];
            const QPointF &p11 = proj[(r+1) * m_cols + c + 1];
            const QPointF &p01 = proj[(r+1) * m_cols + c];
            // Cheap bbox reject before any allocation — this runs per mouse-move.
            if (fp.x() < qMin(qMin(p00.x(), p10.x()), qMin(p11.x(), p01.x()))
                || fp.x() > qMax(qMax(p00.x(), p10.x()), qMax(p11.x(), p01.x()))
                || fp.y() < qMin(qMin(p00.y(), p10.y()), qMin(p11.y(), p01.y()))
                || fp.y() > qMax(qMax(p00.y(), p10.y()), qMax(p11.y(), p01.y())))
                continue;
            QPolygonF quad;
            quad << p00 << p10 << p11 << p01;
            if (!quad.containsPoint(fp, Qt::OddEvenFill)) continue;
            const double depth = (p00.y() + p10.y() + p11.y() + p01.y()) / 4.0;
            if (depth > bestDepth) { bestDepth = depth; fr = r; fc = c; foundFace = true; }
        }
    }
    if (!foundFace) return false;

    double u = 0.5, v = 0.5;
    invBilinear(fp,
                proj[fr * m_cols + fc],       proj[fr * m_cols + fc + 1],
                proj[(fr+1) * m_cols + fc+1], proj[(fr+1) * m_cols + fc],
                &u, &v);
    *normX = (fc + u) / (m_cols - 1);
    *normY = (fr + v) / (m_rows - 1);
    return true;
}

// Cell-snapped variant of pickSurfacePos, with a vertex-radius fallback for
// clicks just off the surface edge.
bool Map3DSimWidget::pickSurfaceCell(const QPoint &pos, int &row, int &col) const
{
    if (!m_hasData || m_cols < 2 || m_rows < 2 || !surfaceRect().contains(pos)) return false;
    double nx = 0, ny = 0;
    if (pickSurfacePos(pos, &nx, &ny)) {
        col = qBound(0, (int)(nx * (m_cols - 1) + 0.5), m_cols - 1);
        row = qBound(0, (int)(ny * (m_rows - 1) + 0.5), m_rows - 1);
        return true;
    }

    const QPointF fp(pos);
    const QVector<QPointF> &proj = projectedVertices();
    constexpr double kPickRadius = 18.0;
    double best = kPickRadius * kPickRadius;
    bool found = false;
    for (int r = 0; r < m_rows; r++) {
        for (int c = 0; c < m_cols; c++) {
            const QPointF d = proj[r * m_cols + c] - fp;
            const double d2 = d.x() * d.x() + d.y() * d.y();
            if (d2 < best) { best = d2; row = r; col = c; found = true; }
        }
    }
    return found;
}

void Map3DSimWidget::selectFromMini(const QPoint &pos)
{
    if (m_miniRect.width() < 1 || m_miniRect.height() < 1) return;
    double tx = (pos.x() - m_miniRect.x()) / (double)m_miniRect.width();
    double ty = (pos.y() - m_miniRect.y()) / (double)m_miniRect.height();
    int col = qBound(0, (int)(tx * m_cols), m_cols - 1);
    int row = qBound(0, (int)(ty * m_rows), m_rows - 1);
    setCursorCell(row, col);
}

void Map3DSimWidget::showMap(const QByteArray &romData, const MapInfo &map, ByteOrder byteOrder)
{
    clear();
    m_data = romData;
    m_map = map;
    m_byteOrder = byteOrder;
    rebuildGrid();
    retranslateReadout();
}

void Map3DSimWidget::clear()
{
    m_hasData = false;
    m_unavailable = Unavailable::NoMap;
    m_grid.clear();
    m_xAxis.clear();
    m_yAxis.clear();
    m_cols = m_rows = 0;
    m_hoverRow = m_hoverCol = -1;
    m_miniRect = {};
    m_miniDragging = m_crossDragging = m_rotating = m_maybeClick = false;
    unsetCursor();
    m_projDirty = true;
    m_labelValue->setText(QStringLiteral("—"));
    m_labelValue->setAccessibleName({});
    updateAvailability();
    update();
}

void Map3DSimWidget::rebuildGrid()
{
    const int cols = m_map.dimensions.x;
    const int rows = m_map.dimensions.y;
    if (cols < 2 || rows < 2) {
        m_unavailable = Unavailable::TooFewCells;
        return;
    }
    if (cols > kMaxSimulationSide || rows > kMaxSimulationSide) {
        m_unavailable = Unavailable::TooLarge;
        return;
    }

    QVector<QVector<double>> grid(rows, QVector<double>(cols));
    const int cellWidth = MapValueCodec::cellWidth(m_map);
    m_minVal = std::numeric_limits<double>::infinity();
    m_maxVal = -m_minVal;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const quint64 offset = MapValueCodec::cellOffset(m_map, r, c);
            if (offset > std::numeric_limits<uint32_t>::max()
                || offset + quint64(cellWidth) > quint64(m_data.size())) {
                m_failedRow = r;
                m_failedColumn = c;
                m_unavailable = Unavailable::CellOutsideFile;
                return;
            }
            const auto value = MapValueCodec::decode(m_data, uint32_t(offset), m_map, m_byteOrder);
            if (!value.isUsable()) {
                m_failedRow = r;
                m_failedColumn = c;
                m_unavailable = Unavailable::InvalidCell;
                return;
            }
            grid[r][c] = value.physicalValue;
            m_minVal = qMin(m_minVal, value.physicalValue);
            m_maxVal = qMax(m_maxVal, value.physicalValue);
        }
    }
    if (m_maxVal == m_minVal)
        m_maxVal += qMax(1.0, std::abs(m_minVal) * 1e-12);
    if (!std::isfinite(m_maxVal - m_minVal)) {
        m_unavailable = Unavailable::ValueRange;
        return;
    }

    m_grid = std::move(grid);
    m_cols = cols;
    m_rows = rows;
    m_hasData = true;

    // Read axes
    m_xAxis.resize(m_cols); m_yAxis.resize(m_rows);
    auto readAxis = [&](int count, const AxisInfo &axis, QVector<QString> &out) {
        for (int i = 0; i < count; ++i) {
            const auto value = MapValueCodec::axisValue(m_data, axis, i, m_byteOrder);
            out[i] = value ? MapValueCodec::formatAxisValue(axis, *value) : QString::number(i);
        }
    };
    readAxis(m_cols, m_map.xAxis, m_xAxis);
    readAxis(m_rows, m_map.yAxis, m_yAxis);
}

// ── Helpers ────────────────────────────────────────────────────────────────

double Map3DSimWidget::interpZ(double normX, double normY) const
{
    // normX, normY in [0..1] → bilinear interpolated grid value → normalized Z
    if (m_cols < 2 || m_rows < 2) return 0;
    double range = m_maxVal - m_minVal;
    double gx = normX * (m_cols - 1);
    double gy = normY * (m_rows - 1);
    int c0 = qBound(0, (int)gx, m_cols - 2);
    int r0 = qBound(0, (int)gy, m_rows - 2);
    double fx = gx - c0, fy = gy - r0;
    double v = m_grid[r0][c0] * (1-fx)*(1-fy) + m_grid[r0][c0+1] * fx*(1-fy)
             + m_grid[r0+1][c0] * (1-fx)*fy + m_grid[r0+1][c0+1] * fx*fy;
    return (v - m_minVal) / range * kZScale;
}

// ── Projection ─────────────────────────────────────────────────────────────

int Map3DSimWidget::plotHeight() const
{
    return qMax(1, height() - m_controlBar->height());
}

QRect Map3DSimWidget::surfaceRect() const
{
    // Keep the heatmap beside the scene where it would compete with the axis labels.
    const int height = plotHeight();
    const int miniContentWidth = height < kShortPlotHeight
        ? kShortMiniSide + kMiniValueGap + kMiniMinValueWidth
        : qMax(kMiniMinValueWidth, miniSideLimit(width()));
    const int left = width() < kCompactCanvasWidth || height < kShortPlotHeight
        ? 3 * kMiniMargin + kMiniYLabelWidth + miniContentWidth
        : 0;
    return QRect(left, 0, width() - left, height);
}

Map3DSimWidget::Pt2 Map3DSimWidget::project(double x, double y, double z) const
{
    double radZ = m_rotZ * PI / 180.0;
    double rx = x * cos(radZ) - y * sin(radZ);
    double ry = x * sin(radZ) + y * cos(radZ);
    double radX = m_rotX * PI / 180.0;
    double tz = ry * sin(radX) + z * cos(radX);
    const QRect viewport = surfaceRect();
    QRectF framing(viewport);
    if (viewport.left() > 0) {
        if (viewport.height() < kShortPlotHeight)
            framing.adjust(48, 22, -16, -14);
        else
            framing.adjust(48, 36, -16, 0); // room beside the mesh and above the highest tick
    }
    const double scale = qMin(framing.width() * 0.30, viewport.height() * 0.35) * m_zoom;
    const QPointF center = framing.center();
    return {center.x() + rx * scale + m_panX, center.y() - tz * scale + m_panY};
}

// ── Paint ──────────────────────────────────────────────────────────────────

void Map3DSimWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const auto &colors = AppConfig::instance().colors;
    p.fillRect(rect(), colors.uiBg);

    if (!m_hasData)
        return;

    p.save();
    p.setClipRect(surfaceRect());

    // ── 1. Base platform ────────────────────────────────────────────────
    {
        double baseH = -0.08;
        Pt2 corners[8];
        double ex = 1.05;
        corners[0] = project(-ex, -ex, 0);
        corners[1] = project( ex, -ex, 0);
        corners[2] = project( ex,  ex, 0);
        corners[3] = project(-ex,  ex, 0);
        corners[4] = project(-ex, -ex, baseH);
        corners[5] = project( ex, -ex, baseH);
        corners[6] = project( ex,  ex, baseH);
        corners[7] = project(-ex,  ex, baseH);

        QPolygonF top;
        top << QPointF(corners[0].x, corners[0].y) << QPointF(corners[1].x, corners[1].y)
            << QPointF(corners[2].x, corners[2].y) << QPointF(corners[3].x, corners[3].y);
        p.setPen(QPen(colors.uiBorder, 0.75));
        p.setBrush(colors.uiPanel);
        p.drawPolygon(top);

        QPolygonF front;
        front << QPointF(corners[0].x, corners[0].y) << QPointF(corners[1].x, corners[1].y)
              << QPointF(corners[5].x, corners[5].y) << QPointF(corners[4].x, corners[4].y);
        p.setBrush(colors.uiPanel.darker(114));
        p.drawPolygon(front);

        QPolygonF right;
        right << QPointF(corners[1].x, corners[1].y) << QPointF(corners[2].x, corners[2].y)
              << QPointF(corners[6].x, corners[6].y) << QPointF(corners[5].x, corners[5].y);
        p.setBrush(colors.uiPanel.darker(125));
        p.drawPolygon(right);
    }

    // ── 2. Glass walls (back + side) with grid ──────────────────────────
    drawGlassWalls(p);

    // ── 3. Surface mesh ─────────────────────────────────────────────────
    drawSurface(p);

    // ── 4. Slice planes (semi-transparent) ──────────────────────────────
    drawSlicePlanes(p);

    // ── 5. Surface intersection lines (glowing) ─────────────────────────
    drawSurfaceIntersections(p);

    // ── 6. Slice curves ON the planes ───────────────────────────────────
    drawSliceCurves(p);

    // ── 7. Crosshair dot + vertical line ────────────────────────────────
    drawCrosshair(p);

    // ── 8. Axes labels ──────────────────────────────────────────────────
    drawAxes(p);

    // Keep the short plot free of the repeated value shown in the readout.
    if (plotHeight() >= kShortPlotHeight)
        drawValueLabel(p);

    // ── 10. Mini heatmap overview (top-left) ────────────────────────────
    p.restore();
    p.setClipRect(0, 0, width(), plotHeight());
    drawMiniHeatmap(p);
}

// ── Glass walls ────────────────────────────────────────────────────────────

void Map3DSimWidget::drawGlassWalls(QPainter &p)
{
    const auto &colors = AppConfig::instance().colors;
    double wallH = kZScale + 0.15;

    // Back wall (at y = 1.05)
    Pt2 bl = project(-1.05, 1.05, 0);
    Pt2 br = project( 1.05, 1.05, 0);
    Pt2 tl = project(-1.05, 1.05, wallH);
    Pt2 tr_ = project( 1.05, 1.05, wallH);
    QPolygonF backWall;
    backWall << QPointF(bl.x, bl.y) << QPointF(br.x, br.y)
             << QPointF(tr_.x, tr_.y) << QPointF(tl.x, tl.y);
    p.setPen(Qt::NoPen);
    p.setBrush(tinted(colors.uiPanel, 110));
    p.drawPolygon(backWall);

    // Grid on back wall
    p.setPen(QPen(tinted(colors.uiBorder, 145), 0.5));
    for (int i = 0; i <= 8; i++) {
        double x = -1.05 + 2.1 * i / 8.0;
        Pt2 a = project(x, 1.05, 0);
        Pt2 b = project(x, 1.05, wallH);
        p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
    }
    for (int i = 0; i <= 6; i++) {
        double z = wallH * i / 6.0;
        Pt2 a = project(-1.05, 1.05, z);
        Pt2 b = project( 1.05, 1.05, z);
        p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
    }

    // Side wall (at x = 1.05)
    Pt2 sl = project(1.05, -1.05, 0);
    Pt2 sr = project(1.05,  1.05, 0);
    Pt2 stl = project(1.05, -1.05, wallH);
    Pt2 str_ = project(1.05,  1.05, wallH);
    QPolygonF sideWall;
    sideWall << QPointF(sl.x, sl.y) << QPointF(sr.x, sr.y)
             << QPointF(str_.x, str_.y) << QPointF(stl.x, stl.y);
    p.setBrush(tinted(colors.uiPanel, 80));
    p.drawPolygon(sideWall);

    // Grid on side wall
    p.setPen(QPen(tinted(colors.uiBorder, 115), 0.5));
    for (int i = 0; i <= 8; i++) {
        double y = -1.05 + 2.1 * i / 8.0;
        Pt2 a = project(1.05, y, 0);
        Pt2 b = project(1.05, y, wallH);
        p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
    }
    for (int i = 0; i <= 6; i++) {
        double z = wallH * i / 6.0;
        Pt2 a = project(1.05, -1.05, z);
        Pt2 b = project(1.05,  1.05, z);
        p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
    }
}

// ── Surface ────────────────────────────────────────────────────────────────

void Map3DSimWidget::drawSurface(QPainter &p)
{
    double range = m_maxVal - m_minVal;

    struct Face { QPolygonF poly; QColor color; double depth = 0.0; };
    QVector<Face> faces;
    faces.reserve((m_rows - 1) * (m_cols - 1));

    for (int r = 0; r < m_rows - 1; r++) {
        for (int c = 0; c < m_cols - 1; c++) {
            double x0 = -1.0 + 2.0 * c / (m_cols - 1);
            double x1 = -1.0 + 2.0 * (c + 1) / (m_cols - 1);
            double y0 = -1.0 + 2.0 * r / (m_rows - 1);
            double y1 = -1.0 + 2.0 * (r + 1) / (m_rows - 1);
            double z00 = (m_grid[r][c] - m_minVal) / range * kZScale;
            double z10 = (m_grid[r][c+1] - m_minVal) / range * kZScale;
            double z01 = (m_grid[r+1][c] - m_minVal) / range * kZScale;
            double z11 = (m_grid[r+1][c+1] - m_minVal) / range * kZScale;

            Pt2 p00 = project(x0, y0, z00);
            Pt2 p10 = project(x1, y0, z10);
            Pt2 p01 = project(x0, y1, z01);
            Pt2 p11 = project(x1, y1, z11);

            QPolygonF poly;
            poly << QPointF(p00.x, p00.y) << QPointF(p10.x, p10.y)
                 << QPointF(p11.x, p11.y) << QPointF(p01.x, p01.y);

            double avgZ = (z00 + z10 + z01 + z11) / 4.0;
            double avgDepth = (p00.y + p10.y + p01.y + p11.y) / 4.0;

            QColor col = heatColor(avgZ / kZScale);
            // Strong depth shading — back faces darker, front brighter
            double depthT = avgDepth / plotHeight();
            double shade = 0.40 + 0.60 * (1.0 - depthT);
            // Also darken low-Z faces slightly for more height contrast
            double heightShade = 0.85 + 0.15 * (avgZ / kZScale);
            shade *= heightShade;
            col = QColor(qBound(0, (int)(col.red() * shade), 255),
                         qBound(0, (int)(col.green() * shade), 255),
                         qBound(0, (int)(col.blue() * shade), 255), 225);

            faces.append({poly, col, avgDepth});
        }
    }

    std::sort(faces.begin(), faces.end(), [](const Face &a, const Face &b) {
        return a.depth < b.depth;
    });

    for (const auto &f : faces) {
        p.setPen(QPen(QColor(255, 255, 255, 18), 0.5));
        p.setBrush(f.color);
        p.drawPolygon(f.poly);
    }
}

// ── Slice planes (semi-transparent cutting planes) ─────────────────────────

void Map3DSimWidget::drawSlicePlanes(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;
    const auto axis = simulationColors();

    double cx = -1.0 + 2.0 * m_crossX; // world X of crosshair
    double cy = -1.0 + 2.0 * m_crossY; // world Y of crosshair
    double planeH = kZScale + 0.08;     // slightly above max surface

    // ── X-slice plane (vertical plane at crosshair Y, spans full X range)
    //    This is the "RPM slice" — blue/cyan tint
    {
        Pt2 bl = project(-1.0, cy, 0);
        Pt2 br = project( 1.0, cy, 0);
        Pt2 tl = project(-1.0, cy, planeH);
        Pt2 tr = project( 1.0, cy, planeH);
        QPolygonF plane;
        plane << QPointF(bl.x, bl.y) << QPointF(br.x, br.y)
              << QPointF(tr.x, tr.y) << QPointF(tl.x, tl.y);
        p.setPen(QPen(tinted(axis.x, 100), 1.0));
        p.setBrush(tinted(axis.x, 28));
        p.drawPolygon(plane);

        // Subtle grid on X-slice plane
        p.setPen(QPen(tinted(axis.x, 38), 0.5));
        for (int i = 1; i < 8; i++) {
            double x = -1.0 + 2.0 * i / 8.0;
            Pt2 a = project(x, cy, 0);
            Pt2 b = project(x, cy, planeH);
            p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
        }
        for (int i = 1; i < 5; i++) {
            double z = planeH * i / 5.0;
            Pt2 a = project(-1.0, cy, z);
            Pt2 b = project( 1.0, cy, z);
            p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
        }
    }

    // ── Y-slice plane (vertical plane at crosshair X, spans full Y range)
    //    This is the "Load slice" — purple tint
    {
        Pt2 bl = project(cx, -1.0, 0);
        Pt2 br = project(cx,  1.0, 0);
        Pt2 tl = project(cx, -1.0, planeH);
        Pt2 tr = project(cx,  1.0, planeH);
        QPolygonF plane;
        plane << QPointF(bl.x, bl.y) << QPointF(br.x, br.y)
              << QPointF(tr.x, tr.y) << QPointF(tl.x, tl.y);
        p.setPen(QPen(tinted(axis.y, 100), 1.0));
        p.setBrush(tinted(axis.y, 28));
        p.drawPolygon(plane);

        // Subtle grid on Y-slice plane
        p.setPen(QPen(tinted(axis.y, 38), 0.5));
        for (int i = 1; i < 8; i++) {
            double y = -1.0 + 2.0 * i / 8.0;
            Pt2 a = project(cx, y, 0);
            Pt2 b = project(cx, y, planeH);
            p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
        }
        for (int i = 1; i < 5; i++) {
            double z = planeH * i / 5.0;
            Pt2 a = project(cx, -1.0, z);
            Pt2 b = project(cx,  1.0, z);
            p.drawLine(QPointF(a.x, a.y), QPointF(b.x, b.y));
        }
    }
}

// ── Surface intersection lines ─────────────────────────────────────────────

void Map3DSimWidget::drawSurfaceIntersections(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;
    const auto axis = simulationColors();
    int steps = qMax(m_cols, m_rows) * 3; // high resolution

    // ── X-intersection: slice at crosshair Y, trace across X ───────────
    {
        QPainterPath path;
        bool first = true;
        for (int i = 0; i <= steps; i++) {
            double t = (double)i / steps;
            double x = -1.0 + 2.0 * t;
            double cy = -1.0 + 2.0 * m_crossY;
            double z = interpZ(t, m_crossY);
            Pt2 pt = project(x, cy, z);
            if (first) { path.moveTo(pt.x, pt.y); first = false; }
            else path.lineTo(pt.x, pt.y);
        }
        p.setPen(QPen(tinted(axis.x, 85), 4.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(path);
    }

    // ── Y-intersection: slice at crosshair X, trace across Y ───────────
    {
        QPainterPath path;
        bool first = true;
        for (int i = 0; i <= steps; i++) {
            double t = (double)i / steps;
            double y = -1.0 + 2.0 * t;
            double cx = -1.0 + 2.0 * m_crossX;
            double z = interpZ(m_crossX, t);
            Pt2 pt = project(cx, y, z);
            if (first) { path.moveTo(pt.x, pt.y); first = false; }
            else path.lineTo(pt.x, pt.y);
        }
        p.setPen(QPen(tinted(axis.y, 85), 4.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(path);
    }
}

// ── Slice curves ON the planes ─────────────────────────────────────────────

void Map3DSimWidget::drawSliceCurves(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;
    const auto axis = simulationColors();
    int steps = 80;

    double cx = -1.0 + 2.0 * m_crossX;
    double cy = -1.0 + 2.0 * m_crossY;

    // ── X-slice curve: on the X-slice plane (at crosshair Y) ───────────
    //    Curve follows the terrain profile, drawn ON the plane, with fill
    //    down to base. This makes the curve feel "carved" from the plane.
    {
        QPainterPath curvePath;
        QPainterPath fillPath;
        bool first = true;
        for (int i = 0; i <= steps; i++) {
            double t = (double)i / steps;
            double x = -1.0 + 2.0 * t;
            double z = interpZ(t, m_crossY);
            Pt2 pt = project(x, cy, z);
            if (first) { curvePath.moveTo(pt.x, pt.y); fillPath.moveTo(pt.x, pt.y); first = false; }
            else { curvePath.lineTo(pt.x, pt.y); fillPath.lineTo(pt.x, pt.y); }
        }
        // Close fill down to base
        Pt2 endBase = project(1.0, cy, 0);
        Pt2 startBase = project(-1.0, cy, 0);
        fillPath.lineTo(endBase.x, endBase.y);
        fillPath.lineTo(startBase.x, startBase.y);
        fillPath.closeSubpath();

        // Filled area (connects curve to surface — no longer floating)
        p.setPen(Qt::NoPen);
        p.setBrush(tinted(axis.x, 27));
        p.drawPath(fillPath);

        // Curve line
        p.setPen(QPen(axis.x, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(curvePath);
    }

    // ── Y-slice curve: on the Y-slice plane (at crosshair X) ───────────
    {
        QPainterPath curvePath;
        QPainterPath fillPath;
        bool first = true;
        for (int i = 0; i <= steps; i++) {
            double t = (double)i / steps;
            double y = -1.0 + 2.0 * t;
            double z = interpZ(m_crossX, t);
            Pt2 pt = project(cx, y, z);
            if (first) { curvePath.moveTo(pt.x, pt.y); fillPath.moveTo(pt.x, pt.y); first = false; }
            else { curvePath.lineTo(pt.x, pt.y); fillPath.lineTo(pt.x, pt.y); }
        }
        Pt2 endBase = project(cx, 1.0, 0);
        Pt2 startBase = project(cx, -1.0, 0);
        fillPath.lineTo(endBase.x, endBase.y);
        fillPath.lineTo(startBase.x, startBase.y);
        fillPath.closeSubpath();

        p.setPen(Qt::NoPen);
        p.setBrush(tinted(axis.y, 27));
        p.drawPath(fillPath);

        p.setPen(QPen(axis.y, 2.0, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p.setBrush(Qt::NoBrush);
        p.drawPath(curvePath);
    }
}

// ── Crosshair ──────────────────────────────────────────────────────────────

void Map3DSimWidget::drawCrosshair(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;
    const QColor cursor = simulationColors().cursor;

    double cx = -1.0 + 2.0 * m_crossX;
    double cy = -1.0 + 2.0 * m_crossY;
    double zNorm = interpZ(m_crossX, m_crossY);

    // Vertical dashed line from base to surface
    Pt2 base = project(cx, cy, 0);
    Pt2 top = project(cx, cy, zNorm);
    p.setPen(QPen(tinted(cursor, 180), 1.5, Qt::DashLine));
    p.drawLine(QPointF(base.x, base.y), QPointF(top.x, top.y));

    // The outline separates the marker from light and dark parts of the mesh.
    p.setPen(QPen(AppConfig::instance().colors.uiBg, 1.5));
    p.setBrush(cursor);
    p.drawEllipse(QPointF(top.x, top.y), 6, 6);
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    p.drawEllipse(QPointF(top.x, top.y), 2, 2);

    // Shadow dot on base
    p.setBrush(tinted(cursor, 80));
    p.drawEllipse(QPointF(base.x, base.y), 5, 5);

    // Transient hover marker on the surface (white ring, no fill)
    if (m_hoverRow >= 0 && m_hoverCol >= 0) {
        double range = m_maxVal - m_minVal;
        double hx = -1.0 + 2.0 * m_hoverCol / (m_cols - 1);
        double hy = -1.0 + 2.0 * m_hoverRow / (m_rows - 1);
        double hz = (m_grid[m_hoverRow][m_hoverCol] - m_minVal) / range * kZScale;
        Pt2 pt = project(hx, hy, hz);
        p.setPen(QPen(QColor(255, 255, 255, 180), 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPointF(pt.x, pt.y), 6, 6);
    }
}

// ── Axes ───────────────────────────────────────────────────────────────────

void Map3DSimWidget::drawAxes(QPainter &p)
{
    const bool shortPlot = plotHeight() < kShortPlotHeight;
    const auto axis = simulationColors();
    const auto &colors = AppConfig::instance().colors;
    const QFont zTickFont = UI::fixedFont(8);
    const QFontMetrics zTickMetrics(zTickFont);
    const double zBaseY = project(-1.14, 1.08, 0).y;
    const double zTopY = project(-1.14, 1.08, kZScale).y;
    const int zIntervals = qBound(1,
        static_cast<int>(std::abs(zTopY - zBaseY) / (zTickMetrics.height() + 5)),
        shortPlot ? 2 : 4);
    QVector<QRectF> tickBounds;
    p.setFont(zTickFont);
    for (int i = 0; i <= zIntervals; i++) {
        double t = double(i) / zIntervals;
        double z = t * kZScale;
        double val = m_minVal + t * (m_maxVal - m_minVal);
        Pt2 pt = project(-1.14, 1.08, z);
        p.setPen(axis.z);
        QString label = QString::number(val, 'g', 5);
        if (shortPlot && i == zIntervals)
            label.prepend(QStringLiteral("Z "));
        const QPointF baseline(pt.x - zTickMetrics.horizontalAdvance(label) - 6, pt.y + 4);
        p.drawText(baseline, label);
        tickBounds.append(QRectF(zTickMetrics.boundingRect(label)).translated(baseline).adjusted(-3, -2, 3, 2));
        p.setPen(QPen(tinted(axis.z, 100), 0.75));
        Pt2 t1 = project(-1.08, 1.05, z);
        Pt2 t2 = project(-1.05, 1.05, z);
        p.drawLine(QPointF(t1.x, t1.y), QPointF(t2.x, t2.y));
    }

    if (shortPlot)
        return; // X/Y are identified next to the sliders and the Z axis is labelled at its highest tick.

    const QFont xyTickFont = UI::fixedFont(7);
    const QFontMetrics xyTickMetrics(xyTickFont);
    p.setFont(xyTickFont);
    auto drawTick = [&](const QPointF &baseline, const QString &label) {
        const QRectF bounds = QRectF(xyTickMetrics.boundingRect(label)).translated(baseline);
        if (std::any_of(tickBounds.cbegin(), tickBounds.cend(),
                        [&](const QRectF &occupied) { return occupied.intersects(bounds); }))
            return;
        p.drawText(baseline, label);
        tickBounds.append(bounds.adjusted(-2, -1, 2, 1));
    };

    p.setPen(axis.x);
    for (int c = 0; c < m_cols; c += qMax(1, m_cols / 8)) {
        const double x = -1.0 + 2.0 * c / (m_cols - 1);
        const Pt2 pt = project(x, -1.1, -0.08);
        const QString &label = m_xAxis.at(c);
        drawTick(QPointF(pt.x - 15, pt.y + 12), label);
    }

    p.setPen(axis.y);
    for (int r = 0; r < m_rows; r += qMax(1, m_rows / 8)) {
        const double y = -1.0 + 2.0 * r / (m_rows - 1);
        const Pt2 pt = project(-1.12, y, -0.08);
        const QString &label = m_yAxis.at(r);
        drawTick(QPointF(pt.x - 25, pt.y + 4), label);
    }

    const QFont badgeFont = UI::uiFont(9, QFont::Bold);
    const QFontMetrics badgeMetrics(badgeFont);
    const int badgeHeight = badgeMetrics.height() + 6;
    const QPointF cursor = crosshairScreenPos();
    const QRectF cursorBounds(cursor - QPointF(9, 9), QSizeF(18, 18));
    const QRectF plot = surfaceRect();
    auto drawAxisBadge = [&](Pt2 pos, UI::Glyph glyph, const QString &name,
                             const QString &unit, const QColor &textColor) {
        const QString label = unit.isEmpty() ? name : unit;
        p.setFont(badgeFont);
        constexpr int iconSize = 12;
        constexpr int sidePadding = 7;
        constexpr int gap = 4;
        const int width = badgeMetrics.horizontalAdvance(label) + 2 * sidePadding + iconSize + gap;
        QRectF bg(pos.x - width / 2.0, pos.y - badgeHeight / 2.0, width, badgeHeight);
        if (bg.intersects(cursorBounds)) {
            const qreal belowCursor = cursorBounds.bottom() + 4;
            if (belowCursor + badgeHeight <= plot.bottom())
                bg.moveTop(belowCursor);
            else
                bg.moveBottom(cursorBounds.top() - 4);
        }
        p.setPen(QPen(tinted(textColor, 120), 1.0));
        p.setBrush(tinted(colors.uiPanel, 240));
        p.drawRoundedRect(bg, 4, 4);
        const QRectF iconRect(bg.left() + sidePadding, bg.center().y() - iconSize / 2.0, iconSize, iconSize);
        UI::paintIcon(p, iconRect, glyph, textColor);
        p.setPen(textColor);
        p.drawText(bg.adjusted(sidePadding + iconSize + gap, 0, -sidePadding, 0),
                   Qt::AlignVCenter | Qt::AlignLeft, label);
    };

    // X-axis badge
    {
        Pt2 pos = project(0, -1.35, -0.12);
        drawAxisBadge(pos, UI::Glyph::Sync, QStringLiteral("X"), m_map.xAxis.scaling.unit, axis.x);
    }

    // Y-axis badge
    {
        Pt2 pos = project(-1.4, 0, -0.12);
        drawAxisBadge(pos, UI::Glyph::ArrowUpDown, QStringLiteral("Y"), m_map.yAxis.scaling.unit, axis.y);
    }

    // Z-axis badge
    {
        Pt2 pos = project(-1.3, 1.15, kZScale + 0.08);
        const Pt2 highestTick = project(-1.14, 1.08, kZScale);
        const double tickTop = highestTick.y + 4 - zTickMetrics.ascent();
        pos.y = qMin(pos.y, tickTop - badgeHeight / 2.0 - 5);
        drawAxisBadge(pos, UI::Glyph::ArrowUp, QStringLiteral("Z"), m_map.scaling.unit, axis.z);
    }
}

// ── Value label (small badge on crosshair dot only) ────────────────────────

void Map3DSimWidget::drawValueLabel(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;

    int col = qBound(0, (int)(m_crossX * (m_cols - 1) + 0.5), m_cols - 1);
    int row = qBound(0, (int)(m_crossY * (m_rows - 1) + 0.5), m_rows - 1);
    double cx = -1.0 + 2.0 * m_crossX;
    double cy = -1.0 + 2.0 * m_crossY;
    double zNorm = interpZ(m_crossX, m_crossY);
    Pt2 top = project(cx, cy, zNorm);

    // Small value badge above the crosshair dot
    QString zu = m_map.scaling.unit;
    QString text = formatZ(row, col);
    if (!zu.isEmpty()) text += " " + zu;
    QFont f = UI::fixedFont(9);
    f.setWeight(QFont::Bold);
    p.setFont(f);
    QFontMetrics fm(f);
    int tw = fm.horizontalAdvance(text) + 12;
    int th = fm.height() + 6;
    QRectF bg(top.x - tw / 2, top.y - th - 14, tw, th);
    if (top.y >= 0 && top.y < plotHeight())
        bg.moveTop(qBound(2.0, bg.top(), qMax(2.0, plotHeight() - bg.height() - 2.0)));
    const QColor cursor = simulationColors().cursor;
    p.setPen(QPen(cursor, 1));
    p.setBrush(AppConfig::instance().colors.uiPanel);
    p.drawRoundedRect(bg, 4, 4);
    p.drawText(bg, Qt::AlignCenter, text);
}

// ── Mini heatmap with values and units ─────────────────────────────────────

void Map3DSimWidget::drawMiniHeatmap(QPainter &p)
{
    if (m_cols < 2 || m_rows < 2) return;
    const auto axis = simulationColors();
    const auto &colors = AppConfig::instance().colors;

    double range = m_maxVal - m_minVal;
    const int labelH = 16;  // X unit label below the heatmap
    const int valueH = 48;
    const bool shortPlot = plotHeight() < kShortPlotHeight;
    const bool valuesBesideMap = shortPlot || (width() >= kCompactCanvasWidth
        && plotHeight() < kMiniMargin + 120 + labelH + valueH + 10);
    const int sideLimit = shortPlot ? kShortMiniSide : miniSideLimit(width());
    const int maxSide = qBound(24, plotHeight() - kMiniMargin - labelH - 10
                               - (valuesBesideMap ? 0 : valueH), sideLimit);

    // Scale to fit while preserving aspect ratio
    double aspect = (double)m_cols / m_rows;
    int mapW, mapH;
    if (aspect >= 1.0) {
        mapW = maxSide;
        mapH = qMax(24, (int)(maxSide / aspect));
    } else {
        mapH = maxSide;
        mapW = qMax(24, (int)(maxSide * aspect));
    }

    const int valueW = valuesBesideMap ? kMiniMinValueWidth : qMax(kMiniMinValueWidth, mapW);
    const int panelW = kMiniYLabelWidth + kMiniMargin
        + (valuesBesideMap ? mapW + valueW + kMiniValueGap : valueW);
    const int panelH = (valuesBesideMap ? qMax(mapH + labelH, valueH)
                                        : mapH + labelH + valueH) + 10;

    int px = kMiniMargin;             // panel x
    int py = kMiniMargin;             // panel y
    int hx = px + kMiniYLabelWidth + 2; // heatmap x
    int hy = py + 4;           // heatmap y

    // Panel background
    p.setPen(QPen(colors.uiBorder, 1));
    p.setBrush(colors.uiPanel);
    p.drawRoundedRect(px - 2, py - 2, panelW + 4, panelH + 4, 6, 6);

    // Draw heatmap cells
    double cellW = (double)mapW / m_cols;
    double cellH = (double)mapH / m_rows;

    for (int r = 0; r < m_rows; r++) {
        for (int c = 0; c < m_cols; c++) {
            double t = (m_grid[r][c] - m_minVal) / range;
            QColor col = heatColor(t);
            int cx = hx + (int)(c * cellW);
            int cy = hy + (int)(r * cellH);
            int cw = (int)((c + 1) * cellW) - (int)(c * cellW);
            int ch = (int)((r + 1) * cellH) - (int)(r * cellH);
            p.fillRect(cx, cy, qMax(cw, 1), qMax(ch, 1), col);
        }
    }

    // Thin border around heatmap
    p.setPen(QPen(colors.uiBorder, 0.5));
    p.setBrush(Qt::NoBrush);
    p.drawRect(hx, hy, mapW, mapH);

    // Remember the heatmap area for mouse hit-testing (cursor sync, #22)
    m_miniRect = QRect(hx, hy, mapW, mapH);

    // Selected-cell outline
    {
        int col = qBound(0, (int)(m_crossX * (m_cols - 1) + 0.5), m_cols - 1);
        int row = qBound(0, (int)(m_crossY * (m_rows - 1) + 0.5), m_rows - 1);
        QRectF cell(hx + col * cellW, hy + row * cellH,
                    qMax(cellW, 2.0), qMax(cellH, 2.0));
        p.setPen(QPen(axis.cursor, 1.5));
        p.setBrush(Qt::NoBrush);
        p.drawRect(cell);
    }

    // Hover-cell outline (transient)
    if (m_hoverRow >= 0 && m_hoverCol >= 0
        && (m_hoverRow != qBound(0, (int)(m_crossY * (m_rows - 1) + 0.5), m_rows - 1)
            || m_hoverCol != qBound(0, (int)(m_crossX * (m_cols - 1) + 0.5), m_cols - 1))) {
        QRectF cell(hx + m_hoverCol * cellW, hy + m_hoverRow * cellH,
                    qMax(cellW, 2.0), qMax(cellH, 2.0));
        p.setPen(QPen(QColor(255, 255, 255, 150), 1.0));
        p.setBrush(Qt::NoBrush);
        p.drawRect(cell);
    }

    // Crosshair lines on minimap
    double dotX = hx + m_crossX * mapW;
    double dotY = hy + m_crossY * mapH;

    p.setPen(QPen(QColor(255, 255, 255, 100), 0.5));
    p.drawLine(QPointF(dotX, hy), QPointF(dotX, hy + mapH));
    p.drawLine(QPointF(hx, dotY), QPointF(hx + mapW, dotY));

    // Position dot
    p.setPen(QPen(colors.uiBg, 1.0));
    p.setBrush(axis.cursor);
    p.drawEllipse(QPointF(dotX, dotY), 4, 4);
    p.setPen(Qt::NoPen);
    p.setBrush(Qt::white);
    p.drawEllipse(QPointF(dotX, dotY), 2, 2);

    // ── X unit label (bottom of heatmap, centered) ─────────────────────
    {
        QString xu = m_map.xAxis.scaling.unit;
        if (xu.isEmpty()) xu = "X";
        QFont f = UI::uiFont(7);
        p.setFont(f);
        p.setPen(axis.x);
        // Arrow hints at ends
        int textY = hy + mapH + 2;
        p.drawText(QRect(hx, textY, mapW, labelH), Qt::AlignCenter, xu);
        // Small arrows
        const qreal arrowY = textY + (labelH - 10) / 2.0;
        UI::paintIcon(p, QRectF(hx - 1, arrowY, 10, 10), UI::Glyph::ArrowLeft, axis.x);
        UI::paintIcon(p, QRectF(hx + mapW - 9, arrowY, 10, 10), UI::Glyph::ArrowRight, axis.x);
    }

    // ── Y unit label (left of heatmap, vertical text) ──────────────────
    {
        QString yu = m_map.yAxis.scaling.unit;
        if (yu.isEmpty()) yu = "Y";
        QFont f = UI::uiFont(7);
        p.setFont(f);
        p.setPen(axis.y);
        p.save();
        p.translate(px + 6, hy + mapH / 2);
        p.rotate(-90);
        QFontMetrics fm(f);
        int tw = fm.horizontalAdvance(yu);
        p.drawText(-tw / 2, 4, yu);
        p.restore();
    }

    // ── Value readout (below heatmap + unit labels) ────────────────────
    {
        int col = qBound(0, (int)(m_crossX * (m_cols - 1) + 0.5), m_cols - 1);
        int row = qBound(0, (int)(m_crossY * (m_rows - 1) + 0.5), m_rows - 1);

        QString xu = m_map.xAxis.scaling.unit;
        QString yu = m_map.yAxis.scaling.unit;
        QString zu = m_map.scaling.unit;

        const QString &xVal = m_xAxis.at(col);
        const QString &yVal = m_yAxis.at(row);
        const QString zVal = formatZ(row, col);

        const int rx = valuesBesideMap ? hx + mapW + kMiniValueGap : hx;
        const int ry = valuesBesideMap ? hy + 4 : hy + mapH + labelH + 4;
        QFont fLabel = UI::uiFont(7);
        QFont fValue = UI::fixedFont(8);
        fValue.setWeight(QFont::Bold);

        // Three rows: X, Y, Z — each with colored label and value
        auto drawRow = [&](int y, const QString &label, const QString &value,
                           const QString &unit, QColor labelCol) {
            p.setFont(fLabel);
            p.setPen(labelCol);
            p.drawText(rx, y, 20, 13, Qt::AlignLeft | Qt::AlignVCenter, label);
            p.setFont(fValue);
            p.setPen(colors.uiText);
            QString txt = value;
            if (!unit.isEmpty()) txt += " " + unit;
            p.drawText(rx + 18, y, valueW - 18, 13, Qt::AlignLeft | Qt::AlignVCenter, txt);
        };

        drawRow(ry,      "X:", xVal, xu, axis.x);
        drawRow(ry + 13, "Y:", yVal, yu, axis.y);
        drawRow(ry + 26, "Z:", zVal, zu, axis.z);
    }
}

// ── Mouse ──────────────────────────────────────────────────────────────────

void Map3DSimWidget::mousePressEvent(QMouseEvent *e)
{
    if (!m_hasData) {
        QWidget::mousePressEvent(e);
        return;
    }
    m_lastMouse = e->pos();
    m_pressPos  = e->pos();
    if (e->button() == Qt::LeftButton) {
        // Click/drag on the mini heatmap selects cells, never rotates.
        if (m_hasData && m_miniRect.contains(e->pos())) {
            m_miniDragging = true;
            selectFromMini(e->pos());
            return;
        }
        // Grab the yellow crosshair dot: dragging it slides the selection
        // along the surface instead of rotating the view.
        if (m_hasData && m_cols >= 2 && m_rows >= 2) {
            const QPointF d = QPointF(e->pos()) - crosshairScreenPos();
            if (d.x() * d.x() + d.y() * d.y() <= 14.0 * 14.0) {
                m_crossDragging = true;
                setCursor(Qt::ClosedHandCursor);
                return;
            }
        }
        m_rotating   = true;
        m_maybeClick = true;   // becomes a cell-pick if released without dragging
        setCursor(Qt::ClosedHandCursor);
    }
}

void Map3DSimWidget::mouseMoveEvent(QMouseEvent *e)
{
    if (m_miniDragging) {
        selectFromMini(e->pos());
        return;
    }
    if (m_crossDragging) {
        double nx = 0, ny = 0;
        if (pickSurfacePos(e->pos(), &nx, &ny))
            setCursorNorm(nx, ny);   // off-surface moves keep the last position
        return;
    }
    if (m_rotating) {
        if ((e->pos() - m_pressPos).manhattanLength() > 4)
            m_maybeClick = false;
        QPoint delta = e->pos() - m_lastMouse;
        m_rotZ += delta.x() * 0.4;
        m_rotX += delta.y() * 0.3;
        m_rotX = qBound(-85.0, m_rotX, -5.0);
        m_lastMouse = e->pos();
        m_projDirty = true;
        update();
        return;
    }

    // Hover (no buttons). Only minimap hover shows the transient highlight —
    // it implies a repaint of the whole scene, which is fine for a deliberate
    // visit to the minimap but would cause a repaint storm (and janky drags)
    // if it fired while sweeping across the 3D surface. Surface hover just
    // updates the cursor, using the cached projection.
    if (m_hasData && m_cols >= 2 && m_rows >= 2) {
        if (m_miniRect.contains(e->pos())) {
            double tx = (e->pos().x() - m_miniRect.x()) / (double)m_miniRect.width();
            double ty = (e->pos().y() - m_miniRect.y()) / (double)m_miniRect.height();
            int hc = qBound(0, (int)(tx * m_cols), m_cols - 1);
            int hr = qBound(0, (int)(ty * m_rows), m_rows - 1);
            setCursor(Qt::PointingHandCursor);
            if (hr != m_hoverRow || hc != m_hoverCol) {
                m_hoverRow = hr;
                m_hoverCol = hc;
                update();
            }
        } else {
            const QPointF d = QPointF(e->pos()) - crosshairScreenPos();
            if (d.x() * d.x() + d.y() * d.y() <= 14.0 * 14.0) {
                setCursor(Qt::OpenHandCursor);   // the dot is grabbable
            } else {
                int hr = -1, hc = -1;
                pickSurfaceCell(e->pos(), hr, hc);
                setCursor(hr >= 0 ? Qt::PointingHandCursor : Qt::ArrowCursor);
            }
            if (m_hoverRow != -1 || m_hoverCol != -1) {
                m_hoverRow = m_hoverCol = -1;   // leaving the minimap clears its highlight
                update();
            }
        }
    }
}

void Map3DSimWidget::mouseReleaseEvent(QMouseEvent *e)
{
    if (m_miniDragging) {
        m_miniDragging = false;
        return;
    }
    if (m_crossDragging) {
        m_crossDragging = false;
        setCursor(Qt::OpenHandCursor);
        return;
    }
    if (m_rotating) {
        m_rotating = false;
        setCursor(Qt::ArrowCursor);
        // A press that never moved: pick the cell under the click on the
        // 3D surface and sync both panes to it (#22).
        if (m_maybeClick
            && (e->pos() - m_pressPos).manhattanLength() <= 4) {
            int row = 0, col = 0;
            if (pickSurfaceCell(e->pos(), row, col))
                setCursorCell(row, col);
        }
        m_maybeClick = false;
    }
}

void Map3DSimWidget::keyPressEvent(QKeyEvent *e)
{
    if (!m_hasData || m_cols < 1 || m_rows < 1) {
        QWidget::keyPressEvent(e);
        return;
    }
    int row = cursorRow(), col = cursorCol();
    switch (e->key()) {
    case Qt::Key_Left:  setCursorCell(row, col - 1); break;
    case Qt::Key_Right: setCursorCell(row, col + 1); break;
    case Qt::Key_Up:    setCursorCell(row - 1, col); break;
    case Qt::Key_Down:  setCursorCell(row + 1, col); break;
    default:
        QWidget::keyPressEvent(e);
        return;
    }
    e->accept();
}

void Map3DSimWidget::wheelEvent(QWheelEvent *e)
{
    if (!m_hasData) {
        QWidget::wheelEvent(e);
        return;
    }
    double delta = e->angleDelta().y() / 120.0;
    m_zoom *= (1.0 + delta * 0.1);
    m_zoom = qBound(0.3, m_zoom, 5.0);
    m_projDirty = true;
    update();
}

void Map3DSimWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    m_projDirty = true;
}

void Map3DSimWidget::changeEvent(QEvent *event)
{
    QWidget::changeEvent(event);
    if (event->type() == QEvent::LanguageChange)
        retranslateReadout();
}

bool Map3DSimWidget::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_controlBar && event->type() == QEvent::Resize) {
        m_projDirty = true;
        update();
    }
    return QWidget::eventFilter(watched, event);
}

void Map3DSimWidget::leaveEvent(QEvent *)
{
    if (m_hoverRow >= 0 || m_hoverCol >= 0) {
        m_hoverRow = m_hoverCol = -1;
        update();
    }
}
