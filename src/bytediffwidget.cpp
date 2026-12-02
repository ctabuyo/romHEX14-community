/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "appconfig.h"
#include "bytediffwidget.h"
#include "romcompare.h"

#include <QPainter>
#include <QScrollBar>
#include <QResizeEvent>
#include <QWheelEvent>
#include <QFontMetrics>

namespace {

// ── Pre-computed lookup tables ──────────────────────────────────────────────
// Building 256 short QStrings once at startup lets paintEvent skip per-cell
// QString allocation entirely (the dominant cost on the previous implementation).
QString HEX2[256];
QString ASCII1[256];

void initLookupsOnce()
{
    static bool ready = false;
    if (ready) return;
    static const char H[] = "0123456789ABCDEF";
    for (int i = 0; i < 256; ++i) {
        const QChar buf[2] = { QChar::fromLatin1(H[(i >> 4) & 0xF]),
                               QChar::fromLatin1(H[i & 0xF]) };
        HEX2[i] = QString(buf, 2);
        ASCII1[i] = (i >= 0x20 && i < 0x7f)
                    ? QString(QChar::fromLatin1((char)i))
                    : QStringLiteral(".");
    }
    ready = true;
}

} // namespace

// ── ByteDiffWidget ──────────────────────────────────────────────────────────

ByteDiffWidget::ByteDiffWidget(QWidget *parent)
    : QAbstractScrollArea(parent)
{
    initLookupsOnce();

    m_font = UI::fixedFont(9);
    m_font.setFixedPitch(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setAccessibleName(tr("Byte differences"));
    setFocusPolicy(Qt::StrongFocus);
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, [this] { viewport()->update(); });
    recomputeMetrics();
}

void ByteDiffWidget::setData(const QByteArray &ref, const QByteArray &cmp)
{
    m_ref = ref;
    m_cmp = cmp;
    const ByteDiffSummary s = RomCompare::diffBytesSummary(ref, cmp);
    m_diffCount       = s.count;
    m_firstDiffOffset = s.firstOffset;
    m_firstRow = 0;
    m_lastEmittedOffset = -1;
    updateScrollbar();
    viewport()->update();
}

void ByteDiffWidget::goToFirstDiff()
{
    if (m_firstDiffOffset < 0) return;
    const int row = (int)(m_firstDiffOffset / m_cols);
    verticalScrollBar()->setValue(row);
}

void ByteDiffWidget::goToOffset(qint64 offset)
{
    if (offset < 0) return;
    const int row = (int)(offset / m_cols);
    verticalScrollBar()->setValue(qMax(0, row - 1)); // -1 = small lead-in padding
}

void ByteDiffWidget::recomputeMetrics()
{
    const QFontMetrics fm(m_font);
    m_charW    = fm.horizontalAdvance(QLatin1Char('F'));
    m_rowH     = fm.height() + 2;
    m_baseline = fm.ascent() + 1;

    m_addrW = fm.horizontalAdvance(QStringLiteral("0x00000000")) + 16;
    m_hexCW = m_charW * 3;
    const int width = viewport()->width();
    const int desired = m_addrW + 16 * (m_hexCW + m_charW) + 14;
    m_stacked = width > 0 && (width - 1) / 2 < desired;
    const int paneWidth = m_stacked ? width : (width - 1) / 2;
    const int colsFit = (paneWidth - m_addrW - 14) / qMax(1, m_hexCW + m_charW);
    if (colsFit >= 32) m_cols = 32;
    else if (colsFit >= 16 || width <= 0) m_cols = 16;
    else m_cols = colsFit >= 8 ? 8 : 4;
    m_asciiOff = m_addrW + m_cols * m_hexCW + 7;
}

QRect ByteDiffWidget::paneRect(bool reference) const
{
    const QRect bounds = viewport()->rect();
    if (m_stacked) {
        const int firstHeight = bounds.height() / 2;
        return reference ? QRect(0, 0, bounds.width(), firstHeight)
                         : QRect(0, firstHeight + 1, bounds.width(), bounds.height() - firstHeight - 1);
    }
    const int firstWidth = bounds.width() / 2;
    return reference ? QRect(0, 0, firstWidth, bounds.height())
                     : QRect(firstWidth + 1, 0, bounds.width() - firstWidth - 1, bounds.height());
}

int ByteDiffWidget::visibleRows() const
{
    return qMax(1, (qMin(paneRect(true).height(), paneRect(false).height()) - m_rowH) / m_rowH);
}

void ByteDiffWidget::updateScrollbar()
{
    const qint64 maxLen = qMax(m_ref.size(), m_cmp.size());
    const int totalRows = (int)((maxLen + m_cols - 1) / m_cols);
    const int visRows = visibleRows();
    verticalScrollBar()->setRange(0, qMax(0, totalRows - visRows));
    verticalScrollBar()->setPageStep(visRows);
    verticalScrollBar()->setSingleStep(3);
}

void ByteDiffWidget::resizeEvent(QResizeEvent *event)
{
    const qint64 offset = qint64(verticalScrollBar()->value()) * m_cols;
    QAbstractScrollArea::resizeEvent(event);
    recomputeMetrics();
    updateScrollbar();
    verticalScrollBar()->setValue(int(offset / m_cols));
    viewport()->update();  // cols may have changed → force repaint with new layout
}

void ByteDiffWidget::wheelEvent(QWheelEvent *event)
{
    const int delta = event->angleDelta().y() / 40;
    verticalScrollBar()->setValue(verticalScrollBar()->value() - delta);
    event->accept();
}

void ByteDiffWidget::scrollContentsBy(int /*dx*/, int /*dy*/)
{
    // Repaint the whole viewport — pixel-shift scrolling would tear because
    // every row's content is recomputed from m_firstRow on each paint.
    viewport()->update();
}

void ByteDiffWidget::paintEvent(QPaintEvent *)
{
    QPainter p(viewport());
    p.setFont(m_font);

    m_firstRow  = verticalScrollBar()->value();
    const qint64 byteOff = (qint64)m_firstRow * m_cols;
    if (byteOff != m_lastEmittedOffset) {
        m_lastEmittedOffset = byteOff;
        emit viewportOffsetChanged(byteOff);
    }
    p.fillRect(viewport()->rect(), AppConfig::instance().colors.uiBorder);
    drawPane(p, paneRect(true), tr("Reference"), m_ref, m_cmp, m_firstRow);
    drawPane(p, paneRect(false), tr("Compare"), m_cmp, m_ref, m_firstRow);
}

void ByteDiffWidget::drawPane(QPainter &p, const QRect &pane, const QString &label,
                              const QByteArray &data, const QByteArray &other,
                              int firstRow)
{
    const auto &colors = AppConfig::instance().colors;
    QColor changed(Theme::resolveStyleSheet(QStringLiteral("${uiWarning}")));
    QColor onlyHere(Theme::resolveStyleSheet(QStringLiteral("${uiAccentInk}")));
    const QColor marker = changed;
    changed.setAlpha(72);
    onlyHere.setAlpha(48);
    p.save();
    p.setClipRect(pane);
    p.fillRect(pane, colors.uiBg);
    p.fillRect(pane.x(), pane.y(), pane.width(), m_rowH, colors.uiPanel);
    p.setPen(colors.uiText);
    p.drawText(QRect(pane.x() + 7, pane.y(), pane.width() - 14, m_rowH),
               Qt::AlignVCenter, label);

    const int paneX = pane.x();
    const char *dataPtr  = data.constData();
    const char *otherPtr = other.constData();
    const qint64 dataSize  = data.size();
    const qint64 otherSize = other.size();
    const qint64 maxSize   = qMax(dataSize, otherSize);

    const int headerH = m_rowH;
    const int asciiX0 = paneX + m_asciiOff;

    char addrBuf[19];   // "0xFFFFFFFFFFFFFFFF\0"

    // Iterate visible rows once. For each cell we do a single byte compare
    // and reuse pre-built QString lookups for the hex/ascii glyphs.
    for (int row = 0; row < visibleRows(); ++row) {
        const qint64 absRow = (qint64)firstRow + row;
        const qint64 offset = absRow * m_cols;
        if (offset >= maxSize) break;

        const int y  = pane.y() + headerH + row * m_rowH;
        const int ty = y + m_baseline;

        // Highlight different and unmatched bytes. Remember changed rows for the gutter marker.
        bool rowHasChange = false;
        for (int col = 0; col < m_cols; ++col) {
            const qint64 byteOff = offset + col;
            if (byteOff >= dataSize) break;
            const bool hasOther = byteOff < otherSize;
            const uint8_t self  = (uint8_t)dataPtr[byteOff];
            const uint8_t oth   = hasOther ? (uint8_t)otherPtr[byteOff] : 0;
            const bool differs  = hasOther && (self != oth);
            if (!differs && hasOther) continue;

            rowHasChange = true;
            const int hx = paneX + m_addrW + col * m_hexCW;
            const int ax = asciiX0 + col * m_charW;
            const QColor &bg = hasOther ? changed : onlyHere;
            p.fillRect(hx, y, m_hexCW - 1, m_rowH, bg);
            p.fillRect(ax, y, m_charW,     m_rowH, bg);
        }

        // Mark changed rows in the gutter so differences are visible while scrolling.
        if (rowHasChange) {
            p.fillRect(paneX, y, 3, m_rowH, marker);
        }

        // Address — sprintf into a stack buffer is much cheaper than QString::arg.
        std::snprintf(addrBuf, sizeof(addrBuf),
                      "0x%08llX", (unsigned long long)offset);
        p.setPen(colors.uiTextDim);
        p.drawText(paneX + 6, ty, QLatin1String(addrBuf));

        // Draw the byte and character values on top of the highlights.
        p.setPen(colors.uiText);
        for (int col = 0; col < m_cols; ++col) {
            const qint64 byteOff = offset + col;
            if (byteOff >= dataSize) break;
            const uint8_t self  = (uint8_t)dataPtr[byteOff];

            const int hx = paneX + m_addrW + col * m_hexCW;
            const int ax = asciiX0 + col * m_charW;
            p.drawText(hx, ty, HEX2[self]);
            p.drawText(ax, ty, ASCII1[self]);
        }
    }
    p.restore();
}
