/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "hexcomparedlg.h"
#include "uiwidgets.h"
#include "uiicons.h"
#include "hexwidget.h"
#include "project.h"
#include "trainingcue.h"

#include <QComboBox>
#include <QDialogButtonBox>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSplitter>
#include <QTimer>
#include <QVBoxLayout>
#include <QFrame>

HexCompareDlg::HexCompareDlg(const QList<Project *> &projects,
                             Project *initialLeft,
                             QWidget *parent,
                             Project *initialRight)
    : QDialog(parent)
{
    setWindowTitle(tr("Compare ROM bytes"));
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

namespace {
// A "diff cluster" is a contiguous run of differing bytes, allowing tiny
// gaps so that a 64-byte calibration table peppered with matching bytes
// still shows up as one region rather than dozens of singletons.
constexpr int kClusterGap = 16;
} // namespace

void HexCompareDlg::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceS);
    root->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("Read-only comparison at matching addresses. Scroll either table and the other follows.")));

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

    // ── Cluster nav toolbar ──
    auto *navPanel = UI::makeCard();
    auto *navLayout = new QVBoxLayout(navPanel);
    navLayout->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    navLayout->setSpacing(Theme::spaceXS);
    auto *nav = new QHBoxLayout();
    nav->setSpacing(Theme::spaceXS);
    m_clusterLbl = new QLabel(tr("no clusters"));
    m_clusterLbl->setProperty("dialogRole", "help");
    m_clusterLbl->setFont(UI::fixedFont(9));
    m_clusterLbl->setMinimumWidth(62);
    m_clusterLbl->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_clusterLbl->setWordWrap(true);
    auto *btnFirst = m_firstButton = new QPushButton();
    auto *btnPrev  = m_prevButton = new QPushButton();
    auto *btnNext  = m_nextButton = new QPushButton();
    auto *btnLast  = m_lastButton = new QPushButton();
    btnFirst->setObjectName(QStringLiteral("hexFirstDifference"));
    const auto updateNavigationIcons = [btnFirst, btnPrev, btnNext, btnLast] {
        btnFirst->setIcon(UI::icon(UI::Glyph::First, 16));
        btnPrev->setIcon(UI::icon(UI::Glyph::ArrowLeft, 16));
        btnNext->setIcon(UI::icon(UI::Glyph::ArrowRight, 16));
        btnLast->setIcon(UI::icon(UI::Glyph::Last, 16));
    };
    updateNavigationIcons();
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, updateNavigationIcons);
    for (auto *b : {btnFirst, btnPrev, btnNext, btnLast}) {
        b->setIconSize(QSize(16, 16));
        b->setFixedWidth(32);
    }
    btnFirst->setToolTip(tr("Jump to first difference cluster"));
    btnPrev ->setToolTip(tr("Previous cluster"));
    btnNext ->setToolTip(tr("Next cluster"));
    btnLast ->setToolTip(tr("Jump to last cluster"));
    for (auto *button : {btnFirst, btnPrev, btnNext, btnLast})
        button->setAccessibleName(button->toolTip());
    const QString clusterHelp = tr("Orange highlights bytes that differ at the same address. "
                                   "The arrows follow address order, including single-byte differences.");
    auto *clusterTitle = UI::makeSectionHeader(tr("Cluster:"));
    UI::setFieldHelp(clusterTitle, clusterHelp);
    UI::setFieldHelp(m_clusterLbl, clusterHelp);
    nav->addWidget(clusterTitle);
    nav->addWidget(btnFirst);
    nav->addWidget(btnPrev);
    nav->addWidget(btnNext);
    nav->addWidget(btnLast);
    nav->addSpacing(Theme::spaceXS);
    nav->addWidget(m_clusterLbl, 1);
    navLayout->addLayout(nav);
    navLayout->addWidget(UI::makeHelpLabel(clusterHelp, navPanel));
    root->addWidget(navPanel);
    connect(btnFirst, &QPushButton::clicked, this, &HexCompareDlg::onFirst);
    connect(btnPrev,  &QPushButton::clicked, this, &HexCompareDlg::onPrev);
    connect(btnNext,  &QPushButton::clicked, this, &HexCompareDlg::onNext);
    connect(btnLast,  &QPushButton::clicked, this, &HexCompareDlg::onLast);

    const QString overviewGuide = tr("The rightmost color strip previews the whole ROM. Colors show byte values. The blue frame shows the current view. Click or drag to jump.");
    root->addWidget(UI::makeHelpLabel(overviewGuide, this));

    // Stack both panes when their byte columns need the full window width.
    m_viewSplit = new QSplitter(Qt::Horizontal);
    m_viewSplit->setHandleWidth(Theme::spaceXS);
    Theme::setLocalStyleSheet(m_viewSplit,
        "QSplitter::handle { background:${uiBorder}; }"
        "QSplitter::handle:hover { background:${uiAccent}; }");
    m_hexLeft  = new HexWidget();
    m_hexRight = new HexWidget();
    for (auto *view : {m_hexLeft, m_hexRight}) {
        view->setReadOnly(true);
        if (auto *overview = view->findChild<HexOverviewBar *>()) {
            overview->setAccessibleName(tr("ROM overview strip"));
            UI::setFieldHelp(overview, overviewGuide + QLatin1Char('\n') + tr(
                "The length and color of each line reflect byte values in that part of the ROM. In the table, orange highlights bytes that differ at the same address."));
        }
    }
    auto makeLane = [](const QString &name, QComboBox *picker, HexWidget *view) {
        auto *lane = UI::makeCard();
        auto *layout = new QVBoxLayout(lane);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        auto *headerBar = new QWidget(lane);
        auto *header = new QHBoxLayout(headerBar);
        header->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
        auto *label = UI::makeSectionHeader(name);
        label->setBuddy(picker);
        picker->setAccessibleName(name);
        header->addWidget(label);
        header->addWidget(picker, 1);
        layout->addWidget(headerBar);
        layout->addWidget(view, 1);
        return lane;
    };
    m_viewSplit->addWidget(makeLane(tr("First ROM:"), m_cboLeft, m_hexLeft));
    m_viewSplit->addWidget(makeLane(tr("Second ROM:"), m_cboRight, m_hexRight));
    m_viewSplit->setStretchFactor(0, 1);
    m_viewSplit->setStretchFactor(1, 1);
    root->addWidget(m_viewSplit, 1);

    // ── Status + close ──
    auto *bottomPanel = UI::makeCard();
    auto *bottom = new QHBoxLayout(bottomPanel);
    bottom->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    auto *statusLayout = new QVBoxLayout();
    statusLayout->setSpacing(0);
    m_status = new QLabel();
    m_status->setMinimumHeight(28);
    m_status->setTextFormat(Qt::RichText);
    m_status->setWordWrap(true);
    const QString matchHelp = tr("For equal-size ROMs, the byte match rate is the share of bytes with the same value at the same address.");
    UI::setFieldHelp(m_status, matchHelp);
    statusLayout->addWidget(m_status);
    statusLayout->addWidget(UI::makeHelpLabel(matchHelp, this));
    bottom->addLayout(statusLayout, 1);
    auto *btnClose = new QPushButton(tr("Close"));
    connect(btnClose, &QPushButton::clicked, this, &QDialog::accept);
    bottom->addWidget(btnClose);
    root->addWidget(bottomPanel);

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

void HexCompareDlg::enableTrainingGuide()
{
    if (m_trainingFeedback)
        return;
    m_trainingFeedback = UI::makeHelpLabel({}, this);
    m_trainingFeedback->setObjectName(QStringLiteral("trainingCompareFeedback"));
    m_trainingFeedback->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    Theme::setLocalStyleSheet(m_trainingFeedback,
        "QLabel#trainingCompareFeedback { background:${uiPanel}; color:${uiText};"
        " border-left:2px solid ${uiAccentInk}; }");
    static_cast<QVBoxLayout *>(layout())->insertWidget(1, m_trainingFeedback);
    resetTrainingPrompt();
}

void HexCompareDlg::resetTrainingPrompt()
{
    if (!m_trainingFeedback)
        return;
    if (m_clusters.isEmpty()) {
        m_trainingFeedback->setText(QStringLiteral(
            "没有可跳转的差异区段。请看底部的文件大小和字节匹配率。"));
        delete m_trainingCue.data();
        return;
    }
    m_trainingFeedback->setText(QStringLiteral(
        "差异跟练 · 点标出的「首个差异区段」。比较两张表的相同地址，橙色是字节值不同的位置。"));
    if (!m_trainingCue)
        m_trainingCue = Training::highlight(m_firstButton);
}

void HexCompareDlg::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    const auto orientation = width() < 1080 ? Qt::Vertical : Qt::Horizontal;
    if (m_viewSplit && m_viewSplit->orientation() != orientation)
        m_viewSplit->setOrientation(orientation);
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

    updateDiffCount();
    recomputeClusters();
    updateClusterControls();
    resetTrainingPrompt();
    // The initial jump is fired from showEvent — when this runs from the
    // constructor the dialog isn't laid out yet so syncScrollTo's
    // verticalScrollBar->maximum() is 0 and the scroll silently no-ops.
}

void HexCompareDlg::showEvent(QShowEvent *e)
{
    QDialog::showEvent(e);
    if (m_initialJumpDone || m_trainingFeedback) return;
    m_initialJumpDone = true;
    // Run AFTER the show-event has been processed and the panes have
    // had a chance to lay out + populate their scrollbar ranges.
    QTimer::singleShot(0, this, [this]() {
        if (!m_trainingFeedback && !m_clusters.isEmpty()) jumpToCluster(0);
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
    const QByteArray &a = m_left->currentData;
    const QByteArray &b = m_right->currentData;
    const int n = qMin(a.size(), b.size());
    if (n <= 0) {
        m_clusterLbl->setText(tr("No overlapping bytes to compare."));
        return;
    }
    const auto *pa = reinterpret_cast<const uint8_t *>(a.constData());
    const auto *pb = reinterpret_cast<const uint8_t *>(b.constData());

    int runStart = -1, lastDiff = -1, runDiffs = 0;
    auto emitRun = [&]() {
        if (runStart < 0) return;
        m_clusters.append({runStart, lastDiff - runStart + 1, runDiffs});
    };
    for (int i = 0; i < n; ++i) {
        if (pa[i] != pb[i]) {
            if (runStart < 0) { runStart = i; lastDiff = i; runDiffs = 1; }
            else if (i - lastDiff <= kClusterGap) {
                lastDiff = i; ++runDiffs;
            } else {
                emitRun();
                runStart = i; lastDiff = i; runDiffs = 1;
            }
        }
    }
    emitRun();

    if (m_clusterLbl) {
        m_clusterLbl->setText(m_clusters.isEmpty()
            ? tr("No sections to jump to")
            : tr("- / %1").arg(m_clusters.size()));
    }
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
            .arg(c.density() * 100.0, 0, 'f', 1));
    }
    m_syncGuard = true;
    m_hexLeft ->syncScrollTo(c.start);
    m_hexRight->syncScrollTo(c.start);
    m_syncGuard = false;
}

void HexCompareDlg::onFirst()
{
    jumpToCluster(0);
    if (!m_trainingFeedback)
        return;
    if (m_clusters.isEmpty()) {
        m_trainingFeedback->setText(QStringLiteral(
            "没有可跳转的差异区段。看底部的匹配率和文件长度，可判断两份数据是否完全相同。"));
        return;
    }
    const auto &cluster = m_clusters.constFirst();
    m_trainingFeedback->setText(QStringLiteral(
        "已定位 0x%1–0x%2，本段有 %3 个字节不同。滚动任意一张表，观察另一张会同步跟随。")
        .arg(cluster.start, 0, 16).arg(cluster.start + cluster.length - 1, 0, 16)
        .arg(cluster.diffBytes));
    delete m_trainingCue.data();
}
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
        m_status->setText(tr("Different sizes · A %1 B, B %2 B. Only shared addresses are compared.")
                              .arg(a.size()).arg(b.size()));
        return;
    }
    int diff = 0;
    const int n = a.size();
    const auto *pa = reinterpret_cast<const uint8_t *>(a.constData());
    const auto *pb = reinterpret_cast<const uint8_t *>(b.constData());
    for (int i = 0; i < n; ++i) if (pa[i] != pb[i]) ++diff;
    const double diffPct  = n > 0 ? (double(diff) * 100.0 / double(n)) : 0.0;
    const double matchPct = 100.0 - diffPct;
    const bool light = qGray(AppConfig::instance().colors.uiBg.rgb()) > 128;
    QString color;
    if      (matchPct >= 95.0) color = QColor(light ? "#166534" : "#74cf8d").name();
    else if (matchPct >= 70.0) color = QColor(light ? "#854d0e" : "#e9bd74").name();
    else                      color = QColor(light ? "#a32122" : "#ff918d").name();
    m_status->setTextFormat(Qt::RichText);
    m_status->setText(tr(
        "<b>Byte match</b> "
        "<span style='color:%1; font-size:14pt; font-weight:700;'>%2%</span>"
        "  <span style='color:%3;'>· %4 differing bytes of %5</span>")
        .arg(color).arg(matchPct, 0, 'f', 2).arg(Theme::textMuted()).arg(diff).arg(n));
}
