/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "hexcomparedlg.h"
#include "hexwidget.h"
#include "project.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSplitter>
#include <QTimer>
#include <QVBoxLayout>
#include <utility>

HexCompareDlg::HexCompareDlg(const QList<Project *> &projects,
                             Project *initialLeft,
                             QWidget *parent,
                             Project *initialRight)
    : QDialog(parent)
{
    setWindowTitle(tr("Compare hex — side by side (read-only)"));
    setMinimumSize(790, 600);
    resize(1100, 650);

    m_projects.reserve(projects.size());
    for (Project *p : projects) m_projects.append(p);

    // Defaults: caller-provided pair if both given, otherwise active on
    // the left and the first different project on the right.
    if (initialLeft) m_left = initialLeft;
    else if (!m_projects.isEmpty()) m_left = m_projects.first();

    if (initialRight && initialRight != initialLeft) {
        m_right = initialRight;
    } else {
        for (const auto &p : m_projects) {
            if (p && p != m_left) { m_right = p; break; }
        }
    }
    if (!m_right && m_projects.size() >= 1) m_right = m_left;

    buildUi();
    rebindPanes();
}

void HexCompareDlg::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(8, 8, 8, 8);
    root->setSpacing(6);

    // ── Top row: project pickers ──
    auto *pickers = new QHBoxLayout();
    pickers->setSpacing(8);

    m_cboLeft  = new QComboBox();
    m_cboRight = new QComboBox();
    for (auto *picker : {m_cboLeft, m_cboRight}) {
        picker->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
        picker->setMinimumContentsLength(12);
    }
    int idxL = 0, idxR = 0;
    for (int i = 0; i < m_projects.size(); ++i) {
        Project *p = m_projects[i].data();
        if (!p) continue;
        const QString label = p->name.isEmpty()
            ? (p->filePath.isEmpty() ? tr("(unnamed)")
                                     : QFileInfo(p->filePath).fileName())
            : p->name;
        m_cboLeft ->addItem(label, QVariant(i));
        m_cboRight->addItem(label, QVariant(i));
        const QString details = p->filePath.isEmpty() ? label : label + QLatin1Char('\n') + p->filePath;
        for (auto *picker : {m_cboLeft, m_cboRight})
            picker->setItemData(picker->count() - 1, details, Qt::ToolTipRole);
        if (p == m_left)  idxL = m_cboLeft ->count() - 1;
        if (p == m_right) idxR = m_cboRight->count() - 1;
    }
    m_cboLeft ->setCurrentIndex(idxL);
    m_cboRight->setCurrentIndex(idxR);

    auto *lblL = new QLabel(tr("Left:"));
    auto *lblR = new QLabel(tr("Right:"));
    pickers->addWidget(lblL);
    pickers->addWidget(m_cboLeft, 1);
    pickers->addSpacing(20);
    pickers->addWidget(lblR);
    pickers->addWidget(m_cboRight, 1);
    root->addLayout(pickers);

    // ── Cluster nav toolbar ──
    auto *nav = new QHBoxLayout();
    nav->setSpacing(4);
    m_clusterLbl = new QLabel();
    m_clusterLbl->setWordWrap(true);
    m_clusterLbl->setStyleSheet(QStringLiteral("color:#c9d1d9; font-weight:600;"));
    m_firstButton = new QPushButton(QStringLiteral("⏮"));
    m_prevButton = new QPushButton(QStringLiteral("◀"));
    m_nextButton = new QPushButton(QStringLiteral("▶"));
    m_lastButton = new QPushButton(QStringLiteral("⏭"));
    for (auto *b : {m_firstButton, m_prevButton, m_nextButton, m_lastButton})
        b->setMaximumWidth(36);
    m_firstButton->setToolTip(tr("Jump to first difference cluster"));
    m_prevButton->setToolTip(tr("Previous cluster"));
    m_nextButton->setToolTip(tr("Next cluster"));
    m_lastButton->setToolTip(tr("Jump to last cluster"));
    nav->addWidget(new QLabel(tr("Cluster:")));
    nav->addWidget(m_firstButton);
    nav->addWidget(m_prevButton);
    nav->addWidget(m_clusterLbl, 1);
    nav->addWidget(m_nextButton);
    nav->addWidget(m_lastButton);
    root->addLayout(nav);
    connect(m_firstButton, &QPushButton::clicked, this, &HexCompareDlg::onFirst);
    connect(m_prevButton,  &QPushButton::clicked, this, &HexCompareDlg::onPrev);
    connect(m_nextButton,  &QPushButton::clicked, this, &HexCompareDlg::onNext);
    connect(m_lastButton,  &QPushButton::clicked, this, &HexCompareDlg::onLast);

    // ── Side-by-side panes ──
    auto *split = new QSplitter(Qt::Horizontal);
    m_hexLeft  = new HexWidget();
    m_hexRight = new HexWidget();
    split->setChildrenCollapsible(false);
    for (auto *view : {m_hexLeft, m_hexRight}) {
        view->setReadOnly(true);
        view->setMinimumWidth(260);
        connect(view, &HexWidget::viewportResized, this, &HexCompareDlg::syncColumns);
        connect(view, &HexWidget::rowWidthRequested, this, [this](int bytes) {
            m_requestedBytesPerRow = bytes;
            syncColumns();
        });
    }
    split->addWidget(m_hexLeft);
    split->addWidget(m_hexRight);
    split->setStretchFactor(0, 1);
    split->setStretchFactor(1, 1);
    root->addWidget(split, 1);

    // ── Status + close ──
    auto *bottom = new QHBoxLayout();
    m_status = new QLabel();
    m_status->setMinimumHeight(28);
    m_status->setTextFormat(Qt::RichText);
    m_status->setWordWrap(true);
    bottom->addWidget(m_status, 1);
    auto *btnClose = new QPushButton(tr("Close"));
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
    bottom->addWidget(btnClose);
    root->addLayout(bottom);

    // Pickers swap panes on change.
    connect(m_cboLeft,  qOverload<int>(&QComboBox::currentIndexChanged),
            this, &HexCompareDlg::onLeftPicked);
    connect(m_cboRight, qOverload<int>(&QComboBox::currentIndexChanged),
            this, &HexCompareDlg::onRightPicked);

    // Synchronized scrolling.  Guard against feedback loops:  while we're
    // forwarding from A to B, ignore B's re-emission back to A.
    connect(m_hexLeft, &HexWidget::scrollSynced, this, [this](int off) {
        if (m_syncGuard) return;
        m_syncGuard = true;
        m_hexRight->syncScrollTo(off);
        m_syncGuard = false;
    });
    connect(m_hexRight, &HexWidget::scrollSynced, this, [this](int off) {
        if (m_syncGuard) return;
        m_syncGuard = true;
        m_hexLeft->syncScrollTo(off);
        m_syncGuard = false;
    });
}

void HexCompareDlg::syncColumns()
{
    // Different row widths would round a byte offset to different row starts.
    const int bytes = qMin(m_hexLeft->normalizedBytesPerRow(m_requestedBytesPerRow),
                           m_hexRight->normalizedBytesPerRow(m_requestedBytesPerRow));
    if (m_syncGuard || (m_hexLeft->bytesPerRow() == bytes && m_hexRight->bytesPerRow() == bytes))
        return;
    m_syncGuard = true;
    m_hexLeft->setBytesPerRow(bytes);
    m_hexRight->setBytesPerRow(bytes);
    m_syncGuard = false;
}

void HexCompareDlg::onLeftPicked(int index)
{
    if (index < 0 || index >= m_cboLeft->count()) return;
    const int projIdx = m_cboLeft->itemData(index).toInt();
    if (projIdx >= 0 && projIdx < m_projects.size())
        m_left = m_projects[projIdx];
    rebindPanes();
}

void HexCompareDlg::onRightPicked(int index)
{
    if (index < 0 || index >= m_cboRight->count()) return;
    const int projIdx = m_cboRight->itemData(index).toInt();
    if (projIdx >= 0 && projIdx < m_projects.size())
        m_right = m_projects[projIdx];
    rebindPanes();
}

void HexCompareDlg::rebindPanes()
{
    const QByteArray L = m_left  ? m_left ->currentData : QByteArray();
    const QByteArray R = m_right ? m_right->currentData : QByteArray();
    const QByteArray Lorig = m_left  ? m_left ->originalData : QByteArray();
    const QByteArray Rorig = m_right ? m_right->originalData : QByteArray();

    if (!L.isEmpty()) m_hexLeft ->loadData(L, Lorig, 0);
    else              m_hexLeft ->loadData(QByteArray(), 0);
    if (!R.isEmpty()) m_hexRight->loadData(R, Rorig, 0);
    else              m_hexRight->loadData(QByteArray(), 0);

    // Cross-set comparison bytes so each pane highlights its own deltas
    // against the OTHER project (not just against its own original).
    m_hexLeft ->setComparisonData(R);
    m_hexRight->setComparisonData(L);

    for (auto *picker : {m_cboLeft, m_cboRight})
        picker->setToolTip(picker->currentData(Qt::ToolTipRole).toString());

    recomputeClusters();
    updateClusterControls();
    updateDiffCount();
    if (m_initialJumpDone && !m_clusters.isEmpty()) jumpToCluster(0);
    // The initial jump is fired from showEvent — when this runs from the
    // constructor the dialog isn't laid out yet so syncScrollTo's
    // verticalScrollBar->maximum() is 0 and the scroll silently no-ops.
}

void HexCompareDlg::showEvent(QShowEvent *e)
{
    QDialog::showEvent(e);
    if (m_initialJumpDone) return;
    m_initialJumpDone = true;
    // Run AFTER the show-event has been processed and the panes have
    // had a chance to lay out + populate their scrollbar ranges.
    QTimer::singleShot(0, this, [this]() {
        if (!m_clusters.isEmpty()) jumpToCluster(0);
    });
}

void HexCompareDlg::recomputeClusters()
{
    m_clusters.clear();
    m_currentCluster = -1;
    if (!m_left || !m_right) {
        m_clusterLbl->setText(tr("Choose two ROMs to locate differences."));
        return;
    }
    m_clusters = RomCompare::diffClusters(m_left->currentData, m_right->currentData);
    m_clusterLbl->setText(m_clusters.isEmpty()
        ? tr("No differences at shared addresses") : tr("- / %1").arg(m_clusters.size()));
}

void HexCompareDlg::updateClusterControls()
{
    const bool available = !m_clusters.isEmpty();
    m_firstButton->setEnabled(available);
    m_lastButton->setEnabled(available);
    m_prevButton->setEnabled(m_currentCluster > 0);
    m_nextButton->setEnabled(available && m_currentCluster + 1 < m_clusters.size());
}

void HexCompareDlg::jumpToCluster(int index)
{
    if (index < 0 || index >= m_clusters.size()) return;
    m_currentCluster = index;
    updateClusterControls();
    const auto &c = m_clusters[index];
    if (m_clusterLbl) {
        const int lastAddress = c.start + (c.length - 1);
        m_clusterLbl->setText(tr("%1 / %2 · 0x%3–0x%4 · %5 of %6 bytes differ (%7%)")
            .arg(index + 1).arg(m_clusters.size())
            .arg(c.start, 0, 16).arg(lastAddress, 0, 16)
            .arg(c.diffBytes).arg(c.length)
            .arg(100.0 * c.diffBytes / c.length, 0, 'f', 1));
    }
    m_syncGuard = true;
    m_hexLeft ->syncScrollTo(c.start);
    m_hexRight->syncScrollTo(c.start);
    m_syncGuard = false;
}

void HexCompareDlg::onFirst() { jumpToCluster(0); }
void HexCompareDlg::onLast()  { jumpToCluster(m_clusters.size() - 1); }
void HexCompareDlg::onPrev()
{
    if (m_currentCluster > 0) jumpToCluster(m_currentCluster - 1);
}
void HexCompareDlg::onNext()
{
    if (m_currentCluster + 1 < m_clusters.size())
        jumpToCluster(m_currentCluster + 1);
}

void HexCompareDlg::updateDiffCount()
{
    if (!m_left || !m_right) {
        m_status->setText(tr("Pick two projects to compare."));
        return;
    }
    const QByteArray &a = m_left->currentData;
    const QByteArray &b = m_right->currentData;
    if (m_left == m_right) {
        m_status->setText(tr("Both selectors show the same project. Choose a different ROM to compare."));
        return;
    }
    if (a.isEmpty() && b.isEmpty()) {
        m_status->setText(tr("Both ROMs are empty."));
        return;
    }
    if (a.size() != b.size()) {
        m_status->setText(tr("Different sizes · Left %1 B, Right %2 B. Only shared addresses are compared.")
                              .arg(a.size()).arg(b.size()));
        return;
    }
    int diff = 0;
    for (const auto &cluster : std::as_const(m_clusters)) diff += cluster.diffBytes;
    const int n = a.size();
    const double diffPct = double(diff) * 100.0 / n;
    const double matchPct = 100.0 - diffPct;
    QString color;
    if      (matchPct >= 95.0) color = QStringLiteral("#3fb950");   // green
    else if (matchPct >= 70.0) color = QStringLiteral("#d29922");   // amber
    else                       color = QStringLiteral("#f85149");   // red
    m_status->setTextFormat(Qt::RichText);
    m_status->setText(tr(
        "<b>Byte-level match:</b> "
        "<span style='color:%1; font-size:14pt; font-weight:700;'>%2%</span>"
        "  <span style='color:#8b949e;'>· %3 differing bytes of %4 ·"
        " the Find-Similar % is an n-gram fingerprint, not byte identity</span>")
        .arg(color).arg(matchPct, 0, 'f', 2).arg(diff).arg(n));
}
