/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "romcomparedlg.h"
#include "mapvaluecodec.h"
#include "uiwidgets.h"
#include "patcheditordlg.h"
#include "mappackdlg.h"
#include "rompatch.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QFontMetrics>
#include <QLabel>
#include <QLineEdit>
#include <QDialog>
#include <QSettings>
#include <QCloseEvent>
#include <algorithm>
#include <cmath>

RomCompareDlg::RomCompareDlg(Project *project,
                              const QByteArray &cmpRom,
                              const QString &cmpLabel,
                              const QMap<QString, uint32_t> &cmpOffsets,
                              QWidget *parent,
                              bool requireCompareOffset)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint
              | Qt::WindowMaximizeButtonHint)
    , m_project(project)
    , m_refRom(project->currentData)
    , m_cmpRom(cmpRom)
    , m_byteOrder(project->byteOrder)
    , m_cmpLabel(cmpLabel)
    , m_cmpOffsets(cmpOffsets)
    , m_requireCompareOffset(requireCompareOffset)
{
    setWindowTitle(tr("ROM comparison"));
    resize(1100, 680);
    connect(project, &QObject::destroyed, this, &QWidget::close);

    // Compute diffs up front
    m_mapDiffs = RomCompare::diffMaps(
        m_refRom, m_cmpRom, project->maps, m_byteOrder,
        m_cmpOffsets, m_requireCompareOffset);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceS);
    root->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("Review the changed calibration maps or compare individual bytes at matching addresses.")));

    auto *sources = new QHBoxLayout;
    sources->setSpacing(Theme::spaceS);
    const auto addSource = [this, sources](const QString &role, const QString &name) {
        auto *title = UI::makeHelpLabel(role, this);
        auto *value = new QLineEdit(name, this);
        value->setReadOnly(true);
        value->setCursorPosition(0);
        value->setMinimumWidth(0);
        value->setToolTip(name);
        value->setAccessibleName(role);
        title->setBuddy(value);
        sources->addWidget(title);
        sources->addWidget(value, 1);
    };
    addSource(tr("Reference ROM"), project->fullTitle());
    addSource(tr("Comparison ROM"), cmpLabel);
    root->addLayout(sources);

    m_tabs = new QTabWidget();
    root->addWidget(m_tabs, 1);

    buildMapTab();
    buildByteTab();

    auto *close = new QPushButton(tr("Close"));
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
    vl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    vl->setSpacing(Theme::spaceS);

    // Summary banner
    m_mapSummary = new QLabel();
    m_mapSummary->setTextFormat(Qt::PlainText);
    m_mapSummary->setWordWrap(true);
    m_mapSummary->setProperty("dialogRole", "heading");

    // Export actions
    {
        auto *summaryCard = UI::makeCard();
        auto *summaryLayout = new QVBoxLayout(summaryCard);
        summaryLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
        summaryLayout->setSpacing(Theme::spaceXS);
        auto *row = new QHBoxLayout();
        row->setSpacing(Theme::spaceS);

        auto *patchBtn = new QPushButton(tr("Create Patch Script…"));
        patchBtn->setToolTip(tr("Generate a .rxpatch script from these differences "
                                "and open the script editor"));

        auto *packBtn = new QPushButton(tr("Export Map Pack…"));
        packBtn->setToolTip(tr("Save the modified maps as a .rxpack file "
                               "that can be applied to other ROMs"));

        row->addWidget(m_mapSummary, 1);
        row->addWidget(patchBtn);
        row->addWidget(packBtn);
        summaryLayout->addLayout(row);
        summaryLayout->addWidget(UI::makeHelpLabel(
            tr("Select a map to compare its values below. Δ is the difference from the reference value.")));
        vl->addWidget(summaryCard);

        connect(patchBtn, &QPushButton::clicked, this, [this] {
            // Ask user whether to include raw byte differences (checksums/CRC)
            auto *dlg = new QDialog(this);
            dlg->setWindowTitle(tr("Create Patch"));
            dlg->setMinimumWidth(460);
            auto *vl = new QVBoxLayout(dlg);
            vl->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
            vl->setSpacing(Theme::spaceM);
            vl->addWidget(UI::makeDialogIntro(dlg->windowTitle(), tr(
                "The %1 ROM has byte differences outside A2L maps "
                "(likely ECU-specific checksums). A full patch captures these for "
                "exact reproduction but will produce incorrect checksums if applied "
                "to a different base ROM.")
                .arg(m_cmpLabel)));

            auto *mapsOnlyBtn = UI::makePrimaryButton(tr("Map cells only"));
            auto *fullBtn = UI::makeDestructiveButton(tr("Full patch (same ECU)"));
            auto addScope = [vl](QPushButton *button, const QString &description) {
                auto *card = UI::makeCard();
                auto *layout = new QVBoxLayout(card);
                layout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
                layout->setSpacing(Theme::spaceXS);
                layout->addWidget(button, 0, Qt::AlignLeft);
                layout->addWidget(UI::makeHelpLabel(description));
                UI::setFieldHelp(button, description);
                vl->addWidget(card);
            };
            addScope(mapsOnlyBtn, tr("Include the changed A2L cells. Checksums are handled separately."));
            addScope(fullBtn, tr("Include byte differences outside the maps. Use the same ECU variant and base ROM."));

            auto *cancelBtn = new QPushButton(tr("Cancel"));
            vl->addWidget(cancelBtn, 0, Qt::AlignRight);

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
    m_mapTable->horizontalHeaderItem(2)->setToolTip(tr("Number of cells that changed, followed by the total number of cells."));
    m_mapTable->horizontalHeaderItem(3)->setToolTip(tr("Largest change in one cell, regardless of direction."));
    m_mapTable->horizontalHeaderItem(4)->setToolTip(tr("Average change in magnitude across all cells, including unchanged cells."));
    m_mapTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_mapTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    for (int col = 2; col < m_mapTable->columnCount(); ++col) {
        auto *header = m_mapTable->horizontalHeader();
        header->setSectionResizeMode(col, QHeaderView::Interactive);
        header->resizeSection(col, qMax(70,
            header->fontMetrics().horizontalAdvance(m_mapTable->horizontalHeaderItem(col)->text()) + 28));
    }
    m_mapTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_mapTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_mapTable->setSelectionMode(QAbstractItemView::SingleSelection);
    m_mapTable->setAlternatingRowColors(true);
    m_mapTable->verticalHeader()->setDefaultSectionSize(27);
    Theme::setLocalStyleSheet(m_mapTable, "QTableWidget { alternate-background-color:${uiPanel}; }");
    m_mapTable->setSortingEnabled(true);
    connect(m_mapTable, &QTableWidget::currentCellChanged, this,
            [this](int row, int col, int previousRow, int) {
        if (row != previousRow) onMapRowClicked(row, col);
    });

    // Cell-value split view (bottom half)
    auto *detail = new QWidget(page);
    auto *detailLayout = new QVBoxLayout(detail);
    detailLayout->setContentsMargins(0, 0, 0, 0);
    detailLayout->setSpacing(Theme::spaceS);
    m_mapContext = UI::makeHelpLabel({}, detail);
    m_mapContext->setTextFormat(Qt::PlainText);
    m_mapContext->setObjectName(QStringLiteral("romCompareMapContext"));
    detailLayout->addWidget(m_mapContext);
    m_mapSplit = new QSplitter(Qt::Horizontal);
    m_mapSplit->setHandleWidth(7);
    m_mapSplit->setObjectName("romMapCellsSplit");
    Theme::setLocalStyleSheet(m_mapSplit,
        "#romMapCellsSplit::handle:horizontal { background:${uiBorder}; margin:3px 0; }"
        "#romMapCellsSplit::handle:horizontal:hover { background:${uiAccent}; }");

    auto *refPane = UI::makeCard();
    auto *refVl   = new QVBoxLayout(refPane);
    refVl->setContentsMargins(Theme::spaceXS, Theme::spaceXS, Theme::spaceXS, Theme::spaceXS);
    refVl->setSpacing(Theme::spaceXS);
    m_refCells = new QTableWidget();
    m_refCells->setAccessibleName(tr("Reference ROM"));
    m_refCells->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_refCells->setAlternatingRowColors(true);
    refVl->addWidget(UI::makeSectionHeader(tr("Reference ROM"), refPane));
    refVl->addWidget(m_refCells, 1);
    m_mapSplit->addWidget(refPane);

    auto *cmpPane = UI::makeCard();
    auto *cmpVl   = new QVBoxLayout(cmpPane);
    cmpVl->setContentsMargins(Theme::spaceXS, Theme::spaceXS, Theme::spaceXS, Theme::spaceXS);
    cmpVl->setSpacing(Theme::spaceXS);
    m_cmpCells = new QTableWidget();
    m_cmpCells->setAccessibleName(tr("Comparison ROM"));
    m_cmpCells->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_cmpCells->setAlternatingRowColors(true);
    cmpVl->addWidget(UI::makeSectionHeader(tr("Comparison ROM"), cmpPane));
    cmpVl->addWidget(m_cmpCells, 1);
    m_mapSplit->addWidget(cmpPane);

    auto *topBottom = new QSplitter(Qt::Vertical);
    topBottom->setHandleWidth(7);
    topBottom->setObjectName("romMapDiffSplit");
    Theme::setLocalStyleSheet(topBottom,
        "#romMapDiffSplit::handle:vertical { background:${uiBorder}; margin:3px 0; }"
        "#romMapDiffSplit::handle:vertical:hover { background:${uiAccent}; }");
    topBottom->addWidget(m_mapTable);
    detailLayout->addWidget(m_mapSplit, 1);
    topBottom->addWidget(detail);
    topBottom->setSizes({160, 440});
    topBottom->setStretchFactor(0, 0);
    topBottom->setStretchFactor(1, 1);
    vl->addWidget(topBottom, 1);

    populateMapTable(m_mapDiffs);
    if (m_mapTable->rowCount() > 0) {
        m_mapTable->setCurrentCell(0, 0);
    } else {
        m_mapContext->setText(m_requireCompareOffset && m_cmpOffsets.isEmpty()
            ? tr("No linked map has an adopted address. Open Byte Diff to view the raw bytes.")
            : tr("No changed calibration maps to show. Open Byte Diff to review changes outside the map definitions."));
        m_mapSplit->hide();
    }

    m_tabs->addTab(page, tr("Map Differences  (%1)").arg(m_mapDiffs.size()));
}

void RomCompareDlg::populateMapTable(const QVector<MapDiff> &diffs)
{
    m_mapTable->setSortingEnabled(false);
    m_mapTable->setRowCount(diffs.size());

    for (int i = 0; i < diffs.size(); ++i) {
        const auto &md = diffs[i];
        const QString unit = md.map.hasScaling ? md.map.scaling.unit : QString();

        auto *nameItem = new QTableWidgetItem(md.map.name);
        nameItem->setData(Qt::UserRole, i);
        nameItem->setToolTip(md.map.name);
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
        chgItem->setToolTip(chgItem->text());
        for (auto *item : {chgItem, maxItem, avgItem}) {
            item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            item->setFont(UI::fixedFont());
        }

        m_mapTable->setItem(i, 0, nameItem);
        m_mapTable->setItem(i, 1, typeItem);
        m_mapTable->setItem(i, 2, chgItem);
        m_mapTable->setItem(i, 3, maxItem);
        m_mapTable->setItem(i, 4, avgItem);
    }

    m_mapTable->setSortingEnabled(true);
    m_mapTable->sortByColumn(3, Qt::DescendingOrder);  // sort by max delta

    if (m_requireCompareOffset) {
        const auto linkedMaps = std::count_if(m_project->maps.cbegin(), m_project->maps.cend(),
            [this](const MapInfo &map) { return m_cmpOffsets.contains(map.name); });
        m_mapSummary->setText(tr("%1 of %2 linked maps changed · Only adopted addresses are compared")
            .arg(m_mapDiffs.size()).arg(linkedMaps));
    } else {
        m_mapSummary->setText(tr("%1 of %2 calibration maps changed")
            .arg(m_mapDiffs.size()).arg(m_project->maps.size()));
    }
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
        : QStringLiteral(" · X: %1   Y: %2").arg(xTitle, yTitle);
    const QString mapDesc = QStringLiteral("%1  (%2  %3×%4)%5%6").arg(md.map.name, md.map.type)
        .arg(cols).arg(rows).arg(axes, unit.isEmpty() ? QString() : QStringLiteral(" · ") + unit);
    m_mapContext->setText(mapDesc);
    m_mapContext->setToolTip(mapDesc);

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

    const auto &colors = AppConfig::instance().colors;
    const auto blend = [background = colors.uiBg](const QColor &tone, double norm) {
        const double t = 0.18 + 0.30 * qBound(0.0, norm, 1.0);
        return QColor::fromRgbF(background.redF() * (1 - t) + tone.redF() * t,
                                background.greenF() * (1 - t) + tone.greenF() * t,
                                background.blueF() * (1 - t) + tone.blueF() * t);
    };
    const QColor positive(Theme::resolveStyleSheet(QStringLiteral("${uiSuccess}")));
    const QColor negative(Theme::resolveStyleSheet(QStringLiteral("${uiDanger}")));
    const auto makeCell = [&](const CodecResult &value) {
        const QString displayed = value.isUsable() || value.status == CodecStatus::NonFinite
            ? MapValueCodec::formatPhysical(value, md.map) : QStringLiteral("—");
        auto *item = new QTableWidgetItem(displayed);
        item->setTextAlignment(Qt::AlignCenter);
        item->setToolTip(tr("Stored bytes: %1").arg(QString::fromLatin1(value.rawBytes.toHex(' ').toUpper())));
        return item;
    };
    const auto markChange = [&](QTableWidgetItem *item, const QColor &tone, double norm) {
        const QColor bg = blend(tone, norm);
        item->setBackground(bg);
        item->setForeground(Theme::contrastingText(bg));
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
            markChange(referenceItem, colors.uiAccent, norm);
            const QColor tone = !available || delta == 0 ? colors.uiAccent : delta > 0 ? positive : negative;
            markChange(comparisonItem, tone, norm);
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
}

// ── Byte diff tab ─────────────────────────────────────────────────────────────

void RomCompareDlg::buildByteTab()
{
    auto *page = new QWidget();
    auto *vl   = new QVBoxLayout(page);
    vl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    vl->setSpacing(Theme::spaceS);
    auto *byteIntro = UI::makeCard();
    auto *byteIntroLayout = new QVBoxLayout(byteIntro);
    byteIntroLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    byteIntroLayout->addWidget(UI::makeHelpLabel(
        tr("Orange marks different values at the same address. The accent color marks bytes present in only one ROM. Scroll to move both views.")));
    vl->addWidget(byteIntro);

    m_byteDiff = new ByteDiffWidget();
    m_byteDiff->setData(m_refRom, m_cmpRom);
    vl->addWidget(m_byteDiff, 1);

    const qint64 diffCount =
        RomCompare::diffBytesSummary(m_refRom, m_cmpRom).count;
    m_tabs->addTab(page, tr("Byte Diff  (%1 bytes)").arg(diffCount));
}
