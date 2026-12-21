/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "a2limportdialog.h"
#include "uiwidgets.h"
#include "appconstants.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QPushButton>
#include <QDialogButtonBox>
#include <QCheckBox>
#include <QComboBox>
#include <QFont>
#include <QMap>
#include <QSettings>
#include <QCloseEvent>

// ── Column indices ────────────────────────────────────────────────────────────
enum Col { ColName = 0, ColType, ColAddress, ColSize, ColDesc };
static const int kColCount = 5;

std::optional<uint32_t> A2LImportDialog::confirmUnverifiedBase(const A2LParser &parser,
                                     int romSize, uint32_t projectBase, QWidget *parent)
{
    QDialog dialog(parent);
    dialog.setObjectName(QStringLiteral("a2lBaseReview"));
    dialog.setWindowTitle(tr("Confirm A2L address mapping"));
    dialog.resize(670, 405);
    auto *layout = new QVBoxLayout(&dialog);
    layout->addWidget(UI::makeDialogIntro(dialog.windowTitle(),
        tr("The file's address base could not be verified from an unchanged Intel HEX or S-record source. "
           "Two bases can place maps inside the file but point to different data.")));
    auto *choice = new QComboBox(&dialog);
    choice->setObjectName(QStringLiteral("a2lBaseCandidate"));
    auto address = [](uint32_t value) {
        return QStringLiteral("0x%1").arg(value, 8, 16, QLatin1Char('0'));
    };
    if (projectBase != 0)
        choice->addItem(tr("0x%1 · current project (unverified)").arg(projectBase, 8, 16, QLatin1Char('0')),
                        QVariant::fromValue(projectBase));
    for (const uint32_t candidate : parser.baseCandidates(romSize)) {
        if (candidate != projectBase || projectBase == 0)
            choice->addItem(tr("%1 · inferred from A2L").arg(address(candidate)), QVariant::fromValue(candidate));
    }
    choice->addItem(tr("Enter a base manually…"));
    choice->setAccessibleName(tr("A2L base address"));
    layout->addWidget(choice);

    auto *baseText = new QLineEdit(&dialog);
    baseText->setObjectName(QStringLiteral("a2lManualBase"));
    baseText->setPlaceholderText(tr("Base in hexadecimal, e.g. 0x80040000"));
    layout->addWidget(baseText);
    auto *preview = UI::makeHelpLabel({}, &dialog);
    preview->setObjectName(QStringLiteral("a2lBasePreview"));
    preview->setTextFormat(Qt::PlainText);
    preview->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(preview, 1);
    auto *confirmed = new QCheckBox(tr("I checked the file offsets against the matching definition or reader information."), &dialog);
    confirmed->setObjectName(QStringLiteral("a2lBaseConfirmed"));
    layout->addWidget(confirmed);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    auto *useBase = buttons->button(QDialogButtonBox::Ok);
    useBase->setText(tr("Use this base"));
    layout->addWidget(buttons);
    std::optional<uint32_t> selected;
    const auto refresh = [&] {
        selected.reset();
        confirmed->setChecked(false);
        const auto current = choice->currentData();
        baseText->setVisible(!current.isValid());
        bool ok = false;
        const QString text = baseText->text().trimmed();
        const uint32_t base = current.isValid() ? current.toUInt(&ok) : text.toUInt(&ok, 16);
        int count = 0;
        int possible = 0;
        QStringList rows;
        for (const auto &map : parser.characteristics()) {
            if (map.type != "MAP" && map.type != "CURVE" && map.type != "VAL_BLK" && map.type != "VALUE")
                continue;
            ++count;
            const qint64 offset = qint64(map.rawAddress) - base;
            const bool fits = ok && offset >= 0 && offset + qMax(1, map.dataLength) <= romSize;
            if (fits) ++possible;
            if (rows.size() < 3 && ok)
                rows.append(tr("%1: ECU %2 → %3")
                    .arg(map.name, address(map.rawAddress), fits ? address(uint32_t(offset)) : tr("outside the ROM")));
        }
        if (possible > 0) selected = base;
        preview->setText(ok ? tr("%1 of %2 map addresses are within the ROM. Compare these example offsets before continuing.\n%3")
                             .arg(possible).arg(count).arg(rows.join(QLatin1Char('\n')))
                           : tr("Enter a valid 32-bit hexadecimal base address."));
        confirmed->setEnabled(selected.has_value());
        useBase->setEnabled(false);
    };
    connect(choice, &QComboBox::currentIndexChanged, &dialog, refresh);
    connect(baseText, &QLineEdit::textChanged, &dialog, refresh);
    connect(confirmed, &QCheckBox::toggled, &dialog,
            [&](bool checked) { useBase->setEnabled(checked && selected.has_value()); });
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
    refresh();
    return dialog.exec() == QDialog::Accepted ? selected : std::nullopt;
}

// ── Construction ──────────────────────────────────────────────────────────────
A2LImportDialog::A2LImportDialog(const QVector<MapInfo>  &maps,
                                 const QVector<A2LGroup> &groups,
                                 uint32_t                 baseAddress,
                                 QWidget                 *parent,
                                 bool                      verifiedSourceBase)
    : QDialog(parent), m_maps(maps), m_groups(groups)
{
    setWindowTitle(tr("Import A2L – Select Maps"));
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    resize(820, 560);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceS);

    const QString sourceText = verifiedSourceBase
            ? tr("The base comes from the original Intel HEX or S-record file and matches this project's baseline. Select the definitions to preview.")
            : tr("Check the groups or individual calibration maps you want to import.");
    const QString baseText = tr("%1 maps found · base address 0x%2")
        .arg(maps.size()).arg(QString::number(baseAddress, 16).toUpper());
    auto *heading = UI::makeDialogIntro(windowTitle(), sourceText + QLatin1Char('\n') + baseText, this);
    UI::setFieldHelp(heading, tr("A2L describes calibration maps. The base address helps RX14 match description-file addresses to the ROM."));
    root->addWidget(heading);

    auto *toolbar = UI::makeCard();
    auto *filterRow = new QHBoxLayout(toolbar);
    filterRow->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    filterRow->setSpacing(Theme::spaceS);
    auto *filterLabel = new QLabel(tr("Filter:"));
    filterRow->addWidget(filterLabel);
    m_searchBox = new QLineEdit();
    m_searchBox->setObjectName(QStringLiteral("a2lSearch"));
    m_searchBox->setPlaceholderText(tr("Type to filter by name or description…"));
    m_searchBox->setClearButtonEnabled(true);
    filterLabel->setBuddy(m_searchBox);
    filterRow->addWidget(m_searchBox, 1);

    // ── Tree ──────────────────────────────────────────────────────────
    m_tree = new QTreeWidget();
    m_tree->setObjectName(QStringLiteral("a2lDefinitions"));
    m_tree->setColumnCount(kColCount);
    m_tree->setHeaderLabels({tr("Name"), tr("Type"), tr("Address"), tr("Size"), tr("Description")});
    m_tree->setRootIsDecorated(true);
    m_tree->setAlternatingRowColors(true);
    m_tree->setUniformRowHeights(true);
    m_tree->setIndentation(17);
    Theme::setLocalStyleSheet(m_tree,
        "QTreeWidget { alternate-background-color:${uiPanel}; }"
        "QTreeWidget::item { min-height:24px; }");
    m_tree->setAnimated(true);
    m_tree->setExpandsOnDoubleClick(false);
    m_tree->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_tree->setSortingEnabled(false); // keep group order
    m_tree->header()->setStretchLastSection(true);
    m_tree->header()->setSectionResizeMode(QHeaderView::Interactive);
    m_tree->setColumnWidth(ColName,    310);
    m_tree->setColumnWidth(ColType,     82);
    m_tree->setColumnWidth(ColAddress, 102);
    m_tree->setColumnWidth(ColSize,     74);

    // Bulk selection shares the toolbar with the filter.
    auto *btnAll    = new QPushButton(tr("Select All"));
    auto *btnNone   = new QPushButton(tr("Select None"));
    auto *btnInvert = new QPushButton(tr("Invert"));
    UI::setFieldHelp(btnInvert, tr("Select every map that is unchecked and clear every map that is checked."));
    filterRow->addSpacing(Theme::spaceS);
    filterRow->addWidget(btnAll);
    filterRow->addWidget(btnNone);
    filterRow->addWidget(btnInvert);
    root->addWidget(toolbar);
    root->addWidget(m_tree, 1);
    buildTree();

    // ── OK / Cancel ───────────────────────────────────────────────────
    auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    m_okButton = bb->button(QDialogButtonBox::Ok);
    m_okButton->setText(tr("Import Selected"));
    m_okButton->setObjectName("primary");
    auto *footerPanel = UI::makeCard();
    auto *footer = new QHBoxLayout(footerPanel);
    footer->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    m_countLabel = new QLabel();
    m_countLabel->setProperty("dialogRole", "help");
    m_countLabel->setWordWrap(true);
    footer->addWidget(m_countLabel);
    footer->addStretch(1);
    footer->addWidget(bb);
    root->addWidget(footerPanel);

    // ── Connections ───────────────────────────────────────────────────
    connect(btnAll,  &QPushButton::clicked, this, [this]() { selectAll(true);  });
    connect(btnNone, &QPushButton::clicked, this, [this]() { selectAll(false); });
    connect(btnInvert, &QPushButton::clicked, this, [this]() {
        m_tree->blockSignals(true);
        QTreeWidgetItemIterator it(m_tree);
        while (*it) {
            auto *item = *it;
            if (item->childCount() == 0) {
                item->setCheckState(ColName,
                    item->checkState(ColName) == Qt::Checked
                    ? Qt::Unchecked : Qt::Checked);
            }
            ++it;
        }
        m_tree->blockSignals(false);
        refreshAllGroupStates();
        updateCount();
    });

    connect(m_tree, &QTreeWidget::itemChanged,
            this,   &A2LImportDialog::onItemChanged);

    connect(m_searchBox, &QLineEdit::textChanged,
            this,        &A2LImportDialog::applyFilter);

    connect(bb, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);

    updateCount();

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/A2LImportDialog").toByteArray());
}

void A2LImportDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/A2LImportDialog", saveGeometry());
    QDialog::closeEvent(event);
}

// ── Tree building ─────────────────────────────────────────────────────────────

void A2LImportDialog::buildTree()
{
    // Map from characteristic name → index in m_maps
    QMap<QString, int> mapIdx;
    for (int i = 0; i < m_maps.size(); i++)
        mapIdx[m_maps[i].name] = i;

    // Map from group name → index in m_groups
    QMap<QString, int> groupIdx;
    for (int i = 0; i < m_groups.size(); i++)
        groupIdx[m_groups[i].name] = i;

    // Find root groups: those not referenced as a sub-group by any other group
    QSet<QString> referencedAsSub;
    for (const auto &g : m_groups)
        for (const auto &s : g.subGroups)
            referencedAsSub.insert(s);

    QSet<QString> placed; // characteristic names already added

    if (!m_groups.isEmpty()) {
        // Add root groups (and recursively their sub-groups)
        for (const auto &g : m_groups) {
            if (!referencedAsSub.contains(g.name))
                addGroupNode(nullptr, g.name, groupIdx, mapIdx, placed);
        }
    }

    // Maps not placed in any group → "(Ungrouped)" folder
    QVector<int> ungrouped;
    for (int i = 0; i < m_maps.size(); i++)
        if (!placed.contains(m_maps[i].name))
            ungrouped.append(i);

    if (!ungrouped.isEmpty()) {
        auto *ug = new QTreeWidgetItem(m_tree);
        ug->setText(ColName, m_groups.isEmpty()
                    ? tr("All Maps  (%1)").arg(ungrouped.size())
                    : tr("(Ungrouped)  (%1)").arg(ungrouped.size()));
        ug->setCheckState(ColName, Qt::Checked);
        ug->setFlags(ug->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        ug->setExpanded(true);
        QFont f = ug->font(ColName);
        f.setBold(true);
        ug->setFont(ColName, f);
        for (int idx : ungrouped)
            addMapLeaf(ug, idx);
    }
}

void A2LImportDialog::addGroupNode(QTreeWidgetItem          *parent,
                                   const QString            &groupName,
                                   const QMap<QString, int> &groupIdx,
                                   const QMap<QString, int> &mapIdx,
                                   QSet<QString>            &placed)
{
    if (!groupIdx.contains(groupName)) return;
    const A2LGroup &g = m_groups[groupIdx[groupName]];

    // Count how many maps will actually be in this node (for label)
    // (do a quick count first)
    int mapCount = 0;
    for (const auto &cn : g.characteristics)
        if (mapIdx.contains(cn) && !placed.contains(cn)) mapCount++;

    auto makeGroupItem = [&](QTreeWidgetItem *p) -> QTreeWidgetItem * {
        auto *item = p ? new QTreeWidgetItem(p) : new QTreeWidgetItem(m_tree);
        QString label = g.description.isEmpty()
                        ? g.name
                        : QString("%1  –  %2").arg(g.name, g.description);
        item->setText(ColName, label);
        item->setCheckState(ColName, Qt::Checked);
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
        item->setExpanded(true);
        QFont f = item->font(ColName);
        f.setBold(true);
        item->setFont(ColName, f);
        return item;
    };

    auto *groupItem = makeGroupItem(parent);

    // Recurse into sub-groups first
    for (const auto &sub : g.subGroups)
        addGroupNode(groupItem, sub, groupIdx, mapIdx, placed);

    // Then add this group's own characteristics
    for (const auto &cn : g.characteristics) {
        if (!mapIdx.contains(cn) || placed.contains(cn)) continue;
        placed.insert(cn);
        addMapLeaf(groupItem, mapIdx[cn]);
    }

    // Update label with actual count; drop groups that ended up empty —
    // childless group items would otherwise be indistinguishable from map leaves
    int actual = groupItem->childCount();
    if (actual == 0) {
        if (parent) parent->removeChild(groupItem);
        else        m_tree->takeTopLevelItem(m_tree->indexOfTopLevelItem(groupItem));
        delete groupItem;
        return;
    }
    groupItem->setText(ColName,
        (g.description.isEmpty()
             ? g.name
             : QString("%1  –  %2").arg(g.name, g.description))
        + QString("   (%1)").arg(actual));
}

void A2LImportDialog::addMapLeaf(QTreeWidgetItem *parent, int idx)
{
    const MapInfo &m = m_maps[idx];
    auto *item = new QTreeWidgetItem(parent);
    item->setFlags(item->flags() | Qt::ItemIsUserCheckable | Qt::ItemIsEnabled);
    item->setCheckState(ColName, Qt::Checked);
    item->setText(ColName,    m.name);
    QString type = m.type;
    if (m.type == QStringLiteral("MAP")) type = tr("Table");
    else if (m.type == QStringLiteral("CURVE")) type = tr("Curve");
    else if (m.type == QStringLiteral("VALUE")) type = tr("Single value");
    else if (m.type == QStringLiteral("VAL_BLK")) type = tr("Value block");
    item->setText(ColType, type);
    item->setToolTip(ColType, m.type);
    item->setText(ColAddress, QString("0x%1").arg(m.address, 0, 16).toUpper());
    item->setText(ColSize,    QString::number(m.length) + " B");
    item->setText(ColDesc,    m.description);
    item->setData(ColName, Qt::UserRole, idx);
    item->setToolTip(ColName, m.description.isEmpty() ? m.name : m.description);

    item->setFont(ColAddress, UI::fixedFont(9));
    item->setTextAlignment(ColAddress, Qt::AlignRight | Qt::AlignVCenter);
    item->setTextAlignment(ColSize,    Qt::AlignRight | Qt::AlignVCenter);
}

// ── Check-state logic ─────────────────────────────────────────────────────────

void A2LImportDialog::onItemChanged(QTreeWidgetItem *item, int col)
{
    if (col != ColName) return;
    m_tree->blockSignals(true);

    if (item->childCount() > 0) {
        // Group toggled → cascade to all leaf descendants
        cascadeDown(item, item->checkState(ColName));
        // Update ancestors above this group
        refreshAncestors(item);
    } else {
        // Leaf toggled → update all ancestors
        refreshAncestors(item);
    }

    m_tree->blockSignals(false);
    updateCount();
}

void A2LImportDialog::cascadeDown(QTreeWidgetItem *item, Qt::CheckState state)
{
    // Don't cascade PartiallyChecked down — only Checked / Unchecked
    if (state == Qt::PartiallyChecked) return;
    for (int i = 0; i < item->childCount(); i++) {
        auto *child = item->child(i);
        child->setCheckState(ColName, state);
        if (child->childCount() > 0)
            cascadeDown(child, state);
    }
}

void A2LImportDialog::refreshAncestors(QTreeWidgetItem *item)
{
    auto *p = item ? item->parent() : nullptr;
    while (p) {
        p->setCheckState(ColName, childrenState(p));
        p = p->parent();
    }
}

void A2LImportDialog::refreshAllGroupStates()
{
    m_tree->blockSignals(true);
    QTreeWidgetItemIterator it(m_tree);
    while (*it) {
        auto *item = *it;
        if (item->childCount() > 0)
            item->setCheckState(ColName, childrenState(item));
        ++it;
    }
    m_tree->blockSignals(false);
}

Qt::CheckState A2LImportDialog::childrenState(QTreeWidgetItem *group) const
{
    // Count ALL leaf nodes — check state is independent of filter visibility
    int checked = 0, unchecked = 0, total = 0;

    std::function<void(QTreeWidgetItem*)> count = [&](QTreeWidgetItem *node) {
        for (int i = 0; i < node->childCount(); i++) {
            auto *child = node->child(i);
            if (child->childCount() > 0) {
                count(child);
            } else {
                total++;
                if      (child->checkState(ColName) == Qt::Checked)   checked++;
                else if (child->checkState(ColName) == Qt::Unchecked)  unchecked++;
            }
        }
    };
    count(group);

    if (total == 0)              return Qt::Unchecked;
    if (checked == total)        return Qt::Checked;
    if (unchecked == total)      return Qt::Unchecked;
    return Qt::PartiallyChecked;
}

// ── Select All / None ─────────────────────────────────────────────────────────

void A2LImportDialog::selectAll(bool checked)
{
    // Applies to every map, including those hidden by the filter — the check
    // state (not visibility) decides what is imported, so "Select None" must
    // really mean none.
    m_tree->blockSignals(true);
    QTreeWidgetItemIterator it(m_tree);
    while (*it) {
        auto *item = *it;
        if (item->childCount() == 0)
            item->setCheckState(ColName, checked ? Qt::Checked : Qt::Unchecked);
        ++it;
    }
    m_tree->blockSignals(false);

    refreshAllGroupStates();
    updateCount();
}

// ── Filter ────────────────────────────────────────────────────────────────────

void A2LImportDialog::applyFilter(const QString &text)
{
    const QString q = text.trimmed().toLower();

    m_tree->blockSignals(true);

    // First pass: show/hide leaf items
    QTreeWidgetItemIterator it(m_tree);
    while (*it) {
        auto *item = *it;
        if (item->childCount() == 0) {
            bool visible = q.isEmpty()
                || item->text(ColName).toLower().contains(q)
                || item->text(ColDesc).toLower().contains(q);
            item->setHidden(!visible);
        }
        ++it;
    }

    // Second pass: hide groups that have no visible children
    for (int i = 0; i < m_tree->topLevelItemCount(); i++)
        refreshGroupVisibility(m_tree->topLevelItem(i));

    m_tree->blockSignals(false);

    // The filter only changes what is visible — check states (and therefore
    // the import set and count) are unaffected.
}

void A2LImportDialog::refreshGroupVisibility(QTreeWidgetItem *group)
{
    // Recurse into sub-groups first
    for (int i = 0; i < group->childCount(); i++) {
        auto *child = group->child(i);
        if (child->childCount() > 0)
            refreshGroupVisibility(child);
    }

    // A group is visible if at least one child is visible
    bool anyVisible = false;
    for (int i = 0; i < group->childCount(); i++) {
        if (!group->child(i)->isHidden()) { anyVisible = true; break; }
    }
    group->setHidden(!anyVisible);
}

// ── Count ─────────────────────────────────────────────────────────────────────

void A2LImportDialog::updateCount()
{
    int checked = 0, total = 0;
    QTreeWidgetItemIterator it(m_tree);
    while (*it) {
        auto *item = *it;
        if (item->childCount() == 0) {
            total++;
            if (item->checkState(ColName) == Qt::Checked) checked++;
        }
        ++it;
    }
    m_countLabel->setText(tr("%1 of %2 selected").arg(checked).arg(total));
    if (m_okButton) {
        m_okButton->setText(tr("Import Selected (%1)").arg(checked));
        m_okButton->setEnabled(checked > 0);
    }
}

// ── Result ────────────────────────────────────────────────────────────────────

QVector<MapInfo> A2LImportDialog::selectedMaps() const
{
    // Every checked map is imported, whether or not the filter currently
    // hides it — the count label and OK button always show the true total.
    QVector<MapInfo> result;
    QSet<int> added;
    QTreeWidgetItemIterator it(m_tree);
    while (*it) {
        auto *item = *it;
        if (item->childCount() == 0
            && item->checkState(ColName) == Qt::Checked)
        {
            const QVariant v = item->data(ColName, Qt::UserRole);
            const int idx = v.toInt();
            if (v.isValid() && idx >= 0 && idx < m_maps.size() && !added.contains(idx)) {
                result.append(m_maps[idx]);
                added.insert(idx);
            }
        }
        ++it;
    }
    return result;
}
