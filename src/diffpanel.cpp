/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "diffpanel.h"

#include "debug/DebugLog.h"
#include "project.h"

#include <QAbstractItemView>
#include <QBrush>
#include <QColor>
#include <QComboBox>
#include <QElapsedTimer>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QKeyEvent>
#include <QShowEvent>
#include <QLabel>
#include <QPushButton>
#include <QRadioButton>
#include <QSet>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QToolButton>
#include <QVBoxLayout>
#include <cstring>

namespace {

// ── Diff colour: red for B>A (positive delta), blue for B<A ────────────────
//
// First pass used a 5-level severity gradient (1-bit / small / medium / large
// / random) — user feedback: visually noisy, harder to scan than the WinOLS
// red/blue convention they're used to.  Two-colour mapping keeps the value
// columns immediately readable and matches the "I added 30 to this map"
// mental model better than a percentage bucket.
enum class DiffSign { Positive, Negative, Zero };

inline DiffSign classify(quint32 a, quint32 b, int wordSize, bool isSigned)
{
    if (a == b) return DiffSign::Zero;
    qint64 sa, sb;
    if (isSigned) {
        if      (wordSize == 1) { sa = static_cast<qint8>(a);  sb = static_cast<qint8>(b);  }
        else if (wordSize == 2) { sa = static_cast<qint16>(a); sb = static_cast<qint16>(b); }
        else                    { sa = static_cast<qint32>(a); sb = static_cast<qint32>(b); }
    } else {
        sa = static_cast<qint64>(a);
        sb = static_cast<qint64>(b);
    }
    return (sb > sa) ? DiffSign::Positive : DiffSign::Negative;
}

inline QColor colorFor(DiffSign s, bool lightTheme)
{
    switch (s) {
    case DiffSign::Positive: return QColor(lightTheme ? "#ad2d27" : "#ff9288");
    case DiffSign::Negative: return QColor(lightTheme ? "#185b96" : "#8ac2ff");
    case DiffSign::Zero:     break;
    }
    return AppConfig::instance().colors.uiText;
}

} // namespace

// ─────────────────────────────────────────────────────────────────────────────
//  ctor / UI
// ─────────────────────────────────────────────────────────────────────────────

DiffPanel::DiffPanel(QWidget *parent)
    : QWidget(parent)
{
    setFocusPolicy(Qt::StrongFocus);   // for keyPressEvent (arrow nudges)
    buildUi();
}

void DiffPanel::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(10, 10, 10, 10);
    root->setSpacing(7);

    root->addWidget(UI::makeDialogIntro(tr("Compare files"),
        tr("Compare the current ROM data from two open projects. Click a row to jump to that location in the files.")));

    auto *inputs = UI::makeCard();
    auto *inputLayout = new QVBoxLayout(inputs);
    inputLayout->setContentsMargins(10, 9, 10, 9);
    inputLayout->setSpacing(7);
    root->addWidget(inputs);

    auto *sources = new QGridLayout();
    sources->setColumnStretch(1, 1);
    const auto addSource = [sources, inputs](int row, const QString &name) {
        auto *label = new QLabel(name, inputs);
        auto *picker = new QComboBox(inputs);
        picker->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        picker->setMinimumContentsLength(8);
        picker->setAccessibleName(name);
        label->setBuddy(picker);
        sources->addWidget(label, row, 0);
        sources->addWidget(picker, row, 1);
        return picker;
    };
    m_pickA = addSource(0, tr("Reference A"));
    m_pickB = addSource(1, tr("Compare B"));
    inputLayout->addLayout(sources);

    const auto addSection = [inputLayout, inputs](const QString &title, QToolButton *&toggle) {
        toggle = new QToolButton(inputs);
        toggle->setText(title);
        toggle->setCheckable(true);
        toggle->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        toggle->setArrowType(Qt::RightArrow);
        toggle->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        inputLayout->addWidget(toggle);

        auto *body = new QWidget(inputs);
        auto *layout = new QVBoxLayout(body);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(5);
        body->hide();
        inputLayout->addWidget(body);
        QObject::connect(toggle, &QToolButton::toggled, body, [toggle, body](bool open) {
            toggle->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
            body->setVisible(open);
        });
        return layout;
    };
    QToolButton *alignmentToggle = nullptr;
    auto *alignment = addSection(tr("Align byte positions"), alignmentToggle);
    alignment->addWidget(UI::makeHelpLabel(tr(
        "An offset finds the matching bytes in B or the target when they start at a different position. Changing an offset only changes the comparison.")));

    // ── Row: B alignment (offset + nudges) ────────────────────────────
    //
    //   B offset:  [-256] [-16] [-1]  [   0   ]  [+1] [+16] [+256]   [Reset]
    //
    auto makeAlignRow = [this](const QString &label, QSpinBox *&spinOut,
                               bool forC) -> QWidget *
    {
        auto *holder = new QWidget();
        auto *lay = new QGridLayout(holder);
        lay->setContentsMargins(0, 0, 0, 0);
        lay->setSpacing(3);

        auto *lbl = new QLabel(label);
        lbl->setProperty("dialogRole", "help");
        lay->addWidget(lbl, 0, 0, 1, 3);

        auto makeBtn = [&](int column, int delta) {
            const QString step = (delta > 0 ? QStringLiteral("+") : QString()) + QString::number(delta);
            auto *b = new QPushButton(step);
            b->setObjectName("diffNudge");
            b->setFont(UI::fixedFont(8));
            b->setFocusPolicy(Qt::NoFocus);   // panel keeps focus for arrow keys
            b->setToolTip(tr("Adjust offset by %1 bytes").arg(step));
            b->setAccessibleName(b->toolTip());
            connect(b, &QPushButton::clicked, this,
                    [this, delta, forC]() { onNudge(delta, forC); });
            lay->addWidget(b, 1, column);
        };

        spinOut = new QSpinBox();
        spinOut->setRange(-0x7FFFFFF, 0x7FFFFFF);
        spinOut->setSingleStep(1);
        spinOut->setAlignment(Qt::AlignRight);
        spinOut->setFixedWidth(90);
        spinOut->setKeyboardTracking(false);
        spinOut->setAccessibleName(label);
        UI::setFieldHelp(spinOut, tr("The aligned position is the address in A plus this offset, in bytes."));
        lbl->setBuddy(spinOut);
        lay->addWidget(spinOut, 0, 3, 1, 3);

        makeBtn(0, -256);
        makeBtn(1, -16);
        makeBtn(2, -1);
        makeBtn(3, 1);
        makeBtn(4, 16);
        makeBtn(5, 256);
        return holder;
    };

    alignment->addWidget(makeAlignRow(tr("B offset:"), m_spinOffsetB, /*forC*/false));
    m_rowAlignC = makeAlignRow(tr("C offset:"), m_spinOffsetC, /*forC*/true);
    m_rowAlignC->hide();   // shown when a target C is picked
    alignment->addWidget(m_rowAlignC);

    connect(m_spinOffsetB, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &DiffPanel::onOffsetSpinBChanged);
    connect(m_spinOffsetC, QOverload<int>::of(&QSpinBox::valueChanged),
            this, &DiffPanel::onOffsetSpinCChanged);

    m_btnReset = new QPushButton(tr("Reset align"));
    m_btnReset->setFocusPolicy(Qt::NoFocus);
    m_btnReset->setToolTip(tr("Clear all alignment regions for this pair"));
    alignment->addWidget(m_btnReset, 0, Qt::AlignRight);

    QToolButton *copyToggle = nullptr;
    auto *copy = addSection(tr("Copy differences to a project"), copyToggle);
    const auto closeOtherSection = [](QToolButton *section, QToolButton *other) {
        QObject::connect(section, &QToolButton::toggled, other, [other](bool open) {
            if (open) other->setChecked(false);
        });
    };
    closeOtherSection(alignmentToggle, copyToggle);
    closeOtherSection(copyToggle, alignmentToggle);
    copy->addWidget(UI::makeHelpLabel(tr(
        "Copying changes the working ROM of the target project. You can undo the copy in that project.")));
    auto *rowC = new QHBoxLayout();
    rowC->setSpacing(4);
    auto *targetLabel = new QLabel(tr("Target C"));
    rowC->addWidget(targetLabel);
    m_pickC = new QComboBox();
    m_pickC->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_pickC->setMinimumContentsLength(9);
    m_pickC->setAccessibleName(tr("Target C"));
    targetLabel->setBuddy(m_pickC);
    UI::setFieldHelp(m_pickC, tr("The target receives bytes when you use the copy buttons."));
    rowC->addWidget(m_pickC, 1);
    copy->addLayout(rowC);
    auto *sourceRow = new QHBoxLayout();
    sourceRow->addWidget(new QLabel(tr("Source:")));
    m_srcA = new QRadioButton(tr("A"));
    m_srcB = new QRadioButton(tr("B"));
    m_srcA->setChecked(true);
    sourceRow->addWidget(m_srcA);
    sourceRow->addWidget(m_srcB);
    sourceRow->addStretch();
    copy->addLayout(sourceRow);

    // ── Row 3: Copy buttons ───────────────────────────────────────────
    auto *rowBtn = new QHBoxLayout();
    rowBtn->setSpacing(6);
    m_btnCopySel = UI::makePrimaryButton(tr("Write selected rows"));
    m_btnCopyAll = new QPushButton(tr("Write listed rows"));
    m_btnCopySel->setEnabled(false);
    m_btnCopyAll->setEnabled(false);
    rowBtn->addWidget(m_btnCopySel, 1);
    rowBtn->addWidget(m_btnCopyAll, 1);
    copy->addLayout(rowBtn);
    m_copyGuide = UI::makeHelpLabel({});
    copy->addWidget(m_copyGuide);

    // ── Severity legend ──────────────────────────────────────────────
    auto *legend = new QLabel();
    legend->setWordWrap(true);
    const auto updateLegend = [legend] {
        const bool lightTheme = AppConfig::instance().colors.uiBg.lightness() > 128;
        legend->setText(tr("Δ = B − A · <span style='color:%1;'>+ B is higher</span> · <span style='color:%2;'>− B is lower</span>")
            .arg(colorFor(DiffSign::Positive, lightTheme).name(),
                 colorFor(DiffSign::Negative, lightTheme).name()));
    };
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, legend, updateLegend);
    updateLegend();
    UI::setFieldHelp(legend, tr("A plus sign means B has the higher value at that location. A minus sign means B has the lower value."));
    root->addWidget(legend);

    // ── Summary label ─────────────────────────────────────────────────
    m_summary = new QLabel(tr("Open two projects, then choose them above to compare their ROM data."));
    m_summary->setProperty("dialogRole", "help");
    m_summary->setWordWrap(true);
    root->addWidget(m_summary);

    // ── Diff table ────────────────────────────────────────────────────
    m_table = new QTableWidget(0, 4);
    m_table->setFont(UI::fixedFont(9));
    const QString address = tr("Address");
    m_table->setHorizontalHeaderLabels(
        QStringList() << address << tr("A") << tr("B") << tr("Δ"));
    m_table->horizontalHeaderItem(0)->setToolTip(tr("Location in reference A. B and the target use their aligned locations."));
    m_table->horizontalHeaderItem(3)->setToolTip(legend->toolTip());
    m_table->setAccessibleName(tr("Differences by address"));
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(24);
    auto *tableHeader = m_table->horizontalHeader();
    tableHeader->setStretchLastSection(true);
    tableHeader->setMinimumSectionSize(tableHeader->fontMetrics().horizontalAdvance(address) + 20);
    tableHeader->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    tableHeader->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    tableHeader->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->setAlternatingRowColors(true);
    Theme::setLocalStyleSheet(m_table,
        "QTableWidget { alternate-background-color:${uiPanel}; }"
        "QHeaderView::section { padding-left:5px; padding-right:5px; }");
    m_table->setShowGrid(false);
    root->addWidget(m_table, 1);

    // ── Wiring ────────────────────────────────────────────────────────
    connect(m_pickA, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DiffPanel::onPickerChanged);
    connect(m_pickB, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DiffPanel::onPickerChanged);
    connect(m_pickC, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &DiffPanel::onPickerChanged);
    connect(m_srcA, &QRadioButton::toggled,
            this, &DiffPanel::onPickerChanged);
    connect(m_btnCopySel, &QPushButton::clicked,
            this, &DiffPanel::onCopyClicked);
    connect(m_btnCopyAll, &QPushButton::clicked, this, [this]() {
        doCopy(false);
    });
    connect(m_btnReset, &QPushButton::clicked, this, &DiffPanel::onResetAlignment);
    connect(m_table, &QTableWidget::itemSelectionChanged,
            this, &DiffPanel::onSelectionChanged);
    connect(m_srcA, &QRadioButton::toggled, this, &DiffPanel::onSelectionChanged);
    connect(m_table, &QTableWidget::cellClicked,
            this, &DiffPanel::onTableActivated);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Public API
// ─────────────────────────────────────────────────────────────────────────────

void DiffPanel::setProjects(const QVector<Project *> &projects)
{
    // Drop alignment entries whose A or B project no longer exists — keeps
    // m_alignments from leaking memory across many open/close cycles.
    QSet<Project *> live;
    for (auto *p : projects) live.insert(p);
    for (auto it = m_alignments.begin(); it != m_alignments.end(); ) {
        if (!live.contains(it.key().first) || !live.contains(it.key().second))
            it = m_alignments.erase(it);
        else
            ++it;
    }

    m_projects = projects;
    rebuildPickers();
    syncOffsetSpinsFromMap();
    recompute();
    // Comparison overlays in waveform / hex depend on the currently picked
    // pair AND on every byte of both ROMs — anything that calls setProjects
    // (project opens/closes, data edits) must also refresh those overlays
    // so the user keeps seeing live colour feedback.
    emit alignmentChanged();
}

void DiffPanel::setActiveProject(Project *p)
{
    m_active = p;
    if (!m_pickA->count() || !projectFromCombo(m_pickA))
        rebuildPickers();
}

void DiffPanel::setDisplayParams(int dataSize, ByteOrder bo,
                                 int displayFmt, bool isSigned)
{
    if (dataSize    == m_dataSize
        && bo       == m_byteOrder
        && displayFmt == m_displayFmt
        && isSigned == m_isSigned) {
        return;
    }
    m_dataSize   = dataSize;
    m_byteOrder  = bo;
    m_displayFmt = displayFmt;
    m_isSigned   = isSigned;
    recompute();
}

Project *DiffPanel::projectA() const { return projectFromCombo(m_pickA); }
Project *DiffPanel::projectB() const { return projectFromCombo(m_pickB); }
Project *DiffPanel::projectC() const { return projectFromCombo(m_pickC); }

qint64 DiffPanel::mapAtoB(qint64 addrA) const
{
    auto it = m_alignments.constFind(makePairKey());
    if (it == m_alignments.constEnd() || it->isEmpty()) return addrA;
    qint64 r = it->mapAtoB(addrA);
    return r >= 0 ? r : addrA;
}

qint64 DiffPanel::mapAtoC(qint64 addrA) const
{
    auto it = m_alignments.constFind(makePairKey());
    if (it == m_alignments.constEnd() || it->isEmpty()) return addrA;
    qint64 r = it->mapAtoC(addrA);
    return r >= 0 ? r : addrA;
}

qint64 DiffPanel::globalDeltaToA(Project *p) const
{
    if (!p) return -1;
    if (p == projectA()) return 0;
    auto it = m_alignments.constFind(makePairKey());
    if (it == m_alignments.constEnd() || !it->isGlobal()) return -1;
    if (p == projectB()) return it->globalDeltaB();
    if (p == projectC()) return it->globalDeltaC();
    return -1;
}

qint64 DiffPanel::translate(Project *fromProj, qint64 fromAddr,
                            Project *toProj) const
{
    if (!fromProj || !toProj) return -1;
    if (fromProj == toProj) return fromAddr;
    qint64 fromDelta = globalDeltaToA(fromProj);
    qint64 toDelta   = globalDeltaToA(toProj);
    if (fromDelta < 0 || toDelta < 0) return -1;
    // fromAddr in fromProj corresponds to (fromAddr - fromDelta) in A.
    // That A-address corresponds to (A + toDelta) in toProj.
    return fromAddr - fromDelta + toDelta;
}

// ─────────────────────────────────────────────────────────────────────────────
//  Pickers
// ─────────────────────────────────────────────────────────────────────────────

Project *DiffPanel::projectFromCombo(QComboBox *cb) const
{
    if (!cb) return nullptr;
    const int idx = cb->currentIndex();
    if (idx < 0) return nullptr;
    const auto v = cb->itemData(idx);
    return reinterpret_cast<Project *>(v.value<quintptr>());
}

void DiffPanel::rebuildPickers()
{
    auto fillCombo = [this](QComboBox *cb, bool allowNone) {
        Project *prev = projectFromCombo(cb);
        QSignalBlocker blk(cb);
        cb->clear();
        if (allowNone)
            cb->addItem(tr("— none —"), QVariant::fromValue<quintptr>(0));
        int wantedIdx = -1;
        for (int i = 0; i < m_projects.size(); ++i) {
            Project *p = m_projects[i];
            if (!p) continue;
            QString label = p->name;
            if (label.isEmpty()) label = QFileInfo(p->filePath).completeBaseName();
            cb->addItem(label, QVariant::fromValue<quintptr>(reinterpret_cast<quintptr>(p)));
            cb->setItemData(cb->count() - 1, p->filePath.isEmpty() ? label
                : label + QLatin1Char('\n') + p->filePath, Qt::ToolTipRole);
            if (p == prev) wantedIdx = cb->count() - 1;
        }
        if (wantedIdx >= 0) cb->setCurrentIndex(wantedIdx);
    };

    fillCombo(m_pickA, /*allowNone*/false);
    fillCombo(m_pickB, /*allowNone*/false);
    fillCombo(m_pickC, /*allowNone*/true);

    if (!projectA() && m_pickA->count() > 0) {
        QSignalBlocker blk(m_pickA);
        int idx = 0;
        for (int i = 0; i < m_pickA->count(); ++i) {
            auto *p = reinterpret_cast<Project *>(m_pickA->itemData(i).value<quintptr>());
            if (p == m_active) { idx = i; break; }
        }
        m_pickA->setCurrentIndex(idx);
    }
    if (m_pickB->count() > 1 && projectFromCombo(m_pickB) == projectA()) {
        QSignalBlocker blk(m_pickB);
        for (int i = 0; i < m_pickB->count(); ++i) {
            auto *p = reinterpret_cast<Project *>(m_pickB->itemData(i).value<quintptr>());
            if (p && p != projectA()) { m_pickB->setCurrentIndex(i); break; }
        }
    }
    updatePickerLabels();
}

void DiffPanel::updatePickerLabels()
{
    m_rowAlignC->setVisible(projectC() != nullptr);
    for (auto *picker : {m_pickA, m_pickB, m_pickC}) {
        QString tooltip = picker->currentData(Qt::ToolTipRole).toString();
        const QString help = picker->accessibleDescription();
        if (!help.isEmpty()) {
            if (!tooltip.isEmpty()) tooltip.append(QLatin1Char('\n'));
            tooltip.append(help);
        }
        picker->setToolTip(tooltip.isEmpty() ? picker->accessibleName() : tooltip);
    }
}

void DiffPanel::onPickerChanged()
{
    updatePickerLabels();
    syncOffsetSpinsFromMap();
    recompute();
    // The pair (A, B) just changed — MainWindow has to refresh both
    // comparison-data overlays and any sync-driven scroll alignment.
    emit alignmentChanged();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Alignment
// ─────────────────────────────────────────────────────────────────────────────

DiffPanel::PairKey DiffPanel::makePairKey() const
{
    return qMakePair(projectA(), projectB());
}

AlignmentMap *DiffPanel::currentMap()
{
    Project *a = projectA();
    Project *b = projectB();
    if (!a || !b || a == b) return nullptr;
    PairKey k = qMakePair(a, b);
    auto it = m_alignments.find(k);
    if (it == m_alignments.end())
        it = m_alignments.insert(k, AlignmentMap{});
    return &it.value();
}

void DiffPanel::ensureGlobalRegion()
{
    AlignmentMap *m = currentMap();
    if (!m) return;
    if (!m->isEmpty()) return;
    Project *a = projectA();
    Project *b = projectB();
    if (!a || !b) return;
    const qint64 sz = qMin<qint64>(a->currentData.size(), b->currentData.size());
    m->setGlobal(0, 0, sz);
}

void DiffPanel::syncOffsetSpinsFromMap()
{
    QSignalBlocker blkB(m_spinOffsetB);
    QSignalBlocker blkC(m_spinOffsetC);
    AlignmentMap *m = currentMap();
    if (!m || !m->isGlobal()) {
        m_spinOffsetB->setValue(0);
        m_spinOffsetC->setValue(0);
        return;
    }
    m_spinOffsetB->setValue(static_cast<int>(m->globalDeltaB()));
    m_spinOffsetC->setValue(static_cast<int>(m->globalDeltaC()));
}

void DiffPanel::onOffsetSpinBChanged(int v)
{
    ensureGlobalRegion();
    AlignmentMap *m = currentMap();
    if (!m || !m->isGlobal()) return;
    AlignRegion r = m->regions()[0];
    r.deltaB = v;
    m->replaceRegion(0, r);
    recompute();
    emit alignmentChanged();   // MainWindow re-syncs B's view live
}

void DiffPanel::onOffsetSpinCChanged(int v)
{
    ensureGlobalRegion();
    AlignmentMap *m = currentMap();
    if (!m || !m->isGlobal()) return;
    AlignRegion r = m->regions()[0];
    r.deltaC = v;
    m->replaceRegion(0, r);
    recompute();
    emit alignmentChanged();
}

void DiffPanel::onNudge(int delta, bool forC)
{
    if (forC) m_spinOffsetC->setValue(m_spinOffsetC->value() + delta);
    else      m_spinOffsetB->setValue(m_spinOffsetB->value() + delta);
}

void DiffPanel::onResetAlignment()
{
    AlignmentMap *m = currentMap();
    if (!m) return;
    m->clear();
    syncOffsetSpinsFromMap();
    recompute();
    emit alignmentChanged();
}

void DiffPanel::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    if (m_recomputePending)
        recompute();
}

void DiffPanel::keyPressEvent(QKeyEvent *e)
{
    // Arrow keys nudge B's offset (the typical case).  Hold Shift for C.
    const bool forC = (e->modifiers() & Qt::ShiftModifier);
    int step = 1;
    if (e->modifiers() & Qt::ControlModifier) step = 16;
    if (e->modifiers() & (Qt::AltModifier))   step = 256;

    switch (e->key()) {
    case Qt::Key_Left:  onNudge(-step, forC); e->accept(); return;
    case Qt::Key_Right: onNudge(+step, forC); e->accept(); return;
    default: break;
    }
    QWidget::keyPressEvent(e);
}

// ─────────────────────────────────────────────────────────────────────────────
//  Diff computation
// ─────────────────────────────────────────────────────────────────────────────

quint32 DiffPanel::readWord(const QByteArray &d, qint64 addr) const
{
    const int sz = wordSize();
    quint32 v = 0;
    if (m_byteOrder == ByteOrder::BigEndian) {
        for (int i = 0; i < sz; ++i)
            v = (v << 8) | static_cast<quint8>(d[addr + i]);
    } else {
        for (int i = sz - 1; i >= 0; --i)
            v = (v << 8) | static_cast<quint8>(d[addr + i]);
    }
    return v;
}

QString DiffPanel::formatAddr(qint64 addr) const
{
    return QString("0x%1").arg(addr, 8, 16, QChar('0')).toUpper().replace("0X", "0x");
}

QString DiffPanel::formatWord(quint32 v) const
{
    const int sz = wordSize();
    if (m_displayFmt == 1) {
        return QString("0x%1").arg(v, sz * 2, 16, QChar('0')).toUpper().replace("0X", "0x");
    }
    if (m_displayFmt == 2) {
        return QString("0b%1").arg(v, sz * 8, 2, QChar('0'));
    }
    if (m_isSigned) {
        qint32 sv = (sz == 1) ? static_cast<qint8>(v)
                : (sz == 2)   ? static_cast<qint16>(v)
                              : static_cast<qint32>(v);
        return QString::number(sv);
    }
    return QString::number(v);
}

QString DiffPanel::formatDelta(quint32 a, quint32 b) const
{
    const int sz = wordSize();
    auto signedOrRaw = [sz, this](quint32 v) -> qint64 {
        if (!m_isSigned) return static_cast<qint64>(v);
        if (sz == 1) return static_cast<qint8>(v);
        if (sz == 2) return static_cast<qint16>(v);
        return static_cast<qint32>(v);
    };
    qint64 sa = signedOrRaw(a);
    qint64 sb = signedOrRaw(b);
    qint64 d = sb - sa;
    return (d > 0 ? "+" : "") + QString::number(d);
}

void DiffPanel::recompute()
{
    // Defer expensive work while the panel is hidden.  Project list changes
    // (open / close / save / data edits) all funnel through here, and a full
    // byte-scan of two multi-MB ROMs blocks the UI thread for seconds.  When
    // the user actually shows the panel, showEvent() picks up m_recomputePending
    // and runs us once.
    if (!isVisible()) {
        m_recomputePending = true;
        return;
    }
    m_recomputePending = false;

    m_table->setRowCount(0);
    onSelectionChanged();

    Project *a = projectA();
    Project *b = projectB();

    if (!a || !b || a == b) {
        m_summary->setText(m_pickB->count() < 2
            ? tr("Open two projects, then choose them above to compare their ROM data.")
            : tr("Choose a different project for A and B."));
        return;
    }

    const QByteArray &da = a->currentData;
    const QByteArray &db = b->currentData;
    if (da.isEmpty() || db.isEmpty()) {
        m_summary->setText(tr("Empty data — nothing to compare"));
        return;
    }

    // Use the alignment map: for each addrA in A, look up addrB in B.
    // If no alignment region exists yet, fabricate a global one with
    // delta=0 so the first compare "just works" without any setup.
    ensureGlobalRegion();
    AlignmentMap *amap = currentMap();
    if (!amap) {
        m_summary->setText(tr("No alignment available"));
        return;
    }

    QElapsedTimer __t; __t.start();

    // QTableWidget bogs down past ~50k rows (each row = 4 QTableWidgetItem
    // allocations + 4 model signals).  Two unrelated ROMs can produce
    // millions of byte-level diffs, which would freeze the UI for tens of
    // seconds.  Cap what we display; the summary line tells the user the
    // real total.
    constexpr int kMaxDisplayRows = 50000;

    const int sz = wordSize();
    QVector<qint64>  diffAddrs;
    QVector<quint32> diffA, diffB;
    QVector<DiffSign> diffSign;
    diffAddrs.reserve(kMaxDisplayRows);
    diffA.reserve(kMaxDisplayRows);
    diffB.reserve(kMaxDisplayRows);
    diffSign.reserve(kMaxDisplayRows);

    // Total scan: counts every diff even past the display cap, so the
    // summary line shows the full picture.
    qint64 totalDiffs = 0;
    bool hasComparableValues = false;
    bool capped = false;

    for (const AlignRegion &reg : amap->regions()) {
        const qint64 aStart = reg.rangeAStart;
        const qint64 aEnd   = qMin<qint64>(reg.rangeAStart + reg.length, da.size());
        for (qint64 ai = aStart; ai + sz <= aEnd; ai += sz) {
            const qint64 bi = ai + reg.deltaB;
            if (bi < 0 || bi + sz > db.size()) continue;
            hasComparableValues = true;
            if (std::memcmp(da.constData() + ai, db.constData() + bi, sz) == 0)
                continue;
            ++totalDiffs;
            if (diffAddrs.size() >= kMaxDisplayRows) {
                capped = true;
                continue;
            }
            const quint32 va = readWord(da, ai);
            const quint32 vb = readWord(db, bi);
            diffAddrs.append(ai);
            diffA.append(va);
            diffB.append(vb);
            diffSign.append(classify(va, vb, sz, m_isSigned));
        }
    }
    const qint64 walkMs = __t.restart();

    m_table->setUpdatesEnabled(false);
    m_table->setRowCount(diffAddrs.size());
    const bool lightTheme = AppConfig::instance().colors.uiBg.lightness() > 128;
    for (int row = 0; row < diffAddrs.size(); ++row) {
        const qint64 addr = diffAddrs[row];
        const quint32 va = diffA[row];
        const quint32 vb = diffB[row];
        const QBrush fg(colorFor(diffSign[row], lightTheme));

        auto *iAddr = new QTableWidgetItem(formatAddr(addr));
        iAddr->setData(Qt::UserRole, QVariant::fromValue<qint64>(addr));
        iAddr->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);

        auto *iA = new QTableWidgetItem(formatWord(va));
        auto *iB = new QTableWidgetItem(formatWord(vb));
        auto *iD = new QTableWidgetItem(formatDelta(va, vb));
        iA->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        iB->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        iD->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

        iA->setForeground(fg);
        iB->setForeground(fg);
        iD->setForeground(fg);

        m_table->setItem(row, 0, iAddr);
        m_table->setItem(row, 1, iA);
        m_table->setItem(row, 2, iB);
        m_table->setItem(row, 3, iD);
    }
    m_table->setUpdatesEnabled(true);
    qCInfo(catFind) << "DiffPanel::recompute walk=" << walkMs
                    << "ms populate=" << __t.elapsed()
                    << "ms diffs=" << totalDiffs
                    << " shown=" << diffAddrs.size();

    if (!hasComparableValues) {
        m_summary->setText(tr("No complete values overlap at this offset and bit width. Check the alignment or bit width."));
    } else if (totalDiffs == 0) {
        m_summary->setText(tr("The compared values match in the aligned range."));
    } else {
        QString txt;
        if (capped) {
            txt = tr("%1 differences · first %2 listed · %3 bytes per value")
                      .arg(totalDiffs)
                      .arg(diffAddrs.size())
                      .arg(sz);
        } else {
            txt = tr("%1 differences · %2 bytes per value")
                      .arg(totalDiffs).arg(sz);
        }
        if (amap->isGlobal()
            && (amap->globalDeltaB() != 0 || amap->globalDeltaC() != 0)) {
            txt += tr("   ·   ΔB=%1, ΔC=%2")
                       .arg(amap->globalDeltaB()).arg(amap->globalDeltaC());
        } else if (!amap->isGlobal()) {
            txt += tr("   ·   %1 region(s)").arg(amap->regionCount());
        }
        m_summary->setText(txt);
    }

    onSelectionChanged();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Selection / clicks
// ─────────────────────────────────────────────────────────────────────────────

void DiffPanel::onSelectionChanged()
{
    Project *source = m_srcA->isChecked() ? projectA() : projectB();
    Project *target = projectC();
    const bool hasRows = m_table->rowCount() > 0;
    const bool hasSelection = m_table->selectionModel()->hasSelection();
    const bool canWrite = hasRows && source && target && target != source && !target->currentData.isEmpty();
    m_btnCopyAll->setEnabled(canWrite);
    m_btnCopySel->setEnabled(canWrite && hasSelection);

    QString guide;
    if (!target)
        guide = tr("Choose a target project to enable copying.");
    else if (target == source)
        guide = tr("Choose a different project for the source and the target.");
    else if (target->currentData.isEmpty())
        guide = tr("The selected target has no ROM data.");
    else if (!hasRows)
        guide = tr("Run a comparison with differences to enable copying.");
    else if (!hasSelection)
        guide = tr("Select rows in the table to write only those differences.");
    m_copyGuide->setText(guide);
    m_copyGuide->setVisible(!guide.isEmpty());
}

void DiffPanel::onTableActivated(int row, int /*col*/)
{
    auto *itm = m_table->item(row, 0);
    if (!itm) return;
    const qint64 addr = itm->data(Qt::UserRole).toLongLong();
    if (addr < 0) return;
    emit rowActivated(static_cast<quint32>(addr));
}

// ─────────────────────────────────────────────────────────────────────────────
//  Copy
// ─────────────────────────────────────────────────────────────────────────────

void DiffPanel::onCopyClicked()
{
    doCopy(true);
}

void DiffPanel::doCopy(bool selectedOnly)
{
    Project *src = m_srcA->isChecked() ? projectA() : projectB();
    Project *dst = projectC();
    if (!src || !dst || src == dst) return;
    if (src->currentData.isEmpty() || dst->currentData.isEmpty()) return;

    // Each diff row is keyed by an A-side address.  Translate it to the
    // src-side and dst-side addresses via the alignment map, so copying
    // works correctly even when src is B (which sits at a different
    // delta) or dst is C (independent delta).
    AlignmentMap *amap = currentMap();
    if (!amap) return;
    const bool srcIsB = (src == projectB());

    QVector<qint64> rowsA;
    if (selectedOnly) {
        const auto rows = m_table->selectionModel()->selectedRows(0);
        rowsA.reserve(rows.size());
        for (const QModelIndex &mi : rows) {
            auto *itm = m_table->item(mi.row(), 0);
            if (itm) rowsA.append(itm->data(Qt::UserRole).toLongLong());
        }
    } else {
        rowsA.reserve(m_table->rowCount());
        for (int r = 0; r < m_table->rowCount(); ++r) {
            auto *itm = m_table->item(r, 0);
            if (itm) rowsA.append(itm->data(Qt::UserRole).toLongLong());
        }
    }
    if (rowsA.isEmpty()) return;

    const int sz = wordSize();
    QVector<QPair<int, QByteArray>> patches;
    for (qint64 addrA : rowsA) {
        qint64 srcAddr = srcIsB ? amap->mapAtoB(addrA) : addrA;
        qint64 dstAddr = amap->mapAtoC(addrA);
        if (srcAddr < 0 || dstAddr < 0) continue;
        if (srcAddr + sz > src->currentData.size())  continue;
        if (dstAddr + sz > dst->currentData.size())  continue;
        const QByteArray bytes = src->currentData.mid(int(srcAddr), sz);
        patches.append({int(dstAddr), bytes});
    }
    if (patches.isEmpty()) return;

    dst->applyRomPatches(patches, selectedOnly ? tr("Apply selected diffs (%1 items)").arg(patches.size())
                                               : tr("Apply all diffs (%1 items)").arg(patches.size()));
    emit copyApplied(dst, patches.size());

    if (dst == projectA() || dst == projectB())
        recompute();
}
