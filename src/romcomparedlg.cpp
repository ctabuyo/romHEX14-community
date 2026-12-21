/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "romcomparedlg.h"
#include "mapvaluecodec.h"
#include "patcheditordlg.h"
#include "mappackdlg.h"
#include "rompatch.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QFontMetrics>
#include <QLabel>
#include <QDialog>
#include <QSettings>
#include <QCloseEvent>
#include <QScrollBar>
#include <cmath>

RomCompareDlg::RomCompareDlg(Project *project,
                              const QByteArray &cmpRom,
                              const QString &cmpLabel,
                              const QMap<QString, uint32_t> &cmpOffsets,
                              QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint
              | Qt::WindowMaximizeButtonHint)
    , m_project(project)
    , m_cmpRom(cmpRom)
    , m_cmpLabel(cmpLabel)
    , m_cmpOffsets(cmpOffsets)
{
    setWindowTitle(tr("Compare  —  %1  vs  %2")
                   .arg(project->fullTitle()).arg(cmpLabel));
    resize(1100, 680);
    connect(project, &QObject::destroyed, this, &QWidget::close);

    // Compute diffs up front
    m_mapDiffs = RomCompare::diffMaps(
        project->currentData, cmpRom,
        project->maps, project->byteOrder, cmpOffsets);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(6);

    m_tabs = new QTabWidget();
    root->addWidget(m_tabs, 1);

    buildMapTab();
    buildByteTab();

    auto *close = new QPushButton(tr("Close"));
    close->setFixedWidth(84);
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    btnRow->addWidget(close);
    root->addLayout(btnRow);

    restoreGeometry(QSettings("CT14", "RX14")
                    .value("dialogGeometry/RomCompareDlg").toByteArray());
}

void RomCompareDlg::closeEvent(QCloseEvent *event)
{
    QSettings("CT14", "RX14")
        .setValue("dialogGeometry/RomCompareDlg", saveGeometry());
    QDialog::closeEvent(event);
}

// ── Map differences tab ───────────────────────────────────────────────────────

void RomCompareDlg::buildMapTab()
{
    auto *page = new QWidget();
    auto *vl   = new QVBoxLayout(page);
    vl->setContentsMargins(6, 6, 6, 6);
    vl->setSpacing(6);

    // Summary banner
    m_mapSummary = new QLabel();
    m_mapSummary->setStyleSheet("color:#c9d1d9; font-size:9pt;");
    vl->addWidget(m_mapSummary);

    // Export actions
    {
        auto *row = new QHBoxLayout();
        row->setSpacing(6);

        auto *patchBtn = new QPushButton(tr("Create Patch Script…"));
        patchBtn->setToolTip(tr("Generate a .rxpatch script from these differences "
                                "and open the script editor"));
        patchBtn->setStyleSheet(
            "QPushButton { background:#1f6feb; color:#fff; border-radius:4px; padding:3px 10px; }"
            "QPushButton:hover { background:#388bfd; }");

        auto *packBtn = new QPushButton(tr("Export Map Pack…"));
        packBtn->setToolTip(tr("Save the modified maps as a .rxpack file "
                               "that can be applied to other ROMs"));
        packBtn->setStyleSheet(
            "QPushButton { background:#238636; color:#fff; border-radius:4px; padding:3px 10px; }"
            "QPushButton:hover { background:#2ea043; }");

        row->addWidget(patchBtn);
        row->addWidget(packBtn);
        row->addStretch();
        vl->addLayout(row);

        connect(patchBtn, &QPushButton::clicked, this, [this] {
            // Ask user whether to include raw byte differences (checksums/CRC)
            auto *dlg = new QDialog(this);
            dlg->setWindowTitle(tr("Create Patch"));
            dlg->resize(420, 0);
            auto *vl = new QVBoxLayout(dlg);
            vl->setContentsMargins(16, 16, 16, 16);
            vl->setSpacing(10);

            auto *title = new QLabel(tr("<b>What should the patch include?</b>"));
            title->setStyleSheet("color:#c9d1d9;");
            vl->addWidget(title);

            auto *mapsOnlyBtn = new QPushButton(
                tr("Maps only  (cross-ECU compatible)"));
            mapsOnlyBtn->setToolTip(tr(
                "Only includes A2L map cell changes.\n"
                "Safe to apply to any ECU with the same map layout.\n"
                "You will need to recalculate checksums separately."));
            mapsOnlyBtn->setStyleSheet(
                "QPushButton { background:#238636; color:#fff; border-radius:4px; "
                "padding:6px 14px; text-align:left; }"
                "QPushButton:hover { background:#2ea043; }");

            auto *fullBtn = new QPushButton(
                tr("Full patch  (exact reproduction — same ECU only)"));
            fullBtn->setToolTip(tr(
                "Also includes checksum/CRC bytes outside map regions.\n"
                "Reproduces the target ROM byte-for-byte.\n"
                "WARNING: Only apply to the same ECU variant and base ROM."));
            fullBtn->setStyleSheet(
                "QPushButton { background:#b45309; color:#fff; border-radius:4px; "
                "padding:6px 14px; text-align:left; }"
                "QPushButton:hover { background:#d97706; }");

            auto *note = new QLabel(tr(
                "<small style='color:#8b949e;'>"
                "The %1 ROM has byte differences outside A2L maps "
                "(likely ECU-specific checksums). A full patch captures these for "
                "exact reproduction but will produce incorrect checksums if applied "
                "to a different base ROM.</small>")
                .arg(m_cmpLabel));
            note->setWordWrap(true);
            vl->addWidget(title);
            vl->addWidget(note);
            vl->addSpacing(4);
            vl->addWidget(mapsOnlyBtn);
            vl->addWidget(fullBtn);

            auto *cancelBtn = new QPushButton(tr("Cancel"));
            cancelBtn->setFlat(true);
            cancelBtn->setStyleSheet("color:#8b949e;");
            vl->addWidget(cancelBtn);

            bool includeRaw = false;
            bool cancelled  = true;
            connect(mapsOnlyBtn, &QPushButton::clicked, dlg, [&]{ includeRaw = false; cancelled = false; dlg->accept(); });
            connect(fullBtn,     &QPushButton::clicked, dlg, [&]{ includeRaw = true;  cancelled = false; dlg->accept(); });
            connect(cancelBtn,   &QPushButton::clicked, dlg, &QDialog::reject);
            dlg->exec();
            dlg->deleteLater();
            if (cancelled) return;

            RomPatch p = RomPatch::fromDiffs(m_mapDiffs,
                                             m_refRom,
                                             m_cmpRom,
                                             m_byteOrder,
                                             includeRaw,
                                             m_project->fullTitle(),
                                             m_cmpLabel);
            auto *ed = new PatchEditorDlg(p, m_project, this);
            ed->setAttribute(Qt::WA_DeleteOnClose);
            ed->show();
        });

        connect(packBtn, &QPushButton::clicked, this, [this] {
            MapPackDlg::exportFromDiffs(m_mapDiffs, m_cmpRom,
                                        m_byteOrder,
                                        m_cmpLabel, m_project, this);
        });
    }

    // Map diff table (top half)
    m_mapTable = new QTableWidget();
    m_mapTable->setColumnCount(5);
    m_mapTable->setHorizontalHeaderLabels({
        tr("Map"), tr("Type"), tr("Changed cells"), tr("Max Δ"), tr("Avg Δ")});
    m_mapTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_mapTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_mapTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_mapTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_mapTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::ResizeToContents);
    m_mapTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_mapTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_mapTable->setAlternatingRowColors(true);
    m_mapTable->setSortingEnabled(true);
    m_mapTable->setStyleSheet(
        "QTableWidget { background:#0d1117; color:#c9d1d9; gridline-color:#21262d; }"
        "QTableWidget::item:alternate { background:#161b22; }"
        "QHeaderView::section { background:#161b22; color:#8b949e; border:none; padding:4px; }");
    connect(m_mapTable, &QTableWidget::currentCellChanged, this,
            [this](int row, int col, int previousRow, int) {
        if (row != previousRow) onMapRowClicked(row, col);
    });

    // Cell-value split view (bottom half)
    m_mapSplit = new QSplitter(Qt::Horizontal);

    auto *refPane = new QWidget();
    auto *refVl   = new QVBoxLayout(refPane);
    refVl->setContentsMargins(0,0,0,0);
    m_refLabel = new QLabel(tr("Reference: %1").arg(m_project->fullTitle()));
    m_refLabel->setStyleSheet("color:#58a6ff; font-size:9pt; font-weight:bold;");
    m_refCells = new QTableWidget();
    m_refCells->setEditTriggers(QAbstractItemView::NoEditTriggers);
    {
        QPalette pal = m_refCells->palette();
        pal.setColor(QPalette::Base,            QColor(0x0d, 0x11, 0x17));
        pal.setColor(QPalette::Text,            QColor(0xc9, 0xd1, 0xd9));
        pal.setColor(QPalette::AlternateBase,   QColor(0x16, 0x1b, 0x22));
        m_refCells->setPalette(pal);
    }
    m_refCells->setStyleSheet(
        "QTableWidget { gridline-color:#21262d; font-size:8pt; }"
        "QTableWidget::item:selected { background:#1f6feb; }"
        "QHeaderView::section { background:#161b22; color:#8b949e; border:none; padding:3px; }");
    refVl->addWidget(m_refLabel);
    refVl->addWidget(m_refCells, 1);
    m_mapSplit->addWidget(refPane);

    auto *cmpPane = new QWidget();
    auto *cmpVl   = new QVBoxLayout(cmpPane);
    cmpVl->setContentsMargins(0,0,0,0);
    m_cmpLabel2 = new QLabel(tr("Compare: %1").arg(m_cmpLabel));
    m_cmpLabel2->setStyleSheet("color:#d29a22; font-size:9pt; font-weight:bold;");
    m_cmpCells = new QTableWidget();
    m_cmpCells->setEditTriggers(QAbstractItemView::NoEditTriggers);
    {
        QPalette pal = m_cmpCells->palette();
        pal.setColor(QPalette::Base,            QColor(0x0d, 0x11, 0x17));
        pal.setColor(QPalette::Text,            QColor(0xc9, 0xd1, 0xd9));
        pal.setColor(QPalette::AlternateBase,   QColor(0x16, 0x1b, 0x22));
        m_cmpCells->setPalette(pal);
    }
    m_cmpCells->setStyleSheet(
        "QTableWidget { gridline-color:#21262d; font-size:8pt; }"
        "QTableWidget::item:selected { background:#1f6feb; }"
        "QHeaderView::section { background:#161b22; color:#8b949e; border:none; padding:3px; }");
    cmpVl->addWidget(m_cmpLabel2);
    cmpVl->addWidget(m_cmpCells, 1);
    m_mapSplit->addWidget(cmpPane);

    // Use the same cell coordinates when scrolling either side.
    for (auto *table : {m_refCells, m_cmpCells}) {
        auto *other = table == m_refCells ? m_cmpCells : m_refCells;
        connect(table->verticalScrollBar(), &QScrollBar::valueChanged,
                other->verticalScrollBar(), &QScrollBar::setValue);
        connect(table->horizontalScrollBar(), &QScrollBar::valueChanged,
                other->horizontalScrollBar(), &QScrollBar::setValue);
    }

    auto *topBottom = new QSplitter(Qt::Vertical);
    topBottom->addWidget(m_mapTable);
    topBottom->addWidget(m_mapSplit);
    topBottom->setSizes({300, 300});
    vl->addWidget(topBottom, 1);

    populateMapTable(m_mapDiffs);
    if (!m_mapDiffs.isEmpty()) m_mapTable->setCurrentCell(0, 0);

    m_tabs->addTab(page, tr("Map Differences  (%1)").arg(m_mapDiffs.size()));
}

void RomCompareDlg::populateMapTable(const QVector<MapDiff> &diffs)
{
    m_mapTable->setSortingEnabled(false);
    m_mapTable->setRowCount(diffs.size());

    for (int i = 0; i < diffs.size(); ++i) {
        const auto &md = diffs[i];
        const QString &unit = md.map.hasScaling ? md.map.scaling.unit : QString();

        auto *nameItem = new QTableWidgetItem(md.map.name);
        nameItem->setData(Qt::UserRole, i);
        auto *typeItem = new QTableWidgetItem(md.map.type);
        auto *chgItem  = new QTableWidgetItem();
        chgItem->setData(Qt::DisplayRole,
            QString("%1 / %2").arg(md.changedCells)
                .arg(md.map.dimensions.x * md.map.dimensions.y));
        chgItem->setData(Qt::UserRole, md.changedCells);

        const bool numericChange = md.changedCells > md.unavailableChanges;
        const auto deltaItem = [&](double magnitude) {
            const QString text = !numericChange ? QStringLiteral("—")
                : QString::number(magnitude, 'g', 10) + (unit.isEmpty() ? QString() : QStringLiteral(" ") + unit);
            auto *item = new QTableWidgetItem(text);
            item->setData(Qt::UserRole, numericChange ? QVariant(magnitude) : QVariant());
            item->setToolTip(md.unavailableChanges
                ? tr("No numeric delta could be read for %1 changed cells.").arg(md.unavailableChanges)
                : text);
            return item;
        };
        auto *maxItem = deltaItem(md.maxAbsDelta);
        auto *avgItem = deltaItem(md.avgAbsDelta);

        // Colour code by change severity
        if (md.changedCells > 0) {
            QColor rowColor = md.maxAbsDelta > 5.0
                ? QColor(0xff, 0x7b, 0x72)   // red — big changes
                : QColor(0xd2, 0x9a, 0x22);  // yellow — small changes
            nameItem->setForeground(rowColor);
        }

        m_mapTable->setItem(i, 0, nameItem);
        m_mapTable->setItem(i, 1, typeItem);
        m_mapTable->setItem(i, 2, chgItem);
        m_mapTable->setItem(i, 3, maxItem);
        m_mapTable->setItem(i, 4, avgItem);
    }

    m_mapTable->setSortingEnabled(true);
    m_mapTable->sortByColumn(3, Qt::DescendingOrder);  // sort by max delta

    int totalMaps    = m_project->maps.size();
    int changedMaps  = m_mapDiffs.size();
    m_mapSummary->setText(tr(
        "<b>%1</b> of <b>%2</b> maps have differences.  "
        "Reference: <span style='color:#58a6ff;'>%3</span>   "
        "Compare: <span style='color:#d29a22;'>%4</span>")
        .arg(changedMaps).arg(totalMaps)
        .arg(m_project->fullTitle()).arg(m_cmpLabel));
}

void RomCompareDlg::onMapRowClicked(int row, int /*col*/)
{
    // Find the MapDiff corresponding to this (sorted) row
    auto *nameItem = m_mapTable->item(row, 0);
    if (!nameItem) return;
    const int index = nameItem->data(Qt::UserRole).toInt();
    if (index >= 0 && index < m_mapDiffs.size())
        showMapCells(m_mapDiffs.at(index));
}

void RomCompareDlg::showMapCells(const MapDiff &md)
{
    const int rows = md.map.dimensions.y;
    const int cols = md.map.dimensions.x;
    const int width = MapValueCodec::cellWidth(md.map);
    const QString unit = md.map.hasScaling ? md.map.scaling.unit : QString();
    const QString unitSuffix = unit.isEmpty() ? QString() : QStringLiteral(" ") + unit;

    const auto axisLabels = [&](const AxisInfo &axis, int count) {
        QStringList labels;
        const QString suffix = axis.hasScaling && !axis.scaling.unit.isEmpty()
            ? QStringLiteral(" ") + axis.scaling.unit : QString();
        for (int i = 0; i < count; ++i) {
            const auto value = MapValueCodec::axisValue(m_refRom, axis, i, m_byteOrder);
            labels.append(value ? MapValueCodec::formatAxisValue(axis, *value) + suffix
                                : QString::number(i));
        }
        return labels;
    };
    const auto axisTitle = [](const AxisInfo &axis) {
        return axis.hasScaling && !axis.scaling.unit.isEmpty()
            ? QStringLiteral("%1 [%2]").arg(axis.inputName, axis.scaling.unit) : axis.inputName;
    };
    const QString xTitle = axisTitle(md.map.xAxis);
    const QString yTitle = axisTitle(md.map.yAxis);
    const QString axes = xTitle.isEmpty() && yTitle.isEmpty() ? QString()
        : tr(" · X: %1   Y: %2").arg(xTitle, yTitle);
    const QString mapDesc = QStringLiteral("%1  (%2  %3×%4)%5%6").arg(md.map.name, md.map.type)
        .arg(cols).arg(rows).arg(axes, unit.isEmpty() ? QString() : QStringLiteral(" · ") + unit);
    m_refLabel->setText(tr("Reference: %1   —   %2").arg(m_project->fullTitle(), mapDesc));
    m_cmpLabel2->setText(tr("Compare: %1   —   %2").arg(m_cmpLabel, mapDesc));

    const QStringList xLabels = axisLabels(md.map.xAxis, cols);
    const QStringList yLabels = axisLabels(md.map.yAxis, rows);
    const int rowHeight = QFontMetrics(m_refCells->font()).height() * 2 + 8;
    for (auto *table : {m_refCells, m_cmpCells}) {
        table->clear();
        table->setRowCount(rows);
        table->setColumnCount(cols);
        table->setHorizontalHeaderLabels(xLabels);
        table->setVerticalHeaderLabels(yLabels);
        table->verticalHeader()->setDefaultSectionSize(rowHeight);
    }

    // ── Per-cell coloring + delta annotation ─────────────────────────────────
    // Fully-opaque colours blended from the dark bg toward a target colour.
    // norm 0→1 maps to t 0.35→1.0 so even the smallest change is clearly visible.
    auto blend = [](int r0, int g0, int b0, double norm) -> QColor {
        double t = 0.35 + 0.65 * norm;
        const int bgR = 13, bgG = 17, bgB = 23;
        return QColor(bgR + (int)((r0 - bgR) * t),
                      bgG + (int)((g0 - bgG) * t),
                      bgB + (int)((b0 - bgB) * t));
    };

    const auto makeCell = [&](const CodecResult &value) {
        QString displayed = QStringLiteral("—");
        if (value.isUsable() || value.status == CodecStatus::NonFinite) {
            // Preserve exact integer text even above double precision.
            const bool scaled = md.map.hasScaling && md.map.scaling.type != CompuMethod::Type::Identical;
            displayed = scaled ? MapValueCodec::formatPhysical(value, md.map)
                               : MapValueCodec::formatRaw(value, md.map, false);
        }
        auto *item = new QTableWidgetItem(displayed);
        item->setTextAlignment(Qt::AlignCenter);
        item->setToolTip(tr("Stored bytes: %1").arg(QString::fromLatin1(value.rawBytes.toHex(' ').toUpper())));
        return item;
    };

    const quint64 refStart = quint64(md.refOffset) + md.map.mapDataOffset;
    const quint64 cmpStart = quint64(md.cmpOffset) + md.map.mapDataOffset;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            const int cell = md.map.columnMajor ? c * rows + r : r * cols + c;
            const quint64 offset = quint64(cell) * width;
            const auto reference = MapValueCodec::decode(m_refRom, uint32_t(refStart + offset), md.map, m_byteOrder);
            const auto comparison = MapValueCodec::decode(m_cmpRom, uint32_t(cmpStart + offset), md.map, m_byteOrder);
            auto *referenceItem = makeCell(reference);
            auto *comparisonItem = makeCell(comparison);
            m_refCells->setItem(r, c, referenceItem);
            m_cmpCells->setItem(r, c, comparisonItem);
            if (reference.rawBits == comparison.rawBits) continue;

            const double delta = md.cellDeltas.at(cell);
            const bool available = std::isfinite(delta);
            const double norm = available && md.maxAbsDelta > 0 ? std::fabs(delta) / md.maxAbsDelta : 0.0;
            referenceItem->setBackground(blend(55, 95, 175, norm));
            comparisonItem->setBackground(!available || delta == 0 ? blend(55, 95, 175, norm)
                : delta > 0 ? blend(40, 140, 55, norm) : blend(180, 40, 40, norm));
            comparisonItem->setForeground(QColor(220, 230, 240));
            const QString change = !available ? QStringLiteral("—")
                : (delta > 0 ? QStringLiteral("+") : QString()) + QString::number(delta, 'g', 10) + unitSuffix;
            comparisonItem->setText(comparisonItem->text() + QStringLiteral("\n") + tr("Δ %1").arg(change));
            const QString help = available ? tr("Change from the reference value: %1").arg(change)
                                            : tr("A numeric change is unavailable for these bytes.");
            comparisonItem->setToolTip(comparisonItem->toolTip() + QLatin1Char('\n') + help);
        }
    }

    m_refCells->resizeColumnsToContents();
    m_cmpCells->resizeColumnsToContents();
    for (int c = 0; c < cols; ++c) {
        const int width = qMax(m_refCells->columnWidth(c), m_cmpCells->columnWidth(c));
        m_refCells->setColumnWidth(c, width);
        m_cmpCells->setColumnWidth(c, width);
    }
}

// ── Byte diff tab ─────────────────────────────────────────────────────────────

void RomCompareDlg::buildByteTab()
{
    auto *page = new QWidget();
    auto *vl   = new QVBoxLayout(page);
    vl->setContentsMargins(4, 4, 4, 4);

    auto *info = new QLabel(tr("Byte differences at matching addresses and bytes present in only one ROM:"));
    info->setStyleSheet("color:#8b949e; font-size:8pt;");
    vl->addWidget(info);

    m_byteDiff = new ByteDiffWidget();
    m_byteDiff->setData(m_refRom, m_cmpRom);
    vl->addWidget(m_byteDiff, 1);

    const qint64 diffCount = m_byteDiff->diffCount();
    m_tabs->addTab(page, tr("Byte Diff  (%1 bytes)").arg(diffCount));
}
