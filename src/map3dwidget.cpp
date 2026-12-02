/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "map3dwidget.h"
#include "mapvaluecodec.h"
#include <QPainter>
#include <QMouseEvent>
#include <QWheelEvent>
#include <QContextMenuEvent>
#include <QMenu>
#include <cmath>
#include <algorithm>
#include <cstring>
#include <limits>

Map3DWidget::Map3DWidget(QWidget *parent)
    : QWidget(parent)
{
    setMouseTracking(true);
    UI::setFieldHelp(this, tr("Drag to rotate the surface. Scroll to zoom."));
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, [this] { update(); });
}

void Map3DWidget::showMap(const QByteArray &romData, const MapInfo &map, ByteOrder byteOrder)
{
    m_data = romData;
    m_map = map;
    m_cellSize = MapValueCodec::cellWidth(map);
    m_byteOrder = byteOrder;
    m_hasMap = true;
    update();
}

void Map3DWidget::clear()
{
    m_hasMap = false;
    update();
}

void Map3DWidget::resetView()
{
    m_rotationX = -35;
    m_rotationZ = 45;
    m_zoom = 1.0;
    update();
}

QVector<QVector<double>> Map3DWidget::extractGrid() const
{
    const int cols = m_map.dimensions.x;
    const int rows = m_map.dimensions.y;
    if (cols < 2 || rows < 2 || cols > 256 || rows > 256) return {};
    QVector<QVector<double>> grid(rows);

    for (int r = 0; r < rows; r++) {
        grid[r].resize(cols);
        for (int c = 0; c < cols; c++) {
            const quint64 offset = MapValueCodec::cellOffset(m_map, r, c);
            if (offset > std::numeric_limits<uint32_t>::max()) return {};
            const auto value = MapValueCodec::decode(m_data, uint32_t(offset), m_map, m_byteOrder);
            if (!value.isUsable()) return {};
            grid[r][c] = value.physicalValue;
        }
    }
    return grid;
}

Map3DWidget::Point3D Map3DWidget::project(double x, double y, double z,
                                           int cols, int rows,
                                           double minZ, double rangeZ) const
{
    double nx = (x / (cols - 1)) * 2.0 - 1.0;
    double ny = (y / (rows - 1)) * 2.0 - 1.0;
    double nz = ((z - minZ) / rangeZ) * 1.2;

    double radX = m_rotationX * M_PI / 180.0;
    double radZ = m_rotationZ * M_PI / 180.0;
    double cosX = std::cos(radX), sinX = std::sin(radX);
    double cosZ = std::cos(radZ), sinZ = std::sin(radZ);

    double rx = nx * cosZ - ny * sinZ;
    double ry = nx * sinZ + ny * cosZ;

    double fy = ry * cosX - nz * sinX;
    double fz = ry * sinX + nz * cosX;

    double scale = qMin(width(), height()) * 0.35 * m_zoom;
    double cx = width() / 2.0;
    double cy = height() / 2.0;

    return { cx + rx * scale, cy - fz * scale, fy };
}

QColor Map3DWidget::surfaceColor(double pct, double depth) const
{
    const int lighting = qBound(76, qRound(92 + depth * 10), 108);
    return heatColor(pct).lighter(lighting);
}

QColor Map3DWidget::wireColor(double pct) const
{
    const QColor color = heatColor(pct);
    return AppConfig::instance().colors.uiBg.lightness() > 128
        ? color.darker(125) : color.lighter(140);
}

void Map3DWidget::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const auto &colors = AppConfig::instance().colors;
    p.fillRect(rect(), colors.uiBg);

    if (!m_hasMap || m_data.isEmpty()) {
        p.setPen(colors.uiTextDim);
        p.drawText(rect().adjusted(24, 0, -24, 0), Qt::AlignCenter | Qt::TextWordWrap,
                   tr("Select a calibration map to view it in 3D."));
        return;
    }

    if (m_map.dimensions.y < 2 || m_map.dimensions.x < 2) {
        p.setPen(colors.uiTextDim);
        p.drawText(rect().adjusted(24, 0, -24, 0), Qt::AlignCenter | Qt::TextWordWrap,
                   tr("Select a map with at least two rows and two columns for the 3D view."));
        return;
    }
    const auto grid = extractGrid();
    if (grid.isEmpty()) {
        p.setPen(colors.uiTextDim);
        p.drawText(rect().adjusted(24, 0, -24, 0), Qt::AlignCenter | Qt::TextWordWrap,
                   tr("The map contains cells that cannot be shown in 3D."));
        return;
    }
    const int rows = grid.size();
    const int cols = grid.first().size();

    // Find min/max
    double minV = grid.first().first(), maxV = minV;
    for (const auto &row : grid) {
        for (auto v : row) {
            if (v < minV) minV = v;
            if (v > maxV) maxV = v;
        }
    }
    double range = (maxV > minV) ? (maxV - minV) : 1.0;

    // Build faces with depth sorting
    QVector<Face> faces;
    faces.reserve((rows - 1) * (cols - 1));

    // Sprint B helper: does cell (r,c) differ from m_originalData?  Cell
    // address derives from the map's base + linear index × cellSize.
    auto cellModified = [&](int r, int c) -> bool {
        if (!m_showOriginalDiff) return false;
        if (m_originalData.isEmpty()) return false;
        const quint64 addr = MapValueCodec::cellOffset(m_map, r, c);
        const auto bytesAvailable = quint64(qMin(m_data.size(), m_originalData.size()));
        if (addr > bytesAvailable || quint64(m_cellSize) > bytesAvailable - addr) return false;
        return std::memcmp(m_data.constData() + addr,
                           m_originalData.constData() + addr, m_cellSize) != 0;
    };

    for (int r = 0; r < rows - 1; r++) {
        for (int c = 0; c < cols - 1; c++) {
            Face f;
            f.pts[0] = project(c, r, grid[r][c], cols, rows, minV, range);
            f.pts[1] = project(c + 1, r, grid[r][c + 1], cols, rows, minV, range);
            f.pts[2] = project(c + 1, r + 1, grid[r + 1][c + 1], cols, rows, minV, range);
            f.pts[3] = project(c, r + 1, grid[r + 1][c], cols, rows, minV, range);

            f.value = (grid[r][c] + grid[r][c + 1] + grid[r + 1][c + 1] + grid[r + 1][c]) / 4.0;
            f.depth = (f.pts[0].depth + f.pts[1].depth + f.pts[2].depth + f.pts[3].depth) / 4.0;
            f.modified = cellModified(r, c) || cellModified(r, c + 1)
                      || cellModified(r + 1, c) || cellModified(r + 1, c + 1);
            faces.append(f);
        }
    }

    // Painter's algorithm: sort by depth (back to front)
    std::sort(faces.begin(), faces.end(), [](const Face &a, const Face &b) {
        return a.depth < b.depth;
    });

    // Draw faces
    for (const auto &face : faces) {
        double pct = (face.value - minV) / range;
        QPolygonF poly;
        for (int i = 0; i < 4; i++)
            poly << QPointF(face.pts[i].x, face.pts[i].y);

        if (!m_wireframe) {
            p.setBrush(surfaceColor(pct, face.depth));
            p.setPen(QPen(QColor(0, 0, 0, 76), 0.5));
        } else {
            p.setBrush(Qt::NoBrush);
            p.setPen(QPen(wireColor(pct), 1));
        }
        p.drawPolygon(poly);

        // Sprint B — overlay tint on modified faces.  Drawn after the
        // base face so it composites on top; alpha keeps the underlying
        // height colour readable.
        if (face.modified) {
            p.setBrush(QColor(0xff, 0x55, 0x55, 110));
            p.setPen(QPen(QColor(0xff, 0x33, 0x33, 200), 1.4));
            p.drawPolygon(poly);
        }
    }

    // Axis labels
    p.setBrush(Qt::NoBrush);
    QFont labelFont = UI::uiFont(11);
    p.setFont(labelFont);

    auto xEnd = project(cols - 1, 0, minV, cols, rows, minV, range);
    auto yEnd = project(0, rows - 1, minV, cols, rows, minV, range);
    auto origin = project(0, 0, minV, cols, rows, minV, range);
    auto top = project(0, 0, maxV, cols, rows, minV, range);

    const auto endLabel = [this](const QString &axisName, const AxisInfo &axis, int count) {
        const auto value = MapValueCodec::axisValue(m_data, axis, count - 1, m_byteOrder);
        if (!value) return QStringLiteral("%1 (%2)").arg(axisName).arg(count);
        return QStringLiteral("%1 %2 %3").arg(axisName, MapValueCodec::formatAxisValue(axis, *value),
                                             axis.scaling.unit).trimmed();
    };
    p.setPen(colors.mapAxisXText);
    p.drawText(QPointF(xEnd.x, xEnd.y + 20), endLabel(QStringLiteral("X"), m_map.xAxis, cols));
    p.setPen(colors.mapAxisYText);
    p.drawText(QPointF(yEnd.x - 20, yEnd.y), endLabel(QStringLiteral("Y"), m_map.yAxis, rows));
    p.setPen(colors.uiTextDim);
    p.drawText(QPointF(origin.x - 30, origin.y + 5), QString::number(minV, 'g', 6));
    p.drawText(QPointF(top.x - 30, top.y + 5), QString::number(maxV, 'g', 6));
}

void Map3DWidget::mousePressEvent(QMouseEvent *event)
{
    m_dragging = true;
    m_lastMouse = event->pos();
    setCursor(Qt::ClosedHandCursor);
}

void Map3DWidget::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_dragging) return;
    int dx = event->pos().x() - m_lastMouse.x();
    int dy = event->pos().y() - m_lastMouse.y();
    m_rotationZ += dx * 0.5;
    m_rotationX += dy * 0.5;
    m_rotationX = qBound(-89.0, m_rotationX, -5.0);
    m_lastMouse = event->pos();
    update();
}

void Map3DWidget::mouseReleaseEvent(QMouseEvent *)
{
    m_dragging = false;
    setCursor(Qt::OpenHandCursor);
}

void Map3DWidget::wheelEvent(QWheelEvent *event)
{
    m_zoom *= event->angleDelta().y() > 0 ? 1.08 : 0.92;
    m_zoom = qBound(0.3, m_zoom, 3.0);
    update();
}

void Map3DWidget::setShowOriginalDiffOverlay(bool on)
{
    if (m_showOriginalDiff == on) return;
    m_showOriginalDiff = on;
    update();
}

void Map3DWidget::contextMenuEvent(QContextMenuEvent *event)
{
    if (!m_hasMap) return;   // nothing meaningful to edit
    QMenu menu(this);
    auto *editMenu = menu.addMenu(tr("Edit map"));
    editMenu->setEnabled(!m_readOnly);
    struct E { const char *label; int code; };
    const E entries[] = {
        { QT_TR_NOOP("Value +1"),                 0 },
        { QT_TR_NOOP("Value −1"),                 1 },
        { QT_TR_NOOP("Change absolute…"),         2 },
        { QT_TR_NOOP("Change relative…"),         3 },
        { QT_TR_NOOP("Change by slider…"),        4 },
        { QT_TR_NOOP("Round / limit…"),           5 },
        { QT_TR_NOOP("Restore original value"),   6 },
        { QT_TR_NOOP("Interpolate"),              7 },
        { QT_TR_NOOP("Smooth"),                   8 },
        { QT_TR_NOOP("Flatten"),                  9 },
    };
    for (const E &e : entries) {
        QAction *a = editMenu->addAction(tr(e.label));
        const int code = e.code;
        connect(a, &QAction::triggered, this,
                [this, code]() { emit editOpRequested(code); });
    }

    menu.addSeparator();
    QAction *resetView = menu.addAction(tr("Reset view"));
    QAction *toggleWire = menu.addAction(tr("Wireframe"));
    toggleWire->setCheckable(true);
    toggleWire->setChecked(m_wireframe);

    QAction *picked = menu.exec(event->globalPos());
    if (picked == resetView) {
        this->resetView();
    } else if (picked == toggleWire) {
        m_wireframe = !m_wireframe;
        update();
    }
}
