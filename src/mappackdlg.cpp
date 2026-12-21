/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "mappackdlg.h"
#include "romdata.h"
#include "uiwidgets.h"
#include <QSet>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QCheckBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QGroupBox>
#include <QDialogButtonBox>
#include <QDateTime>
#include <QRegularExpression>
#include <QProgressDialog>
#include <QCoreApplication>

static QString safeFileName(const QString &label)
{
    QString s = label;
    // Strip characters illegal in Windows filenames
    static const QString illegal = QStringLiteral("\\/:*?\"<>|");
    for (QChar c : illegal)
        s.remove(c);
    // Remove control characters
    s.remove(QRegularExpression(QStringLiteral("[\\x00-\\x1f]")));
    // Trim leading/trailing dots and spaces (Windows disallows them)
    while (!s.isEmpty() && (s.front() == '.' || s.front() == ' '))
        s.remove(0, 1);
    while (!s.isEmpty() && (s.back() == '.' || s.back() == ' '))
        s.chop(1);
    if (s.isEmpty())
        s = QStringLiteral("mappack");
    return s;
}

// ── Static factory methods ────────────────────────────────────────────────────

void MapPackDlg::exportFromDiffs(const QVector<MapDiff> &diffs,
                                  const QByteArray &cmpRom,
                                  ByteOrder bo,
                                  const QString &cmpLabel,
                                  Project *project,
                                  QWidget *parent)
{
    auto *dlg = new MapPackDlg(true, parent);
    dlg->m_project    = project;
    dlg->m_pack       = MapPack::fromDiffs(diffs, cmpRom, bo, cmpLabel);
    dlg->m_labelEdit->setText(cmpLabel + " — Map Pack");
    dlg->m_titleLabel->setText(
        tr("<b>Export map pack</b>  ·  %1 changed map(s) from <i>%2</i>")
        .arg(diffs.size()).arg(cmpLabel));
    dlg->populateTable(dlg->m_pack);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

// True when no entry carries cell data — e.g. a pack parsed from a CSV map
// list.  Applying such a pack only registers map definitions in the project.
static bool isDefinitionOnly(const MapPack &pack)
{
    for (const MapPackEntry &e : pack.maps)
        if (!e.data.isEmpty()) return false;
    return !pack.maps.isEmpty();
}

void MapPackDlg::importPack(Project *project, QWidget *parent, bool preferCsv,
                           const QString &droppedPath)
{
    QString path = droppedPath;
    if (path.isEmpty()) {
        const QString rxpackFilter = QObject::tr("Map packs (*.rxpack)");
        const QString csvFilter    = QObject::tr("CSV map list (*.csv)");
        QString selectedFilter     = preferCsv ? csvFilter : rxpackFilter;
        path = QFileDialog::getOpenFileName(
            parent, QObject::tr("Import Map Pack"), {},
            rxpackFilter + QStringLiteral(";;") + csvFilter
                + QStringLiteral(";;") + QObject::tr("All files (*)"),
            &selectedFilter);
    }
    if (path.isEmpty()) return;

    const bool isCsv = path.endsWith(QLatin1String(".csv"), Qt::CaseInsensitive);
    QString err;
    MapPack pack = isCsv ? MapPack::loadCsv(path, &err)
                         : MapPack::load(path, &err);
    if (!err.isEmpty()) {
        QMessageBox::warning(parent, QObject::tr("Import failed"), err);
        return;
    }

    auto *dlg = new MapPackDlg(false, parent);
    dlg->m_project    = project;
    dlg->m_pack       = pack;
    dlg->m_labelEdit->setText(pack.label);
    dlg->m_labelEdit->setReadOnly(true);
    dlg->m_titleLabel->setText(isCsv
        ? tr("<b>Import map list (CSV)</b>  ·  %1 map definition(s)")
          .arg(pack.maps.size())
        : tr("<b>Import map pack</b>  ·  %1 map(s)  ·  created %2")
          .arg(pack.maps.size()).arg(pack.created));
    dlg->populateTable(pack);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

// ── Constructor ───────────────────────────────────────────────────────────────

MapPackDlg::MapPackDlg(bool exportMode, QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint
              | Qt::WindowMaximizeButtonHint)
    , m_exportMode(exportMode)
{
    setWindowTitle(m_exportMode ? tr("Export map pack") : tr("Map Pack"));
    resize(680, 480);
    buildUi();
}

void MapPackDlg::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(10);

    root->addWidget(UI::makeDialogIntro(windowTitle(), m_exportMode
        ? tr("Choose the maps to include and name the exported pack.")
        : tr("A map pack groups selected calibration maps into one file. Check the Include column to choose its contents.")));

    auto *details = UI::makeCard(this);
    auto *detailsLayout = new QVBoxLayout(details);
    detailsLayout->setContentsMargins(12, 9, 12, 9);
    detailsLayout->setSpacing(8);
    m_titleLabel = new QLabel();
    m_titleLabel->setProperty("dialogRole", "help");
    m_titleLabel->setWordWrap(true);
    detailsLayout->addWidget(m_titleLabel);

    // Label
    auto *labelRow = new QHBoxLayout();
    auto *packLabel = new QLabel(tr("Pack label:"));
    labelRow->addWidget(packLabel);
    m_labelEdit = new QLineEdit();
    packLabel->setBuddy(m_labelEdit);
    UI::setFieldHelp(m_labelEdit, tr("An optional name for the pack, shown when it is opened later."));
    labelRow->addWidget(m_labelEdit, 1);
    detailsLayout->addLayout(labelRow);
    root->addWidget(details);
    root->addWidget(UI::makeSectionHeader(tr("Calibration maps")));

    // Map table
    m_table = new QTableWidget();
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({tr("Include"), tr("Map"), tr("Size"), tr("Data")});
    m_table->horizontalHeaderItem(3)->setToolTip(tr("Definition-only entries describe where a map is and how it is read. Entries with data also contain its values."));
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->verticalHeader()->hide();
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);
    root->addWidget(m_table, 1);

    // Status
    m_statusLabel = new QLabel();
    m_statusLabel->setProperty("dialogRole", "help");
    m_statusLabel->setWordWrap(true);
    root->addWidget(m_statusLabel);

    // Buttons
    auto *btnRow = new QHBoxLayout();
    auto *allBtn  = new QPushButton(tr("Select all"));
    auto *noneBtn = new QPushButton(tr("Select none"));

    auto *actionBtn = UI::makePrimaryButton(QString());    // "Save" or "Apply"

    auto *closeBtn = new QPushButton(tr("Close"));

    connect(allBtn,   &QPushButton::clicked, this, &MapPackDlg::onSelectAll);
    connect(noneBtn,  &QPushButton::clicked, this, &MapPackDlg::onSelectNone);
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    btnRow->addWidget(allBtn);
    btnRow->addWidget(noneBtn);
    btnRow->addStretch();
    btnRow->addWidget(actionBtn);
    btnRow->addWidget(closeBtn);
    root->addLayout(btnRow);

    // Wire action button after we know the mode — done in populateTable
    // Store ref via property so populateTable can relabel it
    actionBtn->setProperty("isActionBtn", true);
    connect(actionBtn, &QPushButton::clicked, this, [this] {
        m_exportMode ? onSave() : onApply();
    });
    actionBtn->setText(m_exportMode ? tr("Save .rxpack…") : tr("Apply selected to ROM"));
}

// ── Populate ──────────────────────────────────────────────────────────────────

void MapPackDlg::populateTable(const MapPack &pack)
{
    m_table->setRowCount(pack.maps.size());
    for (int i = 0; i < pack.maps.size(); ++i) {
        const MapPackEntry &e = pack.maps[i];

        auto *chk = new QCheckBox();
        chk->setChecked(true);
        chk->setStyleSheet("margin-left:8px;");
        m_table->setCellWidget(i, 0, chk);

        m_table->setItem(i, 1, new QTableWidgetItem(e.name));
        m_table->setItem(i, 2, new QTableWidgetItem(
            QString("%1×%2").arg(e.cols).arg(e.rows)));
        m_table->setItem(i, 3, new QTableWidgetItem(e.data.isEmpty()
            ? tr("definition only")
            : QString("%1B  (%2 bytes)").arg(e.dataSize)
              .arg(e.data.size())));
    }

    m_statusLabel->setText(tr("%1 map(s)  ·  created %2")
                           .arg(pack.maps.size()).arg(pack.created));

    // Relabel action button
    const QString applyLabel = isDefinitionOnly(pack)
        ? tr("Add selected to project") : tr("Apply selected to ROM");
    for (auto *btn : findChildren<QPushButton *>()) {
        if (btn->property("isActionBtn").toBool())
            btn->setText(m_exportMode ? tr("Save .rxpack…") : applyLabel);
    }
}

// ── Helpers ───────────────────────────────────────────────────────────────────

QVector<int> MapPackDlg::selectedRows() const
{
    QVector<int> rows;
    for (int i = 0; i < m_table->rowCount(); ++i) {
        auto *chk = qobject_cast<QCheckBox *>(m_table->cellWidget(i, 0));
        if (chk && chk->isChecked()) rows.append(i);
    }
    return rows;
}

void MapPackDlg::onSelectAll()
{
    for (int i = 0; i < m_table->rowCount(); ++i)
        if (auto *c = qobject_cast<QCheckBox *>(m_table->cellWidget(i, 0))) c->setChecked(true);
}

void MapPackDlg::onSelectNone()
{
    for (int i = 0; i < m_table->rowCount(); ++i)
        if (auto *c = qobject_cast<QCheckBox *>(m_table->cellWidget(i, 0))) c->setChecked(false);
}

// ── Save ──────────────────────────────────────────────────────────────────────

void MapPackDlg::onSave()
{
    auto rows = selectedRows();
    if (rows.isEmpty()) {
        QMessageBox::information(this, tr("Nothing selected"),
            tr("Check at least one map to include in the pack."));
        return;
    }

    // Build a subset pack with only selected maps
    MapPack sub;
    sub.version = m_pack.version;
    sub.created = m_pack.created;
    sub.label   = m_labelEdit->text();
    for (int r : rows) sub.maps.append(m_pack.maps[r]);

    QString selectedFilter;
    QString path = QFileDialog::getSaveFileName(
        this, tr("Save Map Pack"), safeFileName(sub.label) + ".rxpack",
        tr("Map packs (*.rxpack);;CSV map list (*.csv);;All files (*)"),
        &selectedFilter);
    if (path.isEmpty()) return;

    const bool asCsv = path.endsWith(QLatin1String(".csv"), Qt::CaseInsensitive)
                       || selectedFilter.contains(QLatin1String("*.csv"));
    QString err;
    const bool ok = asCsv ? sub.saveCsv(path, &err) : sub.save(path, &err);
    if (!ok)
        QMessageBox::warning(this, tr("Save failed"), err);
    else
        m_statusLabel->setText(tr("Saved %1 map(s) to %2").arg(rows.size()).arg(path));
}

// ── Apply ─────────────────────────────────────────────────────────────────────

void MapPackDlg::onApply()
{
    if (!m_project) return;

    auto rows = selectedRows();
    if (rows.isEmpty()) {
        QMessageBox::information(this, tr("Nothing selected"),
            tr("Check at least one map to apply."));
        return;
    }

    // Subset pack
    MapPack sub;
    sub.label = m_pack.label;
    for (int r : rows) sub.maps.append(m_pack.maps[r]);

    // Build rows for confirm dialog
    QVector<UI::RiskyChangeConfirmDialog::ChangeRow> changeRows;
    changeRows.reserve(sub.maps.size());
    qint64 totalCells = 0;
    for (const MapPackEntry &e : sub.maps) {
        totalCells += qint64(e.cols) * e.rows;
        UI::RiskyChangeConfirmDialog::ChangeRow cr;
        cr.label    = e.name;
        cr.oldValue = QStringLiteral("%1×%2").arg(e.cols).arg(e.rows);
        cr.newValue = e.data.isEmpty()
            ? QStringLiteral("$%1").arg(QString::number(e.address, 16).toUpper())
            : QStringLiteral("%1B").arg(e.dataSize);
        cr.delta    = QString();
        changeRows.append(cr);
    }

    const bool defOnly = isDefinitionOnly(sub);

    UI::RiskyChangeConfirmDialog confirm(this);
    if (defOnly) {
        confirm.setHeadline(tr("Add maps from list: %1").arg(sub.label));
        confirm.setDescription(tr(
            "This will add %1 map definition(s) to the project map list. "
            "ROM bytes are not modified.").arg(sub.maps.size()));
        confirm.setRisk(UI::RiskyChangeConfirmDialog::Risk::Info);
        confirm.setSnapshotOption(false);
        confirm.setActionText(tr("Add"));
    } else {
        confirm.setHeadline(tr("Apply map pack: %1").arg(sub.label));
        confirm.setDescription(tr(
            "This will overwrite %1 map(s) (%2 cell(s)) in the current ROM. "
            "A version snapshot will let you revert if needed.")
            .arg(sub.maps.size()).arg(totalCells));
        confirm.setRisk(UI::RiskyChangeConfirmDialog::Risk::Caution);
        confirm.setSnapshotOption(true, true);
        if (sub.maps.size() > 50)
            confirm.setRequireTypedConfirmation(QStringLiteral("APPLY"));
        confirm.setActionText(tr("Apply"));
    }
    confirm.setChanges(changeRows);

    if (confirm.exec() != QDialog::Accepted)
        return;

    if (!m_project)
        return;

    // ── Chunked apply with cancellable progress ───────────────────────────
    QProgressDialog progress(tr("Applying changes..."), tr("Cancel"),
                             0, sub.maps.size(), this);
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(500);
    progress.setAutoClose(false);
    progress.setAutoReset(false);
    progress.setValue(0);

    const auto initialData = m_project->currentData;
    QByteArray stagedData = initialData;
    const auto initialMaps = m_project->maps;
    const auto byteOrder = m_project->byteOrder;
    bool projectChanged = false;
    connect(m_project.data(), &Project::dataChanged, &progress, [&projectChanged] { projectChanged = true; });
    QStringList warnings;
    QSet<int> rejectedRows;
    int applied = 0;
    for (int i = 0; i < sub.maps.size(); ++i) {
        if (progress.wasCanceled() || !m_project || projectChanged)
            break;

        MapPack slice;
        slice.label = sub.label;
        slice.maps.append(sub.maps[i]);
        const auto rejected = slice.apply(stagedData, initialMaps, byteOrder);
        if (!rejected.isEmpty()) {
            rejectedRows.insert(i);
            warnings << rejected;
        } else if (!sub.maps.at(i).data.isEmpty()) {
            ++applied;
        }

        progress.setValue(i + 1);
        QCoreApplication::processEvents();
    }
    const bool cancelled = progress.wasCanceled();
    progress.close();
    if (cancelled) {
        m_statusLabel->setText(tr("Apply canceled — changes rolled back"));
        return;
    }
    if (!m_project || projectChanged) {
        m_statusLabel->setText(tr("The project changed. Reopen the map pack to review it again."));
        return;
    }

    const bool changesRom = stagedData != initialData;
    if (changesRom && confirm.snapshotChecked())
        m_project->snapshotVersion(tr("Before map pack: %1").arg(sub.label));

    // Register any maps from the pack that are not yet in the project's map list.
    // This makes them appear in the left panel and 2D overlay even without an A2L.
    QSet<QString> existingNames;
    for (const MapInfo &mi : m_project->maps)
        existingNames.insert(mi.name);

    int added = 0;
    for (int i = 0; i < sub.maps.size(); ++i) {
        if (rejectedRows.contains(i))
            continue;
        const MapPackEntry &e = sub.maps.at(i);
        if (existingNames.contains(e.name))
            continue;
        if (!e.data.isEmpty() && e.address == 0 && e.mapDataOffset == 0)
            continue;  // no address info — can't place it in the ROM view

        const qint64 end = (qint64)e.address + e.mapDataOffset
                         + (qint64)e.cols * e.rows * e.dataSize;
        if (end > m_project->currentData.size()) {
            warnings << tr("Map outside ROM bounds, not added: %1").arg(e.name);
            continue;
        }

        MapInfo mi;
        mi.name          = e.name;
        mi.description   = e.description;
        mi.address       = e.address;
        mi.rawAddress    = e.address;
        mi.mapDataOffset = e.mapDataOffset;
        mi.dimensions    = { e.cols, e.rows };
        mi.dataSize      = e.dataSize;
        mi.columnMajor   = e.columnMajor;
        mi.length        = (int)e.mapDataOffset + e.cols * e.rows * e.dataSize;
        mi.hasScaling    = e.hasScaling;
        mi.scaling       = e.scaling;

        // Restore axis labels from pack metadata
        if (!e.xAxisValues.isEmpty()) {
            mi.xAxis.fixedValues = e.xAxisValues;
            mi.xAxis.inputName   = e.xAxisName;
            mi.xAxis.hasScaling  = !e.xAxisUnit.isEmpty();
            mi.xAxis.scaling.unit = e.xAxisUnit;
        }
        if (!e.yAxisValues.isEmpty()) {
            mi.yAxis.fixedValues = e.yAxisValues;
            mi.yAxis.inputName   = e.yAxisName;
            mi.yAxis.hasScaling  = !e.yAxisUnit.isEmpty();
            mi.yAxis.scaling.unit = e.yAxisUnit;
        }

        if (e.rows > 1)
            mi.type = QStringLiteral("MAP");
        else if (e.cols > 1)
            mi.type = QStringLiteral("CURVE");
        else
            mi.type = QStringLiteral("VALUE");

        m_project->maps.append(mi);
        existingNames.insert(mi.name);
        ++added;
    }

    if (changesRom) {
        m_project->applyRomPatches({{0, stagedData}}, tr("Apply map pack: %1").arg(sub.label));
    } else if (added > 0) {
        m_project->modified = true;
        emit m_project->dataChanged();
    }

    QString msg = defOnly
        ? tr("Added %1 map definition(s) to the project.").arg(added)
        : tr("Applied %1 map(s).").arg(applied);
    if (!warnings.isEmpty())
        msg += tr("\n\nWarnings:\n") + warnings.join('\n');
    QMessageBox::information(this,
        defOnly ? tr("Map List Imported") : tr("Map Pack Applied"), msg);
    m_statusLabel->setText(defOnly
        ? tr("Added %1 map(s) at %2").arg(added)
              .arg(QDateTime::currentDateTime().toString("hh:mm:ss"))
        : tr("Applied %1 map(s) at %2").arg(applied)
              .arg(QDateTime::currentDateTime().toString("hh:mm:ss")));
}
