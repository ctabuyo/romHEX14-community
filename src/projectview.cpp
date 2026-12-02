/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "projectview.h"
#include "createmapdlg.h"
#include "uiwidgets.h"
#include "uiicons.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QStylePainter>
#include <QPushButton>
#include <QInputDialog>
#include <QMenu>
#include <QMessageBox>
#include <QScrollBar>
#include <QShortcut>
#include <QFileInfo>
#include <QResizeEvent>
#include <QAction>
#include <QMetaObject>
#include <QApplication>
#include <QMainWindow>
#include <QSignalBlocker>
#include <QToolTip>
#include <climits>
#include <cstring>

namespace {
QString hexAddress(uint32_t address)
{
    return QStringLiteral("0x%1").arg(QString::number(address, 16).toUpper().rightJustified(8, QLatin1Char('0')));
}

class ProjectTitleLabel final : public QLabel
{
protected:
    void paintEvent(QPaintEvent *) override
    {
        QStylePainter painter(this);
        const QRect area = contentsRect();
        const QString title = fontMetrics().elidedText(text(), Qt::ElideRight, area.width());
        painter.drawItemText(area, Qt::AlignVCenter | Qt::TextSingleLine, palette(), isEnabled(), title,
                             QPalette::WindowText);
    }
};
}

ProjectView::ProjectView(QWidget *parent)
    : QWidget(parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *topBar = new QWidget(this);
    topBar->setObjectName("pvTopBar");
    topBar->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    m_headerLayout = new QBoxLayout(QBoxLayout::TopToBottom, topBar);
    m_headerLayout->setContentsMargins(12, 7, 12, 7);
    m_headerLayout->setSpacing(6);

    m_titleLabel = new ProjectTitleLabel();
    m_titleLabel->setObjectName("pvTitle");
    m_titleLabel->setTextFormat(Qt::PlainText);
    m_titleLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_headerLayout->addWidget(m_titleLabel, 1);

    auto *versionControls = new QWidget(topBar);
    versionControls->setObjectName("pvVersionControls");
    versionControls->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_versionLayout = new QBoxLayout(QBoxLayout::LeftToRight, versionControls);
    m_versionLayout->setContentsMargins(0, 0, 0, 0);
    m_versionLayout->setSpacing(8);
    m_headerLayout->addWidget(versionControls);

    m_workingControls = new QWidget(versionControls);
    m_workingControls->setObjectName("pvVersionGroup");
    auto *versionRow = new QHBoxLayout(m_workingControls);
    versionRow->setContentsMargins(0, 0, 0, 0);
    versionRow->setSpacing(6);
    m_versionLayout->addWidget(m_workingControls, 3);

    m_versionLabel = new QLabel();
    versionRow->addWidget(m_versionLabel);
    m_versionCombo = new QComboBox();
    m_versionCombo->setObjectName("pvWorkingVersion");
    m_versionCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_versionCombo->setMinimumContentsLength(6);
    m_versionCombo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    m_versionCombo->setMinimumWidth(88);
    m_versionCombo->setMaximumWidth(260);
    m_versionLabel->setBuddy(m_versionCombo);
    versionRow->addWidget(m_versionCombo, 1);

    m_btnAddVer = new QPushButton();
    m_btnAddVer->setObjectName("pvSnapshot");
    m_btnAddVer->setIcon(UI::icon(UI::Glyph::Snapshot, 14));
    m_btnAddVer->setIconSize(QSize(14, 14));
    versionRow->addWidget(m_btnAddVer);

    m_referenceControls = new QWidget(versionControls);
    m_referenceControls->setObjectName("pvVersionGroup");
    auto *compareRow = new QHBoxLayout(m_referenceControls);
    compareRow->setContentsMargins(0, 0, 0, 0);
    compareRow->setSpacing(6);
    m_versionLayout->addWidget(m_referenceControls, 2);
    auto *versionDivider = new QFrame(m_referenceControls);
    versionDivider->setObjectName("pvVersionDivider");
    versionDivider->setFixedWidth(1);
    compareRow->addWidget(versionDivider);
    m_cmpLabel = new QLabel();
    compareRow->addWidget(m_cmpLabel);

    m_cmpCombo = new QComboBox();
    m_cmpCombo->setObjectName("pvReferenceVersion");
    m_cmpCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_cmpCombo->setMinimumContentsLength(6);
    m_cmpCombo->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
    m_cmpCombo->setMinimumWidth(76);
    m_cmpCombo->setMaximumWidth(260);
    m_cmpLabel->setBuddy(m_cmpCombo);
    compareRow->addWidget(m_cmpCombo, 1);

    m_gotoLabel = new QLabel();
    m_addressInput = new QLineEdit();
    m_addressInput->setPlaceholderText("0x00000000");
    m_addressInput->setFont(UI::fixedFont(10));
    m_addressInput->setFixedWidth(110);
    m_addressInput->setObjectName("pvAddress");
    m_gotoLabel->setBuddy(m_addressInput);

    root->addWidget(topBar);

    // ── View stack ────────────────────────────────────────────────────
    m_viewStack  = new QStackedWidget();
    m_hexWidget  = new HexWidget();
    m_waveWidget = new WaveformWidget();
    m_waveWidget->setSizePolicy(QSizePolicy::Ignored, m_waveWidget->sizePolicy().verticalPolicy());
    m_map3d      = new Map3DWidget();
    m_viewStack->addWidget(m_hexWidget);   // 0 – Text
    m_viewStack->addWidget(m_waveWidget);  // 1 – 2D
    m_viewStack->addWidget(m_map3d);       // 2 – 3D

    auto *tabStrip = new QWidget(this);
    tabStrip->setObjectName("pvTabStrip");
    m_viewControls = new QGridLayout(tabStrip);
    m_viewControls->setContentsMargins(10, 4, 10, 5);
    m_viewControls->setHorizontalSpacing(8);
    m_viewControls->setVerticalSpacing(5);
    m_viewControls->setColumnStretch(0, 1);

    m_tabBar = new QTabBar();
    m_tabBar->setObjectName("viewTabBar");
    m_tabBar->setExpanding(false);
    m_tabBar->setElideMode(Qt::ElideRight);
    m_tabBar->setDrawBase(false);
    m_tabBar->setIconSize(QSize(14, 14));
    m_tabBar->addTab(UI::icon(UI::Glyph::Document, 14), QString());
    m_tabBar->addTab(UI::icon(UI::Glyph::Curve, 14), QString());
    m_tabBar->addTab(UI::icon(UI::Glyph::Cube, 14), QString());
    m_viewControls->addWidget(m_tabBar, 0, 0, Qt::AlignLeft);

    m_addressControl = new QWidget(tabStrip);
    m_addressControl->setObjectName("pvAddressControl");
    auto *addressLayout = new QHBoxLayout(m_addressControl);
    addressLayout->setContentsMargins(0, 0, 0, 0);
    addressLayout->setSpacing(6);
    addressLayout->addWidget(m_gotoLabel);
    addressLayout->addWidget(m_addressInput);
    m_viewControls->addWidget(m_addressControl, 0, 1, Qt::AlignRight);

    m_viewHelpRow = new QWidget(tabStrip);
    auto *viewHelpLayout = new QHBoxLayout(m_viewHelpRow);
    viewHelpLayout->setContentsMargins(0, 0, 0, 0);
    viewHelpLayout->setSpacing(6);
    m_viewHint = UI::makeHelpLabel(QString(), m_viewHelpRow);
    viewHelpLayout->addWidget(m_viewHint, 1);
    m_waveUndo = new QPushButton(m_viewHelpRow);
    m_waveUndo->setObjectName(QStringLiteral("waveformUndoRomEdit"));
    m_waveUndo->hide();
    viewHelpLayout->addWidget(m_waveUndo, 0, Qt::AlignVCenter);
    connect(m_waveUndo, &QPushButton::clicked, this, [this] {
        if (m_project) m_project->undoRomEdit();
    });
    m_viewControls->addWidget(m_viewHelpRow, 1, 0, 1, 2);
    root->addWidget(tabStrip);
    root->addWidget(m_viewStack, 1);

    // Friendly empty-state card — overlays the view stack while the active
    // project has no maps. Built once and parented to m_viewStack so it floats
    // above the hex/2D/3D widgets without occupying a layout slot.
    buildEmptyState();
    retranslateUi();

    auto applyTheme = [this]() {
        setStyleSheet(QStringLiteral(
            "#pvTopBar { background:%1; border-bottom:1px solid %2; }"
            "#pvTabStrip { background:%1; border-bottom:1px solid %2; }"
            "#pvTopBar QLabel, #pvTabStrip QLabel { color:%3; background:transparent; }"
            "#pvVersionControls, #pvVersionGroup, #pvAddressControl { background:transparent; }"
            "#pvTopBar #pvTitle { color:%4; font-size:11pt; font-weight:700; }"
            "#pvVersionDivider { background:%2; }"
            "#pvSnapshot { padding-left:8px; padding-right:8px; }"
            "#pvTopBar QComboBox { min-height:24px; }"
            "#pvAddress { font-family:Menlo, Consolas, monospace; }"
            "#viewTabBar { background:transparent; }"
            "#viewTabBar::tab { background:transparent; color:%3; padding:5px 11px;"
            " border:1px solid transparent; border-bottom-width:2px; border-radius:5px; }"
            "#viewTabBar::tab:selected { background:%5; color:%4;"
            " border-bottom-color:%6; font-weight:600; }"
            "#viewTabBar::tab:hover:!selected { background:%5; color:%4; }"
            "#viewTabBar::tab:focus { border-bottom-color:%6; }"
            "#pvEmptyState { background:%1; border:1px solid %2; border-radius:10px; }"
            "#pvEmptyState QLabel { background:transparent; color:%3; font-size:10pt; }"
            "#pvEmptyState #pvEmptyTitle { color:%4; font-size:13pt; font-weight:700; }"
            "#pvDismiss { background:transparent; color:%3; border:1px solid transparent;"
            " padding:0; min-width:0; min-height:0; font-size:12pt; }"
            "#pvDismiss:hover, #pvDismiss:focus { background:%5; color:%4; border-color:%2; }")
            .arg(Theme::bgCard(), Theme::border(), Theme::textMuted(),
                 Theme::textPrimary(), Theme::bgHover(),
                 Theme::resolveStyleSheet(QStringLiteral("${uiAccentInk}"))));
        updateHeaderLayout();
        if (m_emptyState->isVisible()) positionEmptyState();
    };
    applyTheme();
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, applyTheme);

    // ── Connections ───────────────────────────────────────────────────
    connect(m_tabBar, &QTabBar::currentChanged, this, [this](int idx) {
        if (idx >= 0 && idx < 3) {
            switchView(idx);
            emit viewSwitched(idx);
        }
    });

    connect(m_versionCombo,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ProjectView::onVersionChanged);
    connect(m_versionCombo, &QComboBox::currentTextChanged, this, &ProjectView::updateVersionTooltips);
    connect(m_cmpCombo, &QComboBox::currentTextChanged, this, &ProjectView::updateVersionTooltips);

    // Sprint H: right-click the Version combo to open any version
    // (incl. "Current") side-by-side in a new MDI subwindow.
    m_versionCombo->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_versionCombo, &QWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
        if (!m_project) return;
        QMenu menu(m_versionCombo);
        // -1 == Current (working).  0..N-1 map onto Project::versions[i].
        const int n = m_project->versions.size();
        if (n > 0) {
            menu.addAction(tr("Open \"Current (working)\" in new window"),
                           this, [this]() {
                emit cloneVersionRequested(m_project, -1);
            });
            menu.addSeparator();
            for (int i = 0; i < n; ++i) {
                const QString lbl = m_project->versions[i].name.isEmpty()
                    ? tr("Version %1").arg(i + 1)
                    : m_project->versions[i].name;
                const int idx = i;
                menu.addAction(tr("Open \"%1\" in new window").arg(lbl),
                               this, [this, idx]() {
                    emit cloneVersionRequested(m_project, idx);
                });
            }
        } else {
            QAction *a = menu.addAction(tr("(no extra versions)"));
            a->setEnabled(false);
        }
        menu.exec(m_versionCombo->mapToGlobal(pos));
    });

    connect(m_btnAddVer, &QPushButton::clicked, this, &ProjectView::onAddVersion);

    connect(m_cmpCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int idx) {
        updateComparisonSource();
    });

    connect(m_hexWidget, &HexWidget::offsetSelected,
            this,        &ProjectView::onOffsetSelected);
    connect(m_hexWidget, &HexWidget::mapClickedInHex, this, [this](uint32_t address) {
        if (!m_project) return;
        for (const MapInfo &map : m_project->maps) {
            if (map.cellDataStart() == address) {
                m_isSelectingFromHex = true;
                showMap(map);
                emit mapActivated(map, m_project);
                m_isSelectingFromHex = false;
                break;
            }
        }
    });
    connect(m_hexWidget, &HexWidget::dataModified,
            this,        &ProjectView::onDataModified);
    connect(m_hexWidget, &HexWidget::bytesModified, this,
            [this](int start, int length) {
        if (!m_project || start < 0 || length <= 0) return;
        const QByteArray hexData = m_hexWidget->getData();
        if (start + length > hexData.size()) return;
        m_project->applyRomPatches(
            {{start, hexData.mid(start, length)}}, tr("Hex edit"));
    });

    connect(m_waveWidget, &WaveformWidget::mapClicked,
            this, [this](const MapInfo &map) {
        showMap(map);
        emit mapActivated(map, m_project);
    });

    auto runCreateMap = [this](uint32_t address, int length) {
        if (!m_project) return;
        CreateMapDlg dlg(address, length, 2, this);
        if (dlg.exec() == QDialog::Accepted) {
            MapInfo newMap = dlg.resultMap();
            m_project->maps.append(newMap);
            m_project->modified = true;
            m_waveWidget->setMaps(m_project->maps);
            emit m_project->dataChanged(); // refreshes the left panel tree
            emit mapActivated(newMap, m_project);
        }
    };
    connect(m_waveWidget, &WaveformWidget::selectionToMapRequested,
            this, runCreateMap);
    connect(m_hexWidget, &HexWidget::selectionToMapRequested,
            this, runCreateMap);

    // ── Waveform editing → shared Project ROM transaction ──────────
    connect(m_waveWidget, &WaveformWidget::dataModified, this, [this](int start, int end) {
        if (!m_project) return;
        const QByteArray &waveData = m_waveWidget->romData();
        if (waveData.size() != m_project->currentData.size()) return;
        const int len = qMin(end, waveData.size()) - start;
        if (len <= 0 || start < 0) return;
        m_project->applyRomPatches(
            {{start, waveData.mid(start, len)}}, tr("Waveform edit"));
    });

    connect(m_addressInput, &QLineEdit::returnPressed, this, [this]() {
        QString val = m_addressInput->text().trimmed();
        // ROM addresses are entered in hexadecimal, with or without the prefix.
        if (val.startsWith("0x", Qt::CaseInsensitive))
            val = val.mid(2);
        bool ok = false;
        const uint32_t rawAddr = val.toUInt(&ok, 16);
        if (!ok) {
            showAddressHelp(tr("Enter a hexadecimal address, for example 0x1A0."));
            return;
        }
        switchView(0);   // ensure hex/text view is visible
        goToAddress(rawAddr);
    });

    // ── View-switching shortcuts: Ctrl+1/2/3 ─────────────────────────
    auto *s1 = new QShortcut(QKeySequence(tr("Ctrl+1")), this);
    connect(s1, &QShortcut::activated, this, [this]() { switchView(0); });
    auto *s2 = new QShortcut(QKeySequence(tr("Ctrl+2")), this);
    connect(s2, &QShortcut::activated, this, [this]() { switchView(1); });
    auto *s3 = new QShortcut(QKeySequence(tr("Ctrl+3")), this);
    connect(s3, &QShortcut::activated, this, [this]() { switchView(2); });
    // ── Escape: clear selection in active view ───────────────────────
    auto *sEsc = new QShortcut(QKeySequence(Qt::Key_Escape), this);
    connect(sEsc, &QShortcut::activated, this, [this]() {
        if (m_viewStack->currentIndex() == 1 && m_waveWidget
            && m_waveWidget->hasSelection()) {
            m_waveWidget->clearSelection();
        }
    });
}

// ── Public API ────────────────────────────────────────────────────────────────

void ProjectView::loadProject(Project *project)
{
    m_project = project;
    if (!project) {
        m_titleLabel->setText(tr("No project"));
        m_titleLabel->setToolTip(QString());
        updateEmptyState();
        return;
    }

    m_titleLabel->setText(project->fullTitle());
    m_titleLabel->setToolTip(m_titleLabel->text());
    m_hexWidget->setProject(project);
    m_waveWidget->setProject(project);
    {
        // Initial rendering compares against the original ROM for coloring.
        // The count is independent of whether the project has been saved.
        const QSignalBlocker loading(m_hexWidget);
        m_hexWidget->loadData(project->currentData, project->originalData,
                              project->baseAddress);
    }
    m_hexWidget->setAnnotationStore(project->annotations());
    m_waveWidget->setAnnotationStore(project->annotations());

    // Show ROM data in waveform widget
    if (!project->currentData.isEmpty()) {
        m_waveWidget->showROM(project->currentData, project->originalData);
    }

    if (!project->maps.isEmpty()) {
        QVector<MapRegion> regions;
        for (const auto &m : project->maps)
            regions.append(cellDataRegion(m));
        m_hexWidget->setMapRegions(regions);
        m_waveWidget->setMaps(project->maps);
    } else {
        // No A2L-derived maps yet — keep the waveform clean.
        m_waveWidget->setMaps({});
    }

    // Auto-detected overlays render as a fallback until an A2L is imported.
    // setAutoDetectedMaps() is always called so that switching projects or
    // clearing the auto-scan keeps the widget in sync. The widget itself
    // only draws these when project->maps is empty.
    if (!project->hideAutoDetectedMaps)
        m_waveWidget->setAutoDetectedMaps(project->autoDetectedMaps);
    else
        m_waveWidget->setAutoDetectedMaps({});

    rebuildVersionCombo();
    rebuildComparisonCombo();
    updateEmptyState();

    connect(project, &Project::dataChanged, this, [this]() {
        if (m_project) {
            m_hexWidget->refreshData(m_project->currentData);
            m_titleLabel->setText(m_project->fullTitle());
            m_titleLabel->setToolTip(m_titleLabel->text());
            QVector<MapRegion> regions;
            regions.reserve(m_project->maps.size());
            for (const auto &map : m_project->maps)
                regions.append(cellDataRegion(map));
            m_hexWidget->setMapRegions(regions);
            // Re-push both map lists so an async auto-scan result or an A2L
            // import triggers a repaint without the caller having to touch
            // the waveform directly.
            m_waveWidget->setMaps(m_project->maps);
            m_waveWidget->setAutoDetectedMaps(m_project->hideAutoDetectedMaps
                                                  ? QVector<MapInfo>{}
                                                  : m_project->autoDetectedMaps);
            updateEmptyState();
        }
    });
    connect(project, &Project::romPatched, this,
            [this](int start, int end) {
        if (!m_project) return;
        m_hexWidget->refreshData(m_project->currentData);
        m_waveWidget->refreshRomData(m_project->currentData);
        const uint32_t mapStart = m_selectedMap.cellDataStart();
        const uint64_t mapEnd = uint64_t(mapStart)
                              + uint64_t(m_selectedMap.cellDataLength());
        if (m_map3d && m_selectedMap.cellDataLength() > 0
            && start < mapEnd && end > int(mapStart))
            m_map3d->showMap(m_project->currentData, m_selectedMap, m_project->byteOrder);
    });
    connect(project, &Project::versionsChanged,
            this, &ProjectView::rebuildVersionCombo);
    connect(project, &Project::versionsChanged,
            this, &ProjectView::rebuildComparisonCombo);
    connect(project, &Project::romUndoStateChanged, this, &ProjectView::updateWaveformUndo);
    updateWaveformUndo();
}

void ProjectView::showMap(const MapInfo &map)
{
    m_selectedMap = map;
    m_waveWidget->setCurrentMap(map);
    m_hexWidget->setActiveMap(map);

    // A map-list click behaves like WinOLS: select the map's data in the
    // hexdump, without opening an editor window.  Inline axes precede the
    // actual cell grid, so select only the editable map cells.
    const uint32_t dataOffset = map.cellDataStart();
    if (!m_isSelectingFromHex) {
        m_hexWidget->selectRange(dataOffset, map.cellDataLength());
    }
    switchView(0);

    const uint32_t displayAddress = map.rawAddress ? map.rawAddress
        : (m_project ? m_project->baseAddress + dataOffset : dataOffset);
    m_addressInput->setText(hexAddress(displayAddress));
}

void ProjectView::goToAddress(uint32_t addr)
{
    // Convert physical/raw address → file offset by subtracting the project's
    // base address, matching the inline Go-to input's behavior. Without this,
    // addresses like 0x80100000 on a Tricore ECU exceed m_data.size() and
    // HexWidget::goToAddress silently returns — the "Go to" appears broken.
    const uint32_t base = m_project ? m_project->baseAddress : 0;
    const uint32_t fileOffset = (addr >= base && base > 0) ? addr - base : addr;
    const qsizetype romSize = m_hexWidget->romData().size();
    if (romSize == 0) {
        showAddressHelp(tr("Open a ROM with data before going to an address."));
        return;
    }
    if (qint64(fileOffset) >= romSize) {
        showAddressHelp(tr("Address %1 is outside this ROM. The last file offset is %2.")
                            .arg(hexAddress(addr), hexAddress(uint32_t(romSize - 1))));
        return;
    }
    QToolTip::hideText();
    m_hexWidget->goToAddress(fileOffset);
    onOffsetSelected(fileOffset, 0);
}

void ProjectView::switchToView(int index)
{
    if (m_viewStack && index >= 0 && index < m_viewStack->count()) {
        switchView(index);  // use switchView to sync scroll + update tab bar
        emit viewSwitched(index);
    }
}

void ProjectView::goToMap(const MapInfo &map)
{
    if (!m_project) return;
    m_selectedMap = map;

    // Ensure waveform has ROM data and maps
    if (!m_project->currentData.isEmpty())
        m_waveWidget->showROM(m_project->currentData, m_hexWidget->getOriginalData());
    m_waveWidget->setMaps(m_project->maps);
    m_waveWidget->setCurrentMap(map);

    // Switch to 2D view (updates tab bar via switchView)
    switchView(1);

    // Navigate to the map address in both views
    m_waveWidget->goToAddress(map.address);
    m_hexWidget->goToAddress(map.address);
}

void ProjectView::setDisplayParams(int cellSize, ByteOrder bo, int displayFmt, bool isSigned)
{
    m_hexWidget->setDisplayParams(cellSize, bo, displayFmt, isSigned);
}

void ProjectView::setFontSize(int pt)
{
    m_hexWidget->setFontSize(pt);
}

// ── Version management ────────────────────────────────────────────────────────

void ProjectView::rebuildVersionCombo()
{
    if (!m_project) return;
    m_versionCombo->blockSignals(true);
    m_versionCombo->clear();
    for (const auto &v : m_project->versions)
        m_versionCombo->addItem(
            QString("%1  (%2)").arg(v.name)
                .arg(v.created.toString("yyyy-MM-dd HH:mm")));
    m_versionCombo->addItem(UI::icon(UI::Glyph::Star, 14), tr("Current (working)"));
    m_versionCombo->setCurrentIndex(m_versionCombo->count() - 1);
    m_versionCombo->blockSignals(false);
    updateVersionTooltips();
}

void ProjectView::onVersionChanged(int index)
{
    if (!m_project) return;
    if (index < 0 || index >= m_project->versions.size()) return;

    QMessageBox mb(this);
    mb.setWindowTitle(tr("Restore Version"));
    mb.setIcon(QMessageBox::Warning);
    mb.setText(tr("Restore snapshot <b>%1</b>?")
                   .arg(m_project->versions[index].name));
    mb.setInformativeText(tr("Unsaved changes to the current ROM will be lost."));
    auto *btnRestore = mb.addButton(tr("Discard && Restore"), QMessageBox::DestructiveRole);
    mb.addButton(QMessageBox::Cancel);
    mb.setDefaultButton(qobject_cast<QPushButton *>(mb.button(QMessageBox::Cancel)));
    mb.exec();

    if (mb.clickedButton() != btnRestore) {
        m_versionCombo->blockSignals(true);
        m_versionCombo->setCurrentIndex(m_versionCombo->count() - 1);
        m_versionCombo->blockSignals(false);
        updateVersionTooltips();
        return;
    }
    m_project->restoreVersion(index);
}

void ProjectView::onAddVersion()
{
    if (!m_project) return;
    bool ok;
    QString name = UI::promptText(this, tr("Save Version"),
        tr("Enter a name for this snapshot:"),
        tr("A version snapshot preserves the current ROM for later comparison."),
        QString("v%1").arg(m_project->versions.size() + 1), &ok);
    if (ok && !name.trimmed().isEmpty())
        m_project->snapshotVersion(name.trimmed());
}

// ── Address / data events ─────────────────────────────────────────────────────

void ProjectView::onOffsetSelected(uint32_t offset, uint8_t /*value*/)
{
    const uint32_t base = m_hexWidget->baseAddress();
    const QString address = hexAddress(base + offset);
    m_addressInput->setText(address);
    emit statusMessage(base == 0 ? tr("Address %1").arg(address)
                                : tr("Address %1 · file offset %2").arg(address, hexAddress(offset)));
}

void ProjectView::showAddressHelp(const QString &message)
{
    if (m_addressInput->isVisible())
        QToolTip::showText(m_addressInput->mapToGlobal(m_addressInput->rect().bottomLeft()), message,
                           m_addressInput);
    emit statusMessage(message);
}

void ProjectView::onDataModified(int count)
{
    if (!m_project) return;
    m_project->modified = count > 0;
    m_titleLabel->setText(count > 0
        ? tr("%1  [%2 modified]").arg(m_project->fullTitle()).arg(count)
        : m_project->fullTitle());
    m_titleLabel->setToolTip(m_titleLabel->text());
}

void ProjectView::rebuildComparisonCombo()
{
    m_cmpCombo->blockSignals(true);

    // Preserve the user's current selection across rebuilds.
    // We store Project* pointers as item data (via quintptr); the special
    // sentinel values 0 and 1 represent "None" and "Original".
    const quintptr prevData = (m_cmpCombo->count() > 0)
        ? m_cmpCombo->currentData().value<quintptr>()
        : 0;   // default to "None"

    m_cmpCombo->clear();

    if (!m_project) {
        m_cmpCombo->blockSignals(false);
        updateVersionTooltips();
        return;
    }

    // Item 0: "None" — clears comparison data  (sentinel 0)
    m_cmpCombo->addItem(tr("None"), QVariant::fromValue<quintptr>(0));

    // Item 1: "Original" — this project's own original/unmodified data  (sentinel 1)
    m_cmpCombo->addItem(tr("Original"), QVariant::fromValue<quintptr>(1));

    // All other open projects (excluding self)
    for (Project *p : m_allProjects) {
        if (p == m_project) continue;
        m_cmpCombo->addItem(p->listLabel(),
                            QVariant::fromValue<quintptr>(reinterpret_cast<quintptr>(p)));
    }

    // Version snapshots from the current project.
    // Tagged with small sentinel values: VERSION_TAG_BASE + versionIndex.
    // These won't collide with real heap pointers (which are large addresses).
    constexpr quintptr VERSION_TAG_BASE = 0x100;
    if (m_project && !m_project->versions.isEmpty()) {
        m_cmpCombo->insertSeparator(m_cmpCombo->count());
        for (int i = 0; i < m_project->versions.size(); ++i) {
            const auto &v = m_project->versions[i];
            QString label = tr("[Version] %1  (%2)")
                .arg(v.name)
                .arg(v.created.toString("yyyy-MM-dd HH:mm"));
            m_cmpCombo->addItem(label,
                                QVariant::fromValue<quintptr>(VERSION_TAG_BASE + i));
        }
    }

    // Restore the previous selection if it still exists
    int restoreIdx = 0;  // default to "None"
    for (int i = 0; i < m_cmpCombo->count(); i++) {
        if (m_cmpCombo->itemData(i).value<quintptr>() == prevData) {
            restoreIdx = i;
            break;
        }
    }
    m_cmpCombo->setCurrentIndex(restoreIdx);

    m_cmpCombo->blockSignals(false);
    updateVersionTooltips();
    updateComparisonSource();   // Apply comparison data
}

void ProjectView::updateComparisonSource()
{
    if (!m_project || m_cmpCombo->currentIndex() < 0) {
        m_waveWidget->setComparisonData(QByteArray());
        m_hexWidget->setComparisonData(QByteArray());
        return;
    }

    const quintptr val = m_cmpCombo->currentData().value<quintptr>();
    QByteArray cmpData;

    constexpr quintptr VERSION_TAG_BASE = 0x100;
    constexpr quintptr VERSION_TAG_MAX  = VERSION_TAG_BASE + 0xFFFF;

    if (val == 0) {
        // "None" — no comparison
        cmpData = QByteArray();
    } else if (val == 1) {
        // "Original" — this project's own unmodified data
        cmpData = m_project->originalData;
    } else if (val >= VERSION_TAG_BASE && val <= VERSION_TAG_MAX) {
        // Version snapshot from the current project
        int vIdx = static_cast<int>(val - VERSION_TAG_BASE);
        if (m_project && vIdx >= 0 && vIdx < m_project->versions.size())
            cmpData = m_project->versions[vIdx].data;
    } else {
        // Another open project — use its currentData
        auto *otherProject = reinterpret_cast<Project *>(val);
        cmpData = otherProject->currentData;
    }

    m_waveWidget->setComparisonData(cmpData);
    m_hexWidget->setComparisonData(cmpData);
}

// ── Available projects (cross-project comparison) ────────────────────────────

void ProjectView::setAvailableProjects(const QVector<Project*> &projects)
{
    m_allProjects = projects;
    rebuildComparisonCombo();
}

// ── Retranslation ─────────────────────────────────────────────────────────────

void ProjectView::retranslateUi()
{
    if (!m_project)
        m_titleLabel->setText(tr("No project"));
    m_versionLabel->setText(tr("Working ROM:"));
    m_btnAddVer->setText(tr("Save snapshot…"));
    m_btnAddVer->setToolTip(tr("Snapshot the current ROM state as a named version"));
    m_cmpLabel->setText(tr("Compare to:"));
    updateVersionTooltips();
    m_gotoLabel->setText(tr("Go to:"));
    m_addressInput->setAccessibleName(tr("Go to ROM address"));
    UI::setFieldHelp(m_addressInput, tr(
        "Enter a hexadecimal address or file offset, for example 0x1A0, then press Enter. A file offset counts bytes from the start of the file."));
    m_tabBar->setTabText(0, tr("Hex"));
    m_tabBar->setTabText(1, tr("2D Waveform"));
    m_tabBar->setTabText(2, tr("3D Map"));
    m_tabBar->setTabToolTip(0, tr("Each address identifies bytes in the ROM. Drag the overview strip on the right to move through the file."));
    m_tabBar->setTabToolTip(1, tr("Middle-drag to pan. Left-drag to select. Shift + left-drag changes the working ROM as you draw."));
    m_waveUndo->setText(tr("Undo ROM Edit"));
    UI::setFieldHelp(m_waveUndo, tr("Undo the latest change to this ROM, including a drawn stroke."));
    m_tabBar->setTabToolTip(2, tr("Drag to rotate the calibration surface. Scroll to zoom."));
    m_viewHint->setText(m_tabBar->tabToolTip(m_tabBar->currentIndex()));
    m_viewHint->setToolTip(m_viewHint->text());
    updateHeaderLayout();
    if (m_emptyState) {
        m_emptyTitle->setText(tr("No maps in this project yet"));
        m_emptyImportBtn->setText(tr("Import A2L…"));
        m_emptyImportBtn->setToolTip(tr("A2L describes the names, addresses, axes, and units of calibration maps."));
        m_emptyBody->setText(tr(
            "Import an A2L file to give maps their names, axes, and units. "
            "Candidate maps appear as the background scan finds them."));
        if (auto *dismiss = m_emptyState->findChild<QPushButton *>("pvDismiss")) {
            dismiss->setToolTip(tr("Dismiss — don't show this hint again for this project"));
            dismiss->setAccessibleName(dismiss->toolTip());
        }
    }
    if (m_emptyState && m_emptyState->isVisible())
        positionEmptyState();
    if (m_waveWidget) m_waveWidget->retranslateUi();
    if (m_hexWidget) m_hexWidget->retranslateUi();
}

void ProjectView::updateVersionTooltips()
{
    auto setTooltip = [](QComboBox *combo, const QString &description) {
        const QString current = combo->currentText();
        combo->setAccessibleDescription(description);
        combo->setToolTip(current.isEmpty() ? description : QStringLiteral("<b>%1</b><br>%2")
            .arg(current.toHtmlEscaped(), description.toHtmlEscaped()));
    };
    setTooltip(m_versionCombo,
               tr("Selecting a saved snapshot asks to restore it as the working ROM."));
    setTooltip(m_cmpCombo,
               tr("Choose a reference to highlight differences without modifying the working ROM."));
}

void ProjectView::updateHeaderLayout()
{
    const auto margins = m_headerLayout->contentsMargins();
    const int availableWidth = width() - margins.left() - margins.right();
    const int versionMinWidth = m_workingControls->minimumSizeHint().width()
                              + m_referenceControls->minimumSizeHint().width() + m_versionLayout->spacing();
    const bool inlineTitle = availableWidth >= qMax(740, (5 * versionMinWidth + 2) / 3 + m_headerLayout->spacing());
    m_headerLayout->setDirection(inlineTitle ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
    m_headerLayout->setStretch(0, inlineTitle ? 2 : 0);
    m_headerLayout->setStretch(1, inlineTitle ? 3 : 0);

    const bool inlineVersions = availableWidth >= versionMinWidth;
    m_versionLayout->setDirection(inlineVersions ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);

    const bool inlineAddress = width() >= m_tabBar->sizeHint().width()
                             + m_addressControl->sizeHint().width() + 28;
    int addressRow, column, rowSpan, columnSpan;
    m_viewControls->getItemPosition(m_viewControls->indexOf(m_addressControl),
                                   &addressRow, &column, &rowSpan, &columnSpan);
    const int requiredRow = inlineAddress ? 0 : 1;
    if (addressRow == requiredRow) return;

    m_viewControls->removeWidget(m_tabBar);
    m_viewControls->removeWidget(m_addressControl);
    m_viewControls->removeWidget(m_viewHelpRow);
    m_viewControls->addWidget(m_tabBar, 0, 0, 1, inlineAddress ? 1 : 2, Qt::AlignLeft);
    m_viewControls->addWidget(m_addressControl, requiredRow, 1, Qt::AlignRight | Qt::AlignVCenter);
    m_viewControls->addWidget(m_viewHelpRow, 1, 0, 1, inlineAddress ? 2 : 1);
}

void ProjectView::updateWaveformUndo()
{
    m_waveUndo->setVisible(m_viewStack->currentIndex() == 1);
    m_waveUndo->setEnabled(m_project && m_project->canUndoRomEdit());
}

// ── View switching ────────────────────────────────────────────────────────────

void ProjectView::switchView(int index)
{
    const int prevIndex = m_viewStack->currentIndex();

    // ── Sync scroll position between Text ↔ 2D ──────────────────────────
    // Convert the current view's scroll position to a byte offset,
    // then apply it to the target view.
    if (prevIndex != index && m_project && !m_project->currentData.isEmpty()) {
        if (prevIndex == 0 && index == 1) {
            // Text → 2D: carry hex scroll position to waveform
            int row = m_hexWidget->verticalScrollBar()->value();
            uint32_t byteOff = (uint32_t)row * m_hexWidget->bytesPerRow();
            m_waveWidget->showROM(m_project->currentData, m_hexWidget->getOriginalData());
            m_waveWidget->goToAddress(byteOff);
        } else if (prevIndex == 1 && index == 0) {
            // 2D → Text: carry waveform scroll position to hex view
            uint32_t byteOff = (uint32_t)m_waveWidget->scrollOffset();
            m_hexWidget->goToAddress(byteOff);
        }
    }

    m_viewStack->setCurrentIndex(index);
    updateWaveformUndo();
    m_tabBar->blockSignals(true);
    m_tabBar->setCurrentIndex(index);
    m_tabBar->blockSignals(false);
    m_viewHint->setText(m_tabBar->tabToolTip(index));
    m_viewHint->setToolTip(m_viewHint->text());

    if (index == 1 && m_project && !m_project->currentData.isEmpty()) {
        // Only reload ROM if we haven't already done it in the sync block above
        if (prevIndex != 0)
            m_waveWidget->showROM(m_project->currentData, m_hexWidget->getOriginalData());
    }
    if (index == 2 && m_selectedMap.dimensions.x > 0 && m_project) {
        m_map3d->setOriginalData(m_project->originalData);
        m_map3d->showMap(m_project->currentData, m_selectedMap, m_project->byteOrder);
    }
}

// ── Empty-state overlay ───────────────────────────────────────────────────────
//
// Shown over the view stack while the active project has no maps. The card is
// parented to m_viewStack (not added to a layout) so it floats above whichever
// view is current; positionEmptyState() keeps it centred on resize. The import
// button invokes MainWindow's existing actImportA2L slot via QMetaObject.

void ProjectView::buildEmptyState()
{
    if (!m_viewStack) return;

    m_emptyState = new QWidget(m_viewStack);
    m_emptyState->setObjectName("pvEmptyState");
    m_emptyState->setAttribute(Qt::WA_StyledBackground, true);
    m_emptyState->hide();

    auto *card = new QVBoxLayout(m_emptyState);
    card->setContentsMargins(20, 14, 16, 18);
    card->setSpacing(8);

    auto *topRow = new QHBoxLayout();
    m_emptyTitle = new QLabel();
    m_emptyTitle->setObjectName("pvEmptyTitle");
    m_emptyTitle->setWordWrap(true);
    topRow->addWidget(m_emptyTitle, 1);
    auto *closeBtn = new QPushButton(UI::icon(UI::Glyph::Close, 14), QString());
    closeBtn->setIconSize(QSize(14, 14));
    closeBtn->setObjectName("pvDismiss");
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setFixedSize(26, 26);
    connect(closeBtn, &QPushButton::clicked, this, [this]() {
        if (!m_project) return;
        m_project->noMapsHintDismissed = true;
        m_project->modified = true;
        emit m_project->dataChanged();   // triggers debounced autosave
        updateEmptyState();
    });
    topRow->addWidget(closeBtn, 0, Qt::AlignTop);
    card->addLayout(topRow);

    m_emptyBody = new QLabel();
    m_emptyBody->setWordWrap(true);
    card->addWidget(m_emptyBody);

    m_emptyImportBtn = new QPushButton();
    m_emptyImportBtn->setObjectName("primary");
    m_emptyImportBtn->setCursor(Qt::PointingHandCursor);
    connect(m_emptyImportBtn, &QPushButton::clicked, this, [this]() {
        triggerMainWindowAction("actImportA2L",
            QStringList{ tr("Import A2L…"), QStringLiteral("Import A2L…") });
    });
    card->addSpacing(4);
    card->addWidget(m_emptyImportBtn, 0, Qt::AlignLeft);

    m_emptyState->adjustSize();
    positionEmptyState();
}

void ProjectView::updateEmptyState()
{
    if (!m_emptyState) return;
    // Hide the "No maps yet" prompt when EITHER real maps OR auto-detected
    // overlays are present. Showing the "import A2L / scan for maps"
    // helper while autoDetectedMaps already lists 1400+ candidates was
    // confusing — the user was being asked to do something that had
    // already happened automatically.
    const bool hasRealMaps  = m_project && !m_project->maps.isEmpty();
    const bool hasAutoMaps  = m_project && !m_project->autoDetectedMaps.isEmpty();
    const bool dismissed    = m_project && m_project->noMapsHintDismissed;
    if (!m_project || hasRealMaps || hasAutoMaps || dismissed) {
        m_emptyState->hide();
    } else {
        positionEmptyState();
        m_emptyState->show();
        m_emptyState->raise();
    }
}

void ProjectView::positionEmptyState()
{
    if (!m_emptyState || !m_viewStack) return;
    const int maxW = qMin(420, qMax(260, m_viewStack->width() - 80));
    m_emptyState->setMaximumWidth(maxW);
    m_emptyState->adjustSize();
    const QSize sz = m_emptyState->sizeHint();
    const int x = qMax(0, (m_viewStack->width()  - sz.width())  / 2);
    const int y = qMax(0, (m_viewStack->height() - sz.height()) / 2);
    m_emptyState->setGeometry(x, y, sz.width(), sz.height());
}

void ProjectView::triggerMainWindowAction(const char *slotName,
                                          const QStringList &fallbackTextHints)
{
    // Walk up the parent chain to find the QMainWindow that owns this view.
    QObject *o = parent();
    QMainWindow *mw = nullptr;
    while (o) {
        if (auto *w = qobject_cast<QMainWindow*>(o)) { mw = w; break; }
        o = o->parent();
    }
    if (!mw) {
        for (QWidget *top : QApplication::topLevelWidgets()) {
            if ((mw = qobject_cast<QMainWindow*>(top))) break;
        }
    }
    if (!mw) return;

    // Preferred: invoke the named slot directly. Falls through to the
    // text-based QAction lookup if invokeMethod fails (e.g. private method).
    if (slotName && QMetaObject::invokeMethod(mw, slotName, Qt::QueuedConnection))
        return;

    // Fallback: scan QActions for one whose text matches any hint. Mnemonic
    // ampersands are stripped before comparison to avoid locale drift.
    auto strip = [](QString s) { return s.remove(QLatin1Char('&')); };
    for (const QString &hint : fallbackTextHints) {
        const QString want = strip(hint);
        for (QAction *act : mw->findChildren<QAction*>()) {
            if (strip(act->text()).compare(want, Qt::CaseInsensitive) == 0) {
                act->trigger();
                return;
            }
        }
    }
}

void ProjectView::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    updateHeaderLayout();
    if (m_emptyState && m_emptyState->isVisible())
        positionEmptyState();
}

void ProjectView::setShowOriginalDiffOverlay(bool on)
{
    // Sprint B — push the overlay flag down to each child widget.  Each
    // widget owns its own rendering; here we only plumb the bit.
    if (m_hexWidget)  m_hexWidget->setShowOriginalDiffOverlay(on);
    if (m_waveWidget) m_waveWidget->setShowOriginalDiffOverlay(on);
    if (m_map3d)      m_map3d->setShowOriginalDiffOverlay(on);
}
