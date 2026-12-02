#include "mainwindow.h"
#include "appconstants.h"
#include "lua/LuaEngine.h"
#include "hexcomparedlg.h"
#include "diffpanel.h"
#include "savepoints/SavepointManager.h"
#include "annotations/AnnotationStore.h"
#include "io/MapListExporter.h"
#include "io/TuneReport.h"
#include "mapvaluecodec.h"
#include "io/XdfIo.h"
#include "io/OlsMapJson.h"
#include "edit/FindSimilarMapsDlg.h"
#include "edit/MapFingerprint.h"
#include "io/winols/SimilarFilesDlg.h"
#include "io/winols/BuildIndexProgressDlg.h"
#include "io/winols/SimilarityIndex.h"
#include "io/winols/WinOlsConfig.h"
#include "io/winols/OlsCfgParser.h"
#include "io/legion/LegionDlg.h"
#include "module/ModuleRegistry.h"
#include "module/ModulePanel.h"
#include "io/legion/Legion.h"
#include <QCryptographicHash>
#include <QUuid>
#include <QScopedValueRollback>
#include "savepoints/SavepointsPanel.h"
#include "debug/DebugLog.h"
#include <QDockWidget>
#include "DockManager.h"
#include "DockWidget.h"
#include "DockAreaWidget.h"
#include "FloatingDockContainer.h"
#include "IconProvider.h"
#include <QElapsedTimer>
#include <QScrollBar>
#ifdef RX14_DEBUG_RPC
#  include "debug/DebugRpc.h"
#  include "logger.h"
#  include <QJsonObject>
#  include <QJsonArray>
#  include <QDir>
#endif
#include "updatechecker.h"
#include "olsparser.h"
#include "kpimportdlg.h"
#include "frfimportdlg.h"
#include "valuesearchdlg.h"
#include "createmapdlg.h"
#include "mappropertiesdlg.h"
#include "folderpropertiesdlg.h"
#include "io/ols/OlsImporter.h"
#include "io/ols/OlsProjectBuilder.h"
#include "io/ols/OlsExporter.h"
#include "io/ols/MapAutoDetect.h"
#include "io/ols/EcuAutoDetect.h"
#include "io/ols/KpImporter.h"
#include <QDesktopServices>
#include <QProcess>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include "projectpropertiesdlg.h"
#include "projectmanagerdlg.h"
#include "projectregistry.h"
#include "appconfig.h"
#include "configdialog.h"
#include "aboutdialog.h"
#include "logindialog.h"
#include "apiclient.h"
#include "accountwidget.h"
#include "ecudetector.h"
#include "romparser.h"
#include "mappackdlg.h"
#include "patcheditordlg.h"
#include "dtcdialog.h"
#include "cloud/CloudToolsDlg.h"
#include "checksummanager.h"
#include "checksumelectdlg.h"
#include "obdunlock/obdunlock.h"
#include "logger.h"
#include "aifunctionsdlg.h"
#include "aiassistant.h"
#include "uiwidgets.h"
#include "uiicons.h"
#include "uiscale.h"
#include "commandpalette.h"
#include "trainingdialog.h"
#include "trainingcue.h"
#include "traininglocator.h"
#include "datalog/LogViewerWindow.h"
#include <QAbstractButton>
#include <QScreen>
#include <QShowEvent>
#include <QWindow>
#include <cmath>
#include "projectregistry.h"
#include <QStackedWidget>
#include <QListWidget>
#include <QListWidgetItem>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTreeWidgetItemIterator>
#include <QAbstractItemView>
#include <QApplication>
#include <QClipboard>
#include <QCheckBox>
#include <QDir>
#include <QMouseEvent>
#include <QPointer>
#include <QPainterPath>
#include <QRegularExpression>
#include <cstring>
#include <optional>
#include <QRandomGenerator>
#include <QStandardPaths>
#include <QFileDialog>
#include <QMenuBar>
#include <QToolBar>
#include <QHelpEvent>
#include <QToolTip>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QTextBrowser>
#include <QHBoxLayout>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>
#include <QFile>
#include <QFileInfo>
#include <QSaveFile>
#include <QScopeGuard>
#include <QStyle>
#include <QMessageBox>
#include <QInputDialog>
#include <QCloseEvent>
#include <QFutureWatcher>
#include <QtConcurrent>
#include <QEventLoop>
#include <QProgressDialog>
#include <QTimer>
#include <QHeaderView>
#include <QMenu>
#include <QLabel>
#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QDialog>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QPainter>
#include <QFont>
#include <QLibraryInfo>
#include <QSettings>
#include <QSlider>
#include <QTemporaryFile>
#include <QTemporaryDir>
#include <QLocale>
#include <QDateTime>
#include <QScrollArea>
#include <QPixmap>
#include <QGridLayout>
#include <QSignalBlocker>
#include <QRadialGradient>
#include <QUrl>
#include <functional>
#include <numeric>

static const int kTreeFolderRole = Qt::UserRole + 5;
static const int kTreeGlyphRole = Qt::UserRole + 16;

// ADS persists a layout by dock object name. QObject addresses are only valid
// for one process, so derive names from project/map identities that survive a
// normal close and re-open instead.
static QString workspaceProjectKey(const Project *project)
{
    if (!project)
        return QStringLiteral("no-project");

    QFileInfo projectFile(project->filePath);
    const QString identity = !project->filePath.isEmpty()
        ? (projectFile.canonicalFilePath().isEmpty()
               ? projectFile.absoluteFilePath()
               : projectFile.canonicalFilePath())
        : QStringLiteral("%1|%2")
              .arg(project->name,
                   project->createdAt.toString(Qt::ISODateWithMs));
    const QByteArray digest = QCryptographicHash::hash(
        identity.toUtf8(), QCryptographicHash::Sha256).toHex();
    return QString::fromLatin1(digest.left(16));
}

static QString mapTreeKey(const Project *project, const MapInfo &map)
{
    return QStringLiteral("%1:%2:%3")
        .arg(workspaceProjectKey(project))
        .arg(map.cellDataStart(), 0, 16)
        .arg(map.id.isEmpty() ? map.name : map.id);
}

// ── Icon factory ──────────────────────────────────────────────────────────────
// Creates a 22×22 icon by rendering a short symbol string in the given colour.
// Used for all icon-only toolbar buttons.

static int s_iconSize = 28;

// Filesystem-safe default basename for the project's .rx14proj file.
//
// For OLS-imported projects we want `OLS_<brand>_<model>_<ecu>` so the
// saved file is self-describing in Finder. For non-OLS projects we keep
// the existing `displayName()` behaviour.
//
// Spaces collapse to `_` and a small whitelist of FS-hostile characters
// (/, \, :, *, ?, ", <, >, |) is replaced with `_` so the user is never
// prompted to fix the name on Windows or macOS.
static QString suggestedProjectBasename(const Project *p)
{
    auto sanitize = [](QString s) {
        s = s.trimmed();
        static const QRegularExpression bad(QStringLiteral("[ /\\\\:\\*\\?\"<>|]+"));
        s.replace(bad, QStringLiteral("_"));
        // Collapse runs of underscores
        static const QRegularExpression dup(QStringLiteral("_+"));
        s.replace(dup, QStringLiteral("_"));
        // Strip leading/trailing underscores
        while (s.startsWith('_')) s.remove(0, 1);
        while (s.endsWith('_'))   s.chop(1);
        return s;
    };
    if (!p) return QStringLiteral("project");

    // OLS-origin projects carry captured per-segment metadata; non-empty
    // olsSegments == "imported from .ols".
    const bool fromOls = !p->olsSegments.isEmpty();

    if (fromOls) {
        QStringList parts;
        parts << QStringLiteral("OLS");
        if (!p->brand.isEmpty())   parts << sanitize(p->brand);
        if (!p->model.isEmpty())   parts << sanitize(p->model);
        if (!p->ecuType.isEmpty()) parts << sanitize(p->ecuType);
        // Drop empties from sanitize (e.g. brand was just whitespace).
        parts.removeAll(QString());
        if (parts.size() == 1) {
            // Brand/model/ecu all empty — fall back to displayName so user
            // gets *something* recognisable, still prefixed with OLS.
            const QString fallback = sanitize(p->displayName());
            if (!fallback.isEmpty()) parts << fallback;
        }
        return parts.join(QLatin1Char('_'));
    }
    return sanitize(p->displayName());
}

static QDir projectRecoveryDirectory()
{
    return QDir(ProjectRegistry::defaultProjectDir() + QStringLiteral("/recovery"));
}

static QMap<QString, uint32_t> adoptedLinkedOffsets(const QVector<MapInfo> &maps, const LinkedRom &rom)
{
    QHash<QString, int> occurrences;
    for (const auto &map : maps) ++occurrences[map.name];
    QMap<QString, uint32_t> adopted;
    for (const auto &map : maps) {
        const auto address = rom.mapOffsets.constFind(map.name);
        if (address == rom.mapOffsets.cend() || occurrences.value(map.name) != 1
            || rom.mapConfidence.value(map.name, 100) < 50) continue;
        const quint64 end = quint64(*address) + map.mapDataOffset + map.cellDataLength();
        if (end <= quint64(rom.data.size())) adopted.insert(map.name, *address);
    }
    return adopted;
}

static QString projectRecoveryKey(const QString &path)
{
    return QString::fromLatin1(QCryptographicHash::hash(QFileInfo(path).absoluteFilePath().toUtf8(),
                                                      QCryptographicHash::Sha256).toHex().left(16));
}

static QIcon makeLabelIcon(const QString &sym, const QColor &color, int ptSize = -1)
{
    const int S = s_iconSize;
    const qreal dpr = qApp->devicePixelRatio();
    const int pxS = qRound(S * dpr);

    QPixmap pm(pxS, pxS);
    pm.setDevicePixelRatio(dpr);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::TextAntialiasing);
    p.setRenderHint(QPainter::Antialiasing);

    // Detect CJK: if any character is > U+2E80, it's CJK
    bool hasCJK = false;
    for (const QChar &ch : sym)
        if (ch.unicode() > 0x2E80) { hasCJK = true; break; }

    // CJK gets bigger font (80% of S), Latin gets smaller (60% of S)
    int pxFont = (ptSize > 0) ? ptSize : (hasCJK ? (S * 8 / 10) : (S * 6 / 10));
    QFont f = UI::uiFont(10, QFont::Bold);
    f.setStyleHint(QFont::SansSerif);
    f.setPixelSize(pxFont);
    QFontMetrics fm(f);
    while (fm.horizontalAdvance(sym) > S - 2 && pxFont > 8) {
        pxFont--;
        f.setPixelSize(pxFont);
        fm = QFontMetrics(f);
    }

    p.setFont(f);
    p.setPen(color);
    p.drawText(QRectF(0, 0, S, S), Qt::AlignCenter, sym);
    return QIcon(pm);
}

static QIcon mapSidebarIcon(UI::Glyph glyph, int size = 14)
{
    const auto &colors = AppConfig::instance().colors;
    switch (glyph) {
    case UI::Glyph::Folder:
    case UI::Glyph::FolderOpen:
    case UI::Glyph::History:
    case UI::Glyph::Table:
    case UI::Glyph::Chip:
        return UI::icon(glyph, QColor(Theme::resolveStyleSheet("${uiAccentInk}")), size);
    case UI::Glyph::Curve:
        return UI::icon(glyph, QColor(colors.uiBg.lightness() > 128 ? "#65469a" : "#c7b5f3"), size);
    case UI::Glyph::Value:
    case UI::Glyph::Target:
    case UI::Glyph::Check:
        return UI::icon(glyph, QColor(Theme::resolveStyleSheet("${uiSuccess}")), size);
    case UI::Glyph::Edit:
    case UI::Glyph::Star:
        return UI::icon(glyph, QColor(Theme::resolveStyleSheet("${uiWarning}")), size);
    default:
        return UI::icon(glyph, colors.uiTextDim, size);
    }
}

static QIcon modifiedFilterIcon(bool active)
{
    const auto &colors = AppConfig::instance().colors;
    return UI::icon(UI::Glyph::Filter,
        active ? QColor(Theme::resolveStyleSheet("${uiWarning}")) : colors.uiTextDim, 16);
}

static void setTreeGlyph(QTreeWidgetItem *item, UI::Glyph glyph, const QIcon &icon)
{
    item->setData(0, kTreeGlyphRole, static_cast<int>(glyph));
    item->setIcon(0, icon);
}

static const QIcon &cachedTreeIcon(QHash<int, QIcon> &icons, UI::Glyph glyph)
{
    const int key = static_cast<int>(glyph);
    const auto it = icons.constFind(key);
    if (it != icons.cend())
        return it.value();
    return icons.insert(key, mapSidebarIcon(glyph)).value();
}

struct DockButtonGlyph {
    ads::eIcon role;
    const char *objectName;
    UI::Glyph glyph;
};

static constexpr DockButtonGlyph kDockButtonGlyphs[] = {
    { ads::TabCloseIcon, "tabCloseButton", UI::Glyph::Close },
    { ads::AutoHideIcon, "dockAreaAutoHideButton", UI::Glyph::Pin },
    { ads::DockAreaMenuIcon, "tabsMenuButton", UI::Glyph::ChevronDown },
    { ads::DockAreaUndockIcon, "detachGroupButton", UI::Glyph::Undock },
    { ads::DockAreaCloseIcon, "dockAreaCloseButton", UI::Glyph::Close },
    { ads::DockAreaMinimizeIcon, "dockAreaMinimizeButton", UI::Glyph::Minimize },
};

static QString fmtSize(qint64 b)
{
    if (b < 1024)    return QString::number(b) + " B";
    if (b < 1048576) return QString::number(b / 1024.0, 'f', 1) + " KB";
    return QString::number(b / 1048576.0, 'f', 1) + " MB";
}

// ══════════════════════════════════════════════════════════════════════════════



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    LOG_INFO(QStringLiteral("MainWindow ctor BEGIN"));
    // Keep the application side panels flexible. Document docking itself is
    // handled by the ADS workspace below.
    setDockOptions(dockOptions() | QMainWindow::AllowNestedDocks
                   | QMainWindow::AllowTabbedDocks
                   | QMainWindow::GroupedDragging);
    setAcceptDrops(true);

    m_parser  = new A2LParser(this);

    // ── Central: left panel | unified document dock host ───────────────
    m_mainSplitter = new QSplitter(Qt::Horizontal);
    m_mainSplitter->setHandleWidth(3);

    buildLeftPanel();
    m_mainSplitter->addWidget(m_leftPanel);

    // ADS gives document windows proper tab/split/float/re-dock behaviour
    // without reserving geometry for an inert central widget.
#ifdef Q_OS_MACOS
    // macOS compositing handles live (opaque) undocking poorly — flicker and
    // stuck drags when a panel is torn out. Use the non-opaque drag preview.
    ads::CDockManager::setConfigFlags(
        ads::CDockManager::DefaultNonOpaqueConfig
        | ads::CDockManager::AllTabsHaveCloseButton
        | ads::CDockManager::FocusHighlighting);
#else
    ads::CDockManager::setConfigFlags(
        ads::CDockManager::DefaultOpaqueConfig
        | ads::CDockManager::AllTabsHaveCloseButton
        | ads::CDockManager::FocusHighlighting);
#endif
    m_dockManager = new ads::CDockManager();
    m_dockManager->setObjectName(QStringLiteral("workspaceDockManager"));
    // Dock chrome colors come from applyDockManagerTheme(), invoked via
    // applyUiTheme() below and on every later theme change.
    connect(m_dockManager, &ads::CDockManager::focusedDockWidgetChanged, &m_workspaceConnections,
            [this](ads::CDockWidget *, ads::CDockWidget *current) {
        if (!current)
            return;
        m_activeWorkspaceDock = current;
        onWorkspaceDockActivated();
        updateMapTreeEditorAccents();
    });
    m_mainSplitter->addWidget(m_dockManager);

    // Sprint L Iter 1 — initialize embedded Lua engine.
    // Safe to call here: the workspace host exists, MainWindow itself is `this`.
    lua::LuaEngine::instance().initialize(this);

    // Lua scripts run on a worker thread; keep destructive project UI gated
    // while one is active so user actions do not compete with scripted edits.
    connect(&lua::LuaEngine::instance(),
            &lua::LuaEngine::scriptRunningChanged,
            this, [this](bool running) {
        if (m_actClose) m_actClose->setEnabled(!running);
        if (running) {
            statusBar()->showMessage(
                tr("Lua script running..."),
                0);
        } else {
            statusBar()->clearMessage();
        }
    });

    // ── AI Assistant right panel ──────────────────────────────────────
    m_aiAssistant = new AIAssistant(this);
    m_aiAssistant->setMinimumWidth(280);
    m_aiAssistant->setMaximumWidth(600);
    m_aiAssistant->hide();  // hidden by default; toggle via action
    m_mainSplitter->addWidget(m_aiAssistant);

    m_mainSplitter->setStretchFactor(0, 0);
    m_mainSplitter->setStretchFactor(1, 1);
    m_mainSplitter->setStretchFactor(2, 0);
    m_mainSplitter->setSizes({270, 1130, 0});

    connect(m_aiAssistant, &AIAssistant::projectModified, this, [this]() {
        // A dock/menu may own focus, so refresh every live project view rather
        // than relying on the currently active dock.
        for (auto *pv : projectViews())
            if (auto *p = pv->project()) emit p->dataChanged();
        refreshProjectTree();
    });

    buildActions();
    buildMenuBar();
    buildToolBars();

    // Ensure Preferences is ALWAYS visible in Misc menu — guard on every show
    connect(m_menuMisc, &QMenu::aboutToShow, this, [this]() {
        if (m_actPreferences && !m_menuMisc->actions().contains(m_actPreferences)) {
            m_menuMisc->addSeparator();
            m_menuMisc->addAction(m_actPreferences);
        }
    });

    connect(m_parser, &A2LParser::progress, this, [this](const QString &msg, int pct) {
        statusBar()->showMessage(
            tr("Parsing A2L…  %1  (%2%)").arg(msg).arg(pct));
    });

    statusBar()->showMessage(tr("Ready  —  Open a ROM file or project to begin."));

    // Persistent map-scan indicator in the status bar. Hidden by default,
    // shown from runMapAutoDetectOnImport() while a scan is in flight.
    // Gives the user visible confirmation that something's happening in
    // the background — previously the scan was silent and invisible.
    m_scanStatusWidget = new QWidget(this);
    {
        auto *lay = new QHBoxLayout(m_scanStatusWidget);
        lay->setContentsMargins(8, 0, 8, 0);
        lay->setSpacing(6);
        m_scanStatusLabel = new QLabel(tr("Scanning ROM for maps…"),
                                       m_scanStatusWidget);
        m_scanStatusLabel->setStyleSheet("color:#d29922;font-weight:bold");
        m_scanStatusBar = new QProgressBar(m_scanStatusWidget);
        m_scanStatusBar->setRange(0, 0);              // indeterminate busy
        m_scanStatusBar->setTextVisible(false);
        m_scanStatusBar->setFixedHeight(12);
        m_scanStatusBar->setFixedWidth(140);
        lay->addWidget(m_scanStatusLabel);
        lay->addWidget(m_scanStatusBar);
        m_scanStatusWidget->hide();
    }
    statusBar()->addPermanentWidget(m_scanStatusWidget);

    // VSCode-style auto-save indicator: "✓ Saved 12s ago" / "● Modified".
    // Refreshes on every save event and via a 1Hz ticker so the elapsed
    // time stays current without the user having to do anything.
    auto *saveStatus = new QWidget(statusBar());
    auto *saveStatusLayout = new QHBoxLayout(saveStatus);
    saveStatusLayout->setContentsMargins(0, 0, 0, 0);
    saveStatusLayout->setSpacing(4);
    m_saveStatusIcon = new QLabel(saveStatus);
    m_saveStatusIcon->hide();
    m_saveStatusLabel = new QLabel(saveStatus);
    saveStatusLayout->addWidget(m_saveStatusIcon);
    saveStatusLayout->addWidget(m_saveStatusLabel);
    m_recoveryButton = new QToolButton(saveStatus);
    m_recoveryButton->setObjectName(QStringLiteral("projectRecoveryStatusButton"));
    m_recoveryButton->setAutoRaise(true);
    m_recoveryButton->setToolButtonStyle(Qt::ToolButtonTextOnly);
    m_recoveryButton->setText(tr("Recovery Copies"));
    m_recoveryButton->hide();
    connect(m_recoveryButton, &QToolButton::clicked, this, &MainWindow::openRecoveryCopy);
    saveStatusLayout->addWidget(m_recoveryButton);
    statusBar()->addPermanentWidget(saveStatus);
    m_saveStatusTickTimer = new QTimer(this);
    m_saveStatusTickTimer->setInterval(1000);
    connect(m_saveStatusTickTimer, &QTimer::timeout,
            this, &MainWindow::updateAutoSaveStatus);
    m_saveStatusTickTimer->start();

    m_accountWidget = new AccountWidget(this);
    statusBar()->addPermanentWidget(m_accountWidget);

    resize(1440, 880);

    // ── Load persisted config (colors etc.) ───────────────────────────
    AppConfig::instance().load();
    applyUiTheme();
    // Map-list label style (short id vs id + description) is a display
    // setting — rebuild the tree so toggling it in Preferences shows live.
    connect(&AppConfig::instance(), &AppConfig::displaySettingsChanged,
            this, [this]() { refreshProjectTree(); });
    connect(&AppConfig::instance(), &AppConfig::colorsChanged,
            this, [this]() {
        applyUiTheme();
        // DON'T rebuild the left panel — it causes tree state loss
        // and layout glitches. The global QSS handles backgrounds.
        // Just force repaint on the tree and its children.
        if (m_projectTree) {
            m_projectTree->update();
            m_projectTree->viewport()->update();
        }
        // Rebuild welcome page
        if (m_welcomePage && m_centralStack) {
            const int prevIdx = m_centralStack->currentIndex();
            const int wIdx = m_centralStack->indexOf(m_welcomePage);
            if (wIdx >= 0) m_centralStack->removeWidget(m_welcomePage);
            m_welcomePage->deleteLater();
            m_welcomePage = nullptr;
            buildWelcomePage();
            m_centralStack->insertWidget(0, m_welcomePage);
            m_centralStack->setCurrentIndex(prevIdx);
        }
        // Refresh every document dock and its descendants with the new palette.
        for (const auto &record : std::as_const(m_workspaceViews)) {
            if (!record.content) continue;
            record.content->update();
            for (auto *child : record.content->findChildren<QWidget*>())
                child->update();
        }
    });

    // ── Update checker ─────────────────────────────────────────────────
    m_updateBar = new QFrame();
    m_updateBar->setStyleSheet(
        "QFrame{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 rgba(31,111,235,.15), stop:0.5 rgba(124,58,237,.12), stop:1 rgba(31,111,235,.15));"
        "border-bottom:1px solid rgba(31,111,235,.4);padding:0}");
    m_updateBar->hide();
    auto *ubLay = new QHBoxLayout(m_updateBar);
    ubLay->setContentsMargins(12,6,12,6);
    ubLay->setSpacing(10);
    // Animated pulse dot
    auto *dotLabel = new QLabel();
    const auto setPulse = [dotLabel](bool bright) {
        const QColor green(Theme::resolveStyleSheet("${uiSuccess}"));
        const auto pulse = UI::icon(UI::Glyph::Value, bright ? green : green.lighter(135), 12);
        dotLabel->setPixmap(pulse.pixmap(QSize(12, 12), dotLabel->devicePixelRatioF()));
    };
    setPulse(true);
    ubLay->addWidget(dotLabel);
    // Pulsing animation for dot
    auto *pulseTimer = new QTimer(dotLabel);
    connect(pulseTimer, &QTimer::timeout, dotLabel, [setPulse]() {
        static bool bright = false;
        setPulse(bright);
        bright = !bright;
    });
    pulseTimer->start(800);

    m_updateLabel = new QLabel();
    m_updateLabel->setStyleSheet("color:" + AppConfig::instance().colors.uiText.name() + ";font-size:9pt;font-weight:500");
    ubLay->addWidget(m_updateLabel, 1);
    m_updateProgress = new QProgressBar();
    m_updateProgress->setFixedWidth(160);
    m_updateProgress->setFixedHeight(6);
    m_updateProgress->setRange(0, 100);
    m_updateProgress->setTextVisible(false);
    m_updateProgress->setStyleSheet(
        "QProgressBar{background:rgba(255,255,255,.08);border:none;border-radius:3px}"
        "QProgressBar::chunk{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 " + AppConfig::instance().colors.uiAccent.name() + ",stop:1 #7c3aed);border-radius:3px}");
    m_updateProgress->hide();
    ubLay->addWidget(m_updateProgress);
    m_updateBtn = new QPushButton(tr("Update Now"));
    auto *ubBtn = m_updateBtn;
    ubBtn->setIcon(UI::icon(UI::Glyph::Import, QColor(Qt::white), 15));
    ubBtn->setCursor(Qt::PointingHandCursor);
    ubBtn->setStyleSheet(
        "QPushButton{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 " + AppConfig::instance().colors.uiAccent.name() + ",stop:1 #7c3aed);color:white;border:none;border-radius:4px;"
        "padding:5px 20px;font-weight:bold;font-size:9pt}"
        "QPushButton:hover{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,"
        "stop:0 " + AppConfig::instance().colors.uiAccent.lighter(120).name() + ",stop:1 #9b5de5)}");
    ubLay->addWidget(ubBtn);
    auto *ubClose = new QPushButton();
    ubClose->setObjectName(QStringLiteral("updateBarClose"));
    ubClose->setIcon(UI::icon(UI::Glyph::Close, AppConfig::instance().colors.uiTextDim, 15));
    ubClose->setAccessibleName(tr("Close"));
    ubClose->setFixedSize(28,28);
    ubClose->setCursor(Qt::PointingHandCursor);
    ubClose->setStyleSheet("QPushButton{background:none;color:" + AppConfig::instance().colors.uiTextDim.name() + ";border:none;font-size:11pt}"
                           "QPushButton:hover{color:" + AppConfig::instance().colors.uiText.name() + "}");
    ubLay->addWidget(ubClose);
    // Insert update bar above the central widget
    auto *centralWrap = new QWidget();
    auto *cwLay = new QVBoxLayout(centralWrap);
    cwLay->setContentsMargins(0,0,0,0);
    cwLay->setSpacing(0);
    cwLay->addWidget(m_updateBar);
    m_trainingGuide = new TrainingGuide(centralWrap);
    m_trainingGuide->hide();
    cwLay->addWidget(m_trainingGuide);
    connect(m_trainingGuide, &TrainingGuide::closeRequested, this, [this] {
        clearTrainingInteraction();
        m_trainingGuide->hide();
    });
    connect(m_trainingGuide, &TrainingGuide::courseRequested, this, [this] {
        clearTrainingInteraction();
        m_trainingGuide->hide();
        showTraining();
    });
    connect(m_trainingGuide, &TrainingGuide::practiceRequested, this, &MainWindow::showTrainingPractice);
    connect(m_trainingGuide, &TrainingGuide::actionRequested, this, &MainWindow::startTrainingStep);
    connect(m_trainingGuide, &TrainingGuide::stepChanged, this, &MainWindow::startTrainingStep);
    connect(m_trainingGuide, &TrainingGuide::locatorRequested, this, &MainWindow::showTrainingLocator);

    // Stack: [0] welcome page, [1] unified document workspace with sidebars
    m_centralStack = new QStackedWidget();
    buildWelcomePage();
    m_centralStack->addWidget(m_welcomePage);  // page 0
    m_centralStack->addWidget(m_mainSplitter); // page 1
    cwLay->addWidget(m_centralStack, 1);
    setCentralWidget(centralWrap);
    updateCentralPage();

    // Rebuild the welcome page whenever login state flips so the account
    // ribbon appears/disappears live without requiring a restart.
    auto rebuildWelcome = [this]() {
        if (!m_centralStack || !m_welcomePage) return;
        const int prevIdx = m_centralStack->currentIndex();
        const int wIdx = m_centralStack->indexOf(m_welcomePage);
        if (wIdx >= 0) m_centralStack->removeWidget(m_welcomePage);
        m_welcomePage->deleteLater();
        m_welcomePage = nullptr;
        buildWelcomePage();
        m_centralStack->insertWidget(0, m_welcomePage);
        m_centralStack->setCurrentIndex(prevIdx);
    };
    connect(&ApiClient::instance(), &ApiClient::loginStateChanged,
            this, rebuildWelcome);
    // Also rebuild when the ProjectRegistry changes (new save, open, rename,
    // unregister) so the "Recent Projects" tiles stay fresh without restart.
    connect(&ProjectRegistry::instance(), &ProjectRegistry::changed,
            this, rebuildWelcome);

    connect(ubClose, &QPushButton::clicked, m_updateBar, &QFrame::hide);

    m_updateChecker = new UpdateChecker(this);
    connect(m_updateChecker, &UpdateChecker::updateAvailable,
            this, [this](const QString &ver, const QString &changelog, const QString &url) {
        m_updateUrl = url;
        m_updateVersion = ver;
        m_updateChangelog = changelog;
        m_updateLabel->setText(tr("Update available: <b>v%1</b> — %2").arg(ver, changelog));
        m_updateBar->show();
    });
    auto showUpdateResult = [this](const QString &title, const QString &message) {
        if (m_updateChecker->property("silent").toBool())
            return;

        QDialog dialog(this);
        dialog.setWindowTitle(title);
        dialog.setMinimumWidth(400);
        auto *layout = new QVBoxLayout(&dialog);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(12);
        layout->addWidget(UI::makeDialogIntro(title, message));
        auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok, &dialog);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        layout->addWidget(buttons);
        dialog.exec();
    };
    connect(m_updateChecker, &UpdateChecker::noUpdateAvailable,
            this, [this, showUpdateResult]() {
        showUpdateResult(tr("Updates"),
            tr("You are running the latest version (v%1).").arg(UpdateChecker::currentVersion()));
    });
    connect(m_updateChecker, &UpdateChecker::checkFailed, this,
            [this, showUpdateResult](const QString &err) {
        showUpdateResult(tr("Update Check Failed"), err);
    });
    connect(ubBtn, &QPushButton::clicked, this, [this]() {
        if (m_updateUrl.isEmpty()) return;
#ifdef Q_OS_WIN
        // Windows: download installer to temp and launch it
        m_updateLabel->setText(tr("Downloading update…"));
        m_updateProgress->setValue(0);
        m_updateProgress->show();
        auto *nam = new QNetworkAccessManager(this);
        QUrl dlUrl(m_updateUrl);
        QNetworkRequest req{dlUrl};
        req.setTransferTimeout(60000);
        auto *reply = nam->get(req);
        connect(reply, &QNetworkReply::downloadProgress, this,
                [this](qint64 received, qint64 total) {
            if (total > 0)
                m_updateProgress->setValue((int)(received * 100 / total));
        });
        connect(reply, &QNetworkReply::finished, this, [this, reply, nam]() {
            reply->deleteLater();
            nam->deleteLater();
            // GFW-friendly failure UX. The Romhex update CDN is blocked
            // for some users in mainland China; rather than leave a cryptic
            // status-bar message, surface a popup that explains the issue
            // and offers a one-click fallback to the browser (which can
            // route via the user's VPN / proxy / mirror more easily than
            // the in-app QNetworkAccessManager).
            auto showDlFailureDialog = [this](const QString &reason) {
                QMessageBox box(this);
                box.setIcon(QMessageBox::Warning);
                box.setWindowTitle(tr("Update download failed"));
                box.setTextFormat(Qt::RichText);
                box.setText(QString("<b>%1</b>").arg(
                    tr("The installer couldn't be downloaded.")));
                box.setInformativeText(
                    tr("Reason: %1\n\n"
                       "If you are in mainland China, the GFW (\u9632\u706b\u957f\u57ce) "
                       "may be blocking the update server. Try a VPN "
                       "(\u68af\u5b50) and retry, or click \"Open in browser\" "
                       "below to download the installer directly through "
                       "your browser (which can use your system proxy).")
                        .arg(reason));
                auto *openBtn = box.addButton(tr("Open in browser"),
                                              QMessageBox::AcceptRole);
                box.addButton(QMessageBox::Close);
                box.exec();
                if (box.clickedButton() == openBtn && !m_updateUrl.isEmpty())
                    QDesktopServices::openUrl(QUrl(m_updateUrl));
            };
            if (reply->error() != QNetworkReply::NoError) {
                m_updateLabel->setText(tr("Download failed: %1").arg(reply->errorString()));
                showDlFailureDialog(reply->errorString());
                return;
            }
            QByteArray data = reply->readAll();
            if (data.size() < 1024) { // too small to be a real installer
                const QString msg = tr("Server returned only %1 bytes — likely "
                                       "blocked or rate-limited.").arg(data.size());
                m_updateLabel->setText(tr("Download failed: file too small (%1 bytes)").arg(data.size()));
                showDlFailureDialog(msg);
                return;
            }
            QString tmpDir = QStandardPaths::writableLocation(QStandardPaths::TempLocation) + "/rx14-update";
            QDir().mkpath(tmpDir);
            QString tmpPath = tmpDir + "/RX14-Setup-" + QString::number(QRandomGenerator::global()->generate(), 16) + ".exe";
            QFile f(tmpPath);
            if (!f.open(QIODevice::WriteOnly)) {
                m_updateLabel->setText(tr("Failed to write installer to disk."));
                return;
            }
            f.write(data);
            f.close();
            m_updateLabel->setText(tr("Launching installer…"));
            if (!QProcess::startDetached(tmpPath, {"/SILENT", "/UPDATE"})) {
                m_updateLabel->setText(tr("Failed to launch installer."));
                return;
            }
            qApp->quit();
        });
#else
        // macOS/Linux: open browser to download page
        QDesktopServices::openUrl(QUrl(m_updateUrl));
#endif
    });
    // Check on startup (silent)
    QTimer::singleShot(3000, m_updateChecker, [this]() {
        m_updateChecker->setProperty("silent", true);
        m_updateChecker->checkForUpdates(true);
    });

    // ── Refresh entitlements on startup ─────────────────────────────────
    QTimer::singleShot(2000, this, []() {
        if (ApiClient::instance().isLoggedIn())
            ApiClient::instance().refreshEntitlements();
    });

    // ── Load saved language (retranslates UI if not English) ──────────
    QString lang = rx14::appSettings()
                   .value("language",
                          QLocale::system().name().section('_', 0, 0))
                   .toString();
    // Migrate old "zh" code to "zh_CN" (filename is rx14_zh_CN.qm)
    if (lang == "zh") lang = "zh_CN";
    loadLanguage(lang);

    // No intro wizard — the welcome empty-state in the central stack is shown
    // when no project is open, so the app opens straight to a usable surface.

    // ── Auto-save (debounced ~1.5s after last change) ────────────────────
    m_autoSaveTimer = new QTimer(this);
    m_autoSaveTimer->setSingleShot(true);
    m_autoSaveTimer->setInterval(5000); // 5s debounce — long enough for
                                         // mid-edit pauses, short enough
                                         // to feel "always saved".
    connect(m_autoSaveTimer, &QTimer::timeout, this, &MainWindow::autoSaveAll);

    // Auto-save mode: onWindowDeactivate — fire when romHEX14 loses focus.
    connect(qApp, &QApplication::applicationStateChanged,
            this, [this](Qt::ApplicationState s) {
        if (s == Qt::ApplicationInactive
            && rx14::appSettings().value("autoSaveMode", "afterDelay")
                   .toString() == "onWindowDeactivate") {
            autoSaveAll();
        }
    });

    // ── Debounce project-tree refreshes (150 ms) ─────────────────────────
    m_treeRefreshTimer = new QTimer(this);
    m_treeRefreshTimer->setSingleShot(true);
    m_treeRefreshTimer->setInterval(150);
    connect(m_treeRefreshTimer, &QTimer::timeout,
            this, [this](){ this->refreshProjectTreeNow(); });

    // Surface unsaved recovery copies from an earlier session.
    m_hasEarlierRecovery = !projectRecoveryDirectory().entryList({QStringLiteral("*-unsaved.rx14proj")}, QDir::Files).isEmpty();
    if (m_hasEarlierRecovery) {
        updateAutoSaveStatus();
        QTimer::singleShot(1500, this, [this]() {
            statusBar()->showMessage(tr("Unsaved recovery copies are available in Project → Open Recovery Copy."), 10000);
        });
    }

    // ── Differences panel (right-side QDockWidget) ─────────────────────────
    // Compare two open projects byte-by-byte, optionally copy diffs into a
    // third "target" project.  Toggled by m_actToggleDiff (View menu, Ctrl+D).
    m_diffPanel = new DiffPanel(this);
    m_diffDock = new QDockWidget(tr("Differences"), this);
    m_diffDock->setObjectName("diffDock");
    m_diffDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_diffDock->setFeatures(QDockWidget::DockWidgetMovable
                            | QDockWidget::DockWidgetClosable
                            | QDockWidget::DockWidgetFloatable);
    m_diffDock->setWidget(m_diffPanel);
    m_diffDock->setMinimumWidth(320);
    m_diffDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, m_diffDock);

    if (m_actToggleDiff) {
        connect(m_actToggleDiff, &QAction::toggled,
                m_diffDock, &QDockWidget::setVisible);
        connect(m_diffDock, &QDockWidget::visibilityChanged,
                m_actToggleDiff, &QAction::setChecked);
        // First time it's opened, push the current project list so something
        // is visible immediately.
        connect(m_diffDock, &QDockWidget::visibilityChanged, this,
                [this](bool on) {
            if (!on) return;
            m_diffPanel->setActiveProject(activeProject());
            m_diffPanel->setProjects(m_projects);
            m_diffPanel->setDisplayParams(m_dataSize, m_byteOrder,
                                          m_displayFmt, m_signed);
        });
    }
    connect(m_diffPanel, &DiffPanel::rowActivated,
            this, &MainWindow::onDiffRowActivated);
    connect(m_diffPanel, &DiffPanel::alignmentChanged,
            this, &MainWindow::onDiffAlignmentChanged);
    connect(m_diffPanel, &DiffPanel::copyApplied, this,
            [this](Project *target, int n) {
        statusBar()->showMessage(
            tr("Copied %1 word(s) into %2")
                .arg(n)
                .arg(target ? target->name : QString()),
            4000);
    });

    // ── Tuning Branches dock ──────────────────────────────────────────────
    // Per-project named savepoints (Ctrl+B).  Manager is owned by
    // MainWindow but rebound to the active project on every focus change
    // so the panel always reflects the project the user is editing.
    m_savepoints      = new SavepointManager(this);
    m_savepointsPanel = new SavepointsPanel(this);
    m_savepointsPanel->setManager(m_savepoints);

    m_savepointsDock = new QDockWidget(tr("Tuning Branches"), this);
    m_savepointsDock->setObjectName("savepointsDock");
    m_savepointsDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_savepointsDock->setFeatures(QDockWidget::DockWidgetMovable
                                  | QDockWidget::DockWidgetClosable
                                  | QDockWidget::DockWidgetFloatable);
    m_savepointsDock->setWidget(m_savepointsPanel);
    m_savepointsDock->setMinimumWidth(300);
    m_savepointsDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, m_savepointsDock);

    // ── Control-module panel (BCM) — hidden until a module dump is detected,
    // then auto-revealed and pinned on the right. Read-only in this build. ──
    m_modulePanel = new ModulePanel(this);
    m_moduleDock  = new QDockWidget(tr("Module"), this);
    m_moduleDock->setObjectName("moduleDock");
    m_moduleDock->setAllowedAreas(Qt::LeftDockWidgetArea | Qt::RightDockWidgetArea);
    m_moduleDock->setFeatures(QDockWidget::DockWidgetMovable
                              | QDockWidget::DockWidgetClosable
                              | QDockWidget::DockWidgetFloatable);
    m_moduleDock->setWidget(m_modulePanel);
    m_moduleDock->setMinimumWidth(360);
    m_moduleDock->hide();
    addDockWidget(Qt::RightDockWidgetArea, m_moduleDock);
    refreshModulePanel();   // initial (no-op until a module dump is active)

    if (m_actToggleSavepoints) {
        connect(m_actToggleSavepoints, &QAction::toggled,
                m_savepointsDock, &QDockWidget::setVisible);
        connect(m_savepointsDock, &QDockWidget::visibilityChanged,
                m_actToggleSavepoints, &QAction::setChecked);
    }

#ifdef RX14_DEBUG_RPC
    // ── Debug RPC server ───────────────────────────────────────────────────
    // localhost-only TCP JSON-line interface for inspecting & driving the UI
    // from external dev tools.  See src/debug/DebugRpc.h.
    m_debugRpc = new DebugRpc(this, this);
    m_debugRpc->start(48714);
    LOG_INFO(QStringLiteral("DebugRpc start() returned"));
#endif
}

// ── Language loading ──────────────────────────────────────────────────────────

void MainWindow::loadLanguage(const QString &lang)
{
    qApp->removeTranslator(&m_qtTr);
    qApp->removeTranslator(&m_appTr);

    const bool qtOk = m_qtTr.load("qtbase_" + lang, ":/qt-i18n")
        || m_qtTr.load("qt_" + lang, QLibraryInfo::path(QLibraryInfo::TranslationsPath));
    // Try resource first, then filesystem next to exe, then source dir
    bool appOk = m_appTr.load(":/i18n/rx14_" + lang + ".qm");
    if (!appOk) {
        QString exeDir = QCoreApplication::applicationDirPath();
        appOk = m_appTr.load(exeDir + "/rx14_" + lang + ".qm");
    }
    if (!appOk) {
        appOk = m_appTr.load(QCoreApplication::applicationDirPath()
                             + "/../../translations/rx14_" + lang + ".qm");
    }
    qWarning() << "loadLanguage:" << lang
               << "app loaded:" << appOk << "Qt loaded:" << qtOk;

    qApp->installTranslator(&m_qtTr);
    qApp->installTranslator(&m_appTr);

    rx14::appSettings().setValue("language", lang);

    // Map-list naming default follows the language (Chinese → long names)
    // until the user pins a choice in Preferences.  Emits
    // displaySettingsChanged, which rebuilds the project tree.
    AppConfig::instance().reapplyLanguageDefaults();

    qApp->setFont(UI::applicationFont(lang));
    retranslateUi();

    // Also retranslate any open ProjectViews.
    for (auto *pv : projectViews()) pv->retranslateUi();
    for (auto *editor : mapEditorViews())
        editor->retranslateUi();
    if (m_accountWidget)
        m_accountWidget->retranslateUi();
    if (m_aiAssistant)
        m_aiAssistant->retranslateUi();

    // Re-parse + rebuild the module (BCM) panel so its data labels and its own
    // strings pick up the new language (both are tr()'d at parse/build time).
    refreshModulePanel();


}

// ── Left panel ────────────────────────────────────────────────────────────────

static QProgressDialog *makeTranslationProgress(QWidget *parent, const QString &title,
                                                const QString &message, const QString &cancel,
                                                int total)
{
    auto *progress = new QProgressDialog(message, cancel, 0, total, parent);
    progress->setWindowTitle(title);
    progress->setObjectName("translationProgress");
    auto *status = UI::makeHelpLabel(message);
    status->setTextFormat(Qt::PlainText);
    progress->setLabel(status);
    Theme::setLocalStyleSheet(progress,
        "QProgressDialog#translationProgress { background:${uiBg}; }"
        "QProgressDialog#translationProgress QLabel { color:${uiText}; padding:7px 0; }"
        "QProgressDialog#translationProgress QProgressBar {"
        "  background:${uiPanel}; border:1px solid ${uiBorder}; border-radius:5px;"
        "  color:${uiText}; min-height:16px; text-align:center; }"
        "QProgressDialog#translationProgress QProgressBar::chunk {"
        "  background:${uiAccent}; border-radius:4px; }");
    progress->setWindowModality(Qt::WindowModal);
    progress->setMinimumDuration(0);
    progress->setAutoClose(false);
    progress->setAutoReset(false);
    progress->setValue(0);
    progress->setMinimumWidth(440);
    progress->resize(480, progress->sizeHint().height());
    return progress;
}

void MainWindow::buildLeftPanel()
{
    m_leftPanel = new QWidget();
    m_leftPanel->setMinimumWidth(260);
    m_leftPanel->setMaximumWidth(1100);
    auto *lay = new QVBoxLayout(m_leftPanel);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(0);

    // Title bar
    auto *titleBar = new QWidget();
    titleBar->setObjectName("mapSidebarBar");
    auto *titleLay = new QHBoxLayout(titleBar);
    titleLay->setContentsMargins(10, 3, 8, 3);
    titleLay->setSpacing(3);
    m_leftPanelTitle = new QLabel(tr("Map Selection"));
    m_leftPanelTitle->setObjectName("mapSidebarTitle");
    titleLay->addWidget(m_leftPanelTitle);
    titleLay->addStretch();

    // Font size control — –  9pt  +
    auto *btnFsMinus = m_treeFontDecrease = new QPushButton();
    btnFsMinus->setFixedSize(24, 24);
    btnFsMinus->setToolTip(tr("Decrease list font size"));
    btnFsMinus->setAccessibleName(btnFsMinus->toolTip());
    btnFsMinus->setObjectName("mapFontButton");

    m_treeFontLabel = new QLabel(QString("%1").arg(m_treeFontSize));
    m_treeFontLabel->setFixedWidth(24);
    m_treeFontLabel->setAlignment(Qt::AlignCenter);
    m_treeFontLabel->setObjectName("mapSidebarHint");

    auto *btnFsPlus = m_treeFontIncrease = new QPushButton();
    btnFsPlus->setFixedSize(24, 24);
    btnFsPlus->setToolTip(tr("Increase list font size"));
    btnFsPlus->setAccessibleName(btnFsPlus->toolTip());
    btnFsPlus->setObjectName("mapFontButton");

    titleLay->addWidget(btnFsMinus);
    titleLay->addWidget(m_treeFontLabel);
    titleLay->addWidget(btnFsPlus);

    connect(btnFsPlus, &QPushButton::clicked, this, [this]() {
        if (m_treeFontSize >= 16) return;
        ++m_treeFontSize;
        m_treeFontLabel->setText(QString("%1").arg(m_treeFontSize));
        refreshProjectTree();
    });
    connect(btnFsMinus, &QPushButton::clicked, this, [this]() {
        if (m_treeFontSize <= 7) return;
        --m_treeFontSize;
        m_treeFontLabel->setText(QString("%1").arg(m_treeFontSize));
        refreshProjectTree();
    });

    // Hidden language memory — not shown in UI, just remembers last pick
    m_langCombo = new QComboBox();
    m_langCombo->addItem("English", QStringLiteral("en"));
    m_langCombo->addItem("中文",     QStringLiteral("zh_CN"));
    m_langCombo->hide(); // never shown; dialog creates its own visible combo

    // AI Translate All button — lives in the title bar, right-aligned
    m_btnTranslateAll = new QPushButton(tr("✦ AI Translate").remove(QChar(0x2726)).trimmed());
    m_btnTranslateAll->setFixedHeight(20);
    m_btnTranslateAll->setIconSize(QSize(12, 12));
    m_btnTranslateAll->setStyleSheet(
        "QPushButton { background:#1a2a45; color:" + AppConfig::instance().colors.uiAccent.lighter(140).name() + "; border:1px solid " + AppConfig::instance().colors.uiAccent.name() + ";"
        " border-radius:3px; font-size:7pt; font-weight:bold; padding:0 7px; }"
        "QPushButton:hover { background:" + AppConfig::instance().colors.uiAccent.name() + "; color:#fff; }"
        "QPushButton:disabled { background:transparent; color:" + AppConfig::instance().colors.uiBorder.name() + "; border-color:" + AppConfig::instance().colors.buttonBg.name() + "; }");
    m_btnTranslateAll->setToolTip(tr("Sign in to use AI map translation"));
    m_btnTranslateAll->hide();
    titleLay->addWidget(m_btnTranslateAll);

    // Update button state on login change
    auto updateTxBtn = [this]() {
        const auto &api = ApiClient::instance();
        const bool loggedIn  = api.isLoggedIn();
        const bool hasModule = api.hasModule(QStringLiteral("translation"));
        m_btnTranslateAll->setVisible(loggedIn);
        m_btnTranslateAll->setEnabled(hasModule);
        if (loggedIn && !hasModule)
            m_btnTranslateAll->setToolTip(tr("AI Translation module not active"));
        else if (loggedIn)
            m_btnTranslateAll->setToolTip(tr("Translate all map names using AI"));
    };
    updateTxBtn();
    connect(&ApiClient::instance(), &ApiClient::loginStateChanged, this, updateTxBtn);

    // ── Translate All click handler ────────────────────────────────────
    connect(m_btnTranslateAll, &QPushButton::clicked, this, [this]() {
        auto *proj = activeProject();
        if (!proj || proj->maps.isEmpty()) return;

        // Collect all maps
        QVector<QPair<QString,QString>> items;
        items.reserve(proj->maps.size());
        for (const auto &m : proj->maps)
            items.append({m.name, m.description});

        // ── Pre-flight dialog ──────────────────────────────────────────────
        QDialog ask(this);
        ask.setWindowTitle(tr("AI Translation"));
        ask.setMinimumWidth(400);
        auto *askLay = new QVBoxLayout(&ask);
        askLay->setContentsMargins(16, 16, 16, 16);
        askLay->setSpacing(12);

        auto *scope = UI::makeCard(&ask);
        auto *scopeLayout = new QVBoxLayout(scope);
        scopeLayout->setContentsMargins(12, 10, 12, 11);
        scopeLayout->setSpacing(8);
        auto *askLabel = new QLabel(
            tr("<b>Translate %1 maps</b>").arg(items.size()), scope);
        askLabel->setTextFormat(Qt::RichText);
        askLabel->setProperty("dialogRole", "heading");
        askLabel->setWordWrap(true);
        scopeLayout->addWidget(askLabel);
        scopeLayout->addWidget(UI::makeHelpLabel(tr(
            "Run a sample of 25 maps first to verify quality, or translate everything now."), scope));

        // Language row
        auto *langRow = new QHBoxLayout();
        auto *langLabel = new QLabel(tr("Target language:"), &ask);
        auto *langCombo = new QComboBox(&ask);
        langCombo->addItem("English",  QStringLiteral("en"));
        langCombo->addItem("中文",      QStringLiteral("zh_CN"));
        langCombo->setCurrentIndex(m_langCombo->currentIndex() < langCombo->count()
                                   ? m_langCombo->currentIndex() : 0);
        langLabel->setBuddy(langCombo);
        langRow->addWidget(langLabel);
        langRow->addWidget(langCombo, 1);

        // Buttons row
        auto *btnRow  = new QHBoxLayout();
        auto *btnCancel = new QPushButton(tr("Cancel"), &ask);
        auto *btnSample = new QPushButton(tr("Sample (25)"), &ask);
        auto *btnAll    = UI::makePrimaryButton(tr("Translate All"), &ask);
        btnAll->setDefault(true);
        btnRow->addWidget(btnCancel);
        btnRow->addStretch();
        btnRow->addWidget(btnSample);
        btnRow->addWidget(btnAll);

        askLay->addWidget(scope);
        askLay->addLayout(langRow);
        askLay->addLayout(btnRow);
        ask.resize(460, ask.sizeHint().height());

        bool sampleOnly = false;
        bool accepted   = false;
        connect(btnCancel, &QPushButton::clicked, &ask, &QDialog::reject);
        connect(btnSample, &QPushButton::clicked, &ask, [&]() { sampleOnly = true;  accepted = true; ask.accept(); });
        connect(btnAll,    &QPushButton::clicked, &ask, [&]() { sampleOnly = false; accepted = true; ask.accept(); });
        if (ask.exec() != QDialog::Accepted || !accepted) return;

        const QString lang = langCombo->currentData().toString();
        // Remember choice for next time
        for (int i = 0; i < m_langCombo->count(); ++i)
            if (m_langCombo->itemData(i).toString() == lang) { m_langCombo->setCurrentIndex(i); break; }

        // Keep the full list so we can continue after a sample run
        const QVector<QPair<QString,QString>> allItems = items;
        if (sampleOnly) items = items.mid(0, 25);

        const int total = items.size();

        // Progress dialog — modal but processes events so UI stays alive
        auto *progress = makeTranslationProgress(this, tr("AI Translation"),
            tr("Translating %1 maps…").arg(total), tr("Cancel"), total);

        // Shared cancel flag — lets in-flight requests finish but drops results
        auto cancelled = std::make_shared<bool>(false);
        connect(progress, &QProgressDialog::canceled, this, [cancelled]() {
            *cancelled = true;
        });

        m_btnTranslateAll->setEnabled(false);

        ApiClient::instance().translateMapsBatch(
            items, lang,
            // progressCb — called from Qt event loop (network replies)
            [progress, cancelled](int done, int total) {
                if (*cancelled) return;
                progress->setValue(done);
                progress->setLabelText(
                    QObject::tr("Translating maps…  %1 / %2").arg(done).arg(total));
            },
            // doneCb — called once everything is done
            [this, progress, cancelled, proj, sampleOnly, allItems, lang]
            (const QVector<TranslationResult> &results) {
                progress->close();
                progress->deleteLater();

                m_btnTranslateAll->setEnabled(
                    ApiClient::instance().hasModule(QStringLiteral("translation")));

                int applied = 0;
                for (const auto &r : results) {
                    if (!r.translation.isEmpty()) {
                        m_translations[r.name] = r;
                        ++applied;
                    }
                }
                if (applied > 0) {
                    // Save expanded state of all groups before refresh
                    QSet<QString> expandedGroups;
                    std::function<void(QTreeWidgetItem*)> collectExp;
                    collectExp = [&collectExp, &expandedGroups](QTreeWidgetItem *it) {
                        if (it->childCount() > 0 && !(it->flags() & Qt::ItemIsSelectable) && it->isExpanded()) {
                            expandedGroups.insert(it->text(0).section("  (", 0, 0));
                        }
                        for (int i = 0; i < it->childCount(); ++i)
                            collectExp(it->child(i));
                    };
                    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                        collectExp(m_projectTree->topLevelItem(i));

                    refreshProjectTree();

                    // Restore expanded state
                    std::function<void(QTreeWidgetItem*)> restoreExp;
                    restoreExp = [&restoreExp, &expandedGroups](QTreeWidgetItem *it) {
                        if (it->childCount() > 0 && !(it->flags() & Qt::ItemIsSelectable)) {
                            QString gname = it->text(0).section("  (", 0, 0);
                            if (expandedGroups.contains(gname)) {
                                it->setExpanded(true);
                            }
                        }
                        for (int i = 0; i < it->childCount(); ++i)
                            restoreExp(it->child(i));
                    };
                    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                        restoreExp(m_projectTree->topLevelItem(i));
                }

                if (*cancelled) return;

                if (sampleOnly) {
                    // Show sample results and ask whether to continue
                    const int remaining = allItems.size() - 25;
                    QMessageBox confirm(this);
                    confirm.setWindowTitle(tr("AI Translation – Sample Complete"));
                    confirm.setText(
                        tr("Sample translated <b>%1 of %2</b> maps successfully.")
                            .arg(applied).arg(results.size()));
                    confirm.setInformativeText(
                        remaining > 0
                            ? tr("Does the quality look good? Click \"Continue\" to translate "
                                 "the remaining %1 maps, or \"Done\" to keep only the sample.")
                                  .arg(remaining)
                            : tr("All maps were already in the sample."));
                    QPushButton *btnContinue = nullptr;
                    if (remaining > 0)
                        btnContinue = confirm.addButton(
                            tr("Continue (%1 maps)").arg(remaining), QMessageBox::AcceptRole);
                    confirm.addButton(
                        remaining > 0 ? tr("Done (keep sample)") : tr("Done"),
                        QMessageBox::RejectRole);
                    confirm.exec();

                    if (!btnContinue || confirm.clickedButton() != btnContinue) {
                        statusBar()->showMessage(
                            tr("Sample complete: %1 of %2 maps translated.")
                                .arg(applied).arg(results.size()), 8000);
                        return;
                    }

                    // ── Continue with the remaining maps ───────────────────
                    auto remaining_items = allItems.mid(25);
                    const int remTotal   = remaining_items.size();

                    auto *prog2 = makeTranslationProgress(this, tr("AI Translation"),
                        tr("Translating %1 maps…").arg(remTotal), tr("Cancel"), remTotal);

                    auto cancelled2 = std::make_shared<bool>(false);
                    connect(prog2, &QProgressDialog::canceled, this, [cancelled2]() {
                        *cancelled2 = true;
                    });

                    m_btnTranslateAll->setEnabled(false);

                    ApiClient::instance().translateMapsBatch(
                        remaining_items, lang,
                        [prog2, cancelled2](int done, int total2) {
                            if (*cancelled2) return;
                            prog2->setValue(done);
                            prog2->setLabelText(
                                QObject::tr("Translating maps…  %1 / %2").arg(done).arg(total2));
                        },
                        [this, prog2, cancelled2, remaining_items, lang]
                        (const QVector<TranslationResult> &res2) {
                            prog2->close();
                            prog2->deleteLater();
                            m_btnTranslateAll->setEnabled(
                                ApiClient::instance().hasModule(QStringLiteral("translation")));
                            int applied2 = 0;
                            QVector<QPair<QString,QString>> failed2;
                            for (const auto &r : res2) {
                                if (!r.translation.isEmpty()) {
                                    m_translations[r.name] = r;
                                    ++applied2;
                                } else {
                                    failed2.append({r.name, {}});
                                }
                            }
                            if (applied2 > 0)
                                refreshProjectTree();
                            if (*cancelled2) return;
                            autoRetryFailed(failed2, lang, remaining_items, applied2, res2.size());
                        });
                } else {
                    // Collect failed maps and auto-retry without prompting
                    QVector<QPair<QString,QString>> failed;
                    for (const auto &r : results)
                        if (r.translation.isEmpty())
                            failed.append({r.name, {}});
                    autoRetryFailed(failed, lang, allItems, applied, results.size());
                }
            });
    });

    lay->addWidget(titleBar);

    // ── Search bar ────────────────────────────────────────────────────────
    auto *filterBar = new QWidget();
    filterBar->setObjectName("mapSidebarBand");
    auto *filterStack = new QVBoxLayout(filterBar);
    filterStack->setContentsMargins(8, 5, 8, 5);
    filterStack->setSpacing(4);

    auto *filterLay = new QHBoxLayout();
    filterLay->setSpacing(4);
    filterStack->addLayout(filterLay);
    m_filterEdit = new QLineEdit();
    m_filterEdit->setPlaceholderText(tr("Filter maps…"));
    m_filterEdit->setAccessibleName(tr("Filter maps…"));
    m_filterEdit->setClearButtonEnabled(true);
    m_filterEdit->setMinimumHeight(26);
    m_filterEdit->setObjectName("mapFilter");
    filterLay->addWidget(m_filterEdit, 1);

    m_filterChangedBtn = new QPushButton();
    m_filterChangedBtn->setCheckable(true);
    m_filterChangedBtn->setFixedSize(26, 26);
    m_filterChangedBtn->setIconSize(QSize(16, 16));
    m_filterChangedBtn->setToolTip(tr("Show only modified maps"));
    m_filterChangedBtn->setAccessibleName(m_filterChangedBtn->toolTip());
    m_filterChangedBtn->setObjectName("mapFilterToggle");
    connect(m_filterChangedBtn, &QPushButton::toggled, this, [this](bool on) {
        m_filterChangedBtn->setIcon(modifiedFilterIcon(on));
    });
    filterLay->addWidget(m_filterChangedBtn);
    // Filter chips: project status first, map type second.

    auto makeChip = [](const QString &label, QPushButton *&out) {
        out = new QPushButton(label);
        out->setObjectName("mapFilterChip");
        out->setIconSize(QSize(16, 16));
        out->setCheckable(true);
        out->setFixedHeight(24);
    };

    // Row 1: All | Modified | Starred | Recent
    auto *row1 = new QHBoxLayout();
    row1->setSpacing(4);
    makeChip(tr("All"),      m_chipAll);
    makeChip(tr("Modified"), m_chipModified);
    makeChip(tr("Starred"),  m_chipStarred);
    makeChip(tr("Recent"),   m_chipRecent);
    row1->addWidget(m_chipAll,      1);
    row1->addWidget(m_chipModified, 1);
    row1->addWidget(m_chipStarred,  1);
    row1->addWidget(m_chipRecent,   1);

    // Row 2: Values | Curves | Maps
    auto *row2 = new QHBoxLayout();
    row2->setSpacing(4);
    makeChip(tr("Values"), m_chipValue);
    makeChip(tr("Curves"), m_chipCurve);
    makeChip(tr("Maps"),   m_chipMap);
    row2->addWidget(m_chipValue, 1);
    row2->addWidget(m_chipCurve, 1);
    row2->addWidget(m_chipMap,   1);

    filterStack->addLayout(row1);
    filterStack->addLayout(row2);
    m_chipAll->setChecked(true);
    lay->addWidget(filterBar);

    // Wire chips
    auto onChip = [this](QPushButton *pressed, PanelFilter mode) {
        for (auto *ch : {m_chipAll, m_chipModified, m_chipStarred, m_chipRecent,
                         m_chipValue, m_chipCurve, m_chipMap})
            ch->setChecked(false);
        pressed->setChecked(true);
        m_panelFilter = mode;
        applyTreeFilter();
    };
    connect(m_chipAll,      &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipAll,      PanelFilter::All); });
    connect(m_chipModified, &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipModified, PanelFilter::Modified); });
    connect(m_chipStarred,  &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipStarred,  PanelFilter::Starred); });
    connect(m_chipRecent,   &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipRecent,   PanelFilter::Recent); });
    connect(m_chipValue,    &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipValue,    PanelFilter::TypeValue); });
    connect(m_chipCurve,    &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipCurve,    PanelFilter::TypeCurve); });
    connect(m_chipMap,      &QPushButton::clicked, this, [this, onChip]{ onChip(m_chipMap,      PanelFilter::TypeMap); });

    // ── Tree — configurable table columns, with the hierarchy in Name ─────
    m_projectTree = new QTreeWidget();
    m_projectTree->viewport()->installEventFilter(this);
    m_projectTree->setColumnCount(5);
    m_projectTree->setHeaderLabels({tr("Name"), tr("Address"), tr("ID"),
                                    tr("Type"), tr("Size")});
    m_projectTree->setHeaderHidden(false);
    // Sprint E — multi-select for bulk edit (Ctrl+click / Shift+click).
    m_projectTree->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_projectTree->setRootIsDecorated(true);
    m_projectTree->setExpandsOnDoubleClick(false);  // we handle double-click manually
    m_projectTree->setAlternatingRowColors(false);
    m_projectTree->setUniformRowHeights(true);
    m_projectTree->setIndentation(14);
    m_projectTree->setIconSize(QSize(14, 14));
    m_projectTree->setTextElideMode(Qt::ElideRight);
    m_projectTree->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    m_projectTree->setAllColumnsShowFocus(true);
    auto *treeHeader = m_projectTree->header();
    treeHeader->setSectionsMovable(true);
    treeHeader->setStretchLastSection(false);
    treeHeader->setSectionResizeMode(QHeaderView::Interactive);
    treeHeader->resizeSection(0, 154);
    treeHeader->resizeSection(1, 92);
    treeHeader->resizeSection(2, 260);
    treeHeader->resizeSection(3, 72);
    treeHeader->resizeSection(4, 72);

    const QString treeHeaderStateKey = QStringLiteral("projectTree/headerStateV3");
    const QByteArray savedHeaderState = rx14::appSettings()
                                            .value(treeHeaderStateKey)
                                            .toByteArray();
    if (savedHeaderState.isEmpty() || !treeHeader->restoreState(savedHeaderState)) {
        m_projectTree->setColumnHidden(2, true);
        m_projectTree->setColumnHidden(3, true);
        m_projectTree->setColumnHidden(4, true);
    }
    UI::setFieldHelp(treeHeader,
        tr("Right-click a column heading to show or hide ID, type, size, or address."));

    auto saveTreeHeaderState = [treeHeader, treeHeaderStateKey]() {
        rx14::appSettings().setValue(treeHeaderStateKey, treeHeader->saveState());
    };
    connect(treeHeader, &QHeaderView::sectionResized, this,
            [saveTreeHeaderState](int, int, int) { saveTreeHeaderState(); });
    connect(treeHeader, &QHeaderView::sectionMoved, this,
            [saveTreeHeaderState](int, int, int) { saveTreeHeaderState(); });
    treeHeader->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(treeHeader, &QHeaderView::customContextMenuRequested, this,
            [this, treeHeader, treeHeaderStateKey, saveTreeHeaderState](const QPoint &pos) {
        QMenu menu(treeHeader);
        for (int column = 0; column < m_projectTree->columnCount(); ++column) {
            auto *action = menu.addAction(
                m_projectTree->headerItem()->text(column));
            action->setCheckable(true);
            action->setChecked(!m_projectTree->isColumnHidden(column));
            if (column == 0) {
                action->setEnabled(false); // hierarchy must remain visible
                continue;
            }
            connect(action, &QAction::toggled, &menu,
                    [this, column, treeHeaderStateKey, saveTreeHeaderState](bool visible) {
                m_projectTree->setColumnHidden(column, !visible);
                saveTreeHeaderState();
            });
        }
        menu.exec(treeHeader->mapToGlobal(pos));
    });
    // Folder navigation nodes share the workbench's open/closed folder icons.
    // Map leaves retain their colored type icon instead.
    connect(m_projectTree, &QTreeWidget::itemExpanded, this,
            [](QTreeWidgetItem *item) {
        if (item->data(0, kTreeFolderRole).toBool())
            setTreeGlyph(item, UI::Glyph::FolderOpen, mapSidebarIcon(UI::Glyph::FolderOpen));
    });
    connect(m_projectTree, &QTreeWidget::itemCollapsed, this,
            [](QTreeWidgetItem *item) {
        if (item->data(0, kTreeFolderRole).toBool())
            setTreeGlyph(item, UI::Glyph::Folder, mapSidebarIcon(UI::Glyph::Folder));
    });

    // ── Recent Maps strip (above the tree) ────────────────────────────────
    auto *recentStrip = new QWidget();
    recentStrip->setObjectName("mapSidebarBand");
    auto *recentLay = new QHBoxLayout(recentStrip);
    recentLay->setContentsMargins(8, 4, 8, 4);
    recentLay->setSpacing(5);

    m_recentMapsButton = new QPushButton(tr("History"), recentStrip);
    m_recentMapsButton->setObjectName("mapRecentChip");
    m_recentMapsButton->setFixedHeight(22);
    m_recentMapsButton->setIconSize(QSize(13, 13));
    UI::setFieldHelp(m_recentMapsButton, tr("Recent Maps"));
    auto *recentMenu = new QMenu(m_recentMapsButton);
    recentMenu->setToolTipsVisible(true);
    m_recentMapsButton->setMenu(recentMenu);
    recentLay->addWidget(m_recentMapsButton);

    m_recentMapLatest = new QPushButton(recentStrip);
    m_recentMapLatest->setObjectName("mapRecentChip");
    m_recentMapLatest->setFixedHeight(22);
    m_recentMapLatest->setIconSize(QSize(13, 13));
    m_recentMapLatest->setCursor(Qt::PointingHandCursor);
    recentLay->addWidget(m_recentMapLatest);
    connect(m_recentMapLatest, &QPushButton::clicked, this, [recentMenu]() {
        const auto actions = recentMenu->actions();
        if (!actions.isEmpty())
            actions.constFirst()->trigger();
    });

    m_recentMapsEmpty = new QLabel(tr("No recent maps yet"), recentStrip);
    m_recentMapsEmpty->setObjectName("mapSidebarHint");
    recentLay->addWidget(m_recentMapsEmpty);
    recentLay->addStretch();

    lay->addWidget(recentStrip);

    m_mapNavigationHint = new QLabel;
    m_mapNavigationHint->setObjectName("mapSidebarHint");
    m_mapNavigationHint->setContentsMargins(10, 3, 10, 3);
    m_mapNavigationHint->setWordWrap(true);
    lay->addWidget(m_mapNavigationHint);

    lay->addWidget(m_projectTree, 1);

    // Initial build of the strip (likely empty on startup)
    refreshRecentMapsStrip();

    // Filter logic — both controls call the same method
    connect(m_filterEdit,       &QLineEdit::textChanged,
            this, &MainWindow::applyTreeFilter);
    connect(m_filterChangedBtn, &QPushButton::toggled,
            this, &MainWindow::applyTreeFilter);

    // Single-click on a map leaf → select its byte range in the hex viewer.
    connect(m_projectTree, &QTreeWidget::itemClicked,
            this,          &MainWindow::onTreeItemClicked);
    // Arrow-key navigation changes the current item but does not emit
    // itemClicked.  Keep keyboard and mouse map navigation identical.
    connect(m_projectTree, &QTreeWidget::currentItemChanged,
            this, [this](QTreeWidgetItem *current, QTreeWidgetItem *) {
        if (current && current->data(0, Qt::UserRole + 2).isValid())
            activateTreeMapItem(current);
        updateTrainingGuide();
    });

    // Item activation is emitted for both double-click and Enter.  Keeping
    // one path ensures keyboard and mouse open the same project-backed map
    // viewer window without duplicating the activation on a double-click.
    connect(m_projectTree, &QTreeWidget::itemActivated,
            this, [this](QTreeWidgetItem *item, int col) {
        Q_UNUSED(col);

        // Project root → restore/focus its Hex workspace. Expansion remains
        // available through the disclosure arrow; activation is document
        // navigation, matching WinOLS' one-click project-frame reopening.
        auto projRootVar = item->data(0, Qt::UserRole);
        auto mapVar      = item->data(0, Qt::UserRole + 2);
        if (projRootVar.isValid() && !mapVar.isValid()) {
            auto *proj = static_cast<Project *>(projRootVar.value<void *>());
            if (proj) openProject(proj);
            return;
        }

        // Map leaf → open a new editable map window.
        if (!mapVar.isValid()) return;
        auto map = mapVar.value<MapInfo>();
        auto *proj = static_cast<Project*>(item->data(0, Qt::UserRole + 1).value<void*>());
        if (!proj) return;
        if (hasVisibleProjectView(proj)) {
            if (auto *pv = activeView()) pv->showMap(map);
        }
        onMapActivated(map, proj);
        openMapViewer(proj, map);
    });

    // Right-click context menu: expand/collapse groups + map comments
    m_projectTree->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(m_projectTree, &QTreeWidget::customContextMenuRequested,
            this, [this](const QPoint &pos) {
        QTreeWidgetItem *item = m_projectTree->itemAt(pos);
        if (item && (item->flags() & Qt::ItemIsSelectable) && !item->isSelected()) {
            m_projectTree->clearSelection();
            item->setSelected(true);
            m_projectTree->setCurrentItem(item);
        }

        QMenu menu(m_projectTree);
        struct SelectedMapEntry { Project *project = nullptr; MapInfo map; };
        QVector<SelectedMapEntry> selectedMapEntries;
        for (auto *selected : m_projectTree->selectedItems()) {
            const auto mapVar = selected->data(0, Qt::UserRole + 2);
            auto *project = static_cast<Project *>(
                selected->data(0, Qt::UserRole + 1).value<void *>());
            if (mapVar.isValid() && project)
                selectedMapEntries.append({project, mapVar.value<MapInfo>()});
        }
        const int selectedCount = selectedMapEntries.size();

        // ── Map actions (only for map leaf items) ───────────────────────
        QAction *actOpenMap       = nullptr;
        QAction *actViewInHex     = nullptr;
        QAction *actSearchForName = nullptr;
        QAction *actCopyMapNames  = nullptr;
        QAction *actCloseSelectedMapViews = nullptr;
        QAction *actCloseMapViews = nullptr;
        QAction *actStarMap       = nullptr;
        QAction *actDuplicateMap  = nullptr;
        QAction *actSelectAllMaps = nullptr;
        QAction *actClearMapSelection = nullptr;
        QAction *actSelectStarredMaps = nullptr;
        QAction *actNewFolder     = nullptr;
        QAction *actMoveToFolder  = nullptr;
        QAction *actEditComment   = nullptr;
        QAction *actClearComment  = nullptr;
        QAction *actMapProperties = nullptr;
        QAction *actDeleteMap     = nullptr;
        Project *menuMapProject   = nullptr;
        MapInfo menuMap;
        if (item) {
            auto mapVar = item->data(0, Qt::UserRole + 2);
            if (mapVar.isValid()) {
                menuMap = mapVar.value<MapInfo>();
                menuMapProject = static_cast<Project *>(
                    item->data(0, Qt::UserRole + 1).value<void *>());

                actOpenMap       = menu.addAction(tr("Open"));
                actViewInHex     = menu.addAction(tr("View in hexdump"));
                actSearchForName = menu.addAction(tr("Search for name"));
                actCopyMapNames  = menu.addAction(tr("Copy name"));
                if (selectedCount > 1)
                    actCloseSelectedMapViews = menu.addAction(
                        tr("Close selected map windows"));
                actCloseMapViews = menu.addAction(tr("Close all map windows"));
                menu.addSeparator();
                const bool allStarred = !selectedMapEntries.isEmpty()
                    && std::all_of(selectedMapEntries.cbegin(), selectedMapEntries.cend(),
                        [](const SelectedMapEntry &entry) {
                            return isProjectMapStarred(*entry.project, entry.map);
                        });
                actStarMap = menu.addAction(allStarred
                    ? (selectedCount > 1 ? tr("Unstar %1 maps").arg(selectedCount)
                                         : tr("Unstar map"))
                    : (selectedCount > 1 ? tr("Star %1 maps").arg(selectedCount)
                                         : tr("Star map")));
                actDuplicateMap  = menu.addAction(selectedCount > 1
                    ? tr("Duplicate %1 maps").arg(selectedCount)
                    : tr("Duplicate"));
                auto *selectMenu = menu.addMenu(tr("Select…"));
                actSelectAllMaps = selectMenu->addAction(tr("All maps"));
                actSelectStarredMaps = selectMenu->addAction(tr("Starred maps"));
                actClearMapSelection = selectMenu->addAction(tr("Clear selection"));
                menu.addSeparator();
                actNewFolder    = menu.addAction(tr("New folder with selected maps…"));
                actNewFolder->setEnabled(selectedCount == 1);
                actMoveToFolder = menu.addAction(tr("Move to folder…"));
                menu.addSeparator();

                if (selectedCount == 1) {
                    actEditComment  = menu.addAction(
                        menuMap.userNotes.isEmpty()
                        ? tr("Add Comment…")
                        : tr("Edit Comment…"));
                    if (!menuMap.userNotes.isEmpty())
                        actClearComment = menu.addAction(tr("Clear Comment"));
                    actMapProperties = menu.addAction(tr("Properties…"));
                }
                actDeleteMap = menu.addAction(selectedCount > 1
                    ? tr("Delete %1 maps…").arg(selectedMapEntries.size())
                    : tr("Delete Map…"));
                menu.addSeparator();
            }
        }

        // ── Rename action (Project / sub-project / ProjectVersion) ─────
        // Multi-Version .ols imports create sub-project Project* entries AND
        // mirror them as ProjectVersion snapshots inside each sibling's
        // versions[]. Renaming a sub-project has to update BOTH: the tree
        // label (project->name) and every sibling's versions[].name so the
        // dropdown stays consistent.
        QAction *actRename = nullptr;
        Project *renameTarget = nullptr;
        if (item) {
            auto projVar = item->data(0, Qt::UserRole);
            auto mapVar  = item->data(0, Qt::UserRole + 2);
            if (projVar.isValid() && !mapVar.isValid()) {
                auto *proj = static_cast<Project *>(projVar.value<void *>());
                // Only offer rename for real Project items — not parent shells
                // (those get their name from the source filename) and not
                // group headers (those have no UserRole).
                if (proj && !(proj->currentData.isEmpty()
                              && !proj->subProjects.isEmpty())) {
                    actRename = menu.addAction(tr("Rename…"));
                    renameTarget = proj;
                }
            }
        }

        QAction *actExpandAll   = menu.addAction(tr("Expand All Groups"));
        QAction *actCollapseAll = menu.addAction(tr("Collapse All Groups"));

        // Per-project expand/collapse when multiple projects exist
        QAction *actExpandProj   = nullptr;
        QAction *actCollapseProj = nullptr;
        if (m_projectTree->topLevelItemCount() > 1) {
            // Find the project root for the clicked item
            QTreeWidgetItem *projRoot = item;
            while (projRoot && projRoot->parent())
                projRoot = projRoot->parent();
            if (projRoot && projRoot->childCount() > 0) {
                QString projName = projRoot->text(0).section("  ", 0, 0); // strip size suffix
                menu.addSeparator();
                actExpandProj   = menu.addAction(tr("Expand \"%1\"").arg(projName));
                actCollapseProj = menu.addAction(tr("Collapse \"%1\"").arg(projName));
            }
        }

        // Per-group expand/collapse & properties for clicked group node
        QAction *actExpandThis   = nullptr;
        QAction *actCollapseThis = nullptr;
        QAction *actFolderProps  = nullptr;
        QAction *actTranslateGroup = nullptr;
        if (item && item->childCount() > 0 && item->parent()) {
            menu.addSeparator();
            actFolderProps  = menu.addAction(tr("Folder Properties…"));
            actExpandThis   = menu.addAction(tr("Expand \"%1\"").arg(item->text(0).section("  ", 0, 0)));
            actCollapseThis = menu.addAction(tr("Collapse \"%1\"").arg(item->text(0).section("  ", 0, 0)));

            // ── AI Translate Group (only for group header items with translation module) ──
            if (ApiClient::instance().hasModule(QStringLiteral("translation"))) {
                menu.addSeparator();
                actTranslateGroup = menu.addAction(UI::icon(UI::Glyph::Assistant, 16),
                    tr("✦ AI Translate Group…").remove(QChar(0x2726)).trimmed());
            }
        }

        // Sprint E — bulk edit when 2+ map rows are selected
        QAction *actBulkEdit = nullptr;
        QVector<MapInfo> bulkSelection;
        {
            for (auto *it : m_projectTree->selectedItems()) {
                auto v = it->data(0, Qt::UserRole + 2);
                if (v.isValid()) bulkSelection.append(v.value<MapInfo>());
            }
            if (bulkSelection.size() >= 2) {
                menu.addSeparator();
                actBulkEdit = menu.addAction(
                    tr("Bulk edit %1 maps…").arg(bulkSelection.size()));
            }
        }

        // Sprint F — Find similar maps when exactly one map row is selected
        QAction *actFindSimilar = nullptr;
        MapInfo  findSimilarRef;
        if (bulkSelection.size() == 1
            || (item && item->data(0, Qt::UserRole + 2).isValid()
                && bulkSelection.size() <= 1)) {
            if (item) {
                auto v = item->data(0, Qt::UserRole + 2);
                if (v.isValid()) {
                    findSimilarRef = v.value<MapInfo>();
                    menu.addSeparator();
                    actFindSimilar = menu.addAction(tr("Find similar maps…"));
                }
            }
        }

        QAction *chosen = menu.exec(m_projectTree->mapToGlobal(pos));
        if (!chosen) return;

        if (actFolderProps && chosen == actFolderProps && item) {
            QString folderPath = item->text(0).section("  ", 0, 0).trimmed();
            QTreeWidgetItem *pNode = item->parent();
            QString parentPath;
            if (pNode && pNode->parent()) {
                parentPath = pNode->text(0).section("  ", 0, 0).trimmed();
            }

            Project *proj = menuMapProject;
            if (!proj && pNode) {
                proj = static_cast<Project *>(pNode->data(0, Qt::UserRole + 1).value<void *>());
            }
            if (!proj) proj = activeProject();
            if (!proj) return;

            int mapCount = 0;
            for (const auto &m : proj->maps) {
                if (m.folderPath == folderPath || m.folderPath.startsWith(folderPath + "/")) {
                    mapCount++;
                }
            }

            QStringList availableFolders;
            for (const auto &m : proj->maps) {
                if (!m.folderPath.isEmpty() && !availableFolders.contains(m.folderPath)) {
                    availableFolders.append(m.folderPath);
                }
            }
            std::sort(availableFolders.begin(), availableFolders.end());

            FolderPropertiesDialog::FolderInfo info;
            info.name = folderPath.contains('/') ? folderPath.section('/', -1) : folderPath;
            info.parentPath = parentPath;
            info.fullPath = folderPath;
            info.description = QString();
            info.mapCount = mapCount;

            FolderPropertiesDialog dlg(info, availableFolders, this);
            if (dlg.exec() == QDialog::Accepted) {
                FolderPropertiesDialog::FolderInfo res = dlg.result();
                if (res.fullPath != folderPath && !res.fullPath.isEmpty()) {
                    for (auto &m : proj->maps) {
                        if (m.folderPath == folderPath) {
                            m.folderPath = res.fullPath;
                        } else if (m.folderPath.startsWith(folderPath + "/")) {
                            m.folderPath.replace(0, folderPath.length(), res.fullPath);
                        }
                    }
                    proj->modified = true;
                    emit proj->dataChanged();
                    refreshProjectTree();
                }
            }
            return;
        }

        if (actBulkEdit && chosen == actBulkEdit) {
            runBulkEdit(bulkSelection);
            return;
        }
        if (actFindSimilar && chosen == actFindSimilar) {
            runFindSimilar(findSimilarRef);
            return;
        }

        if (actSearchForName && chosen == actSearchForName) {
            m_filterEdit->setText(menuMap.name);
            m_filterEdit->setFocus();
            applyTreeFilter();
            return;
        }

        if (actCopyMapNames && chosen == actCopyMapNames) {
            QStringList names;
            names.reserve(selectedMapEntries.size());
            for (const auto &entry : selectedMapEntries)
                names.append(entry.map.name);
            QApplication::clipboard()->setText(names.join(QLatin1Char('\n')));
            statusBar()->showMessage(
                tr("Copied %1 map name(s)").arg(names.size()), 2500);
            return;
        }

        if (actOpenMap && chosen == actOpenMap && menuMapProject) {
            for (const auto &entry : selectedMapEntries) {
                openProject(entry.project);
                if (auto *pv = activeView()) pv->showMap(entry.map);
                onMapActivated(entry.map, entry.project);
                openMapViewer(entry.project, entry.map);
            }
            return;
        }

        if (actViewInHex && chosen == actViewInHex && menuMapProject) {
            openProject(menuMapProject);
            if (auto *pv = activeView()) pv->showMap(menuMap);
            onMapActivated(menuMap, menuMapProject);
            return;
        }

        if (actCloseMapViews && chosen == actCloseMapViews && menuMapProject) {
            QSet<Project *> projects;
            for (const auto &entry : selectedMapEntries) projects.insert(entry.project);
            for (Project *project : projects)
                closeMapEditors(project);
            return;
        }

        if (actCloseSelectedMapViews && chosen == actCloseSelectedMapViews) {
            for (const auto &entry : selectedMapEntries)
                closeMapEditors(entry.project, &entry.map);
            return;
        }

        if (actStarMap && chosen == actStarMap && menuMapProject) {
            const bool shouldStar = !std::all_of(
                selectedMapEntries.cbegin(), selectedMapEntries.cend(),
                [](const SelectedMapEntry &entry) {
                    return isProjectMapStarred(*entry.project, entry.map);
                });
            QSet<Project *> changedProjects;
            for (const auto &entry : selectedMapEntries) {
                setProjectMapStarred(*entry.project, entry.map, shouldStar);
                entry.project->modified = true;
                changedProjects.insert(entry.project);
            }
            for (Project *project : changedProjects)
                emit project->dataChanged();
            refreshProjectTree();
            return;
        }

        if (actDuplicateMap && chosen == actDuplicateMap && menuMapProject) {
            QSet<Project *> changedProjects;
            for (const auto &entry : selectedMapEntries) {
                MapInfo duplicate = entry.map;
                const QString baseName = entry.map.name.isEmpty() ? tr("Map") : entry.map.name;
                duplicate.name = baseName + tr(" copy");
                for (int suffix = 2; ; ++suffix) {
                    const bool exists = std::any_of(entry.project->maps.cbegin(),
                        entry.project->maps.cend(), [&duplicate](const MapInfo &candidate) {
                            return candidate.name == duplicate.name;
                        });
                    if (!exists) break;
                    duplicate.name = baseName + tr(" copy %1").arg(suffix);
                }
                entry.project->maps.append(duplicate);
                entry.project->modified = true;
                changedProjects.insert(entry.project);
            }
            for (Project *project : changedProjects)
                emit project->dataChanged();
            refreshProjectTree();
            return;
        }

        if (actSelectAllMaps && chosen == actSelectAllMaps && menuMapProject) {
            m_projectTree->clearSelection();
            std::function<void(QTreeWidgetItem *)> selectMaps =
                [&](QTreeWidgetItem *node) {
                const auto mapVar = node->data(0, Qt::UserRole + 2);
                const auto *project = static_cast<Project *>(
                    node->data(0, Qt::UserRole + 1).value<void *>());
                if (mapVar.isValid() && project == menuMapProject)
                    node->setSelected(true);
                for (int i = 0; i < node->childCount(); ++i)
                    selectMaps(node->child(i));
            };
            for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                selectMaps(m_projectTree->topLevelItem(i));
            return;
        }

        if (actSelectStarredMaps && chosen == actSelectStarredMaps && menuMapProject) {
            m_projectTree->clearSelection();
            std::function<void(QTreeWidgetItem *)> selectStarred =
                [&](QTreeWidgetItem *node) {
                const auto mapVar = node->data(0, Qt::UserRole + 2);
                auto *project = static_cast<Project *>(
                    node->data(0, Qt::UserRole + 1).value<void *>());
                if (mapVar.isValid() && project == menuMapProject
                    && isProjectMapStarred(*project, mapVar.value<MapInfo>()))
                    node->setSelected(true);
                for (int i = 0; i < node->childCount(); ++i)
                    selectStarred(node->child(i));
            };
            for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                selectStarred(m_projectTree->topLevelItem(i));
            return;
        }

        if (actClearMapSelection && chosen == actClearMapSelection) {
            m_projectTree->clearSelection();
            return;
        }

        if ((actNewFolder && chosen == actNewFolder)
            || (actMoveToFolder && chosen == actMoveToFolder)) {
            if (!menuMapProject) return;
            QVector<MapInfo> mapsToMove;
            for (auto *selected : m_projectTree->selectedItems()) {
                const auto mapVar = selected->data(0, Qt::UserRole + 2);
                const auto *project = static_cast<Project *>(
                    selected->data(0, Qt::UserRole + 1).value<void *>());
                if (mapVar.isValid() && project == menuMapProject)
                    mapsToMove.append(mapVar.value<MapInfo>());
            }
            if (mapsToMove.isEmpty()) mapsToMove.append(menuMap);

            QString folder;
            if (chosen == actNewFolder) {
                const QString suggestion = menuMap.folderPath.isEmpty()
                    ? tr("New folder") : menuMap.folderPath + QStringLiteral("/") + tr("New folder");
                bool ok = false;
                folder = QInputDialog::getText(this, tr("New Folder"),
                    tr("Folder path:"), QLineEdit::Normal, suggestion, &ok);
                if (!ok) return;
            } else {
                QStringList folders;
                for (const auto &candidate : menuMapProject->maps) {
                    if (!candidate.folderPath.isEmpty() && !folders.contains(candidate.folderPath))
                        folders.append(candidate.folderPath);
                }
                std::sort(folders.begin(), folders.end());
                folders.prepend(tr("(Project root)"));
                bool ok = false;
                folder = QInputDialog::getItem(this, tr("Move to Folder"),
                    tr("Folder path:"), folders, 0, true, &ok);
                if (!ok) return;
                if (folder == tr("(Project root)")) folder.clear();
            }

            folder = folder.trimmed();
            folder.replace(QLatin1Char('\\'), QLatin1Char('/'));
            while (folder.contains(QStringLiteral("//")))
                folder.replace(QStringLiteral("//"), QStringLiteral("/"));
            // remove(0,1), not removeFirst(): QString::removeFirst needs
            // Qt 6.5, and Linux builds target Ubuntu's Qt 6.4.
            while (folder.startsWith(QLatin1Char('/'))) folder.remove(0, 1);
            while (folder.endsWith(QLatin1Char('/'))) folder.chop(1);
            if (chosen == actNewFolder && folder.isEmpty()) return;

            for (const auto &source : mapsToMove) {
                const auto it = std::find(menuMapProject->maps.begin(),
                    menuMapProject->maps.end(), source);
                if (it != menuMapProject->maps.end()) it->folderPath = folder;
            }
            menuMapProject->modified = true;
            emit menuMapProject->dataChanged();
            refreshProjectTree();
            return;
        }

        if (actMapProperties && chosen == actMapProperties && item) {
            const auto map = item->data(0, Qt::UserRole + 2).value<MapInfo>();
            auto *proj = static_cast<Project *>(
                item->data(0, Qt::UserRole + 1).value<void *>());
            if (!proj) return;

            MapInfo savedMap = map;
            MapPropertiesDialog dlg(map, proj->byteOrder, this);

            // Live preview: update overlay display & project tree as properties change
            MapEditorView *targetOv = nullptr;
            for (auto *ov : mapEditorViews(proj)) {
                if (ov && ov->displaysMap(map)) {
                    targetOv = ov;
                    break;
                }
            }

            connect(&dlg, &MapPropertiesDialog::previewChanged,
                    this, [this, proj, map, targetOv](const MapInfo &preview) {
                if (targetOv) targetOv->previewMapUpdate(preview);
                const auto it = std::find(proj->maps.begin(), proj->maps.end(), map);
                if (it != proj->maps.end()) {
                    *it = preview;
                    updateMapEditorKey(proj, targetOv, *it);
                    refreshProjectTreeNow();
                }
            });

            if (dlg.exec() != QDialog::Accepted) {
                // Restore original snapshot on cancel
                const auto it = std::find(proj->maps.begin(), proj->maps.end(), map);
                if (it != proj->maps.end()) {
                    *it = savedMap;
                    updateMapEditorKey(proj, targetOv, *it);
                    refreshProjectTreeNow();
                }
                if (targetOv) targetOv->previewMapUpdate(savedMap);
                return;
            }

            const auto it = std::find(proj->maps.begin(), proj->maps.end(), map);
            if (it == proj->maps.end()) return;
            MapInfo updated = dlg.result();
            updated.cellBigEndian = dlg.byteOrder() == ByteOrder::BigEndian;
            *it = updated;
            updateMapEditorKey(proj, targetOv, *it);
            proj->modified = true;
            emit proj->dataChanged();
            refreshProjectTreeNow();
            if (targetOv) targetOv->previewMapUpdate(updated);
            return;
        }

        if (actDeleteMap && chosen == actDeleteMap && menuMapProject) {
            const int count = selectedMapEntries.size();
            if (QMessageBox::question(
                    this, tr("Delete Map"),
                    count > 1
                    ? tr("Delete %1 selected map definitions?").arg(count)
                    : tr("Delete the map definition \"%1\"?").arg(menuMap.name),
                    QMessageBox::Yes | QMessageBox::Cancel,
                    QMessageBox::Cancel) != QMessageBox::Yes)
                return;

            QSet<Project *> changedProjects;
            for (const auto &entry : selectedMapEntries) {
                closeMapEditors(entry.project, &entry.map);
                const auto it = std::find(entry.project->maps.begin(),
                    entry.project->maps.end(), entry.map);
                if (it == entry.project->maps.end()) continue;
                entry.project->maps.erase(it);
                entry.project->modified = true;
                changedProjects.insert(entry.project);
            }
            for (Project *project : changedProjects)
                emit project->dataChanged();
            refreshProjectTree();
            return;
        }

        // ── Handle rename ──────────────────────────────────────────────
        if (actRename && chosen == actRename && renameTarget) {
            bool ok = false;
            const QString oldName = renameTarget->name;
            const QString newName = QInputDialog::getText(
                this, tr("Rename"),
                tr("New name:"),
                QLineEdit::Normal, oldName, &ok).trimmed();
            if (!ok || newName.isEmpty() || newName == oldName) return;
            renameTarget->name = newName;
            renameTarget->modified = true;
            // Cascade to sibling sub-projects' versions[] so every open
            // window's Versions dropdown reflects the new label.
            if (renameTarget->isSubProject && renameTarget->parentProject) {
                const int idx = renameTarget->subProjectIndex;
                for (Project *sib : renameTarget->parentProject->subProjects) {
                    if (!sib) continue;
                    if (idx < 0 || idx >= sib->versions.size()) continue;
                    sib->versions[idx].name = newName;
                    emit sib->versionsChanged();
                }
            } else {
                // Top-level project rename: mirror to any snapshots that match
                // the old name (no subProjects here, so this is a no-op for
                // plain projects, but it keeps the flow symmetric).
                for (auto &v : renameTarget->versions)
                    if (v.name == oldName) v.name = newName;
                emit renameTarget->versionsChanged();
            }
            emit renameTarget->dataChanged();   // refreshes document title + tree
            refreshProjectTree();
            return;
        }

        // ── Handle comment actions ──────────────────────────────────────
        if (chosen == actEditComment || chosen == actClearComment) {
            auto mapVar = item->data(0, Qt::UserRole + 2);
            auto map    = mapVar.value<MapInfo>();
            auto *proj  = static_cast<Project *>(
                              item->data(0, Qt::UserRole + 1).value<void *>());
            if (!proj) return;

            QString newNote;
            if (chosen == actEditComment) {
                bool ok;
                newNote = QInputDialog::getMultiLineText(
                    this, tr("Map Comment"),
                    tr("Comment for  \"%1\":").arg(map.name),
                    map.userNotes, &ok);
                if (!ok) return;
            }
            // Update the map in the project
            for (auto &m : proj->maps) {
                if (m.name == map.name) {
                    m.userNotes = newNote.trimmed();
                    break;
                }
            }
            proj->modified = true;
            refreshProjectTree();
            return;
        }

        // ── Handle expand/collapse actions ─────────────────────────────
        auto forEachGroup = [this](auto fn) {
            std::function<void(QTreeWidgetItem*)> walk = [&](QTreeWidgetItem *it) {
                if (it->childCount() > 0 && !(it->flags() & Qt::ItemIsSelectable))
                    fn(it);
                for (int i = 0; i < it->childCount(); ++i)
                    walk(it->child(i));
            };
            for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                walk(m_projectTree->topLevelItem(i));
        };

        if (chosen == actExpandAll)
            forEachGroup([](QTreeWidgetItem *it){ it->setExpanded(true); });
        else if (chosen == actCollapseAll)
            forEachGroup([](QTreeWidgetItem *it){ it->setExpanded(false); });
        else if (actExpandProj && chosen == actExpandProj) {
            // Expand all children of this project
            QTreeWidgetItem *projRoot = item;
            while (projRoot && projRoot->parent()) projRoot = projRoot->parent();
            std::function<void(QTreeWidgetItem*)> expandAll = [&](QTreeWidgetItem *it) {
                it->setExpanded(true);
                for (int i = 0; i < it->childCount(); ++i) expandAll(it->child(i));
            };
            if (projRoot) expandAll(projRoot);
        }
        else if (actCollapseProj && chosen == actCollapseProj) {
            QTreeWidgetItem *projRoot = item;
            while (projRoot && projRoot->parent()) projRoot = projRoot->parent();
            std::function<void(QTreeWidgetItem*)> collapseAll = [&](QTreeWidgetItem *it) {
                it->setExpanded(false);
                for (int i = 0; i < it->childCount(); ++i) collapseAll(it->child(i));
            };
            if (projRoot) collapseAll(projRoot);
        }
        else if (actExpandThis  && chosen == actExpandThis)
            item->setExpanded(true);
        else if (actCollapseThis && chosen == actCollapseThis)
            item->setExpanded(false);
        else if (actTranslateGroup && chosen == actTranslateGroup) {
            // Collect maps from group children
            QVector<QPair<QString,QString>> groupItems;
            Project *proj = nullptr;
            for (int i = 0; i < item->childCount(); i++) {
                QTreeWidgetItem *child = item->child(i);
                auto mapVar = child->data(0, Qt::UserRole + 2);
                if (!mapVar.isValid()) continue;
                auto map = mapVar.value<MapInfo>();
                if (!proj) proj = static_cast<Project *>(
                    child->data(0, Qt::UserRole + 1).value<void *>());
                groupItems.append({map.name, map.description});
            }
            if (groupItems.isEmpty() || !proj) return;

            const QString groupName = item->text(0).section("  (", 0, 0).trimmed();

            // ── Pre-flight dialog ──────────────────────────────────────────────
            QDialog ask(this);
            ask.setWindowTitle(tr("AI Translation"));
            ask.setMinimumWidth(400);
            auto *askLay = new QVBoxLayout(&ask);
            askLay->setContentsMargins(16, 16, 16, 16);
            askLay->setSpacing(12);

            auto *scope = UI::makeCard(&ask);
            auto *scopeLayout = new QVBoxLayout(scope);
            scopeLayout->setContentsMargins(12, 10, 12, 11);
            scopeLayout->setSpacing(8);
            auto *askLabel = new QLabel(tr("<b>Translate group \"%1\" (%2 maps)</b>")
                .arg(groupName.toHtmlEscaped()).arg(groupItems.size()), scope);
            askLabel->setTextFormat(Qt::RichText);
            askLabel->setProperty("dialogRole", "heading");
            askLabel->setWordWrap(true);
            scopeLayout->addWidget(askLabel);
            scopeLayout->addWidget(UI::makeHelpLabel(tr(
                "Only map names and descriptions in this group are translated."), scope));

            auto *langRow  = new QHBoxLayout();
            auto *langLabel = new QLabel(tr("Target language:"), &ask);
            auto *langCombo = new QComboBox(&ask);
            langCombo->addItem("English",  QStringLiteral("en"));
            langCombo->addItem("中文",      QStringLiteral("zh_CN"));
            langLabel->setBuddy(langCombo);
            langRow->addWidget(langLabel);
            langRow->addWidget(langCombo, 1);

            auto *btnRow    = new QHBoxLayout();
            auto *btnCancel = new QPushButton(tr("Cancel"), &ask);
            auto *btnOk     = UI::makePrimaryButton(tr("Translate"), &ask);
            btnOk->setDefault(true);
            btnRow->addWidget(btnCancel);
            btnRow->addStretch();
            btnRow->addWidget(btnOk);

            askLay->addWidget(scope);
            askLay->addLayout(langRow);
            askLay->addLayout(btnRow);
            ask.resize(460, ask.sizeHint().height());

            connect(btnCancel, &QPushButton::clicked, &ask, &QDialog::reject);
            connect(btnOk,     &QPushButton::clicked, &ask, &QDialog::accept);
            if (ask.exec() != QDialog::Accepted) return;

            const QString lang = langCombo->currentData().toString();
            const int total = groupItems.size();

            // ── Progress dialog ────────────────────────────────────────────────
            auto *progress = makeTranslationProgress(this, tr("AI Translation"),
                tr("Translating group \"%1\"…").arg(groupName), tr("Cancel"), total);

            auto cancelled = std::make_shared<bool>(false);
            connect(progress, &QProgressDialog::canceled, this, [cancelled]() {
                *cancelled = true;
            });

            ApiClient::instance().translateMapsBatch(
                groupItems, lang,
                // progressCb — called from Qt event loop (network replies)
                [progress, cancelled](int done, int total) {
                    if (*cancelled) return;
                    progress->setValue(done);
                    progress->setLabelText(
                        QObject::tr("Translating maps…  %1 / %2").arg(done).arg(total));
                },
                // doneCb — called once everything is done
                [this, progress, cancelled, groupName]
                (const QVector<TranslationResult> &results) {
                    // Check if user cancelled FIRST, before showing any dialogs
                    if (*cancelled) {
                        progress->close();
                        progress->deleteLater();
                        return;
                    }

                    progress->close();
                    progress->deleteLater();

                    int applied = 0;
                    int totalReceived = results.size();
                    for (const auto &r : results) {
                        // Store all results regardless of whether translation is empty
                        // (empty translations might indicate cached or failed entries)
                        if (!r.translation.isEmpty()) {
                            m_translations[r.name] = r;
                            ++applied;
                        }
                    }

                    // Show status message first (before checking for active project)
                    if (applied > 0) {
                        // Status-bar feedback only — non-destructive success doesn't need a modal.
                        statusBar()->showMessage(
                            tr("Translated %1 maps in group \"%2\".").arg(applied).arg(groupName), 5000);
                    } else if (totalReceived > 0) {
                        // Got results but no translations - show debug info
                        statusBar()->showMessage(
                            tr("API returned %1 results but no translations for group \"%2\" (possible network/API issue)").arg(totalReceived).arg(groupName), 8000);
                        QMessageBox::warning(this, tr("Translation Issue"),
                            tr("API returned %1 results but no translations were generated.\n\nThis usually means:\n- The maps already have translations cached\n- Or there was an API error\n\nResults received: %1\nApplied: %2").arg(totalReceived).arg(applied));
                        return;
                    } else {
                        // No results at all
                        statusBar()->showMessage(
                            tr("No translation results for group \"%1\" (API error or network issue)").arg(groupName), 8000);
                        QMessageBox::critical(this, tr("Translation Failed"),
                            tr("No translation results for group \"%1\"\n\nThe API did not return any data.\nPossible issues:\n- Network error\n- API error\n- Invalid map names").arg(groupName));
                        return;
                    }

                    auto *proj = activeProject();
                    if (!proj) return;

                    // Save expanded state of all groups before refresh
                    QSet<QString> expandedGroups;
                    std::function<void(QTreeWidgetItem*)> collectExpanded;
                    collectExpanded = [&collectExpanded, &expandedGroups](QTreeWidgetItem *it) {
                        if (it->childCount() > 0 && !(it->flags() & Qt::ItemIsSelectable) && it->isExpanded()) {
                            expandedGroups.insert(it->text(0).section("  (", 0, 0));
                        }
                        for (int i = 0; i < it->childCount(); ++i)
                            collectExpanded(it->child(i));
                    };
                    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                        collectExpanded(m_projectTree->topLevelItem(i));

                    proj->modified = true;
                    refreshProjectTree();

                    // Restore expanded state
                    std::function<void(QTreeWidgetItem*)> restoreExpanded;
                    restoreExpanded = [&restoreExpanded, &expandedGroups](QTreeWidgetItem *it) {
                        if (it->childCount() > 0 && !(it->flags() & Qt::ItemIsSelectable)) {
                            QString groupName = it->text(0).section("  (", 0, 0);
                            if (expandedGroups.contains(groupName)) {
                                it->setExpanded(true);
                            }
                        }
                        for (int i = 0; i < it->childCount(); ++i)
                            restoreExpanded(it->child(i));
                    };
                    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
                        restoreExpanded(m_projectTree->topLevelItem(i));
                });
        }
    });
}

// ── Actions ───────────────────────────────────────────────────────────────────

void MainWindow::autoRetryFailed(const QVector<QPair<QString,QString>> &failed,
                                  const QString &lang,
                                  const QVector<QPair<QString,QString>> &allItems,
                                  int prevApplied, int totalMaps)
{
    if (failed.isEmpty()) {
        statusBar()->showMessage(
            tr("AI translation complete: %1 of %2 maps translated.")
                .arg(prevApplied).arg(totalMaps), 8000);
        return;
    }

    // Build description lookup from allItems
    QMap<QString,QString> descOf;
    for (const auto &p : allItems) descOf[p.first] = p.second;

    QVector<QPair<QString,QString>> retryItems;
    retryItems.reserve(failed.size());
    for (const auto &p : failed)
        retryItems.append({p.first, descOf.value(p.first)});

    statusBar()->showMessage(tr("Retrying %1 maps…").arg(retryItems.size()));
    m_btnTranslateAll->setEnabled(false);

    ApiClient::instance().translateMapsBatch(
        retryItems, lang,
        [](int, int) {},   // silent — no progress bar for retry
        [this, prevApplied, totalMaps, retryItems, lang, allItems]
        (const QVector<TranslationResult> &res) {
            m_btnTranslateAll->setEnabled(
                ApiClient::instance().hasModule(QStringLiteral("translation")));
            int applied = prevApplied;
            QVector<QPair<QString,QString>> stillFailed;
            for (const auto &r : res) {
                if (!r.translation.isEmpty()) {
                    m_translations[r.name] = r;
                    ++applied;
                } else {
                    stillFailed.append({r.name, {}});
                }
            }
            refreshProjectTree();
            // Recurse until nothing fails (server-side retries handle rate limits,
            // so this should converge quickly)
            autoRetryFailed(stillFailed, lang, allItems, applied, totalMaps);
        });
}

void MainWindow::buildActions()
{
    // File / project
    m_actProjectMgr = new QAction(tr("Project Manager…"),       this);
    m_actProjectMgr->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_M));
    m_actNew        = new QAction(tr("New Project…"),           this);
    m_actOpen       = new QAction(tr("Open Project…"),          this);
    m_actSave       = new QAction(tr("Save"),                   this);
    m_actSaveAs     = new QAction(tr("Save As…"),               this);
    m_actClose      = new QAction(tr("Close Project"),          this);
    m_actHome       = new QAction(tr("Home"),                   this);
    m_actImportA2L  = new QAction(tr("Import A2L…"),            this);
    m_actImportKP   = new QAction(tr("Import KP…"),             this);
    m_actImportKP->setToolTip(tr("Import a .kp map pack and apply map labels to the current project"));
    m_actImportXDF  = new QAction(tr("Import XDF…"),            this);
    m_actImportXDF->setToolTip(tr("Import a TunerPro .xdf definition and apply its maps to the current project"));
    m_actImportOlsJson = new QAction(tr("Import OLS map pack (JSON)…"), this);
    m_actImportOlsJson->setToolTip(tr("Import an OLS map-pack .json (map definitions) into the current project"));
    m_actImportFRF  = new QAction(tr("Import FRF / ODX…"),      this);
    m_actImportFRF->setToolTip(tr("Extract a VAG .frf / .sgo / .odx flash container to a ROM binary"));
    // Single OLS-import action — replaces the previous Import OLS / Import
    // WinOLS Project pair (both routed to the same actImportOlsProject
    // slot anyway). Toolbar OLS button + Project menu both point here.
    m_actImportOLS = new QAction(tr("Import OLS…"), this);
    m_actAddVersion = new QAction(tr("Save Version Snapshot…"), this);
    m_actExport        = new QAction(tr("Export ROM…"),            this);
    m_actExportOLS  = new QAction(tr("Export WinOLS Project (.ols)…"), this);

    m_actNew->setShortcut(QKeySequence::New);
    m_actOpen->setShortcut(QKeySequence::Open);
    m_actSave->setShortcut(QKeySequence::Save);
    m_actSaveAs->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S));
    m_actExport->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_E));

    // ROM linking / compare
    m_actLinkRom         = new QAction(tr("Link ROM to Project…"),       this);
    m_actImportLinkedVer = new QAction(tr("Import ROM as Version…"),     this);
    m_actCompareRoms     = new QAction(tr("Compare ROM / Version…"),     this);
    m_actCompareHex      = new QAction(tr("Compare Hex…"),                this);
    m_actImportMapPack   = new QAction(tr("Import Map Pack…"),           this);
    m_actImportCsvList   = new QAction(tr("Import Map List (CSV)…"),     this);
    m_actPatchEditor     = new QAction(tr("Open Patch Script…"),         this);
    m_actDtcManager      = new QAction(tr("DTC Manager (A2L)…"),         this);
    m_actDtcWizard       = new QAction(tr("Cloud Tools (DTC && Features)…"), this);
    m_actAIFunctions     = new QAction(tr("AI Functions…"), this);
    m_actVerifyChecksum  = new QAction(tr("Verify Checksum"),   this);
    m_actCorrectChecksum = new QAction(tr("Correct Checksum…"), this);
    m_actOBDUnlock       = new QAction(tr("OBD Unlock (MG1)…"), this);
    m_actVerifyChecksum->setToolTip(tr("Verify the ROM checksum using the ECU-specific algorithm"));
    m_actCorrectChecksum->setToolTip(tr("Recalculate and write the correct ROM checksum"));
    m_actOBDUnlock->setToolTip(tr("Apply the MG1 / MEVD17.2.G OBD unlock patch to the ROM"));
    m_actLinkRom->setToolTip(tr("Link another ROM file to this project and auto-locate all maps"));
    m_actImportLinkedVer->setToolTip(tr("Import a ROM file as a new version snapshot of this project"));
    m_actCompareRoms->setToolTip(tr("Compare current ROM against a linked ROM or saved version"));
    m_actImportMapPack->setToolTip(tr("Import a .rxpack map pack and apply selected maps to the current ROM"));
    m_actImportCsvList->setToolTip(tr("Import a CSV map list (Address;Name;Size) and add the map definitions to the project"));
    m_actPatchEditor->setToolTip(tr("Open a .rxpatch script file in the patch editor"));

    // Window
    m_actTile        = new QAction(tr("Restore Workspace Layout"), this);
    m_actCascade     = new QAction(tr("Save Workspace Layout…"),   this);
    m_actCompare     = new QAction(tr("Compare Projects…"), this);
    m_actFloatWindow = new QAction(tr("Float / Re-dock Active Window"), this);
    m_actLoadWorkspaceLayout = new QAction(tr("Load Workspace Layout…"), this);
    m_actTile->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F4));
    m_actCascade->setShortcut(QKeySequence(Qt::SHIFT | Qt::Key_F5));
    m_actFloatWindow->setShortcut(QKeySequence(Qt::ALT | Qt::Key_F5));
    m_actTile->setShortcutContext(Qt::ApplicationShortcut);
    m_actCascade->setShortcutContext(Qt::ApplicationShortcut);
    m_actFloatWindow->setShortcutContext(Qt::ApplicationShortcut);
    m_actTile->setToolTip(tr("Restore the default per-project tab layout  (Shift+F4)"));
    m_actCascade->setToolTip(tr("Save the current dock arrangement as a named layout  (Shift+F5)"));
    m_actFloatWindow->setToolTip(
        tr("Float or re-dock the active document  (Alt+F5)"));
    m_actLoadWorkspaceLayout->setToolTip(tr("Restore a saved workspace layout"));
    this->addAction(m_actTile);
    this->addAction(m_actCascade);
    this->addAction(m_actFloatWindow);
    this->addAction(m_actLoadWorkspaceLayout);

    // Navigation
    m_actPrevMap     = new QAction(this);
    m_actNextMap     = new QAction(this);
    m_actSyncCursors = new QAction(this);
    m_actSyncCursors->setCheckable(true);
    m_actPrevMap->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Left));
    m_actNextMap->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Right));
    m_actPrevMap->setToolTip(tr("Move cursor to previous map  (Ctrl+←)"));
    m_actNextMap->setToolTip(tr("Move cursor to next map  (Ctrl+→)"));
    m_actSyncCursors->setToolTip(tr("Sync 2D view scroll across all open projects"));

    // VSCode-style command palette. Cmd+K on macOS, Ctrl+K elsewhere
    // (Qt::CTRL maps to ⌘ on macOS automatically). Added to the window
    // (and to the Misc menu via retranslateUi) so the shortcut works
    // even when no menu is open.
    m_actCmdPalette = new QAction(tr("Command Palette\u2026"), this);
    m_actCmdPalette->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_K));
    m_actCmdPalette->setShortcutContext(Qt::ApplicationShortcut);
    addAction(m_actCmdPalette);
    connect(m_actCmdPalette, &QAction::triggered,
            this, &MainWindow::actShowCommandPalette);

    m_actPreferences = new QAction(tr("Settings\u2026"), this);
    m_actPreferences->setMenuRole(QAction::NoRole);
    connect(m_actPreferences, &QAction::triggered, this, [this]() {
        ConfigDialog dlg(this);
        connect(&dlg, &ConfigDialog::settingsApplied, this, [this]() {
            refreshProjectTree();
            if (m_aiAssistant) {
                m_aiAssistant->loadSettings();
            }
            for (const auto &record : std::as_const(m_workspaceViews))
                if (record.content) record.content->update();
        });
        dlg.exec();
        refreshProjectTree();
        if (m_aiAssistant) {
            m_aiAssistant->loadSettings();
        }
        for (const auto &record : std::as_const(m_workspaceViews))
            if (record.content) record.content->update();
    });

    m_actToggleAI = new QAction(tr("AI Assistant"), this);
    m_actToggleAI->setCheckable(true);
    m_actToggleAI->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_Backslash));
    m_actToggleAI->setToolTip(tr("Show / hide the AI Assistant panel  (Ctrl+\\)"));
    connect(m_actToggleAI, &QAction::toggled, this, [this](bool on) {
        if (!m_aiAssistant) return;
        m_aiAssistant->setVisible(on);
        if (on) {
            // Give it a reasonable width if it was previously hidden
            QList<int> sizes = m_mainSplitter->sizes();
            if (sizes.size() >= 3 && sizes[2] < 50) {
                sizes[2] = 360;
                sizes[1] = qMax(400, sizes[1] - 360);
                m_mainSplitter->setSizes(sizes);
            }
            auto *proj = activeProject();
            if (proj) m_aiAssistant->setProject(proj);
            m_aiAssistant->setAllProjects(m_projects);
        }
        // Reset the document arrangement after the splitter settles.
        QTimer::singleShot(50, this, [this]() { retileWindows(); });
    });

    // Map operations
    m_actOptimize   = new QAction(this);
    m_actDifference = new QAction(this);
    m_actIgnore     = new QAction(this);
    m_actFactor     = new QAction(this);
    m_actOrigFactor = new QAction(this);
    m_actOptimize->setToolTip(tr("Optimize value range — fit colour scale to current map"));
    m_actDifference->setCheckable(true);
    m_actDifference->setToolTip(tr("Show difference to original ROM data"));
    m_actIgnore->setCheckable(true);
    m_actIgnore->setToolTip(tr("Ignore this map (exclude from operations)"));
    m_actFactor->setToolTip(tr("Apply custom scaling factor"));
    m_actOrigFactor->setToolTip(tr("Reset to original scaling factor"));

    // Data size group (exclusive)
    m_act8bit  = new QAction(this); m_act8bit->setCheckable(true);
    m_act16bit = new QAction(this); m_act16bit->setCheckable(true);
    m_act32bit = new QAction(this); m_act32bit->setCheckable(true);
    m_actFloat = new QAction(this); m_actFloat->setCheckable(true);
    m_act8bit->setToolTip(tr("8-bit cell width"));
    m_act16bit->setToolTip(tr("16-bit cell width"));
    m_act32bit->setToolTip(tr("32-bit cell width"));
    m_actFloat->setToolTip(tr("32-bit float cell width"));
    m_act8bit->setChecked(true);
    m_grpDataSize = new QActionGroup(this);
    m_grpDataSize->addAction(m_act8bit);
    m_grpDataSize->addAction(m_act16bit);
    m_grpDataSize->addAction(m_act32bit);
    m_grpDataSize->addAction(m_actFloat);
    m_grpDataSize->setExclusive(true);

    // Byte order group (exclusive)
    m_actLo = new QAction(this); m_actLo->setCheckable(true);
    m_actHi = new QAction(this); m_actHi->setCheckable(true);
    m_actLo->setToolTip(tr("Low byte first (Little Endian)"));
    m_actHi->setToolTip(tr("High byte first (Big Endian)"));
    m_actHi->setChecked(true);
    m_grpByteOrder = new QActionGroup(this);
    m_grpByteOrder->addAction(m_actLo);
    m_grpByteOrder->addAction(m_actHi);
    m_grpByteOrder->setExclusive(true);

    // Sign group (exclusive)
    m_actSigned   = new QAction(this); m_actSigned->setCheckable(true);
    m_actUnsigned = new QAction(this); m_actUnsigned->setCheckable(true);
    m_actSigned->setToolTip(tr("Signed integer interpretation"));
    m_actUnsigned->setToolTip(tr("Unsigned integer interpretation"));
    m_actUnsigned->setChecked(true);
    m_grpSign = new QActionGroup(this);
    m_grpSign->addAction(m_actSigned);
    m_grpSign->addAction(m_actUnsigned);
    m_grpSign->setExclusive(true);

    // Display format group (exclusive)
    m_actDec = new QAction(this); m_actDec->setCheckable(true);
    m_actHex = new QAction(this); m_actHex->setCheckable(true);
    m_actBin = new QAction(this); m_actBin->setCheckable(true);
    m_actPct = new QAction(this); m_actPct->setCheckable(true);
    m_actDec->setToolTip(tr("Display values as decimal"));
    m_actHex->setToolTip(tr("Display values as hexadecimal"));
    m_actBin->setToolTip(tr("Display values as binary"));
    m_actPct->setToolTip(tr("Show percentages in the Differences panel"));
    m_actHex->setChecked(true);
    m_grpDisplayFmt = new QActionGroup(this);
    m_grpDisplayFmt->addAction(m_actDec);
    m_grpDisplayFmt->addAction(m_actHex);
    m_grpDisplayFmt->addAction(m_actBin);
    m_grpDisplayFmt->addAction(m_actPct);
    m_grpDisplayFmt->setExclusive(true);

    // Visual
    m_actHeightColors = new QAction(this);
    m_actHeightColors->setCheckable(true);
    m_actHeightColors->setChecked(true);
    m_actHeightColors->setToolTip(tr("Turn height colours on / off"));

    // Differences panel toggle (View → Differences, Ctrl+D)
    m_actToggleDiff = new QAction(tr("Differences"), this);
    m_actToggleDiff->setCheckable(true);
    m_actToggleDiff->setShortcut(QKeySequence("Ctrl+D"));
    m_actToggleDiff->setToolTip(
        tr("Show/hide the Differences panel (compare two projects byte-by-byte)"));

    // Differences-to-Original overlay (Sprint B) — Ctrl+Shift+O.
    // Lights up every byte that differs from Project::originalData in
    // hex / waveform / 3D simultaneously.
    m_actDiffOriginal = new QAction(tr("Differences vs Original"), this);
    m_actDiffOriginal->setCheckable(true);
    m_actDiffOriginal->setShortcut(QKeySequence("Ctrl+Shift+O"));
    m_actDiffOriginal->setToolTip(
        tr("Highlight every cell that differs from the project's original ROM"));
    m_showOriginalDiff = rx14::appSettings()
                            .value("view/showOriginalDiff", false).toBool();
    m_actDiffOriginal->setChecked(m_showOriginalDiff);
    connect(m_actDiffOriginal, &QAction::toggled,
            this, &MainWindow::onToggleDiffOriginal);

    // Annotations (Sprint C) — comments + markers at ROM offsets.
    m_actInsertComment = new QAction(tr("Insert comment…"), this);
    m_actInsertComment->setShortcut(QKeySequence("Shift+Return"));
    m_actInsertComment->setToolTip(
        tr("Attach a free-text comment to the current ROM offset"));
    connect(m_actInsertComment, &QAction::triggered,
            this, &MainWindow::onInsertComment);

    m_actInsertMarker = new QAction(tr("Insert marker"), this);
    m_actInsertMarker->setShortcut(QKeySequence("Ctrl+F5"));
    m_actInsertMarker->setToolTip(
        tr("Pin a quick marker at the current ROM offset (no text)"));
    connect(m_actInsertMarker, &QAction::triggered,
            this, &MainWindow::onInsertMarker);

    m_actDeleteComment = new QAction(tr("Delete annotation here"), this);
    m_actDeleteComment->setToolTip(
        tr("Remove the comment / marker at the current ROM offset"));
    connect(m_actDeleteComment, &QAction::triggered,
            this, &MainWindow::onDeleteComment);

    m_actNextMarker = new QAction(tr("Next marker"), this);
    m_actNextMarker->setShortcut(QKeySequence(Qt::Key_F6));
    connect(m_actNextMarker, &QAction::triggered,
            this, [this]() { onJumpMarker(true); });

    m_actPrevMarker = new QAction(tr("Previous marker"), this);
    m_actPrevMarker->setShortcut(QKeySequence("Shift+F6"));
    connect(m_actPrevMarker, &QAction::triggered,
            this, [this]() { onJumpMarker(false); });

    // Tuning Branches / Savepoints (View → Tuning Branches, Ctrl+B)
    m_actToggleSavepoints = new QAction(tr("Tuning Branches"), this);
    m_actToggleSavepoints->setCheckable(true);
    m_actToggleSavepoints->setShortcut(QKeySequence("Ctrl+B"));
    m_actToggleSavepoints->setToolTip(
        tr("Named snapshots of the active project — save current state, "
           "switch back, compare trials"));

    // ── Selection / map editing operations (Sprint A) ──────────────────
    // These are project-level actions rather than per-widget actions. Every
    // editable view writes through Project's shared ROM transaction stack, so
    // the menu history matches the Ctrl+Z/Ctrl+Y history in every view.
    m_actUndoRom = new QAction(this);
    m_actUndoRom->setShortcut(QKeySequence::Undo);
    m_actUndoRom->setEnabled(false);
    connect(m_actUndoRom, &QAction::triggered, this, [this]() {
        if (auto *project = activeProject()) project->undoRomEdit();
    });
    m_actRedoRom = new QAction(this);
    m_actRedoRom->setShortcut(QKeySequence::Redo);
    m_actRedoRom->setEnabled(false);
    connect(m_actRedoRom, &QAction::triggered, this, [this]() {
        if (auto *project = activeProject()) project->redoRomEdit();
    });

    m_actValPlus1     = new QAction(tr("Value +1"), this);
    m_actValPlus1->setShortcut(QKeySequence(Qt::Key_Plus));
    m_actValMinus1    = new QAction(tr("Value −1"), this);
    m_actValMinus1->setShortcut(QKeySequence(Qt::Key_Minus));
    m_actChangeAbs    = new QAction(tr("Change absolute…"), this);
    m_actChangeAbs->setShortcut(QKeySequence(Qt::Key_Equal));
    m_actChangeRel    = new QAction(tr("Change relative…"), this);
    m_actChangeRel->setShortcut(QKeySequence(Qt::Key_Percent));
    m_actChangeSlider = new QAction(tr("Change by slider…"), this);
    m_actRoundLimit   = new QAction(tr("Round / limit values…"), this);
    m_actOriginalVal  = new QAction(tr("Restore original value"), this);
    m_actOriginalVal->setShortcut(QKeySequence(Qt::Key_F11));
    m_actInterpolate  = new QAction(tr("Interpolate"), this);
    m_actSmooth       = new QAction(tr("Smooth"), this);
    m_actFlatten      = new QAction(tr("Flatten (set to mean)"), this);
    m_actAgain        = new QAction(tr("Again"), this);
    m_actAgain->setShortcut(QKeySequence(Qt::Key_F4));
    m_actAgain->setToolTip(
        tr("Re-apply the last edit operation on the current selection"));

    auto wireEdit = [this](QAction *a, EditOp op) {
        connect(a, &QAction::triggered, this, [this, op]() {
            onEditOpFromMenu(op);
        });
    };
    wireEdit(m_actValPlus1,     EditOp::ValuePlus1);
    wireEdit(m_actValMinus1,    EditOp::ValueMinus1);
    wireEdit(m_actChangeAbs,    EditOp::Absolute);
    wireEdit(m_actChangeRel,    EditOp::Relative);
    wireEdit(m_actChangeSlider, EditOp::Slider);
    wireEdit(m_actRoundLimit,   EditOp::RoundLimit);
    wireEdit(m_actOriginalVal,  EditOp::Original);
    wireEdit(m_actInterpolate,  EditOp::Interpolate);
    wireEdit(m_actSmooth,       EditOp::Smooth);
    wireEdit(m_actFlatten,      EditOp::Flatten);
    connect(m_actAgain, &QAction::triggered, this, [this]() {
        if (m_haveLastEdit) applyEditOp(m_lastEditOp, m_lastEditParams);
    });

    // Connect slots
    connect(m_actProjectMgr, &QAction::triggered, this, &MainWindow::actProjectManager);
    connect(m_actNew,        &QAction::triggered, this, &MainWindow::actNewProject);
    connect(m_actOpen,       &QAction::triggered, this, &MainWindow::actOpenProject);
    connect(m_actSave,       &QAction::triggered, this, &MainWindow::actSaveProject);
    connect(m_actSaveAs,     &QAction::triggered, this, &MainWindow::actSaveProjectAs);
    connect(m_actClose,      &QAction::triggered, this, &MainWindow::actCloseProject);
    connect(m_actHome,       &QAction::triggered, this, &MainWindow::actGoHome);
    connect(m_actImportA2L,  &QAction::triggered, this, [this]{ actImportA2L(); });
    connect(m_actImportKP,      &QAction::triggered, this, [this]{ actImportKP(); });
    connect(m_actImportXDF,     &QAction::triggered, this, [this]{ actImportXdf(); });
    connect(m_actImportOlsJson, &QAction::triggered, this, [this]{ actImportOlsJson(); });
    connect(m_actImportFRF,     &QAction::triggered, this, &MainWindow::actImportFrf);
    connect(m_actImportOLS, &QAction::triggered, this, &MainWindow::actImportOlsProject);
    connect(m_actAddVersion,   &QAction::triggered, this, &MainWindow::actAddVersion);
    connect(m_actExport,     &QAction::triggered, this, &MainWindow::actExportROM);
    connect(m_actExportOLS, &QAction::triggered, this, &MainWindow::actExportOlsProject);
    connect(m_actLinkRom,         &QAction::triggered, this, &MainWindow::actLinkRom);
    connect(m_actImportLinkedVer, &QAction::triggered, this, &MainWindow::actImportLinkedVersion);
    connect(m_actCompareRoms,     &QAction::triggered, this, &MainWindow::actCompareRoms);
    connect(m_actCompareHex,      &QAction::triggered, this, &MainWindow::actCompareHex);
    connect(m_actImportMapPack,   &QAction::triggered, this, &MainWindow::actImportMapPack);
    connect(m_actImportCsvList,   &QAction::triggered, this, [this]() {
        Project *proj = activeProject();
        if (!proj) {
            QMessageBox::information(this, tr("No project"),
                tr("Open a project before importing a map list."));
            return;
        }
        MapPackDlg::importPack(proj, this, /*preferCsv=*/true);
    });
    connect(m_actPatchEditor,     &QAction::triggered, this, &MainWindow::actOpenPatchEditor);
    connect(m_actDtcWizard,      &QAction::triggered, this, [this]() {
        auto *proj = activeProject();
        if (!proj || proj->currentData.isEmpty()) {
            QMessageBox::information(this, tr("No project"),
                tr("Open a project with ROM data first."));
            return;
        }
        auto *dlg = new CloudToolsDlg(proj, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });
    connect(m_actDtcManager,     &QAction::triggered, this, [this]() {
        auto *proj = activeProject();
        if (!proj) {
            QMessageBox::information(this, tr("No project"), tr("Open a project with A2L maps first."));
            return;
        }
        // Check if project has any DFC maps (A2L-driven path)
        bool hasDfc = false;
        for (const auto &m : proj->maps) {
            if (m.name.contains("DFC_CtlMsk")) { hasDfc = true; break; }
        }
        if (!hasDfc) {
            QMessageBox::information(this, tr("No DTCs Found"),
                tr("No DFC_CtlMsk maps found in this project.\n"
                   "DTC Manager (A2L) needs DFC definitions from an imported A2L file.\n\n"
                   "Use “Disable DTC && Features…” for ROM-based (signature-driven) detection."));
            return;
        }
        auto *dlg = new DtcDialog(proj, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });
    connect(m_actAIFunctions, &QAction::triggered, this, [this]() {
        auto *proj = activeProject();
        if (!proj) {
            QMessageBox::information(this, tr("No project"), tr("Open a project first."));
            return;
        }
        if (proj->maps.size() < 5) {
            QMessageBox::information(this, tr("AI Functions"),
                tr("AI Functions requires map definitions.\nImport an A2L file first to define ECU maps."));
            return;
        }
        if (!ApiClient::instance().isLoggedIn() || !ApiClient::instance().hasModule(QStringLiteral("ai_functions"))) {
            QMessageBox::information(this, tr("AI Functions"),
                tr("AI Functions requires a Pro account.\nPurchase from romhex14.com to unlock."));
            return;
        }
        auto *dlg = new AIFunctionsDlg(m_projects, proj, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        dlg->show();
    });
    connect(m_actVerifyChecksum, &QAction::triggered, this, &MainWindow::actVerifyChecksum);
    connect(m_actCorrectChecksum, &QAction::triggered, this, &MainWindow::actCorrectChecksum);
    connect(m_actOBDUnlock, &QAction::triggered, this, &MainWindow::actOBDUnlock);
    connect(m_actTile,       &QAction::triggered, this, &MainWindow::actTileWindows);
    connect(m_actCascade,    &QAction::triggered, this, &MainWindow::actCascadeWindows);
    connect(m_actCompare,    &QAction::triggered, this, &MainWindow::actCompareProjects);
    connect(m_actFloatWindow, &QAction::triggered, this, [this]() {
        if (!m_activeWorkspaceDock) return;
        if (m_activeWorkspaceDock->isFloating())
            redockWorkspaceDock(m_activeWorkspaceDock);
        else
            m_activeWorkspaceDock->setFloating();
    });
    connect(m_actLoadWorkspaceLayout, &QAction::triggered,
            this, &MainWindow::actLoadWorkspacePerspective);
    connect(m_actPrevMap,    &QAction::triggered, this, &MainWindow::actPrevMap);
    connect(m_actNextMap,    &QAction::triggered, this, &MainWindow::actNextMap);
    connect(m_actSyncCursors, &QAction::toggled, this, [this](bool on) {
        // Re-wire every open view when sync is toggled
        for (auto *pv : projectViews()) {
            auto *ww = pv->waveformWidget();
            auto *hw = pv->hexWidget();
            if (on) {
                connect(ww, &WaveformWidget::scrollSynced, this, &MainWindow::onWaveSyncScroll,
                        Qt::UniqueConnection);
                connect(ww, &WaveformWidget::zoomSynced, this, &MainWindow::onWaveSyncZoom,
                        Qt::UniqueConnection);
                if (hw) connect(hw, &HexWidget::scrollSynced, this, &MainWindow::onHexSyncScroll,
                                Qt::UniqueConnection);
                connect(pv, &ProjectView::viewSwitched, this, &MainWindow::onSyncViewSwitch,
                        Qt::UniqueConnection);
            } else {
                disconnect(ww, &WaveformWidget::scrollSynced, this, &MainWindow::onWaveSyncScroll);
                disconnect(ww, &WaveformWidget::zoomSynced,   this, &MainWindow::onWaveSyncZoom);
                if (hw) disconnect(hw, &HexWidget::scrollSynced, this, &MainWindow::onHexSyncScroll);
                disconnect(pv, &ProjectView::viewSwitched,    this, &MainWindow::onSyncViewSwitch);
            }
        }
        // When turning sync ON, snap all non-active waveforms + hex views
        // to the active project's scroll position.
        if (on) {
            auto *av = activeView();
            if (av) {
                auto *activeWW = av->waveformWidget();
                auto *activeHW = av->hexWidget();
                const int waveOff = activeWW ? activeWW->scrollOffset() : 0;
                const int hexOff  = activeHW
                    ? activeHW->verticalScrollBar()->value() * activeHW->bytesPerRow()
                    : 0;
                for (auto *pv : projectViews()) {
                    auto *ww = pv->waveformWidget();
                    auto *hw = pv->hexWidget();
                    if (activeWW && ww && ww != activeWW)
                        ww->syncScrollTo(waveOff);
                    if (activeHW && hw && hw != activeHW)
                        hw->syncScrollTo(hexOff);
                }
            }
        }
    });

    connect(m_grpDataSize,   &QActionGroup::triggered, this, &MainWindow::onDataSizeChanged);
    connect(m_grpDisplayFmt, &QActionGroup::triggered, this, &MainWindow::onDisplayFmtChanged);
    connect(m_grpByteOrder,  &QActionGroup::triggered, this, &MainWindow::onByteOrderChanged);
    connect(m_grpSign,       &QActionGroup::triggered, this, &MainWindow::onSignChanged);
    connect(m_actHeightColors,&QAction::toggled, this, [this](bool on) {
        m_heightColors = on;
        applyDisplayFormat();
    });
    connect(m_actDifference, &QAction::toggled, this, [this](bool on) {
        m_showDiff = on;
        applyDisplayFormat();
    });
}

// ── Menu bar (WinOLS naming) ───────────────────────────────────────────────────

void MainWindow::buildMenuBar()
{
    m_menuProject = menuBar()->addMenu("");
    m_menuEdit    = menuBar()->addMenu("");
    m_menuView    = menuBar()->addMenu("");
    m_menuSel     = menuBar()->addMenu("");
    m_menuFind    = menuBar()->addMenu("");
    m_menuMisc    = menuBar()->addMenu("");
    m_menuDatalog = menuBar()->addMenu("");
    m_menuWindow  = menuBar()->addMenu("");
    m_menuHelp    = menuBar()->addMenu("&?");
    // The active document can change while a menu has focus. Refreshing here
    // keeps Edit → Undo/Redo accurate in that case as well.
    connect(m_menuEdit, &QMenu::aboutToShow,
            this, &MainWindow::updateRomUndoActions);
    // Add Preferences immediately so it's always in the menu
    if (m_actPreferences) m_menuMisc->addAction(m_actPreferences);
}

void MainWindow::updateRomUndoActions()
{
    const Project *project = activeProject();
    if (m_actUndoRom)
        m_actUndoRom->setEnabled(project && project->canUndoRomEdit());
    if (m_actRedoRom)
        m_actRedoRom->setEnabled(project && project->canRedoRomEdit());
}

// ── retranslateUi — rebuilds all menus and updates all translatable strings ───

void MainWindow::retranslateUi()
{
    if (!m_menuProject) return;

    // Keep menu labels concise while exposing the same contextual text
    // through menu hover and the toolbar actions.
    for (QMenu *menu : findChildren<QMenu *>())
        menu->setToolTipsVisible(true);
    // ── Stored action tooltips/texts ──────────────────────────────────
    m_actProjectMgr->setText(tr("Project Manager…"));
    m_actNew->setText(tr("New Project…"));
    m_actOpen->setText(tr("Open Project…"));
    m_actSave->setText(tr("Save"));
    m_actSaveAs->setText(tr("Save As…"));
    m_recoveryButton->setText(tr("Recovery Copies"));
    m_actClose->setText(tr("Close Project"));
    m_actHome->setText(tr("Home"));
    m_actImportA2L->setText(tr("Import A2L…"));
    m_actImportA2L->setToolTip(tr("Import an A2L description file (.a2l) and map labels"));
    m_actImportKP->setText(tr("Import KP…"));
    m_actImportKP->setToolTip(tr("Import a .kp map pack and apply map labels to the current project"));
    m_actImportXDF->setText(tr("Import XDF…"));
    m_actImportXDF->setToolTip(tr("Import a TunerPro .xdf definition and apply its maps to the current project"));
    m_actImportOlsJson->setText(tr("Import OLS map pack (JSON)…"));
    m_actImportOlsJson->setToolTip(tr("Import an OLS map-pack .json (map definitions) into the current project"));
    if (m_actImportFRF) {
        m_actImportFRF->setText(tr("Import FRF / ODX…"));
        m_actImportFRF->setToolTip(tr("Extract a VAG .frf / .sgo / .odx flash container to a ROM binary"));
    }
    m_actImportOLS->setText(tr("Import OLS…"));
    m_actImportOLS->setToolTip(tr("Import a WinOLS project file (.ols)"));
    m_actAddVersion->setText(tr("Save Version Snapshot…"));
    m_actExport->setText(tr("Export ROM…"));
    m_actExport->setToolTip(tr("Export modified ROM file"));
    m_actExportOLS->setText(tr("Export WinOLS Project (.ols)…"));
    m_actExportOLS->setToolTip(tr("Export as WinOLS project file (.ols)"));
    m_actLinkRom->setText(tr("Link ROM to Project…"));
    m_actImportLinkedVer->setText(tr("Import ROM as Version…"));
    m_actCompareRoms->setText(tr("Compare ROM / Version…"));
    m_actCompareHex->setText(tr("Compare Hex…"));
    m_actImportMapPack->setText(tr("Import Map Pack…"));
    m_actImportCsvList->setText(tr("Import Map List (CSV)…"));
    m_actPatchEditor->setText(tr("Open Patch Script…"));
    m_actDtcManager->setText(tr("DTC Manager (A2L)…"));
    m_actDtcWizard->setText(tr("Cloud Tools (DTC && Features)…"));
    m_actAIFunctions->setText(tr("AI Functions…"));
    m_actVerifyChecksum->setText(tr("Verify Checksum"));
    m_actCorrectChecksum->setText(tr("Correct Checksum…"));
    m_actOBDUnlock->setText(tr("OBD Unlock (MG1)…"));
    if (m_actCmdPalette) m_actCmdPalette->setText(tr("Command Palette\u2026"));
    if (m_actPreferences) m_actPreferences->setText(tr("Settings\u2026"));
    m_actTile->setText(tr("Restore Workspace Layout"));
    m_actCascade->setText(tr("Save Workspace Layout…"));
    if (m_actLoadWorkspaceLayout)
        m_actLoadWorkspaceLayout->setText(tr("Load Workspace Layout…"));
    if (m_actFloatWindow)
        m_actFloatWindow->setText(tr("Float / Re-dock Active Window"));
    m_actCompare->setText(tr("Compare Projects…"));
    if (m_actUndoRom)         m_actUndoRom->setText(tr("Undo"));
    if (m_actRedoRom)         m_actRedoRom->setText(tr("Redo"));
    m_actPrevMap->setText(tr("Previous Map"));
    m_actNextMap->setText(tr("Next Map"));
    m_actSyncCursors->setText(tr("Synchronize Cursors"));
    m_act8bit->setText(tr("8-bit"));
    m_act16bit->setText(tr("16-bit"));
    m_act32bit->setText(tr("32-bit"));
    m_actFloat->setText(tr("32-bit Float"));
    m_actLo->setText(tr("Little Endian"));
    m_actHi->setText(tr("Big Endian"));
    m_actSigned->setText(tr("Signed"));
    m_actUnsigned->setText(tr("Unsigned"));
    m_actDec->setText(tr("Decimal"));
    m_actHex->setText(tr("Hexadecimal"));
    m_actBin->setText(tr("Binary"));
    m_actPct->setText(tr("Percentage"));
    m_actDifference->setText(tr("Show Difference"));
    m_actHeightColors->setText(tr("Height Colours"));
    m_actPrevMap->setToolTip(tr("Move cursor to previous map  (Ctrl+←)"));
    m_actNextMap->setToolTip(tr("Move cursor to next map  (Ctrl+→)"));
    m_actSyncCursors->setToolTip(tr("Sync 2D view scroll across all open projects"));
    m_actOptimize->setToolTip(tr("Optimize value range — fit colour scale to current map"));
    m_actDifference->setToolTip(tr("Show difference to original ROM data"));
    m_actIgnore->setToolTip(tr("Ignore this map (exclude from operations)"));
    m_actFactor->setToolTip(tr("Apply custom scaling factor"));
    m_actOrigFactor->setToolTip(tr("Reset to original scaling factor"));
    m_act8bit->setToolTip(tr("8-bit cell width"));
    m_act16bit->setToolTip(tr("16-bit cell width"));
    m_act32bit->setToolTip(tr("32-bit cell width"));
    m_actFloat->setToolTip(tr("32-bit float cell width"));
    m_actLo->setToolTip(tr("Low byte first (Little Endian)"));
    m_actHi->setToolTip(tr("High byte first (Big Endian)"));
    m_actSigned->setToolTip(tr("Signed integer interpretation"));
    m_actUnsigned->setToolTip(tr("Unsigned integer interpretation"));
    m_actDec->setToolTip(tr("Display values as decimal"));
    m_actHex->setToolTip(tr("Display values as hexadecimal"));
    m_actBin->setToolTip(tr("Display values as binary"));
    m_actPct->setToolTip(tr("Show percentages in the Differences panel"));
    m_actHeightColors->setToolTip(tr("Turn height colours on / off"));

    // ── PR3 feature actions ───────────────────────────────────────────
    if (m_actToggleAI)        { m_actToggleAI->setText(tr("AI Assistant")); m_actToggleAI->setToolTip(tr("Show / hide the AI Assistant panel  (Ctrl+\\)")); }
    if (m_actToggleDiff)      { m_actToggleDiff->setText(tr("Differences")); m_actToggleDiff->setToolTip(tr("Show / hide the Differences dock")); }
    if (m_actToggleSavepoints) { m_actToggleSavepoints->setText(tr("Tuning Branches")); m_actToggleSavepoints->setToolTip(tr("Show / hide the Tuning Branches (Savepoints) dock")); }
    if (m_actDiffOriginal)    { m_actDiffOriginal->setText(tr("Differences vs Original")); m_actDiffOriginal->setToolTip(tr("Compare active ROM against the original unmodified file")); }
    if (m_actVerifyChecksum)  m_actVerifyChecksum->setToolTip(tr("Verify the ROM checksum using the ECU-specific algorithm"));
    if (m_actCorrectChecksum) m_actCorrectChecksum->setToolTip(tr("Recalculate and write the correct ROM checksum"));
    if (m_actLinkRom)         m_actLinkRom->setToolTip(tr("Link another ROM file to this project and auto-locate all maps"));
    if (m_actImportLinkedVer) m_actImportLinkedVer->setToolTip(tr("Import a ROM file as a new version snapshot of this project"));
    if (m_actCompareRoms)     m_actCompareRoms->setToolTip(tr("Compare current ROM against a linked ROM or saved version"));
    if (m_actImportMapPack)   m_actImportMapPack->setToolTip(tr("Import a .rxpack map pack and apply selected maps to the current ROM"));
    if (m_actImportCsvList)   m_actImportCsvList->setToolTip(tr("Import a CSV map list (Address;Name;Size) and add the map definitions to the project"));
    if (m_actPatchEditor)     m_actPatchEditor->setToolTip(tr("Open a .rxpatch script file in the patch editor"));
    if (m_actTile)            m_actTile->setToolTip(tr("Restore the default per-project tab layout  (Shift+F4)"));
    if (m_actCascade)         m_actCascade->setToolTip(tr("Save the current dock arrangement as a named layout  (Shift+F5)"));
    if (m_actFloatWindow)     m_actFloatWindow->setToolTip(tr("Float / Re-dock Active Window"));
    if (m_actLoadWorkspaceLayout) m_actLoadWorkspaceLayout->setToolTip(tr("Restore a saved workspace layout"));
    if (m_actValPlus1)        m_actValPlus1->setText(tr("Value +1"));
    if (m_actValMinus1)       m_actValMinus1->setText(tr("Value \u22121"));
    if (m_actChangeAbs)       m_actChangeAbs->setText(tr("Change absolute\u2026"));
    if (m_actChangeRel)       m_actChangeRel->setText(tr("Change relative\u2026"));
    if (m_actChangeSlider)    m_actChangeSlider->setText(tr("Change by slider\u2026"));
    if (m_actRoundLimit)      m_actRoundLimit->setText(tr("Round / limit values\u2026"));
    if (m_actOriginalVal)     m_actOriginalVal->setText(tr("Restore original value"));
    if (m_actInterpolate)     m_actInterpolate->setText(tr("Interpolate"));
    if (m_actSmooth)          m_actSmooth->setText(tr("Smooth"));
    if (m_actFlatten)         m_actFlatten->setText(tr("Flatten (set to mean)"));
    if (m_actAgain)           { m_actAgain->setText(tr("Again")); m_actAgain->setToolTip(tr("Repeat the last edit operation")); }
    if (m_actInsertComment)   { m_actInsertComment->setText(tr("Insert comment\u2026")); m_actInsertComment->setToolTip(tr("Insert comment / annotation at current location")); }
    if (m_actInsertMarker)    { m_actInsertMarker->setText(tr("Insert marker")); m_actInsertMarker->setToolTip(tr("Insert marker at current location")); }
    if (m_actDeleteComment)   { m_actDeleteComment->setText(tr("Delete annotation here")); m_actDeleteComment->setToolTip(tr("Delete annotation at current location")); }
    if (m_actNextMarker)      m_actNextMarker->setText(tr("Next marker"));
    if (m_actPrevMarker)      m_actPrevMarker->setText(tr("Previous marker"));
    if (m_diffDock)           m_diffDock->setWindowTitle(tr("Differences"));
    if (m_savepointsDock)     m_savepointsDock->setWindowTitle(tr("Tuning Branches"));

    // ── Menu titles ───────────────────────────────────────────────────
    m_menuProject->setTitle(tr("&Project"));
    m_menuEdit->setTitle(tr("&Edit"));
    m_menuView->setTitle(tr("&View"));
    m_menuSel->setTitle(tr("&Selection"));
    m_menuFind->setTitle(tr("&Find"));
    m_menuMisc->setTitle(tr("&Miscellaneous"));
    if (m_menuDatalog) m_menuDatalog->setTitle(tr("&Datalog"));
    m_menuWindow->setTitle(tr("&Window"));
    // m_menuHelp stays "&?"

    // QToolBar's windowTitle is what shows in the main-window right-click
    // "show/hide toolbar" context menu. Must be retranslated on language
    // switch — bare addToolBar("...") leaves them stuck in the source lang.
    if (m_projectToolbar) m_projectToolbar->setWindowTitle(tr("Project"));
    if (m_formatToolbar)  m_formatToolbar->setWindowTitle(tr("Format"));
    const auto translateGroup = [this](const char *name, const QString &text) {
        if (auto *label = findChild<QLabel *>(QLatin1String(name)))
            label->setText(text);
    };
    translateGroup("projectToolsGroup", tr("Project"));
    translateGroup("importToolsGroup", tr("Import"));
    translateGroup("viewToolsGroup", tr("Views"));
    translateGroup("widthToolsGroup", tr("Cell width"));
    translateGroup("orderToolsGroup", tr("Byte order"));
    translateGroup("signToolsGroup", tr("Number sign"));
    translateGroup("displayToolsGroup", tr("Display"));
    if (auto *fontSpin = findChild<QSpinBox *>(QStringLiteral("hexFontSize"))) {
        fontSpin->setToolTip(tr("Hex editor font size"));
        fontSpin->setAccessibleName(tr("Hex editor font size"));
    }

    // ── Project menu ──────────────────────────────────────────────────
    m_menuProject->clear();
    m_menuProject->addAction(m_actProjectMgr);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actNew);
    m_menuProject->addAction(m_actOpen);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actSave);
    m_menuProject->addAction(m_actSaveAs);
    m_menuProject->addAction(tr("Open Recovery Copy…"), this, &MainWindow::openRecoveryCopy);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actImportA2L);
    m_menuProject->addAction(m_actImportOLS);   // "Import OLS…"
    m_menuProject->addAction(m_actImportKP);
    m_menuProject->addAction(m_actImportXDF);
    m_menuProject->addAction(m_actImportOlsJson);
    m_menuProject->addAction(m_actImportFRF);
    m_menuProject->addAction(m_actExport);
    m_menuProject->addAction(m_actExportOLS);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actAddVersion);
    {
        // Sprint H — Open Version in new window submenu (dynamic).
        // Populated lazily from the active project's versions[] every
        // time the menu is about to show, so it always reflects the
        // current state.
        QMenu *openVerMenu = m_menuProject->addMenu(tr("Open Version in New Window"));
        connect(openVerMenu, &QMenu::aboutToShow, this, [this, openVerMenu]() {
            openVerMenu->clear();
            Project *p = activeProject();
            if (!p) {
                QAction *a = openVerMenu->addAction(tr("(no active project)"));
                a->setEnabled(false);
                return;
            }
            QAction *cur = openVerMenu->addAction(tr("Current (working)"));
            connect(cur, &QAction::triggered, this, [this, p]() {
                onCloneVersionRequested(p, -1);
            });
            if (p->versions.isEmpty()) {
                QAction *a = openVerMenu->addAction(tr("(no extra versions)"));
                a->setEnabled(false);
                return;
            }
            openVerMenu->addSeparator();
            for (int i = 0; i < p->versions.size(); ++i) {
                const QString lbl = p->versions[i].name.isEmpty()
                    ? tr("Version %1").arg(i + 1)
                    : p->versions[i].name;
                QAction *a = openVerMenu->addAction(lbl);
                const int idx = i;
                connect(a, &QAction::triggered, this, [this, p, idx]() {
                    onCloneVersionRequested(p, idx);
                });
            }
        });
    }
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actLinkRom);
    m_menuProject->addAction(m_actImportLinkedVer);
    m_menuProject->addAction(m_actCompareRoms);
    m_menuProject->addAction(m_actCompareHex);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actImportMapPack);
    m_menuProject->addAction(m_actImportCsvList);
    m_menuProject->addAction(m_actPatchEditor);
    m_menuProject->addAction(m_actDtcWizard);
    m_menuProject->addAction(m_actDtcManager);
#ifdef RX14_PRO_BUILD
    m_menuProject->addAction(m_actAIFunctions);
#endif
    m_menuProject->addAction(m_actVerifyChecksum);
    m_menuProject->addAction(m_actCorrectChecksum);
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actOBDUnlock);
    m_menuProject->addSeparator();
    // Sprint D — map list export
    m_menuProject->addAction(tr("Export map list as &CSV…"),
                             this, [this]() { exportMapListCsv(); });
    m_menuProject->addAction(tr("Export map list as &JSON…"),
                             this, [this]() { exportMapListJson(); });
    m_menuProject->addAction(tr("Export XD&F (TunerPro)…"),
                             this, [this]() { actExportXdf(); });
    m_menuProject->addAction(tr("Export &OLS map pack (JSON)…"),
                             this, [this]() { actExportOlsJson(); });
    m_menuProject->addAction(tr("Export &Tuning Report…"),
                             this, [this]() { exportTuningReport(); });
    m_menuProject->addSeparator();
    m_menuProject->addAction(m_actClose);
    m_menuProject->addSeparator();
    m_menuProject->addAction(tr("E&xit"), QKeySequence::Quit, this, &QWidget::close);

    // ── Edit menu ─────────────────────────────────────────────────────
    m_menuEdit->clear();
    m_menuEdit->addAction(m_actUndoRom);
    m_menuEdit->addAction(m_actRedoRom);
    m_menuEdit->addSeparator();
    // WinOLS keeps value transforms in Edit. All of these route through the
    // shared Project transaction stream: one operation, one history entry,
    // and one synchronized refresh for hex, waveform and map views.
    m_menuEdit->addAction(m_actValPlus1);
    m_menuEdit->addAction(m_actValMinus1);
    m_menuEdit->addSeparator();
    m_menuEdit->addAction(m_actChangeAbs);
    m_menuEdit->addAction(m_actChangeRel);
    m_menuEdit->addAction(m_actChangeSlider);
    m_menuEdit->addAction(m_actRoundLimit);
    m_menuEdit->addAction(m_actOriginalVal);
    m_menuEdit->addSeparator();
    m_menuEdit->addAction(m_actInterpolate);
    m_menuEdit->addAction(m_actSmooth);
    m_menuEdit->addAction(m_actFlatten);
    m_menuEdit->addSeparator();
    m_menuEdit->addAction(m_actAgain);

    // ── View menu ─────────────────────────────────────────────────────
    m_menuView->clear();
    m_menuView->addAction(tr("&Hex Editor"), this, [this]() {
        if (auto *v = activeView()) v->switchView(0); });
    m_menuView->addAction(tr("&Waveform"), this, [this]() {
        if (auto *v = activeView()) v->switchView(1); });
    m_menuView->addAction(tr("&3D Map"), this, [this]() {
        if (auto *v = activeView()) v->switchView(2); });
    m_menuView->addSeparator();
    {
        QMenu *widthMenu = m_menuView->addMenu(tr("Data &Width"));
        widthMenu->addAction(m_act8bit);
        widthMenu->addAction(m_act16bit);
        widthMenu->addAction(m_act32bit);
        widthMenu->addAction(m_actFloat);

        QMenu *byteOrderMenu = m_menuView->addMenu(tr("Byte &Order"));
        byteOrderMenu->addAction(m_actLo);
        byteOrderMenu->addAction(m_actHi);

        QMenu *signMenu = m_menuView->addMenu(tr("&Sign"));
        signMenu->addAction(m_actSigned);
        signMenu->addAction(m_actUnsigned);

        QMenu *numberMenu = m_menuView->addMenu(tr("Number &Format"));
        numberMenu->addAction(m_actDec);
        numberMenu->addAction(m_actHex);
        numberMenu->addAction(m_actBin);
        numberMenu->addAction(m_actPct);
    }
    m_menuView->addAction(m_actDifference);
    m_menuView->addAction(m_actHeightColors);
    m_menuView->addSeparator();
    m_menuView->addAction(m_actToggleAI);
    if (m_actToggleDiff)
        m_menuView->addAction(m_actToggleDiff);
    if (m_actToggleSavepoints)
        m_menuView->addAction(m_actToggleSavepoints);
    if (m_actDiffOriginal)
        m_menuView->addAction(m_actDiffOriginal);
    m_menuView->addSeparator();
    m_menuView->addAction(tr("Zoom &In"), QKeySequence::ZoomIn, this, [this]() {
        if (m_fontSize < 24 && m_fontSizeLabel) {
            ++m_fontSize;
            m_fontSizeLabel->setText(QString("%1pt").arg(m_fontSize));
            for (auto *pv : projectViews()) pv->setFontSize(m_fontSize);
        }
    });
    m_menuView->addAction(tr("Zoom &Out"), QKeySequence::ZoomOut, this, [this]() {
        if (m_fontSize > 7 && m_fontSizeLabel) {
            --m_fontSize;
            m_fontSizeLabel->setText(QString("%1pt").arg(m_fontSize));
            for (auto *pv : projectViews()) pv->setFontSize(m_fontSize);
        }
    });

    // ── Selection menu ────────────────────────────────────────────────
    m_menuSel->clear();
    m_menuSel->addAction(m_actSyncCursors);
    m_menuSel->addSeparator();
    m_menuSel->addAction(m_actPrevMap);
    m_menuSel->addAction(m_actNextMap);

    // ── Find menu ─────────────────────────────────────────────────────
    m_menuFind->clear();
    m_menuFind->addAction(tr("Find &Address…"), this, [this]() {
        auto *v = activeView();
        if (!v) return;
        bool ok;
        QString s = UI::promptText(this, tr("Go to Address"), tr("Address (hex or dec):"),
            tr("Enter a byte address. Use 0x before a hexadecimal value."), QString(), &ok);
        if (!ok || s.isEmpty()) return;
        uint32_t addr = s.startsWith("0x", Qt::CaseInsensitive)
                        ? s.toUInt(nullptr, 16) : s.toUInt(nullptr, 0);
        v->goToAddress(addr);
    });
    m_menuFind->addAction(tr("Find &Value…"), this, &MainWindow::actFindValue);
    m_menuFind->addAction(tr("Find &Map…"), QKeySequence::Find, this, [this]() {
        if (m_filterEdit) { m_filterEdit->setFocus(); m_filterEdit->selectAll(); }
    });

    // Sprint C — annotations / markers
    m_menuFind->addSeparator();
    m_menuFind->addAction(tr("Find &Similar Files…"),
                          this, &MainWindow::actFindSimilarFiles);
    m_menuFind->addAction(tr("Catalog Tune &Suggestions…"), this, [this]() {
        Project *p = activeProject();
        if (!p || p->currentData.isEmpty()) {
            statusBar()->showMessage(
                tr("Open a project first to scan the catalog."), 4000);
            return;
        }
        auto *dlg = new legion::LegionDlg(p, this);
        dlg->setAttribute(Qt::WA_DeleteOnClose);
        connect(dlg, &QDialog::accepted, this, [this, dlg, p]() {
            const auto verdicts = dlg->selectedVerdicts();
            if (verdicts.isEmpty()) return;

            // Bounding box of touched bytes — single undo entry covers it.
            uint32_t lo = std::numeric_limits<uint32_t>::max(), hi = 0;
            for (const auto &v : verdicts) {
                if (v.startAddr < lo) lo = v.startAddr;
                if (v.endAddr   > hi) hi = v.endAddr;
            }
            if (hi < lo || hi >= uint32_t(p->currentData.size())) {
                statusBar()->showMessage(
                    tr("No applicable catalog suggestions for this ROM."), 4000);
                return;
            }
            const int spanLen = int(hi - lo + 1);
            const QByteArray before = p->currentData.mid(int(lo), spanLen);
            int totalChanged = 0;
            for (const auto &v : verdicts) {
                totalChanged += legion::applyVerdict(p->currentData, v);
            }
            const QByteArray after = p->currentData.mid(int(lo), spanLen);

            // Each view keeps its OWN byte buffer:
            //   - Project::currentData (we just wrote into this)
            //   - WaveformWidget::m_data (waveform-editor backing store)
            //   - HexWidget::m_data + m_modifications set
            //
            // ProjectView's existing WaveformWidget::dataModified handler
            // copies wave→project on every edit; if we skip resyncing
            // wave first, that copy would clobber the LEGION writes with
            // STALE wave bytes.  HexWidget also needs an explicit refresh
            // so the new diff-vs-original highlights (m_modifications) get
            // recomputed.
            // #4: the dialog is modeless, so the user may have switched to a
            // different project's window since it opened.  Resolve the view
            // that actually owns `p` instead of activeView(), or the refresh /
            // undo / dataChanged would land on — and could clobber — the wrong
            // project.  If p's view was closed meanwhile, pv stays null and we
            // skip the view refresh (the data write to p->currentData already
            // happened correctly).
            ProjectView *pv = nullptr;
            for (auto *cand : projectViews())
                if (cand->project() == p) { pv = cand; break; }
            WaveformWidget *ww = pv ? pv->waveformWidget() : nullptr;
            WaveformEditor *ed = ww ? ww->editor() : nullptr;

            if (ww) ww->showROM(p->currentData, p->originalData);
            if (pv && pv->hexWidget())
                pv->hexWidget()->refreshData(p->currentData);

            // Route the undo entry through the editor so Ctrl+Z reverts
            // the whole LEGION batch in one shot.  emitModified fires
            // dataModified, but with wave now in sync the ProjectView
            // handler's memcmp short-circuits — no clobber.
            if (ed) {
                ed->submitExternal(int(lo), before, after);
            }
            p->modified = true;
            emit p->dataChanged();
            statusBar()->showMessage(
                tr("Applied %1 catalog suggestions (%2 bytes changed). Ctrl+Z to undo.")
                .arg(verdicts.size()).arg(totalChanged), 6000);
        });
        dlg->show();
        dlg->raise();
        dlg->activateWindow();
    });
    m_menuFind->addSeparator();
    m_menuFind->addAction(m_actInsertComment);
    m_menuFind->addAction(m_actInsertMarker);
    m_menuFind->addAction(m_actDeleteComment);
    m_menuFind->addAction(m_actNextMarker);
    m_menuFind->addAction(m_actPrevMarker);

    // ── Datalog menu ───────────────────────────────────────────────────
    rebuildDatalogMenu();

    // ── Miscellaneous menu ────────────────────────────────────────────
        m_menuMisc->clear();
    m_menuMisc->addAction(tr("Project &Info…"), this, &MainWindow::editProjectInfo);
    m_menuMisc->addSeparator();
    m_menuMisc->addAction(m_actAddVersion);
    m_menuMisc->addSeparator();
    // ── Auto-detect Maps (WinOLS-style scanner) ────────────────────────
    // NOTE: parallel agents may also add items to this menu (e.g.
    //       "Auto-detect ECU"). If you're touching this region, leave
    //       this comment marker so commits don't collide.
    m_menuMisc->addAction(tr("Auto-detect &Maps\u2026"), this,
                          &MainWindow::actAutoDetectMaps);
#ifdef RX14_PRO_BUILD
    m_menuMisc->addAction(tr("Auto-detect &ECU\u2026"), this,
                          &MainWindow::actAutoDetectEcu);
#endif
    m_actAutoScanOnLoad = m_menuMisc->addAction(tr("Auto-scan &ROM on import"));
    m_actAutoScanOnLoad->setCheckable(true);
    m_actAutoScanOnLoad->setChecked(
        rx14::appSettings().value("autoDetectMapsOnLoad", true).toBool());
    connect(m_actAutoScanOnLoad, &QAction::toggled, this, [](bool on) {
        rx14::appSettings().setValue("autoDetectMapsOnLoad", on);
    });
    m_menuMisc->addSeparator();
    // Preferences and Command Palette — placed BEFORE submenus
    if (m_actCmdPalette) m_menuMisc->addAction(m_actCmdPalette);
    if (m_actPreferences) m_menuMisc->addAction(m_actPreferences);
    m_menuMisc->addSeparator();

    // ── Auto Save submenu (VSCode-style modes) ──────────────────────────
    {
        QMenu *autoSaveMenu = m_menuMisc->addMenu(tr("Auto &Save"));
        auto *grp = new QActionGroup(autoSaveMenu);
        grp->setExclusive(true);
        const QString cur = rx14::appSettings()
                               .value("autoSaveMode", "afterDelay").toString();
        auto add = [&](const QString &label, const QString &mode,
                       const QString &tip, QAction **slot) {
            QAction *a = autoSaveMenu->addAction(label);
            a->setCheckable(true);
            a->setChecked(cur == mode);
            a->setToolTip(tip);
            grp->addAction(a);
            connect(a, &QAction::toggled, this, [this, mode](bool on) {
                if (!on) return;
                rx14::appSettings().setValue("autoSaveMode", mode);
                if (mode == "off" && m_autoSaveTimer)
                    m_autoSaveTimer->stop();
                updateAutoSaveStatus();
                if (m_autoSaveTimer) {
                    for (auto *editor : mapEditorViews())
                        editor->setAutoSaveMode(mode, m_autoSaveTimer->interval() / 1000);
                }
            });
            *slot = a;
        };
        add(tr("Off"),                       "off",
            tr("Manual save only (Ctrl+S)"),
            &m_actAutoSaveOff);
        add(tr("After Delay"),               "afterDelay",
            tr("Save 5 s after the last edit (recommended)"),
            &m_actAutoSaveDelay);
        add(tr("On Focus Change"),           "onFocusChange",
            tr("Save when switching projects"),
            &m_actAutoSaveFocus);
        add(tr("On Window Deactivate"),      "onWindowDeactivate",
            tr("Save when romHEX14 loses focus"),
            &m_actAutoSaveDeact);
    }
    m_menuMisc->addSeparator();

    // Language submenu (recreated on each retranslate to update checked state)
    m_menuLang = m_menuMisc->addMenu(tr("&Language"));
    struct LangEntry { QString code; QString label; };
    const LangEntry langs[] = {
        { "en",    "English"                                         },
        { "nl",    "Nederlands (Dutch)"                             },
        { "zh_CN", "\u7B80\u4F53\u4E2D\u6587 (Chinese Simplified)"  },
        { "es",    "Espa\u00F1ol (Spanish)"                          },
        { "th",    "\u0E20\u0E32\u0E29\u0E32\u0E44\u0E17\u0E22 (Thai)" },
    };
    auto *langGroup = new QActionGroup(m_menuLang);
    langGroup->setExclusive(true);
    const QString curLang = rx14::appSettings().value("language", "en").toString();
    for (const auto &l : langs) {
        auto *a = m_menuLang->addAction(l.label);
        a->setCheckable(true);
        a->setChecked(l.code == curLang);
        langGroup->addAction(a);
        const QString code = l.code;
        connect(a, &QAction::triggered, this, [this, code]() {
            loadLanguage(code);
        });
    }



    // ── Window menu ───────────────────────────────────────────────────
    m_menuWindow->clear();
    m_menuWindow->addAction(m_actTile);
    m_menuWindow->addAction(m_actCascade);
    m_menuWindow->addAction(m_actLoadWorkspaceLayout);
    m_menuWindow->addSeparator();
    m_menuWindow->addAction(m_actCompare);
    m_menuWindow->addAction(m_actFloatWindow);

    // ── Help menu ─────────────────────────────────────────────────────
    m_menuHelp->clear();
    m_menuHelp->addAction(UI::icon(UI::Glyph::Book, 16), tr("ECU Training"), this,
                          &MainWindow::showTraining);
    m_menuHelp->addAction(tr("Guide for the Current File"), this, &MainWindow::showTrainingGuide);
    m_menuHelp->addAction(tr("Find a Map by Goal"), this, &MainWindow::showTrainingLocator);
    m_menuHelp->addSeparator();
    m_menuHelp->addAction(tr("&About RX14"), this, [this]() {
        AboutDialog dlg(this);
        dlg.exec();
    });
#ifdef RX14_PRO_BUILD
    m_menuHelp->addAction(tr("Check for &Updates\u2026"), this, [this]() {
        m_updateChecker->setProperty("silent", false);
        m_updateChecker->checkForUpdates(false);
    });
    m_menuHelp->addSeparator();
    if (!m_actAccount) {
        m_actAccount = new QAction(this);
        connect(m_actAccount, &QAction::triggered, this, [this]() {
            LoginDialog dlg(this);
            dlg.exec();
        });
        connect(&ApiClient::instance(), &ApiClient::loginStateChanged,
                this, [this]() {
            const auto &api = ApiClient::instance();
            if (api.isLoggedIn())
                m_actAccount->setText(tr("&Account: %1").arg(api.userEmail()));
            else
                m_actAccount->setText(tr("&Account / Sign in\u2026"));
        });
    }
    {
        const auto &api = ApiClient::instance();
        if (api.isLoggedIn())
            m_actAccount->setText(tr("&Account: %1").arg(api.userEmail()));
        else
            m_actAccount->setText(tr("&Account / Sign in\u2026"));
    }
    m_menuHelp->addAction(m_actAccount);
#endif

    // ── Left panel ────────────────────────────────────────────────────
    if (m_leftPanelTitle) {
        m_leftPanelTitle->setText(tr("Map Selection"));
        m_leftPanelTitle->setToolTip(
            tr("A calibration map is a value, curve, or table used by the ECU."));
    }
    if (m_filterEdit)
        m_filterEdit->setPlaceholderText(tr("Filter maps…"));
    if (m_filterChangedBtn) {
        UI::setFieldHelp(m_filterChangedBtn, tr("Show only modified maps"));
        m_filterChangedBtn->setAccessibleName(m_filterChangedBtn->toolTip());
    }
    if (m_treeFontDecrease) {
        UI::setFieldHelp(m_treeFontDecrease, tr("Decrease list font size"));
        m_treeFontDecrease->setAccessibleName(m_treeFontDecrease->toolTip());
    }
    if (m_treeFontIncrease) {
        UI::setFieldHelp(m_treeFontIncrease, tr("Increase list font size"));
        m_treeFontIncrease->setAccessibleName(m_treeFontIncrease->toolTip());
    }
    if (m_recentMapsButton) {
        m_recentMapsButton->setText(tr("History"));
        UI::setFieldHelp(m_recentMapsButton, tr("Recent Maps"));
    }
    if (m_recentMapsEmpty)
        m_recentMapsEmpty->setText(tr("No recent maps yet"));
    if (m_mapNavigationHint)
        m_mapNavigationHint->setText(tr("Click a map to locate it. Double-click to open."));
    if (m_projectTree) {
        m_projectTree->setHeaderLabels({tr("Name"), tr("Address"), tr("ID"),
                                        tr("Type"), tr("Size")});
        m_projectTree->setAccessibleDescription(
            tr("A calibration map is a value, curve, or table used by the ECU."));
    }

    // ── AI Translate button ───────────────────────────────────────────
    if (m_btnTranslateAll)
        m_btnTranslateAll->setText(tr("✦ AI Translate").remove(QChar(0x2726)).trimmed());

    // ── Filter chips ──────────────────────────────────────────────────
    if (m_chipAll)      m_chipAll->setText(tr("All"));
    if (m_chipModified) m_chipModified->setText(tr("Modified"));
    if (m_chipStarred)  m_chipStarred->setText(tr("Starred"));
    if (m_chipRecent)   m_chipRecent->setText(tr("Recent"));
    if (m_chipValue)    m_chipValue->setText(tr("Values"));
    if (m_chipCurve)    m_chipCurve->setText(tr("Curves"));
    if (m_chipMap)      m_chipMap->setText(tr("Maps"));

    m_actNew->setStatusTip(tr("Start with a ROM file, then name the RX14 project."));
    m_actOpen->setStatusTip(tr("Open a project that has already been saved as an .rx14proj file."));
    m_actAddVersion->setStatusTip(tr("A version snapshot records the current state of the ROM so you can return to it later."));
    m_actExport->setStatusTip(tr("Export the current ROM as a binary file outside the project."));

    updateToolbarIcons();

    refreshProjectTree();

    // Update banner — retranslate live (skipped while downloading, to preserve
    // the transient progress/status text shown during the install flow).
    if (m_updateBtn)
        m_updateBtn->setText(tr("Update Now"));
    if (m_updateLabel && !m_updateVersion.isEmpty()
        && m_updateProgress && !m_updateProgress->isVisible()) {
        m_updateLabel->setText(tr("Update available: <b>v%1</b> — %2")
                               .arg(m_updateVersion, m_updateChangelog));
    }

    // Status bar — reset to localized idle message. Any transient status
    // (e.g. "Project saved: …") is ephemeral and fine to replace on language
    // switch; long-running operations re-post their own progress on next tick.
    statusBar()->showMessage(tr("Ready  —  Open a ROM file or project to begin."));

    // Welcome page — built before loadLanguage() during construction, so its
    // tr() strings were captured untranslated. Rebuild it whenever language
    // changes so it always reflects the active locale. Cheap (only called on
    // language switch and once at startup).
    if (m_centralStack) {
        const int prevIdx = m_centralStack->currentIndex();
        if (m_welcomePage) {
            const int wIdx = m_centralStack->indexOf(m_welcomePage);
            if (wIdx >= 0) m_centralStack->removeWidget(m_welcomePage);
            m_welcomePage->deleteLater();
            m_welcomePage = nullptr;
        }
        buildWelcomePage();
        m_centralStack->insertWidget(0, m_welcomePage);
        m_centralStack->setCurrentIndex(prevIdx);
    }
}

// ── Toolbars (icon-only, tooltip on hover) ─────────────────────────────────────

void MainWindow::updateToolbarIcons()
{
    const auto &colors = AppConfig::instance().colors;
    const QColor ink = colors.uiText;
    const QColor muted = colors.uiTextDim;
    const QColor accent = colors.uiPanel.lightness() > 128
        ? colors.uiAccent : colors.uiAccent.lighter(175);

    const auto tool = [](UI::Glyph glyph, const QColor &color) {
        return UI::icon(glyph, color, s_iconSize);
    };
    m_actHome->setIcon(tool(UI::Glyph::Home, ink));
    m_actNew->setIcon(tool(UI::Glyph::NewFile, ink));
    m_actOpen->setIcon(tool(UI::Glyph::FolderOpen, ink));
    m_actProjectMgr->setIcon(tool(UI::Glyph::Library, ink));
    m_actSave->setIcon(tool(UI::Glyph::Save, ink));
    m_actSaveAs->setIcon(tool(UI::Glyph::SaveAs, ink));
    m_actClose->setIcon(tool(UI::Glyph::Close, ink));
    m_actImportA2L->setIcon(makeLabelIcon("A2L", accent));
    m_actImportOLS->setIcon(makeLabelIcon("OLS", accent));   // toolbar OLS button
    m_actImportKP->setIcon(makeLabelIcon("KP", accent));
    m_actImportXDF->setIcon(makeLabelIcon("XDF", accent));
    m_actImportCsvList->setIcon(makeLabelIcon("CSV", accent));
    m_actAddVersion->setIcon(tool(UI::Glyph::Snapshot, accent));
    m_actExport->setIcon(tool(UI::Glyph::Export, ink));
    m_actTile->setIcon(tool(UI::Glyph::Tile, ink));
    m_actCascade->setIcon(tool(UI::Glyph::Cascade, ink));

    m_actPrevMap->setIcon(tool(UI::Glyph::Previous, accent));
    m_actNextMap->setIcon(tool(UI::Glyph::Next, accent));
    m_actSyncCursors->setIcon(tool(UI::Glyph::Sync, accent));
    m_actToggleAI->setIcon(tool(UI::Glyph::Assistant, accent));
    m_actOptimize->setIcon(tool(UI::Glyph::Optimize, muted));
    m_actDifference->setIcon(makeLabelIcon("Δ", muted));
    m_actIgnore->setIcon(tool(UI::Glyph::Ignore, muted));
    m_actFactor->setIcon(tool(UI::Glyph::Factor, muted));
    m_actOrigFactor->setIcon(tool(UI::Glyph::ResetFactor, muted));
    m_actHeightColors->setIcon(tool(UI::Glyph::Heatmap, accent));

    m_act8bit->setIcon(makeLabelIcon("8", ink));
    m_act16bit->setIcon(makeLabelIcon("16", ink));
    m_act32bit->setIcon(makeLabelIcon("32", ink));
    m_actFloat->setIcon(makeLabelIcon("F", ink));
    m_actLo->setIcon(makeLabelIcon(tr("LE", "toolbar icon"), muted));
    m_actHi->setIcon(makeLabelIcon(tr("BE", "toolbar icon"), muted));
    m_actSigned->setIcon(makeLabelIcon("±", ink));
    m_actUnsigned->setIcon(makeLabelIcon("+", ink));
    m_actDec->setIcon(makeLabelIcon("10", ink));
    m_actHex->setIcon(makeLabelIcon("0x", ink));
    m_actBin->setIcon(makeLabelIcon("01", ink));
    m_actPct->setIcon(makeLabelIcon("%", ink, 22));

    // Qt keeps overflow mechanics and sets the available button extent.
    const QString moreActions = tr("More toolbar actions");
    const QIcon overflowIcon = UI::icon(UI::Glyph::More, ink, 16);
    for (auto *toolbar : {m_projectToolbar, m_formatToolbar}) {
        if (auto *overflow = toolbar->findChild<QToolButton *>(QStringLiteral("qt_toolbar_ext_button"))) {
            overflow->setIcon(overflowIcon);
            overflow->setIconSize(QSize(16, 16));
            overflow->setAccessibleName(moreActions);
            overflow->setToolTip(moreActions);
        }
    }
}

void MainWindow::buildToolBars()
{
    const auto addGroup = [](QToolBar *toolbar, const char *name, const QString &title) {
        auto *label = new QLabel(title, toolbar);
        label->setObjectName(QLatin1String(name));
        label->setProperty("toolbarRole", "group");
        toolbar->addWidget(label);
    };

    // ── Toolbar 1: File / Project + Navigation ─────────────────────────
    auto *tb1 = addToolBar(tr("Project"));
    m_projectToolbar = tb1;
    tb1->setObjectName("tb1");
    tb1->setMovable(false);
    tb1->setIconSize(QSize(s_iconSize, s_iconSize));

    addGroup(tb1, "projectToolsGroup", tr("Project"));
    tb1->addAction(m_actHome);
    tb1->addAction(m_actNew);
    tb1->addAction(m_actOpen);
    tb1->addAction(m_actProjectMgr);
    tb1->addAction(m_actSave);
    tb1->addAction(m_actSaveAs);
    tb1->addSeparator();
    addGroup(tb1, "importToolsGroup", tr("Import"));
    tb1->addAction(m_actImportA2L);
    tb1->addAction(m_actImportOLS);   // toolbar OLS button → unified import
    tb1->addAction(m_actImportKP);
    tb1->addAction(m_actImportXDF);
    tb1->addAction(m_actImportCsvList);
    tb1->addAction(m_actAddVersion);
    tb1->addSeparator();
    tb1->addAction(m_actExport);
    tb1->addSeparator();
    tb1->addAction(m_actClose);
    tb1->addSeparator();
    addGroup(tb1, "viewToolsGroup", tr("Views"));
    tb1->addAction(m_actTile);
    tb1->addAction(m_actCascade);
    tb1->addSeparator();
    tb1->addAction(m_actPrevMap);
    tb1->addAction(m_actNextMap);
    tb1->addAction(m_actSyncCursors);
    tb1->addSeparator();
    tb1->addAction(m_actToggleAI);
    tb1->addSeparator();
    tb1->addAction(m_actOptimize);


    // ── Toolbar 2: Data format ─────────────────────────────────────────
    addToolBarBreak();
    auto *tb2 = addToolBar(tr("Format"));
    m_formatToolbar = tb2;
    tb2->setObjectName("tb2");
    tb2->setMovable(false);
    tb2->setIconSize(QSize(s_iconSize, s_iconSize));

    // Data size
    addGroup(tb2, "widthToolsGroup", tr("Cell width"));
    tb2->addAction(m_act8bit);
    tb2->addAction(m_act16bit);
    tb2->addAction(m_act32bit);
    tb2->addAction(m_actFloat);
    tb2->addSeparator();

    // Byte order
    addGroup(tb2, "orderToolsGroup", tr("Byte order"));
    tb2->addAction(m_actLo);
    tb2->addAction(m_actHi);
    tb2->addSeparator();

    // Sign
    addGroup(tb2, "signToolsGroup", tr("Number sign"));
    tb2->addAction(m_actSigned);
    tb2->addAction(m_actUnsigned);
    tb2->addSeparator();

    // Display format
    addGroup(tb2, "displayToolsGroup", tr("Display"));
    tb2->addAction(m_actDec);
    tb2->addAction(m_actHex);
    tb2->addAction(m_actBin);
    tb2->addAction(m_actPct);
    tb2->addSeparator();

    // Operations
    tb2->addAction(m_actDifference);
    tb2->addAction(m_actIgnore);
    tb2->addAction(m_actFactor);
    tb2->addAction(m_actOrigFactor);
    tb2->addSeparator();

    // Visual
    tb2->addAction(m_actHeightColors);
    tb2->addSeparator();

    // ── Font size spinner ─────────────────────────────────────────────
    auto *fontSpin = new QSpinBox;
    fontSpin->setRange(7, 24);
    fontSpin->setValue(m_fontSize);
    fontSpin->setSuffix("pt");
    fontSpin->setFixedWidth(62);
    fontSpin->setMinimumHeight(24);
    fontSpin->setToolTip(tr("Hex editor font size"));
    fontSpin->setAccessibleName(tr("Hex editor font size"));
    fontSpin->setObjectName("hexFontSize");
    tb2->addWidget(fontSpin);

    // Keep m_fontSizeLabel as a thin alias (zoom menu still uses it)
    m_fontSizeLabel = new QLabel; // unused visually, kept for zoom-menu sync
    m_fontSizeLabel->hide();

    connect(fontSpin, &QSpinBox::valueChanged, this, [this, fontSpin](int val) {
        m_fontSize = val;
        m_fontSizeLabel->setText(QString("%1pt").arg(val));
        for (auto *pv : projectViews())
            pv->setFontSize(m_fontSize);
    });
}

// ── Project management ────────────────────────────────────────────────────────

ads::CDockWidget *MainWindow::openProject(Project *project)
{
    QElapsedTimer __op_t; __op_t.start();
    auto __step = [&__op_t](const char *what) {
        qCInfo(catFind) << "  openProject:" << what << __op_t.restart() << "ms";
    };
    // Re-show the sole Hex/2D/3D dock for this project if it already exists.
    if (auto *existing = projectDock(project)) {
        existing->toggleView(true);
        existing->setAsCurrentTab();
        existing->raise();
        m_activeWorkspaceDock = existing;
        onWorkspaceDockActivated();
        return existing;
    }

    if (!m_projects.contains(project))
        m_projects.append(project);

    updateCentralPage();

    auto *view = new ProjectView();
    view->loadProject(project);
    const int hexFormat = m_displayFmt == 0 ? 1 : (m_displayFmt == 2 ? 2 : 0);
    view->setDisplayParams(m_dataSize, m_byteOrder, hexFormat, m_signed);
    __step("loadProject");

    auto *dock = new ads::CDockWidget(m_dockManager, project->modified
        ? project->fullTitle() + "  *" : project->fullTitle());
    dock->setObjectName(QStringLiteral("hex_%1").arg(workspaceProjectKey(project)));
    dock->setFeatures(ads::CDockWidget::DefaultDockWidgetFeatures
                      | ads::CDockWidget::DockWidgetDeleteOnClose
                      | ads::CDockWidget::CustomCloseHandling);
    dock->setWidget(view, ads::CDockWidget::ForceNoScrollArea);
    m_dockManager->addDockWidget(ads::CenterDockWidgetArea, dock);

    registerWorkspaceDock(project, dock, view, WorkspaceViewRecord::Kind::HexView, {});
    dock->toggleView(true);
    dock->raise();
    m_activeWorkspaceDock = dock;
    __step("addDock+show");

    connect(view, &ProjectView::mapActivated,
            this, &MainWindow::onMapActivated);
    connect(view, &ProjectView::statusMessage,
            this, &MainWindow::onStatusMessage);
    connect(view, &ProjectView::cloneVersionRequested,
            this, &MainWindow::onCloneVersionRequested);
    QPointer<ads::CDockWidget> safeDock(dock);
    QPointer<Project> safeProject(project);
    connect(project, &Project::romPatched, this,
            [this, project](int, int) {
        m_projectsWithPendingRomPatch.insert(project);
    });
    connect(project, &Project::romUndoStateChanged, this, [this]() {
        updateRomUndoActions();
    });
    connect(project, &QObject::destroyed, &m_workspaceConnections, [this, project]() {
        m_projectsWithPendingRomPatch.remove(project);
    });
    connect(project, &Project::dataChanged, dock, [this, safeDock, safeProject]() {
        const bool isRomPatch = m_projectsWithPendingRomPatch.remove(safeProject.data());
        if (!safeDock || !safeProject) return;
        safeDock->setWindowTitle(safeProject->modified
            ? safeProject->fullTitle() + "  *"
            : safeProject->fullTitle());
        // romPatched() has already refreshed the byte-level views. Rebuilding
        // the tree here destroys/reselects items and scrolls it on every +/-.
        if (!isRomPatch)
            refreshProjectTree();
    });

    // Debounced autosave on any mutation (data edits, version snapshots,
    // linked-ROM additions). Qt::UniqueConnection guards against duplicate
    // wiring if openProject() is invoked more than once for the same project.
    connect(project, &Project::dataChanged,       this, &MainWindow::scheduleAutoSave, Qt::UniqueConnection);
    connect(project, &Project::versionsChanged,   this, &MainWindow::scheduleAutoSave, Qt::UniqueConnection);
    connect(project, &Project::linkedRomsChanged, this, &MainWindow::scheduleAutoSave, Qt::UniqueConnection);

    // Differences panel: re-run the diff scan whenever this project's data
    // changes.  Must be a member function so Qt::UniqueConnection can verify
    // duplicate detection — lambdas trigger an assertion failure here.
    connect(project, &Project::dataChanged,
            this, &MainWindow::onProjectDataChangedForDiff,
            Qt::UniqueConnection);

    // Linked-ROM child → parent sync. When this project is a linked ROM whose
    // parent is still alive in m_projects, mirror every byte change back into
    // the parent's linkedRoms[idx].data. This is what makes "Save parent
    // project" actually persist the user's edits to a linked ROM.
    //
    // No Qt::UniqueConnection — Qt forbids that flag with lambda slots
    // (asserts in debug). The early-return at the top of openProject() that
    // re-shows an existing dock prevents this branch from running twice
    // for the same project, so duplicate connections aren't possible.
    if (project->isLinkedRom && project->parentProject
        && project->parentLinkedIndex >= 0) {
        connect(project, &Project::dataChanged, this, [project]() {
            Project *parent = project->parentProject;
            const int idx   = project->parentLinkedIndex;
            if (!parent) return;
            if (idx < 0 || idx >= parent->linkedRoms.size()) return;
            if (parent->linkedRoms[idx].data == project->currentData) return;
            parent->linkedRoms[idx].data = project->currentData;
            parent->modified = true;
            emit parent->linkedRomsChanged();   // triggers parent autosave
        });
    }

    // If sync is already on, wire this new project's signals immediately
    if (m_actSyncCursors && m_actSyncCursors->isChecked()) {
        connect(view->waveformWidget(), &WaveformWidget::scrollSynced,
                this, &MainWindow::onWaveSyncScroll, Qt::UniqueConnection);
        connect(view->waveformWidget(), &WaveformWidget::zoomSynced,
                this, &MainWindow::onWaveSyncZoom, Qt::UniqueConnection);
        if (auto *hw = view->hexWidget())
            connect(hw, &HexWidget::scrollSynced,
                    this, &MainWindow::onHexSyncScroll, Qt::UniqueConnection);
        connect(view, &ProjectView::viewSwitched,
                this, &MainWindow::onSyncViewSwitch, Qt::UniqueConnection);
    }

    // Hex / 3D view right-click "Edit ..." submenus emit editOpRequested(int)
    // — route through the same dispatcher used by the global Selection
    // menu so all paths converge on one applyEditOp() / one undo stack.
    // NOTE: must be a member-function slot, not a lambda.  Qt::UniqueConnection
    // requires it (qobject.h:263) and a lambda there crashes with
    // QtFatalMsg.
    if (auto *hw = view->hexWidget()) {
        connect(hw, &HexWidget::editOpRequested,
                this, &MainWindow::onEditOpRequestedFromView,
                Qt::UniqueConnection);
    }
    if (auto *m3 = view->map3dWidget()) {
        connect(m3, &Map3DWidget::editOpRequested,
                this, &MainWindow::onEditOpRequestedFromView,
                Qt::UniqueConnection);
    }

    // Inherit current "Diff vs Original" overlay state — Sprint B.
    view->setShowOriginalDiffOverlay(m_showOriginalDiff);
    __step("connect+overlay");

    refreshProjectTree();
    __step("refreshProjectTree");
    refreshRecentMapsStrip();
    __step("refreshRecentMapsStrip");
    broadcastAvailableProjects();
    __step("broadcastAvailableProjects");

    // Mark this project for full group-expansion on the next tree rebuild.
    // refreshProjectTreeNow() consumes the flag so the FIRST rebuild after
    // open shows everything expanded; subsequent rebuilds preserve whatever
    // the user has manually collapsed/expanded since.
    if (!project->isLinkedRom)
        m_expandAllOnNextBuild.insert(project);

    // When opening a parent project that has previously-saved linked ROMs,
    // auto-spawn each one as its own Hex dock so the user sees the same
    // workspace they had when they last saved. Skip if this IS a linked ROM
    // (recursive linking is not a concept here) or if any spawned linked ROM
    // is already open in a sibling document dock.
    if (!project->isLinkedRom && !project->linkedRoms.isEmpty()) {
        // Defer until the parent's dock is fully registered before arranging.
        QTimer::singleShot(0, this, [this, project]() {
            spawnLinkedRomSubwindowsFor(project);
            // After children are added, reset them to a predictable side-by-side
            // arrangement. A second singleShot lets dock insertion flush first.
            QTimer::singleShot(0, this, [this]() {
                retileWindows();
                if (m_actSyncCursors && !m_actSyncCursors->isChecked())
                    m_actSyncCursors->setChecked(true);
            });
        });
    }

    onWorkspaceDockActivated();
    return dock;
}

void MainWindow::spawnLinkedRomSubwindowsFor(Project *parent, int firstIndex)
{
    if (!parent || parent->isLinkedRom) return;

    // For each persisted linked-ROM entry, build a child Project (mirroring
    // the construction in actLinkRom) and openProject() it — unless one is
    // already open for this parent at this index.
    for (int i = firstIndex; i < parent->linkedRoms.size(); ++i) {
        const LinkedRom &lr = parent->linkedRoms[i];

        // Skip if a child for this parent + index is already open.
        bool alreadyOpen = false;
        for (Project *p : m_projects) {
            if (p->isLinkedRom
                && p->parentProject == parent
                && p->parentLinkedIndex == i) {
                alreadyOpen = true;
                break;
            }
        }
        if (alreadyOpen) continue;

        auto *child = new Project(this);
        child->name              = lr.label;
        child->brand             = parent->brand;
        child->model             = parent->model;
        child->ecuType           = parent->ecuType;
        child->displacement      = parent->displacement;
        child->year              = parent->year;
        child->notes             = parent->notes;
        child->byteOrder         = parent->byteOrder;
        child->baseAddress       = lr.targetBaseAddress.value_or(parent->baseAddress);
        child->currentData       = lr.data;
        child->originalData      = lr.data;
        child->a2lContent        = parent->a2lContent;
        child->groups            = parent->groups;
        child->isLinkedRom       = true;
        child->isLinkedReference = lr.isReference;
        child->linkedToProjectPath = parent->filePath;
        child->linkedFromData    = parent->currentData;
        child->parentProject     = parent;
        child->parentLinkedIndex = i;

        const auto offsets = adoptedLinkedOffsets(parent->maps, lr);
        for (const MapInfo &m : parent->maps) {
            const auto linked = offsets.constFind(m.name);
            if (linked == offsets.cend()) continue;
            MapInfo nm = m;
            nm.linkConfidence = lr.mapConfidence.value(m.name, 0);
            const qint64 delta = qint64(*linked) - m.address;
            nm.address = *linked;
            if (lr.targetBaseAddress || m.rawAddress)
                nm.rawAddress = child->baseAddress + *linked;
            const auto remapAxis = [&](AxisInfo &axis) {
                if (!axis.hasPtsAddress) return;
                const auto independent = lr.axisOffsets.constFind(axis.ptsAddress);
                const qint64 target = independent == lr.axisOffsets.cend()
                    ? qint64(axis.ptsAddress) + delta : qint64(*independent);
                axis.hasPtsAddress = target >= 0 && target < lr.data.size();
                if (axis.hasPtsAddress) axis.ptsAddress = static_cast<uint32_t>(target);
            };
            remapAxis(nm.xAxis);
            remapAxis(nm.yAxis);
            child->maps.append(nm);
        }
        // child is freshly loaded from disk-snapshot — not modified.
        child->modified = false;

        m_projects.append(child);
        openProject(child);   // also wires the child→parent sync
    }
}

void MainWindow::broadcastAvailableProjects()
{
    for (auto *pv : projectViews())
        pv->setAvailableProjects(m_projects);
    if (m_diffPanel)
        m_diffPanel->setProjects(m_projects);
}

bool MainWindow::loadROMIntoProject(Project *project, const QString &romPath)
{
    const QString fileName = QFileInfo(romPath).fileName();

    // ── Progress dialog ───────────────────────────────────────────────────────
    auto *progress = new QProgressDialog(this);
    progress->setWindowTitle(tr("Loading ROM"));
    progress->setLabelText(tr("Reading  %1…").arg(fileName));
    progress->setCancelButton(nullptr);          // ROM load can't be cancelled
    progress->setRange(0, 0);                    // indeterminate spinner
    progress->setMinimumWidth(400);
    progress->setWindowModality(Qt::WindowModal);
    progress->setWindowFlags(progress->windowFlags() & ~Qt::WindowContextHelpButtonHint);
    progress->show();

    // Cycle the label text through stages so the user knows work is happening
    const QStringList stages = {
        tr("Reading  %1…").arg(fileName),
        tr("Parsing ROM format…"),
        tr("Detecting ECU type…"),
        tr("Almost done…")
    };
    int stageIdx = 0;
    auto *stageTimer = new QTimer(progress);
    stageTimer->setInterval(600);
    connect(stageTimer, &QTimer::timeout, progress, [&stageIdx, &stages, progress] {
        stageIdx = (stageIdx + 1) % stages.size();
        progress->setLabelText(stages[stageIdx]);
    });
    stageTimer->start();

    // ── Run parsing on a background thread ───────────────────────────────────
    QFuture<ParsedROM> future = QtConcurrent::run([romPath]() {
        return parseROMFile(romPath);
    });

    QFutureWatcher<ParsedROM> watcher;
    QEventLoop loop;
    connect(&watcher, &QFutureWatcher<ParsedROM>::finished, &loop, &QEventLoop::quit);
    watcher.setFuture(future);
    loop.exec();   // blocks this function but keeps event loop alive (spinner animates)

    stageTimer->stop();
    progress->close();
    progress->deleteLater();

    // ── Apply result ─────────────────────────────────────────────────────────
    ParsedROM parsed = watcher.result();
    if (!parsed.ok) {
        QMessageBox::critical(this, tr("Error"),
            tr("Cannot load ROM file:\n%1\n\n%2\n\nChoose another ROM file to continue.").arg(romPath, parsed.error));
        return false;
    }
    project->currentData = parsed.data;
    // Snapshot original only on first ROM load (never overwrite if already set)
    if (project->originalData.isEmpty())
        project->originalData = parsed.data;
    project->baseAddress = parsed.baseAddress;
    project->romPath     = romPath;
    if (project->name.isEmpty())
        project->name = QFileInfo(romPath).baseName();
    project->modified = false;

    // Auto-detect ECU type and set byte order
    ECUDetection det = detectECU(project->currentData);
    project->byteOrder = det.byteOrder;

    // Control-module dump detection (BCM). When recognized, prefill the
    // vehicle/module metadata and reveal the pinned, read-only Module panel.
    if (module::ModuleRegistry::instance().detect(project->currentData)) {
        const module::ModuleInfo mi =
            module::ModuleRegistry::instance().parse(project->currentData);
        auto fill = [](QString &dst, const QString &src) {
            if (dst.trimmed().isEmpty() && !src.isEmpty()) dst = src;
        };
        fill(project->brand,       mi.brand);
        fill(project->model,       mi.vehicleModel);
        fill(project->vin,         mi.vin);
        fill(project->ecuProducer, mi.manufacturer);
        fill(project->ecuType,     mi.ecuLabel);
        statusBar()->showMessage(
            tr("%1 detected (%2)").arg(mi.moduleType, mi.variant), 8000);
        QMetaObject::invokeMethod(this, [this]{ refreshModulePanel(); },
                                  Qt::QueuedConnection);
    }

    // If the ROM parser gave us a base address from HEX/SREC, trust it over
    // the ECU detector heuristic (the HEX address is authoritative).
    if (parsed.baseAddress != 0)
        det.baseAddr = parsed.baseAddress;
    else
        project->baseAddress = det.baseAddr;

    // Run the 73-detector chain (ols::EcuAutoDetect) and seed any blank
    // ECU metadata fields with the result. This gives raw HEX/BIN imports
    // the same Make/ECU/HW/SW prefill that .ols imports get from the
    // project-block metadata. Detection failure is silent — empty fields
    // stay empty and the user can fill them in via the properties dialog.
    {
        // project->currentData is already the decoded flat binary (parseROMFile
        // stripped any HEX/SREC envelope). Do NOT call decodeRom again — that
        // re-decodes based on the .hex filename hint and mangles the binary,
        // moving the P010 ID block to a bogus offset so HW/SW extraction fails.
        ols::EcuDetectionResult ecuRes =
            ols::EcuAutoDetect::detect(project->currentData);
        if (ecuRes.ok) {
            // 'slots' is reserved as a Qt keyword (Q_OBJECT), so use 'fields'
            ols::EcuMetadataFields fields;
            fields.producer     = &project->ecuProducer;
            fields.ecuName      = &project->ecuType;
            fields.hwNumber     = &project->ecuNrEcu;
            fields.swNumber     = &project->ecuSwNumber;
            fields.swVersion    = &project->ecuSwVersion;
            fields.productionNo = &project->ecuNrProd;
            fields.engineCode   = &project->engineCode;
            ols::EcuAutoDetect::applyToFields(ecuRes, fields, /*overwrite=*/false);
            statusBar()->showMessage(tr("ECU detected: %1").arg(ecuRes.family), 5000);
        }
    }

    statusBar()->showMessage(
        QString("ROM loaded  |  %1 (%2)  |  Base: 0x%3  |  %4")
            .arg(det.identifier)
            .arg(parsed.format)
            .arg(project->baseAddress, 8, 16, QChar('0')).toUpper()
            .arg(det.byteOrder == ByteOrder::LittleEndian ? "LE" : "BE"),
        8000);

    // Sync toolbar byte-order toggles
    m_byteOrder = det.byteOrder;
    m_actLo->blockSignals(true); m_actHi->blockSignals(true);
    m_actLo->setChecked(det.byteOrder == ByteOrder::LittleEndian);
    m_actHi->setChecked(det.byteOrder == ByteOrder::BigEndian);
    m_actLo->blockSignals(false); m_actHi->blockSignals(false);

    // ── Automatic map auto-detection on raw ROM import ──────────────────
    // Runs the WinOLS-style MapAutoDetect scanner on a background thread,
    // populates project->autoDetectedMaps (separate from project->maps).
    // Waveform widget renders those as dashed/translucent overlays until an
    // A2L import populates project->maps — see waveformwidget.cpp's
    // m_autoMaps handling. First run shows an opt-out wizard.
    runMapAutoDetectOnImport(project);

    emit project->dataChanged();
    return true;
}

// Cancel any in-flight async map scan for the given project. Used when
// the user cancels a new-project import (we don't want a background scan
// holding CPU after the project's been deleted) and also called by the
// A2L import path before populating real maps.
void MainWindow::cancelMapScan(Project *project)
{
    if (!project) return;
    if (auto *w = m_mapScanWatchers.take(project)) {
        w->disconnect(this);
        // Don't bother waiting — the orphan future runs to completion in
        // the background pool and its result is thrown away by the
        // disconnected handler.
        w->deleteLater();
    }
    if (m_scanStatusWidget && m_mapScanWatchers.isEmpty())
        m_scanStatusWidget->hide();
}

// ── Auto-scan on raw ROM import ───────────────────────────────────────────
// Lives as a member function so we can reach m_menuMisc and settings without
// plumbing pointers through. Called unconditionally from loadROMIntoProject;
// internally gated by the QSettings toggle + opt-out wizard.
void MainWindow::runMapAutoDetectOnImport(Project *project)
{
    if (!project || project->currentData.isEmpty()) return;

    QSettings s("CT14", "RX14");
    const bool wizardShown = s.value("autoDetectWizardShown", false).toBool();
    if (!wizardShown) {
        // First-run opt-out wizard.
        QDialog dlg(this);
        dlg.setWindowTitle(tr("Auto-detect Maps"));
        dlg.setMinimumWidth(440);
        auto *lay = new QVBoxLayout(&dlg);
        lay->setSpacing(12);
        lay->addWidget(UI::makeDialogIntro(dlg.windowTitle(),
            tr("Choose whether to look for candidate maps when opening a ROM.")));
        auto *body = new QLabel(
            tr("romHEX14 can automatically scan every ROM file you open and "
               "highlight the maps it finds in the 2D waveform view.\n\n"
               "This is a fallback while you haven't imported an A2L — once "
               "an A2L is loaded, the auto-detected overlays disappear and "
               "the real maps take over."),
            &dlg);
        body->setWordWrap(true);
        lay->addWidget(body);
        auto *check = new QCheckBox(
            tr("Enable automatic map scanning for every ROM I open"), &dlg);
        check->setChecked(true);
        lay->addWidget(check);
        auto *btn = new QDialogButtonBox(QDialogButtonBox::Ok, &dlg);
        lay->addWidget(btn);
        QObject::connect(btn, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        dlg.exec();
        s.setValue("autoDetectMapsOnLoad", check->isChecked());
        s.setValue("autoDetectWizardShown", true);
        // Update the toggle menu entry's checked state if it exists.
        if (m_actAutoScanOnLoad)
            m_actAutoScanOnLoad->setChecked(check->isChecked());
    }
    if (!s.value("autoDetectMapsOnLoad", true).toBool()) return;

    // If a previous scan is still running for this project (e.g. user picked
    // a different ROM mid-scan), don't double-enqueue — the stale result
    // will be discarded in onMapScanFinished anyway, but also skipping the
    // re-launch avoids confusing status-bar messages.
    if (m_mapScanWatchers.contains(project)) return;

    // FULLY ASYNC: kick off the scan on a background thread and return
    // immediately. The ROM and Hex dock open right away; when the
    // QFutureWatcher fires `finished()`, onMapScanFinished applies the
    // results to project->autoDetectedMaps and refreshes the tree. If an
    // A2L is imported before the scan completes, loadA2LIntoProject cancels
    // the watcher so we don't clobber real maps with stale auto-detected
    // overlays. This is "the WinOLS way" per the user's request — never
    // block the UI on a full-ROM scan.
    const QByteArray rom  = project->currentData;
    const quint32    base = project->baseAddress;
    auto *watcher =
        new QFutureWatcher<QVector<ols::MapCandidate>>(this);
    m_mapScanWatchers.insert(project, watcher);
    // Light up the permanent status-bar indicator so the user sees the
    // scan is happening. Text includes the project name to disambiguate
    // multiple concurrent scans.
    if (m_scanStatusWidget) {
        m_scanStatusLabel->setText(
            tr("Scanning  %1  for maps…")
                .arg(project->displayName()));
        m_scanStatusWidget->show();
    }
    QPointer<Project> projPtr(project);
    Project *projectKey = project;
    QFuture<QVector<ols::MapCandidate>> fut = QtConcurrent::run(
        [rom, base]() {
            ols::MapAutoDetectOptions opts;
            opts.topN = 500;   // strict mode: don't flood the overlay list (#25)
            return ols::MapAutoDetect::scan(rom, base, opts);
        });
    watcher->setFuture(fut);
    connect(watcher,
            &QFutureWatcher<QVector<ols::MapCandidate>>::finished,
            this, [this, projPtr, watcher, projectKey]() {
        m_mapScanWatchers.remove(projectKey);
        // Hide the status-bar spinner once no scans remain.
        if (m_scanStatusWidget && m_mapScanWatchers.isEmpty())
            m_scanStatusWidget->hide();
        watcher->deleteLater();
        // Project gone (closed mid-scan) or A2L already arrived → discard.
        if (!projPtr || !m_projects.contains(projPtr.data())) return;
        if (!projPtr->maps.isEmpty()) return;

        const QVector<ols::MapCandidate> candidates = watcher->result();
        QVector<MapInfo> auto_maps;
        auto_maps.reserve(candidates.size());
        const quint32 base = projPtr->baseAddress;
        for (const auto &c : candidates) {
            MapInfo m;
            m.name           = c.name;
            m.description    = tr("Auto-detected: %1")
                                   .arg(c.reason);
            m.type           = (c.height <= 1) ? QStringLiteral("CURVE")
                                               : QStringLiteral("MAP");
            m.rawAddress     = c.romAddress;
            m.address        = (c.romAddress >= base)
                                 ? c.romAddress - base : c.romAddress;
            m.dimensions.x   = int(c.width);
            m.dimensions.y   = int(c.height);
            m.dataSize       = c.cellBytes;
            m.dataSigned     = c.cellSigned;
            m.length         = m.dimensions.x * m.dimensions.y * m.dataSize;
            m.cellDataType   = (c.cellBytes == 1) ? 1
                                                  : (c.bigEndian ? 2 : 3);
            m.cellBigEndian  = c.bigEndian;
            m.linkConfidence = 100;
            auto_maps.append(m);
        }
        projPtr->autoDetectedMaps = auto_maps;
        statusBar()->showMessage(
            tr("Auto-detected %n map(s) — visible in 2D view until an A2L is imported",
               "", auto_maps.size()),
            8000);
        // Refresh tree + waveform so the new overlays show immediately.
        emit projPtr->dataChanged();
        refreshProjectTree();
    });
    statusBar()->showMessage(
        tr("Scanning ROM for maps in the background…"), 4000);
}

void MainWindow::loadA2LIntoProject(Project *project, const QString &a2lPath)
{
    if (!project || m_parsingProject) return;
    QFile f(a2lPath);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot open A2L file:\n") + a2lPath);
        return;
    }
    QByteArray rawA2l = f.readAll();
    f.close();

    // DAMOS files that are actually ASAP2/A2L text parse fine here. The Bosch
    // *binary* DAMOS container has no public parser, and the industry path is
    // to convert it to A2L first — so if the file has no ASAP2 markers and
    // looks binary, guide the user instead of silently importing nothing.
    {
        const bool hasA2lMarkers = rawA2l.contains("CHARACTERISTIC")
            || rawA2l.contains("ASAP2_VERSION") || rawA2l.contains("/begin");
        int nonText = 0;
        const int probe = qMin(4096, rawA2l.size());
        for (int i = 0; i < probe; ++i) {
            const auto c = static_cast<unsigned char>(rawA2l.at(i));
            if (c == 0 || (c < 0x09) || (c > 0x0D && c < 0x20 && c != 0x1B)) ++nonText;
        }
        const bool looksBinary = probe > 0 && nonText * 20 > probe;   // >5% control bytes
        if (!hasA2lMarkers && looksBinary) {
            QMessageBox::information(this, tr("Binary DAMOS not supported"),
                tr("This looks like a binary DAMOS file, which has no open format and "
                   "cannot be read directly.\n\nConvert it to A2L (ASAP2) first — e.g. with "
                   "your OLS/DAMOS toolchain's \"DAMOS/ASAP2 export\" — then import the "
                   ".a2l here. Text-based DAMOS/A2L files import directly."));
            return;
        }
    }

    QString text = QString::fromUtf8(rawA2l);

    m_parsingProject = project;
    m_actImportA2L->setEnabled(false);
    statusBar()->showMessage(tr("Parsing A2L file…"));

    // ── Progress dialog ───────────────────────────────────────────────────────
    const QString a2lName = QFileInfo(a2lPath).fileName();
    auto *progress = new QProgressDialog(this);
    progress->setWindowTitle(tr("Importing A2L"));
    progress->setLabelText(tr("Parsing  %1…").arg(a2lName));
    progress->setCancelButton(nullptr);
    progress->setRange(0, 0);
    progress->setMinimumWidth(420);
    progress->setWindowModality(Qt::WindowModal);
    progress->setWindowFlags(progress->windowFlags() & ~Qt::WindowContextHelpButtonHint);
    progress->show();

    // Animated stage labels
    const QStringList a2lStages = {
        tr("Parsing  %1…").arg(a2lName),
        tr("Reading RECORD_LAYOUTs…"),
        tr("Parsing CHARACTERISTIC blocks…"),
        tr("Resolving COMPU_METHODs…"),
        tr("Building map list…"),
        tr("Almost done…")
    };
    auto *a2lTimer = new QTimer(progress);
    a2lTimer->setInterval(700);
    // stage index stored in a shared_ptr so both the timer slot and the
    // finished handler can access it safely without dangling references.
    auto stageCounter = std::make_shared<int>(0);
    connect(a2lTimer, &QTimer::timeout, progress,
            [stageCounter, a2lStages = a2lStages, progress]() mutable {
        *stageCounter = (*stageCounter + 1) % a2lStages.size();
        progress->setLabelText(a2lStages[*stageCounter]);
    });
    a2lTimer->start();

    const int romSize = project->currentData.size();
    const QString sourcePath = project->romPath;
    const QByteArray originalRom = project->originalData;

    // Use QtConcurrent but with a custom thread pool that has a large stack
    auto *pool = new QThreadPool(this);
    pool->setMaxThreadCount(1);
    pool->setStackSize(64 * 1024 * 1024); // 64 MB stack for large A2L files

    struct A2LParseResult {
        std::optional<uint32_t> sourceBase;
        bool success = false;
    };
    auto *watcher = new QFutureWatcher<A2LParseResult>(this);

    connect(watcher, &QFutureWatcher<A2LParseResult>::finished, this,
            [this, p = QPointer<Project>(project), a2lPath, rawA2l, watcher, progress, a2lTimer, pool, romSize]()
    {
        a2lTimer->stop();
        progress->close();
        progress->deleteLater();
        pool->deleteLater();

        const auto cleanup = qScopeGuard([this, watcher] {
            m_actImportA2L->setEnabled(true);
            m_parsingProject = nullptr;
            watcher->deleteLater();
        });
        const auto parsed = watcher->result();
        if (!p) return;
        auto *project = p.data();
        if (!parsed.success || m_parser->characteristics().isEmpty()) {
            QMessageBox::warning(this, tr("Import A2L"), tr("This file does not contain any usable A2L characteristics."));
            return;
        }
        auto selectedBase = parsed.sourceBase;
        if (!selectedBase)
            selectedBase = A2LImportDialog::confirmUnverifiedBase(*m_parser, romSize, project->baseAddress, this);
        if (!selectedBase || !p) return;
        const uint32_t base = *selectedBase;

        qDebug() << "A2L parse finished, building map list...";
        QVector<MapInfo> allMaps;
        try {
            allMaps = m_parser->getMapList(base);
        } catch (...) {
            qWarning() << "Exception in getMapList()";
            return;
        }
        qDebug() << QString("A2L: %1 maps found, base=0x%2")
            .arg(allMaps.size()).arg(base, 0, 16);

        A2LImportDialog dlg(allMaps, m_parser->groups(), base, this, parsed.sourceBase.has_value());
        if (dlg.exec() != QDialog::Accepted || !p) {
            statusBar()->showMessage(tr("A2L import cancelled."));
            return;
        }

        qDebug() << QString("A2L import accepted: %1 maps selected").arg(dlg.selectedMaps().size());

        // ── Validate maps against ROM ─────────────────────────────────
        QVector<MapInfo> selectedMaps = dlg.selectedMaps();
        const int romSize = project->currentData.size();
        const char *romData = project->currentData.constData();
        int outOfBounds = 0;
        int nMaps = 0, nCurves = 0, nValues = 0;
        QVector<MapInfo> validMaps;
        validMaps.reserve(selectedMaps.size());
        const auto axisFits = [romSize](const AxisInfo &axis) {
            return !axis.hasPtsAddress || (axis.ptsCount > 0 && axis.ptsDataSize > 0
                && quint64(axis.ptsAddress) + quint64(axis.ptsCount) * axis.ptsDataSize <= quint64(romSize));
        };
        for (auto &m : selectedMaps) {
            if (m.rawAddress < base) { outOfBounds++; continue; }
            const quint64 start = quint64(m.address) + m.mapDataOffset;
            const quint64 width = qMax(1, m.dataSize);
            const quint64 count = quint64(qMax(1, m.dimensions.x)) * qMax(1, m.dimensions.y);
            if (start >= quint64(romSize) || count > (quint64(romSize) - start) / width
                || !axisFits(m.xAxis) || !axisFits(m.yAxis)) {
                ++outOfBounds;
                continue;
            }
            validMaps.append(m);
            if (m.type == "MAP") nMaps++;
            else if (m.type == "CURVE") nCurves++;
            else nValues++;
        }

        // ── Multi-factor compatibility scoring ───────────────────────
        int scorePoints = 0;  // accumulated weighted points
        int scoreMax = 0;     // max possible points
        bool identityConflict = false;
        QString scoreDetails;

        // Check 1: EPK (ECU Production Key) — weight: 40 points
        // This is the most reliable indicator. Exact string match in ROM.
        {
            scoreMax += 40;
            QRegularExpression epkRe(R"re(EPK\s+"([^"]+)")re");
            auto epkM = epkRe.match(QString::fromLatin1(rawA2l.left(200000)));
            if (epkM.hasMatch()) {
                QByteArray epkBytes = epkM.captured(1).toLatin1();
                if (project->currentData.contains(epkBytes)) {
                    scorePoints += 40;
                    scoreDetails += tr("EPK \"%1\" found in ROM").arg(epkM.captured(1)) + " \u2713\n";
                } else {
                    identityConflict = true;
                    scoreDetails += tr("EPK \"%1\" NOT found in ROM").arg(epkM.captured(1)) + " \u2717\n";
                }
            } else {
                scoreDetails += tr("No EPK in A2L (skipped)") + "\n";
                scoreMax -= 40;
            }
        }

        // Check 2: STD_AXIS axis count headers — weight: 30 points (proportional)
        // For STD_AXIS maps, the first byte at the map address should be the axis count.
        // Score proportionally based on match percentage.
        {
            scoreMax += 30;
            int axisMatches = 0, axisSamples = 0;
            for (const auto &m : validMaps) {
                if (m.type != "MAP" && m.type != "CURVE") continue;
                if (m.dimensions.x <= 1) continue;
                if (m.mapDataOffset == 0) continue;
                int off = (int)m.address;
                if (off + 2 > romSize) continue;
                uint8_t b0 = (uint8_t)romData[off];
                if (b0 == m.dimensions.x || b0 == m.dimensions.y) axisMatches++;
                axisSamples++;
                if (axisSamples >= 200) break;
            }
            if (axisSamples > 10) {
                int pct = 100 * axisMatches / axisSamples;
                scorePoints += 30 * pct / 100; // proportional
                scoreDetails += tr("Axis header check: %1% match (%2/%3)")
                    .arg(pct).arg(axisMatches).arg(axisSamples);
                scoreDetails += (pct > 50) ? " \u2713\n" : " \u2717\n";
            } else {
                scoreDetails += tr("Axis header check: skipped (no STD_AXIS maps)") + "\n";
                scoreMax -= 30;
            }
        }

        // Check 3: MAP data smoothness — weight: 30 points (proportional)
        // Real calibration data has gradual transitions between adjacent cells.
        // Random code bytes at wrong addresses will be chaotic.
        {
            scoreMax += 30;
            int smoothMaps = 0, sampledMaps = 0;
            for (const auto &m : validMaps) {
                if (m.type != "MAP" || m.dimensions.x < 4 || m.dimensions.y < 4
                    || (m.dataSize != 1 && m.dataSize != 2 && m.dataSize != 4)
                    || MapValueCodec::isFloatingPoint(m)) continue;
                int off = (int)(m.address + m.mapDataOffset);
                int cells = m.dimensions.x * m.dimensions.y;
                int len = cells * m.dataSize;
                if (off + len > romSize) continue;
                // Check smoothness: count how many adjacent cell pairs have small differences
                int smooth = 0, total = 0;
                const auto order = cellByteOrder(m, m_parser->byteOrder());
                const auto *data = reinterpret_cast<const uint8_t *>(romData);
                for (int i = 0; i < cells - 1 && i < 64; i++) {
                    const auto v0 = qint64(readRomValue(data, romSize, off + i * m.dataSize, m.dataSize, order));
                    const auto v1 = qint64(readRomValue(data, romSize, off + (i + 1) * m.dataSize, m.dataSize, order));
                    int64_t diff = v1 - v0;
                    if (diff < 0) diff = -diff;
                    int64_t maxVal = (1LL << (m.dataSize * 8)) - 1;
                    if (diff < maxVal / 4) smooth++; // adjacent values within 25% of range
                    total++;
                }
                if (total > 0 && smooth * 100 / total > 60) smoothMaps++;
                sampledMaps++;
                if (sampledMaps >= 50) break;
            }
            if (sampledMaps > 5) {
                int pct = 100 * smoothMaps / sampledMaps;
                scorePoints += 30 * pct / 100; // proportional
                scoreDetails += tr("MAP data smoothness: %1% (%2/%3 maps)")
                    .arg(pct).arg(smoothMaps).arg(sampledMaps);
                scoreDetails += (pct > 50) ? " \u2713\n" : " \u2717\n";
            } else {
                scoreDetails += tr("MAP data smoothness: skipped (not enough MAPs)") + "\n";
                scoreMax -= 30;
            }
        }

        // Calculate overall score
        int matchScore = scoreMax > 0 ? (100 * scorePoints / scoreMax) : 0;
        const bool mismatch = identityConflict || (scoreMax > 0 && matchScore < 50);
        enum ImportMode { Append, Merge, Replace };
        ImportMode mode = Append;
        QHash<QPair<QString, uint32_t>, qsizetype> existing;
        QSet<QString> existingNames;
        for (qsizetype i = 0; i < project->maps.size(); ++i) {
            const auto &map = project->maps.at(i);
            if (!existing.contains({map.name, map.address}))
                existing.insert({map.name, map.address}, i);
            existingNames.insert(map.name);
        }
        int definitionsToUpdate = 0;
        int sameNameDifferentOffset = 0;
        for (const auto &map : validMaps) {
            if (existing.contains({map.name, map.address})) ++definitionsToUpdate;
            else if (existingNames.contains(map.name)) ++sameNameDifferentOffset;
        }

        // ── Import results dialog ────────────────────────────────────────
        {
            int total = selectedMaps.size();
            int valid = validMaps.size();
            int failPct = total > 0 ? (int)(100.0 * outOfBounds / total) : 0;
            int okPct = total > 0 ? (100 - failPct) : 0;
            // mismatch already computed from matchScore above

            QDialog resultDlg(this);
            resultDlg.setObjectName(QStringLiteral("a2lImportReview"));
            resultDlg.setWindowTitle(tr("A2L import preview"));
            resultDlg.setMinimumWidth(495);
            auto *rLay = new QVBoxLayout(&resultDlg);
            rLay->setContentsMargins(16, 16, 16, 16);
            rLay->setSpacing(12);

            const QString outcome = mismatch
                ? tr("A2L identity or layout needs review")
                : tr("Preview A2L import");
            rLay->addWidget(UI::makeDialogIntro(outcome,
                tr("Review the definitions before applying them. Import changes project metadata and preserves the ROM bytes.")));

            // Stats table
            QString stats;
            stats += "<table style='margin:8px auto; font-size:10pt;'>";
            stats += tr("<tr><td style='padding:2px 12px;'>Selected definitions:</td><td><b>%1</b></td></tr>").arg(total);
            stats += tr("<tr><td style='padding:2px 12px; color:#3fb950;'>Valid (in ROM):</td><td><b>%1</b> (%2%)</td></tr>").arg(valid).arg(okPct);
            stats += tr("<tr><td style='padding:2px 12px; color:#ff7b72;'>Out of bounds:</td><td><b>%1</b> (%2%)</td></tr>").arg(outOfBounds).arg(failPct);
            stats += "</table>";
            stats.replace(QStringLiteral("#3fb950"), Theme::resolveStyleSheet(QStringLiteral("${uiSuccess}")));
            stats.replace(QStringLiteral("#ff7b72"), Theme::resolveStyleSheet(QStringLiteral("${uiDanger}")));
            if (valid > 0) {
                stats += "<table style='margin:4px auto; font-size:9pt; color:" + AppConfig::instance().colors.uiTextDim.name() + ";'>";
                stats += tr("<tr><td style='padding:1px 8px;'>MAPs:</td><td>%1</td>"
                           "<td style='padding:1px 8px;'>CURVEs:</td><td>%2</td>"
                           "<td style='padding:1px 8px;'>VALUEs:</td><td>%3</td></tr>")
                    .arg(nMaps).arg(nCurves).arg(nValues);
                stats += "</table>";
            }
            auto *statsCard = UI::makeCard(&resultDlg);
            auto *statsLayout = new QVBoxLayout(statsCard);
            statsLayout->setContentsMargins(12, 8, 12, 8);
            auto *statsLabel = new QLabel(stats, statsCard);
            statsLayout->addWidget(statsLabel);
            rLay->addWidget(statsCard);

            // Compatibility score
            if (scoreMax > 0) {
                const QString scoreColor = Theme::resolveStyleSheet(matchScore >= 75
                    ? QStringLiteral("${uiSuccess}") : matchScore >= 50
                        ? QStringLiteral("${uiWarning}") : QStringLiteral("${uiDanger}"));
                const QString scoreEmoji = matchScore >= 75 ? "\u2705" : matchScore >= 50 ? "\u26A0" : "\u274C";
                auto *scoreCard = UI::makeCard(&resultDlg);
                auto *scoreLayout = new QVBoxLayout(scoreCard);
                scoreLayout->setContentsMargins(12, 10, 12, 10);
                auto *scoreWidget = new QLabel(
                    tr("<div style='background:rgba(255,255,255,0.03); border:1px solid rgba(255,255,255,0.08); "
                       "border-radius:8px; padding:12px; margin:4px 0;'>"
                       "<b style='font-size:11pt;'>%1 %2: %3%</b><br>"
                       "<pre style='color:%5; font-size:8pt; margin-top:6px;'>%4</pre>"
                       "</div>")
                    .arg(scoreEmoji)
                    .arg(tr("Sampled layout evidence"))
                    .arg(QString("<span style='color:%1'>%2</span>").arg(scoreColor).arg(matchScore))
                    .arg(scoreDetails.trimmed().toHtmlEscaped().replace("\n", "<br>")).arg(AppConfig::instance().colors.uiTextDim.name()),
                    scoreCard);
                scoreWidget->setWordWrap(true);
                scoreLayout->addWidget(scoreWidget);
                rLay->addWidget(scoreCard);
            }

            if (mismatch || scoreMax == 0) {
                rLay->addWidget(UI::makeHelpLabel(identityConflict
                    ? tr("The A2L hardware/software identifier was not found in this ROM. Verify it with the original file before proceeding.")
                    : mismatch
                        ? tr("The sampled layout checks were weak. Verify the ECU version and a known map before proceeding.")
                        : tr("There was not enough identity or layout evidence to verify this definition."), &resultDlg));
            }

            auto *importMode = new QComboBox(&resultDlg);
            importMode->setObjectName(QStringLiteral("a2lImportMode"));
            importMode->addItem(tr("Append only · keep existing definitions"), Append);
            importMode->addItem(tr("Merge · update matching name and address"), Merge);
            importMode->addItem(tr("Replace · remove the project's current definitions"), Replace);
            auto *modePreview = UI::makeHelpLabel({}, &resultDlg);
            modePreview->setObjectName(QStringLiteral("a2lImportModePreview"));
            importMode->setVisible(!project->maps.isEmpty());
            rLay->addWidget(importMode);
            rLay->addWidget(modePreview);
            auto *acknowledge = new QCheckBox(&resultDlg);
            acknowledge->setObjectName(QStringLiteral("a2lImportConfirm"));
            rLay->addWidget(acknowledge);

            auto *btnRow = new QHBoxLayout();
            btnRow->addStretch();
            auto *btnCancel = UI::makeSecondaryButton(tr("Cancel import"));
            btnCancel->setDefault(true);
            connect(btnCancel, &QPushButton::clicked, &resultDlg, &QDialog::reject);
            btnRow->addWidget(btnCancel);
            auto *btnApply = UI::makePrimaryButton(tr("Apply definitions"));
            btnApply->setObjectName(QStringLiteral("a2lImportApply"));
            btnApply->setAutoDefault(false);
            connect(btnApply, &QPushButton::clicked, &resultDlg, &QDialog::accept);
            btnRow->addWidget(btnApply);
            rLay->addLayout(btnRow);

            const auto applyAvailability = [&] {
                const bool requiresConfirmation = mismatch || mode == Replace;
                btnApply->setEnabled(valid > 0 && (!requiresConfirmation || acknowledge->isChecked()));
            };
            const qsizetype existingCount = project->maps.size();
            const auto showPlan = [&] {
                mode = ImportMode(importMode->currentData().toInt());
                const int added = valid - definitionsToUpdate;
                QString text;
                if (mode == Replace)
                    text = tr("Replace %1 existing definitions with %2 selected definitions.").arg(existingCount).arg(valid);
                else if (mode == Merge)
                    text = tr("Add %1 definitions and update %2 matches. Existing names, notes and folders stay intact.")
                        .arg(added).arg(definitionsToUpdate);
                else
                    text = tr("Add %1 definitions. Leave %2 matches unchanged.").arg(added).arg(definitionsToUpdate);
                if (sameNameDifferentOffset && mode != Replace)
                    text += QStringLiteral("\n") + tr("%1 definitions share a name with an existing map at a different address. They will be kept separately.").arg(sameNameDifferentOffset);
                modePreview->setText(text);
                acknowledge->setText(mode == Replace
                    ? tr("I reviewed the address mapping and want to remove the existing definitions.")
                    : tr("I verified that this A2L matches the current ROM."));
                acknowledge->setVisible(mismatch || mode == Replace);
                acknowledge->setChecked(false);
                applyAvailability();
            };
            connect(importMode, &QComboBox::currentIndexChanged, &resultDlg, showPlan);
            connect(acknowledge, &QCheckBox::toggled, &resultDlg, applyAvailability);
            showPlan();
            if (resultDlg.exec() != QDialog::Accepted || !p) return;
        }

        const bool updateBase = project->maps.isEmpty() || mode == Replace || parsed.sourceBase.has_value();
        int applied = 0;
        if (mode == Replace) {
            project->maps = validMaps;
            project->groups = m_parser->groups();
            applied = validMaps.size();
        } else {
            for (auto &map : validMaps) {
                const auto key = qMakePair(map.name, map.address);
                const auto match = existing.constFind(key);
                if (match == existing.constEnd()) {
                    existing.insert(key, project->maps.size());
                    project->maps.append(map);
                    ++applied;
                } else if (mode == Merge) {
                    auto &previous = project->maps[*match];
                    map.id = previous.id;
                    map.folderPath = previous.folderPath;
                    map.userNotes = previous.userNotes;
                    previous = map;
                    ++applied;
                }
            }
            if (!applied) {
                statusBar()->showMessage(tr("All selected definitions are already in the project."), 5000);
                return;
            }
            QSet<QString> groups;
            for (const auto &group : project->groups) groups.insert(group.name);
            for (const auto &group : m_parser->groups()) {
                if (!groups.contains(group.name)) {
                    project->groups.append(group);
                    groups.insert(group.name);
                }
            }
        }
        cancelMapScan(project);
        project->autoDetectedMaps.clear();
        if (updateBase) project->baseAddress = base;
        project->a2lPath     = a2lPath;
        project->a2lContent  = rawA2l;   // embed full A2L for portability

        // Mark the project as modified + notify listeners — VSCode-style
        // autosave (Option A) will write the real .rx14proj on the next
        // debounced tick, no eager-save needed.
        project->modified = true;
        emit project->dataChanged();

        qDebug() << "Loading maps into project view...";
        for (auto *pv : projectViews()) {
            if (pv->project() == project) {
                pv->loadProject(project);
                break;
            }
        }

        qDebug() << "Refreshing project tree...";
        refreshProjectTree();

        // Expand all map group folders in the tree
        std::function<void(QTreeWidgetItem*)> expandAll = [&](QTreeWidgetItem *item) {
            item->setExpanded(true);
            for (int i = 0; i < item->childCount(); i++)
                expandAll(item->child(i));
        };
        for (int i = 0; i < m_projectTree->topLevelItemCount(); i++)
            expandAll(m_projectTree->topLevelItem(i));

        // Switch project view to 2D mode and center on first map
        for (auto *pv : projectViews()) {
            if (pv->project() == project) {
                pv->switchToView(1); // 1 = 2D waveform view
                if (!project->maps.isEmpty()) {
                    // Center on the first MAP-type entry, or first map if no MAPs
                    const MapInfo *firstMap = nullptr;
                    for (const auto &m : project->maps) {
                        if (m.type == "MAP") { firstMap = &m; break; }
                    }
                    if (!firstMap) firstMap = &project->maps.first();
                    pv->goToMap(*firstMap);
                }
                break;
            }
        }

        statusBar()->showMessage(
            tr("A2L import applied %1 definitions.").arg(applied), 6000);
    });

    watcher->setFuture(QtConcurrent::run(pool, [this, text, romSize, sourcePath, originalRom]() {
        A2LParseResult result;
        try {
            if (!sourcePath.isEmpty() && !originalRom.isEmpty()) {
                const auto source = parseROMFile(sourcePath);
                if (source.ok && source.data == originalRom
                    && (source.format == QLatin1String("Intel HEX")
                        || source.format == QLatin1String("Motorola S-record")))
                    result.sourceBase = source.baseAddress;
            }
            m_parser->parse(text, romSize, result.sourceBase.value_or(0));
            result.success = true;
        } catch (const std::exception &e) {
            qWarning("A2L parse exception: %s", e.what());
        } catch (...) {
            qWarning("A2L parse unknown exception");
        }
        return result;
    }));
}

// Returns true if any of the map's ROM bytes differ from the original snapshot
// .kp = WinOLS Kennfeldpaket (map pack). Unlike .ols files (full project
// containers that BECOME a new project), a .kp is a bag of map labels that
// should be APPLIED ON TOP of the currently-open project — same UX shape
// as Import A2L. Previous wiring routed this through actImportOlsProject
// which created a brand-new project, which is wrong.
void MainWindow::actImportKP(const QString &droppedPath)
{
    Project *proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Import KP"),
            tr("Open a project with ROM data first. KP map packs are added "
               "on top of an existing project (the same way A2L files are)."));
        return;
    }

    QString path = droppedPath;
    if (path.isEmpty())
        path = QFileDialog::getOpenFileName(this,
            tr("Import KP map pack"), {},
            tr("KP map packs (*.kp);;All files (*)"));
    if (path.isEmpty()) return;

    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Cannot open file: %1").arg(path));
        return;
    }
    const QByteArray data = f.readAll();
    f.close();

    auto result = ols::KpImporter::importFromBytes(
        data, proj->baseAddress,
        static_cast<uint32_t>(qMax(0, proj->currentData.size())));
    if (!result.error.isEmpty()) {
        QMessageBox::critical(this, tr("Import Error"), result.error);
        return;
    }
    if (result.maps.isEmpty()) {
        QMessageBox::information(this, tr("Import KP"),
            tr("No maps found in this .kp file."));
        return;
    }

    // ── Review dialog: show the decoded maps and let the user pick which to
    // add (table + select-all/none + ROM overview), the same as before. The
    // deterministic parser already resolves addresses/dimensions, so the
    // dialog's offset defaults to 0 and passes the maps through unchanged. ──
    KPVehicleInfo kpInfo;
    kpInfo.romByteSize = static_cast<uint32_t>(proj->currentData.size());
    KPImportDlg reviewDlg(kpInfo, result.maps,
                          static_cast<int>(proj->currentData.size()),
                          proj->currentData, this);
    if (reviewDlg.exec() != QDialog::Accepted)
        return;                              // user cancelled — nothing added
    const QVector<MapInfo> chosenMaps = reviewDlg.selectedMaps();
    const bool importValues = reviewDlg.importMapValues()
        && !result.carriedData.isEmpty();
    if (chosenMaps.isEmpty()) {
        statusBar()->showMessage(tr("Import KP: no maps selected."), 4000);
        return;
    }

    // De-dupe against existing maps by (name + address). New maps are
    // appended; same-name+addr maps are skipped so a second KP import on
    // the same project doesn't double-stack labels.
    QSet<QPair<QString, uint32_t>> existing;
    for (const auto &m : proj->maps)
        existing.insert({m.name, m.address});

    int added = 0, skipped = 0, valueRanges = 0;
    bool existingMetadataUpdated = false;
    auto transferRange = [&](uint32_t destination, uint32_t source, int length) {
        if (length <= 0
            || uint64_t(destination) + uint64_t(length) > uint64_t(proj->currentData.size())
            || uint64_t(source) + uint64_t(length) > uint64_t(result.carriedData.size()))
            return false;
        std::memcpy(proj->currentData.data() + destination,
                    result.carriedData.constData() + source, size_t(length));
        ++valueRanges;
        return true;
    };
    // Keep every parser-provided field intact here.  In particular, KP folder
    // paths and axis point addresses are consumed by the project tree and map
    // overlay respectively; deriving replacement groups or map records loses
    // that schema-750 metadata.
    for (const auto &m : chosenMaps) {
        const bool duplicate = existing.contains({m.name, m.address});
        if (importValues) {
            transferRange(m.address,
                          m.getSideProp(QStringLiteral("kpValueOffset")).toUInt(),
                          m.getSideProp(QStringLiteral("kpValueLength")).toInt());
            if (m.xAxis.hasPtsAddress)
                transferRange(m.xAxis.ptsAddress,
                              m.getSideProp(QStringLiteral("kpXAxisOffset")).toUInt(),
                              m.getSideProp(QStringLiteral("kpXAxisLength")).toInt());
            if (m.yAxis.hasPtsAddress)
                transferRange(m.yAxis.ptsAddress,
                              m.getSideProp(QStringLiteral("kpYAxisOffset")).toUInt(),
                              m.getSideProp(QStringLiteral("kpYAxisLength")).toInt());
        }
        // Duplicate avoidance concerns the map definition, not its selected
        // carried bytes. This lets a user re-import the same pack to apply its
        // values to an already-present map without creating a second tree row.
        if (duplicate) {
            for (auto &existingMap : proj->maps) {
                if (existingMap.name == m.name && existingMap.address == m.address) {
                    if (existingMap.columnMajor != m.columnMajor) {
                        existingMap.columnMajor = m.columnMajor;
                        existingMetadataUpdated = true;
                    }
                    if (existingMap.dataSigned != m.dataSigned) {
                        existingMap.dataSigned = m.dataSigned;
                        existingMetadataUpdated = true;
                    }
                    if (existingMap.xAxis.ptsSigned != m.xAxis.ptsSigned) {
                        existingMap.xAxis.ptsSigned = m.xAxis.ptsSigned;
                        existingMetadataUpdated = true;
                    }
                    if (existingMap.yAxis.ptsSigned != m.yAxis.ptsSigned) {
                        existingMap.yAxis.ptsSigned = m.yAxis.ptsSigned;
                        existingMetadataUpdated = true;
                    }
                    if (!m.scaling.format.isEmpty()
                        && existingMap.scaling.format != m.scaling.format) {
                        existingMap.scaling.format = m.scaling.format;
                        existingMetadataUpdated = true;
                    }
                    if (!m.xAxis.scaling.format.isEmpty()
                        && existingMap.xAxis.scaling.format != m.xAxis.scaling.format) {
                        existingMap.xAxis.scaling.format = m.xAxis.scaling.format;
                        existingMetadataUpdated = true;
                    }
                    if (!m.yAxis.scaling.format.isEmpty()
                        && existingMap.yAxis.scaling.format != m.yAxis.scaling.format) {
                        existingMap.yAxis.scaling.format = m.yAxis.scaling.format;
                        existingMetadataUpdated = true;
                    }
                    break;
                }
            }
            ++skipped;
            continue;
        }
        proj->maps.append(m);
        existing.insert({m.name, m.address});
        ++added;
    }

    if (added == 0 && valueRanges == 0 && !existingMetadataUpdated) {
        QMessageBox::information(this, tr("Import KP"),
            tr("All %1 selected maps were already present in the project.")
                .arg(chosenMaps.size()));
        return;
    }

    proj->modified = true;
    emit proj->dataChanged();   // tree refresh + autosave

    QString msg = added > 0
        ? tr("Imported %1 maps from %2").arg(added).arg(QFileInfo(path).fileName())
        : tr("Updated existing maps from %1").arg(QFileInfo(path).fileName());
    if (skipped > 0)
        msg += tr(" (%1 already present, skipped)").arg(skipped);
    if (valueRanges > 0)
        msg += tr("; %1 data range(s) applied").arg(valueRanges);
    statusBar()->showMessage(msg, 6000);
}

// ── WinOLS unified import (replaces legacy actImportOLS / actImportKP) ───────
void MainWindow::actImportOlsProject()
{
    QString path = QFileDialog::getOpenFileName(this,
        tr("Import WinOLS Project"), {},
        tr("WinOLS files (*.ols *.kp);;All files (*)"));
    if (path.isEmpty()) return;

    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot open file: %1").arg(path));
        return;
    }
    QByteArray fileData = f.readAll();
    f.close();

    // Import via the structured pipeline
    ols::OlsImportResult result = ols::OlsImporter::importFromBytes(fileData);
    if (!result.error.isEmpty()) {
        QMessageBox::critical(this, tr("Import Error"), result.error);
        return;
    }
    if (!result.warnings.isEmpty()) {
        statusBar()->showMessage(tr("Import completed with %1 warning(s)").arg(result.warnings.size()));
    }

    // ── Multi-Version sub-project tree ──────────────────────────────────
    // OLD behaviour: pop a "Select Version" dialog and load only the chosen
    // one. NEW behaviour (see project.h "Multi-Version sub-project hierarchy"
    // for design rationale): build one parent shell + N child sub-projects
    // — never prompt the user. Single-Version files still create one flat
    // top-level project for backward compatibility.
    QVector<Project*> projects =
        ols::buildProjectsFromOlsImport(result, path, this);
    if (projects.isEmpty()) {
        QMessageBox::critical(this, tr("Import Error"),
            tr("No Versions found in WinOLS file."));
        return;
    }

    // Sync toolbar byte-order from the imported project.
    Project *primary = projects.first();
    m_byteOrder = primary->byteOrder;
    if (m_actLo) {
        m_actLo->blockSignals(true);
        m_actLo->setChecked(m_byteOrder == ByteOrder::LittleEndian);
        m_actLo->blockSignals(false);
    }
    if (m_actHi) {
        m_actHi->blockSignals(true);
        m_actHi->setChecked(m_byteOrder == ByteOrder::BigEndian);
        m_actHi->blockSignals(false);
    }

    // ── ECU auto-detect (opportunistic blank-fill, per project) ──────────
    // The .ols project block frequently has empty HwNumber/SwNumber for
    // older files. Run the 73-detector chain on each project's assembled
    // ROM and fill in blanks. Existing non-empty values are preserved
    // (overwrite=false). For multi-Version imports the parent shell has
    // no ROM bytes, so we only detect on children (where currentData
    // lives). [Coordination marker for ECU auto-detect agent: this block
    // now runs per sub-project rather than once on a single Project.]
    bool anyEcuDetected = false;
    QString detectedFamily;
    for (Project *proj : projects) {
        if (proj->currentData.isEmpty()) continue;
        ols::EcuDetectionResult ecuRes =
            ols::EcuAutoDetect::detect(proj->currentData);
        if (!ecuRes.ok) continue;
        // 'slots' is reserved as a Qt keyword (Q_OBJECT) — use 'fields'
        ols::EcuMetadataFields fields;
        fields.producer     = &proj->ecuProducer;
        fields.ecuName      = &proj->ecuType;
        fields.hwNumber     = &proj->ecuNrEcu;
        fields.swNumber     = &proj->ecuSwNumber;
        fields.swVersion    = &proj->ecuSwVersion;
        fields.productionNo = &proj->ecuNrProd;
        fields.engineCode   = &proj->engineCode;
        const int filled =
            ols::EcuAutoDetect::applyToFields(ecuRes, fields,
                                                 /*overwrite=*/false);
        if (filled > 0 && !anyEcuDetected) {
            anyEcuDetected = true;
            detectedFamily = ecuRes.family;
        }
    }
    if (anyEcuDetected)
        statusBar()->showMessage(tr("ECU detected: %1").arg(detectedFamily), 5000);

    // buildProjectsFromOlsImport returns exactly 1 Project (Version 0 = main
    // ROM; Versions 1..N-1 live inside its versions[] as snapshots).
    for (Project *p : projects)
        if (!m_projects.contains(p)) m_projects.append(p);
    if (primary) openProject(primary);
    refreshProjectTree();

    const int totalMaps = primary ? primary->maps.size() : 0;
    const int extraVersions = primary ? primary->versions.size() : 0;
    if (extraVersions > 0) {
        statusBar()->showMessage(
            tr("Imported WinOLS project: %1 — %2 maps, %3 extra version(s)")
                .arg(QFileInfo(path).fileName())
                .arg(totalMaps).arg(extraVersions));
    } else {
        statusBar()->showMessage(
            tr("Imported WinOLS project: %1 — %2 maps loaded")
                .arg(QFileInfo(path).fileName()).arg(totalMaps));
    }
}

static bool mapHasChanges(const Project *proj, const MapInfo &m)
{
    if (proj->originalData.isEmpty() || proj->currentData.isEmpty()) return false;
    const int len = m.length > 0 ? m.length
                  : m.dimensions.x * m.dimensions.y * m.dataSize;
    if (len <= 0 || m.address == 0) return false;
    if ((int)(m.address + len) > proj->currentData.size()) return false;
    if ((int)(m.address + len) > proj->originalData.size()) return false;
    return std::memcmp(proj->currentData.constData()  + m.address,
                       proj->originalData.constData() + m.address, len) != 0;
}

namespace {

constexpr int kWelcomeGutter = 32;
constexpr int kWelcomeWidth = 1064;
constexpr int kWelcomeRailWidth = 232;
constexpr int kWelcomeColumnGap = 18;
constexpr int kWelcomeWideViewport = 820;

class WelcomeBanner : public QWidget {
public:
    using QWidget::QWidget;

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter painter(this);
        painter.setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform);
        const QRectF bounds = QRectF(rect()).adjusted(0.5, 0.5, -0.5, -0.5);
        QPainterPath shape;
        shape.addRoundedRect(bounds, 12, 12);
        const QColor backdrop(QStringLiteral("#102126"));
        painter.fillPath(shape, backdrop);

        if (width() >= 600 && !m_art.isNull()) {
            const qreal artLeft = qMax(bounds.width() * 0.52, width() - height() * 1.51);
            const QRectF artRect(artLeft, 14, width() - artLeft - 14, height() - 28);
            const QSizeF artSource = m_art.size();
            const qreal zoom = qMax(artRect.width() / artSource.width(),
                                    artRect.height() / artSource.height());
            const QSizeF crop = artRect.size() / zoom;
            QPainterPath frame;
            frame.addRoundedRect(artRect, 8, 8);
            painter.save();
            painter.setClipPath(frame);
            painter.drawPixmap(artRect, m_art,
                QRectF(QPointF(artSource.width() - crop.width(),
                               (artSource.height() - crop.height()) / 2), crop));
            painter.restore();
            painter.setPen(QColor(QStringLiteral("#304247")));
            painter.drawPath(frame);
        }

        painter.setPen(QColor(QStringLiteral("#304247")));
        painter.drawPath(shape);
    }

private:
    const QPixmap m_art{QStringLiteral(":/workbench-ecu.jpg")};
};

class RecentProjectLabel : public QLabel {
public:
    explicit RecentProjectLabel(const QString &label, QWidget *parent = nullptr)
        : QLabel(parent), m_fullText(label)
    {
        setTextFormat(Qt::PlainText);
        setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
        setAttribute(Qt::WA_TransparentForMouseEvents);
    }

protected:
    void resizeEvent(QResizeEvent *event) override
    {
        QLabel::resizeEvent(event);
        setText(fontMetrics().elidedText(m_fullText, Qt::ElideMiddle, width()));
    }

private:
    const QString m_fullText;
};

// Click-to-trigger event filter for any widget. Mouse-release inside the
// widget rect fires the callback. Used by recent projects and maps.
class WelcomeClickRelay : public QObject {
public:
    std::function<void()> fn;
    explicit WelcomeClickRelay(QObject *p, std::function<void()> f)
        : QObject(p), fn(std::move(f)) {}
protected:
    bool eventFilter(QObject *o, QEvent *e) override {
        if (e->type() == QEvent::MouseButtonRelease) {
            auto *me = static_cast<QMouseEvent *>(e);
            if (me->button() == Qt::LeftButton) {
                auto *w = qobject_cast<QWidget *>(o);
                if (w && w->rect().contains(me->pos())) {
                    fn();
                    return true;
                }
            }
        }
        return QObject::eventFilter(o, e);
    }
};

// Resize-driven adaptive grid rebuilder. Installed on the welcome page
// widget so the recent-projects QGridLayout reflows with the window. The
// rebuild closure captures the column-count math + the cards so we just
// need to invoke it on QEvent::Resize.
class WelcomeResizeFilter : public QObject {
public:
    std::function<void(int)> rebuild;
    explicit WelcomeResizeFilter(QObject *p, std::function<void(int)> f)
        : QObject(p), rebuild(std::move(f)) {}
protected:
    bool eventFilter(QObject *o, QEvent *e) override {
        if (e->type() == QEvent::Resize) {
            auto *w = qobject_cast<QWidget *>(o);
            if (w && rebuild) rebuild(w->width());
        }
        return QObject::eventFilter(o, e);
    }
};

} // namespace

void MainWindow::showTraining()
{
    if (!m_trainingDialog) {
        m_trainingDialog = new TrainingDialog(this);
        connect(m_trainingDialog, &TrainingDialog::projectGuideRequested,
                this, &MainWindow::showTrainingGuide);
        connect(m_trainingDialog, &TrainingDialog::workspaceStepRequested,
                this, &MainWindow::openTrainingTarget);
    }
    m_trainingDialog->show();
    m_trainingDialog->raise();
    m_trainingDialog->activateWindow();
}

void MainWindow::showTrainingGuide()
{
    openTrainingTarget(Training::Target::MapList);
}

void MainWindow::showTrainingPractice()
{
    clearTrainingInteraction();
    m_trainingGuide->hide();
    showTraining();
    m_trainingDialog->openCalibrationPractice();
}

bool MainWindow::ensureTrainingProject(const QString &title)
{
    if (!m_projects.isEmpty())
        return true;

    QWidget *owner = m_trainingDialog && m_trainingDialog->isVisible()
        ? static_cast<QWidget *>(m_trainingDialog) : this;
    QMessageBox prompt(QMessageBox::Information, title,
                       tr("Open an existing RX14 project, import a ROM into a new project, or start an offline exercise with sample data."),
                       QMessageBox::NoButton, owner);
    auto *open = prompt.addButton(tr("Open Project…"), QMessageBox::ActionRole);
    auto *import = prompt.addButton(tr("Import ROM…"), QMessageBox::ActionRole);
    auto *practice = prompt.addButton(tr("Open Sample Exercise"), QMessageBox::ActionRole);
    prompt.addButton(QMessageBox::Cancel);
    prompt.exec();

    if (prompt.clickedButton() == open)
        actOpenProject();
    else if (prompt.clickedButton() == import)
        actNewProject();
    else if (prompt.clickedButton() == practice)
        showTrainingPractice();
    return !m_projects.isEmpty();
}

void MainWindow::openTrainingTarget(Training::Target target)
{
    using Target = Training::Target;
    if (target >= Target::GoalBoost && target <= Target::GoalProtection) {
        showTrainingLocatorForGoal(target);
        return;
    }
    if (target == Target::HexCompare || (target >= Target::LogViewer && target <= Target::LogProtection)) {
        clearTrainingInteraction();
        m_trainingGuide->hide();
        if (m_trainingDialog)
            m_trainingDialog->hide();
        if (target == Target::HexCompare)
            showTrainingHexCompare();
        else
            showTrainingLogViewer(target);
        return;
    }

    if (!ensureTrainingProject(tr("Guide for the Current File")))
        return;
    if (m_trainingDialog)
        m_trainingDialog->hide();
    updateCentralPage();
    m_trainingGuide->show();
    updateTrainingGuide();
    raise();
    activateWindow();

    auto step = TrainingGuide::Locate;
    if (target == Target::MapTable)
        step = TrainingGuide::Table;
    else if (target == Target::MapSimulation)
        step = TrainingGuide::Simulate;
    else if (target == Target::MapOriginal)
        step = TrainingGuide::Original;
    else if (target == Target::MapDifference)
        step = TrainingGuide::Difference;
    else if (target == Target::MapAdjust)
        step = TrainingGuide::Adjust;

    if (step == m_trainingGuide->currentStep())
        startTrainingStep(step);
    else
        m_trainingGuide->goToStep(step);
}

void MainWindow::setTrainingCue(QWidget *target)
{
    if (m_trainingCue && m_trainingCue->parentWidget() == target)
        return;
    delete m_trainingCue.data();
    m_trainingCue = Training::highlight(target);
}

void MainWindow::clearTrainingInteraction()
{
    setTrainingCue(nullptr);
    delete m_trainingActivity;
    m_trainingActivity = nullptr;
    m_trainingMapKey.clear();
}

void MainWindow::startTrainingStep(TrainingGuide::Step step)
{
    clearTrainingInteraction();
    if (m_trainingGuide->isHidden())
        return;

    const auto [project, map] = trainingMap();
    m_trainingMapKey = project ? mapTreeKey(project, map) : QString();
    if (step == TrainingGuide::Locate || !project) {
        setTrainingCue(m_projectTree);
        if (project) {
            m_projectTree->scrollToItem(m_projectTree->currentItem());
            m_trainingGuide->setTaskFeedback(QStringLiteral("已选中 %1。把鼠标停在名称或地址上，看参数说明，再点「下一步」。").arg(map.name), true);
        } else {
            m_trainingGuide->setTaskFeedback(QStringLiteral("先在黄框里的列表选一张图。若只看到文件夹，先点文件夹展开。"));
        }
        m_projectTree->setFocus();
        return;
    }

    if ((step == TrainingGuide::Simulate && (map.dimensions.x <= 1 || map.dimensions.y <= 1))
        || ((step == TrainingGuide::Original || step == TrainingGuide::Difference)
             && project->originalData.isEmpty())) {
        setTrainingCue(m_projectTree);
        m_trainingGuide->setTaskFeedback(QStringLiteral("请选择另一张图，或用「下一步」跳过这一项。"));
        return;
    }
    openMapViewer(project, map);
    auto *dock = findMapEditorDock(project, map);
    auto *editor = dock ? qobject_cast<MapEditorView *>(dock->widget()) : nullptr;
    if (!editor) {
        m_trainingGuide->setTaskFeedback(QStringLiteral("这张图无法打开。请核对地址或另选一张图。"));
        return;
    }

    using View = MapEditorView::TrainingPreview;
    if (!editor->showTrainingPreview(step == TrainingGuide::Simulate ? View::Simulation : View::Table)) {
        m_trainingGuide->setTaskFeedback(tr("Finish the current cell edit before changing the preview."));
        return;
    }
    m_trainingActivity = new QObject(m_trainingGuide);
    const auto done = [this](const QString &message) {
        setTrainingCue(nullptr);
        m_trainingGuide->setTaskFeedback(message, true);
    };

    if (step == TrainingGuide::Table) {
        auto *table = editor->findChild<QTableWidget *>(QStringLiteral("meGrid"));
        if (!table || table->rowCount() == 0) {
            m_trainingGuide->setTaskFeedback(QStringLiteral("这张图没有可查看的数据格。请另选一张图。"));
            return;
        }
        setTrainingCue(table);
        m_trainingGuide->setTaskFeedback(QStringLiteral("选择黄框中的任意数据格，核对行和列。可打开编辑器顶部的「参数说明」查看含义、单位和文件地址。"));
        const auto selected = [table, done](int row, int column) {
            if (const auto *cell = table->item(row, column);
                cell && cell->flags().testFlag(Qt::ItemIsSelectable) && !cell->text().isEmpty()) {
                done(QStringLiteral("已选中数值 %1。可以点「下一步」看同一张图的三维读数。").arg(cell->text()));
            }
        };
        connect(table, &QTableWidget::cellClicked, m_trainingActivity, selected);
        connect(table, &QTableWidget::currentCellChanged, m_trainingActivity,
                [selected](int row, int column, int, int) { selected(row, column); });
    } else if (step == TrainingGuide::Simulate) {
        auto *simulation = editor->findChild<Map3DSimWidget *>();
        if (!simulation)
            return;
        if (!simulation->hasSimulation()) {
            m_trainingGuide->setTaskFeedback(simulation->unavailableReason()
                + QStringLiteral(" 可点「返回表格」，或选另一张图继续跟练。"));
            return;
        }
        auto *x = editor->findChild<QSlider *>(QStringLiteral("mapSimulationX"));
        auto *y = editor->findChild<QSlider *>(QStringLiteral("mapSimulationY"));
        if (!x || !y)
            return;
        setTrainingCue(x);
        m_trainingGuide->setTaskFeedback(QStringLiteral("移动黄框里的 X 滑杆，直到下方的列号变动。"));
        connect(simulation, &Map3DSimWidget::sliderReadoutChanged, m_trainingActivity,
                [this, x, y, done](Qt::Orientation axis) {
            if (!m_trainingCue)
                return;
            if (axis == Qt::Horizontal && m_trainingCue->parentWidget() == x) {
                setTrainingCue(y);
                m_trainingGuide->setTaskFeedback(QStringLiteral("列号已变化。现在移动 Y 滑杆，直到行号变动。"));
            } else if (axis == Qt::Vertical && m_trainingCue->parentWidget() == y) {
                done(QStringLiteral("行号和列号都已更新。点「下一步」查看原版数值。"));
            }
        });
    } else if (step == TrainingGuide::Original) {
        auto *control = editor->findChild<QToolButton *>(QStringLiteral("mapOriginalButton"));
        setTrainingCue(control);
        m_trainingGuide->setTaskFeedback(QStringLiteral("点黄框里的「原版 ROM」，观察表格进入只读。"));
        if (control)
            connect(control, &QToolButton::toggled, m_trainingActivity, [done](bool checked) {
                if (checked)
                    done(QStringLiteral("原版已显示。点「下一步」学习怎样看差值。"));
            });
    } else if (step == TrainingGuide::Difference) {
        auto *control = editor->findChild<QComboBox *>(QStringLiteral("mapDisplayMode"));
        setTrainingCue(control);
        m_trainingGuide->setTaskFeedback(QStringLiteral("打开黄框里的「显示」下拉框，选择「与原版差值」。"));
        if (control)
            connect(control, &QComboBox::currentIndexChanged, m_trainingActivity, [control, done](int) {
                if (control->currentData().toString() == QLatin1String("delta-original"))
                    done(QStringLiteral("差值已显示。零表示相同，正数表示当前更高，负数表示当前更低。"));
            });
    } else if (step == TrainingGuide::Adjust) {
        auto *table = editor->findChild<QTableWidget *>(QStringLiteral("meGrid"));
        if (!table || table->rowCount() == 0) {
            m_trainingGuide->setTaskFeedback(QStringLiteral("这张图没有可选择的数据格。请另选一张图。"));
            return;
        }
        setTrainingCue(table);
        m_trainingGuide->setTaskFeedback(QStringLiteral("先选一个数值格。此处只确认选区，实际修改请到离线练习。"));
        const auto selected = [this, table, editor] {
            const auto *cell = table->currentItem();
            if (!cell || !cell->isSelected() || cell->text().isEmpty()
                || !cell->flags().testFlag(Qt::ItemIsSelectable))
                return;
            setTrainingCue(editor->findChild<QWidget *>(QStringLiteral("meOperations")));
            m_trainingGuide->setTaskFeedback(QStringLiteral("已选中数据格，黄框内是改值工具。点「完成并练习」在离线示例里试一次加值和撤销。"), true);
        };
        connect(table, &QTableWidget::itemSelectionChanged, m_trainingActivity, selected);
        connect(table, &QTableWidget::cellClicked, m_trainingActivity, selected);
        selected();
    }
}

void MainWindow::showTrainingHexCompare()
{
    auto *baseline = new Project();
    auto *changed = new Project();
    baseline->name = QStringLiteral("练习 A · 原始数据");
    changed->name = QStringLiteral("练习 B · 有变化");
    baseline->currentData = QByteArray(1024, char(40));
    changed->currentData = baseline->currentData;
    changed->currentData.replace(0x100, 24, QByteArray(24, char(42)));

    auto *dialog = new HexCompareDlg({baseline, changed}, baseline, this, changed);
    baseline->setParent(dialog);
    changed->setParent(dialog);
    dialog->setAttribute(Qt::WA_DeleteOnClose);
    dialog->setObjectName(QStringLiteral("trainingHexCompare"));
    dialog->resize(850, 700);
    dialog->enableTrainingGuide();
    connect(dialog, &QDialog::finished, this, [this] { showTraining(); });
    dialog->show();
    dialog->raise();
    dialog->activateWindow();
}

void MainWindow::showTrainingLogViewer(Training::Target target)
{
    using Training::Target;
    using datalog::Signal;
    QByteArray columns;
    QVector<QByteArray> samples;
    QVector<Signal> required;
    Target mapGoal = Target::MapList;
    QString title;
    switch (target) {
    case Target::LogTorque:
        title = QStringLiteral("踏板与扭矩");
        columns = "Accelerator pedal position (%),Engine torque setpoint (Nm),Engine torque (Nm)";
        samples = {"15,75,73", "20,82,80", "30,101,96", "42,125,115", "50,144,127",
                   "54,150,127", "59,152,126", "38,108,104", "18,76,74"};
        required = {Signal::AcceleratorPedal, Signal::EngineTorqueSetpoint, Signal::EngineTorque};
        mapGoal = Target::GoalTorque;
        break;
    case Target::LogFuel:
        title = QStringLiteral("混合气与油轨压力");
        columns = "Lambda target (lambda),Lambda (lambda),Fuel high pressure setpoint (bar),Fuel high pressure (bar)";
        samples = {"1.00,1.00,90,90", "1.00,1.01,95,95", "0.99,1.00,100,100", "0.98,0.98,105,106",
                   "0.98,1.01,105,99", "0.98,1.03,105,94", "0.98,1.04,105,92", "1.00,1.01,97,96", "1.00,1.00,92,92"};
        required = {Signal::LambdaTarget, Signal::LambdaActual, Signal::RailPressureSetpoint, Signal::RailPressureActual};
        mapGoal = Target::GoalFuel;
        break;
    case Target::LogIgnition:
        title = QStringLiteral("点火角与爆震修正");
        columns = "Ignition advance (deg),Ignition withdrawal timing Cylinder 1 (deg),Intake air temperature (deg C)";
        samples = {"10,0,25", "12,0,25", "13,0,26", "14,0,27", "13,1,30",
                   "11,3,32", "10,4,33", "12,1,31", "11,0,30"};
        required = {Signal::IgnitionTimingOut, Signal::KnockRetardCyl, Signal::IntakeAirTemp};
        mapGoal = Target::GoalIgnition;
        break;
    case Target::LogProtection:
        title = QStringLiteral("温度和控制请求");
        columns = "Intake air temperature (deg C),Engine temperature (deg C),Engine torque setpoint (Nm),"
                  "Engine torque (Nm),Engine protection active (0/1)";
        samples = {"26,82,81,80,0", "28,83,90,86,0", "30,84,115,111,0", "33,85,135,129,0",
                   "38,86,142,140,0", "42,87,131,127,1", "45,89,116,114,1", "44,88,105,104,1", "43,87,81,80,0"};
        required = {Signal::IntakeAirTemp, Signal::EngineTorqueSetpoint, Signal::EngineTorque, Signal::ProtectionActive};
        mapGoal = Target::GoalProtection;
        break;
    default:
        title = QStringLiteral("目标与实测增压");
        columns = "Boost pressure setpoint (mbar),Boost pressure (mbar),Wastegate position (%),Throttle valve position (%)";
        samples = {"1010,1010,14,6", "1015,1013,16,7", "1030,1020,19,9", "1050,1040,22,12",
                   "1070,1065,25,14", "1075,1070,28,15", "1040,1050,22,13", "1020,1030,18,9", "1010,1017,15,8"};
        required = target == Target::LogBoost
            ? QVector<Signal>{Signal::BoostSetpoint, Signal::IntakeManifoldPressure, Signal::WastegatePos}
            : QVector<Signal>{Signal::EngineRpm, Signal::RelativeLoad};
        mapGoal = Target::GoalBoost;
        break;
    }
    const QVector<QByteArray> conditions{
        "950,22", "980,24", "1100,28", "1250,32", "1400,37", "1550,42", "1610,36", "1470,28", "1280,24"};
    QByteArray csv = "timestamp (ms),Engine speed (rpm),Relative load (%)," + columns + '\n';
    for (int i = 0; i < samples.size(); ++i)
        csv += QByteArray::number(i * 500) + ',' + conditions.at(i) + ',' + samples.at(i) + '\n';

    auto *viewer = new datalog::LogViewerWindow(this);
    auto *sample = new QTemporaryFile(QDir::temp().filePath(QStringLiteral("rx14-training-log-XXXXXX.csv")), viewer);
    QString error;
    bool ready = sample->open() && sample->write(csv) == csv.size() && sample->flush();
    if (ready) {
        sample->close();
        ready = viewer->openFile(sample->fileName(), &error);
    }
    if (!ready) {
        delete viewer;
        showTraining();
        QMessageBox::information(m_trainingDialog, QStringLiteral("打开练习日志"),
                                 QStringLiteral("示例日志没能打开。请稍后重试。"));
        return;
    }
    const QString heading = QStringLiteral("日志跟练 · %1 · 模拟示例").arg(title);
    viewer->setAttribute(Qt::WA_DeleteOnClose);
    viewer->setObjectName(QStringLiteral("trainingLogViewer"));
    viewer->setWindowTitle(heading);
    viewer->setTrainingExampleName(QStringLiteral("%1 · 模拟示例").arg(title));
    viewer->resize(850, 700);
    viewer->enableTrainingGuide(required);
    connect(viewer, &datalog::LogViewerWindow::trainingLogRequested, this, [this, viewer] {
        const QString path = QFileDialog::getOpenFileName(viewer, QStringLiteral("打开要跟练的日志"), {},
            tr("Datalog CSV — VehiCAL / Autotuner / VCDS (*.csv);;All files (*)"));
        QString error;
        if (!path.isEmpty() && !viewer->openFile(path, &error))
            QMessageBox::warning(viewer, QStringLiteral("日志没能打开"), error);
        else if (!path.isEmpty())
            datalogPushRecent(path);
    });
    connect(viewer, &datalog::LogViewerWindow::trainingExampleRequested, this, [viewer, sample, heading, title] {
        if (viewer->openFile(sample->fileName())) {
            viewer->setWindowTitle(heading);
            viewer->setTrainingExampleName(QStringLiteral("%1 · 模拟示例").arg(title));
        }
    });
    connect(viewer, &datalog::LogViewerWindow::trainingCourseRequested, this, [this, viewer] {
        viewer->close();
        showTraining();
    });
    connect(viewer, &datalog::LogViewerWindow::trainingMapRequested, this, [this, viewer, mapGoal] {
        if (m_projects.isEmpty()) {
            QMessageBox::information(viewer, QStringLiteral("在当前项目定位标定图"),
                                     QStringLiteral("先打开一个 RX14 项目或 ROM，再回到本课定位标定图。"));
            return;
        }
        viewer->hide();
        if (showTrainingLocatorForGoal(mapGoal))
            viewer->close();
        else
            viewer->show();
    });
    viewer->show();
    viewer->raise();
    viewer->activateWindow();
}

void MainWindow::showTrainingLocator()
{
    showTrainingLocatorForGoal(Training::Target::GoalBoost);
}

bool MainWindow::showTrainingLocatorForGoal(Training::Target target)
{
    if (!ensureTrainingProject(tr("Find a Map by Goal")))
        return false;
    auto [selectedProject, currentMap] = trainingMap();
    Q_UNUSED(currentMap);
    Project *project = selectedProject ? selectedProject : activeProject();
    if (!project && !m_projects.isEmpty())
        project = m_projects.constFirst();
    if (!project)
        return false;

    TrainingLocator locator(project->maps.isEmpty() && !project->hideAutoDetectedMaps
                                ? project->autoDetectedMaps : project->maps, this);
    const int goal = target == Training::Target::GoalProtection
        ? 5 : int(target) - int(Training::Target::GoalBoost);
    locator.selectGoal(goal);
    locator.resize(740, 610);
    if (locator.exec() != QDialog::Accepted || !m_projects.contains(project))
        return false;
    if (const auto map = locator.selectedMap()) {
        onMapActivated(*map, project);
        openTrainingTarget(Training::Target::MapTable);
        return true;
    }
    return false;
}

QPair<Project *, MapInfo> MainWindow::trainingMap() const
{
    if (auto *item = m_projectTree->currentItem()) {
        const QVariant data = item->data(0, Qt::UserRole + 2);
        auto *project = static_cast<Project *>(item->data(0, Qt::UserRole + 1).value<void *>());
        if (project && m_projects.contains(project) && data.canConvert<MapInfo>())
            return {project, data.value<MapInfo>()};
    }
    return {};
}

void MainWindow::updateTrainingGuide()
{
    if (!m_trainingGuide || m_trainingGuide->isHidden())
        return;
    const auto [selectedProject, map] = trainingMap();
    Project *project = selectedProject ? selectedProject : activeProject();
    if (!project && !m_projects.isEmpty())
        project = m_projects.constFirst();
    if (!project) {
        clearTrainingInteraction();
        m_trainingGuide->hide();
        return;
    }
    const bool hasMaps = !project->maps.isEmpty()
        || (!project->hideAutoDetectedMaps && !project->autoDetectedMaps.isEmpty());
    m_trainingGuide->setContext(project->displayName(), map.name, hasMaps,
                                map.dimensions.x > 1 && map.dimensions.y > 1,
                                !project->originalData.isEmpty());
    const QString mapKey = selectedProject ? mapTreeKey(selectedProject, map) : QString();
    if (mapKey != m_trainingMapKey) {
        QTimer::singleShot(0, this, [this] {
            if (m_trainingGuide->isHidden())
                return;
            const auto [project, current] = trainingMap();
            const QString key = project ? mapTreeKey(project, current) : QString();
            if (m_trainingMapKey != key)
                startTrainingStep(m_trainingGuide->currentStep());
        });
    }
}

void MainWindow::buildWelcomePage()
{
    m_welcomePage = new QWidget();
    m_welcomePage->setObjectName("welcomePage");
    m_welcomePage->setAttribute(Qt::WA_StyledBackground);
    m_welcomePage->setStyleSheet(QString("QWidget#welcomePage { background:%1; }")
                               .arg(Theme::bgRoot()));

    auto *root = new QVBoxLayout(m_welcomePage);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *topBar = new QFrame();
    topBar->setObjectName("welcomeTopBar");
    topBar->setFixedHeight(44);
    topBar->setStyleSheet(QString(
        "QFrame#welcomeTopBar { background:%1; border-bottom:1px solid %2; }"
        "QLabel { background:transparent; }").arg(Theme::bgCard(), Theme::border()));
    auto *topLay = new QHBoxLayout(topBar);
    topLay->setContentsMargins(20, 0, 14, 0);
    topLay->setSpacing(9);

    auto *brandIcon = new QLabel;
    brandIcon->setPixmap(qApp->windowIcon().pixmap(QSize(24, 24),
                            m_welcomePage->devicePixelRatioF()));
    topLay->addWidget(brandIcon);

    auto *wordmark = new QLabel(QStringLiteral("romHEX14"));
    wordmark->setStyleSheet(QString("color:%1; font-size:11pt; font-weight:600;")
                            .arg(Theme::textBright()));
    topLay->addWidget(wordmark);

    auto *version = new QLabel(QStringLiteral("v") + qApp->applicationVersion());
    version->setStyleSheet(QString("color:%1; font-size:9pt;").arg(Theme::textMuted()));
    topLay->addWidget(version);

    topLay->addStretch(1);

#ifdef RX14_PRO_BUILD
    // Account chip / Sign-in button. When signed in, give the chip a subtle
    // green gradient + 1px success border so the bar feels alive.
    // Pro-only: the community edition has no account system, so no sign-in UI.
    {
        auto &api = ApiClient::instance();
        if (api.isLoggedIn()) {
            const QString email = api.userEmail();
            const QStringList mods = api.modules();
            const int modCount = mods.size();
            // Show the FULL email — there's plenty of horizontal real estate
            // in the top bar and ellipsising "test@ct14garage.com" down to
            // "test@…" hid the actually-useful info. Only truncate if the
            // email exceeds 32 chars (rare in practice).
            QString displayEmail = email;
            if (displayEmail.size() > 32)
                displayEmail = displayEmail.left(29) + QStringLiteral("\u2026");
            const QString modsText = (modCount > 0)
                ? tr("%n modules", "", modCount)
                : tr("Free");
            const QString chipText = QStringLiteral("\u25CF  ") + displayEmail
                + QStringLiteral(" \u00B7 ") + modsText;

            auto *acctBtn = new QPushButton(chipText);
            acctBtn->setCursor(Qt::PointingHandCursor);
            acctBtn->setToolTip(email);
            acctBtn->setFlat(true);
            acctBtn->setFocusPolicy(Qt::NoFocus);
            {
                QFont f = acctBtn->font();
                f.setPointSize(10);             // bumped 9→10 for legibility
                f.setWeight(QFont::DemiBold);
                acctBtn->setFont(f);
            }
            // Brighter fills + green text (#3fb950) so the chip reads at a
            // glance against the dark backdrop. Previous gradient was so
            // subtle the user couldn't see it at all.
            acctBtn->setStyleSheet(QString(
                "QPushButton {"
                "  background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                "    stop:0 rgba(63,185,80,0.30), stop:1 rgba(63,185,80,0.12));"
                "  color:%1; border:1px solid %1; border-radius:14px;"
                "  padding:4px 12px;"
                "}"
                "QPushButton:hover {"
                "  background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
                "    stop:0 rgba(63,185,80,0.45), stop:1 rgba(63,185,80,0.20));"
                "  color:#ffffff;"
                "}"
                "QPushButton:pressed { background:rgba(63,185,80,0.40); }")
                .arg(Theme::success));
            connect(acctBtn, &QPushButton::clicked, this, [this]() {
                LoginDialog dlg(this);
                dlg.exec();
            });
            topLay->addWidget(acctBtn);
        } else {
            auto *signInBtn = UI::makeFlatButton(tr("Sign in"));
            signInBtn->setCursor(Qt::PointingHandCursor);
            signInBtn->setToolTip(tr("Sign in to your account"));
            signInBtn->setFocusPolicy(Qt::NoFocus);
            {
                QFont f = signInBtn->font();
                f.setPointSize(10);
                signInBtn->setFont(f);
            }
            connect(signInBtn, &QPushButton::clicked, this, [this]() {
                LoginDialog dlg(this);
                dlg.exec();
            });
            topLay->addWidget(signInBtn);
        }
    }
#endif // RX14_PRO_BUILD

    const auto openDocumentation = []() {
        QString lang = rx14::appSettings().value("language", "en").toString();
        if (lang == QLatin1String("zh_CN") || lang == QLatin1String("zh"))
            lang = QStringLiteral("zh");
        QDesktopServices::openUrl(QUrl(
            QStringLiteral("https://romhex14.com/docs/?lang=%1").arg(lang)));
    };
    const auto preferences = [this]() {
        ConfigDialog dlg(this);
        dlg.exec();
        refreshProjectTree();
    };
    const auto buttonStyle = QString(
        "QPushButton { background:%1; color:%2; border:1px solid %3;"
        " border-radius:6px; padding:5px 12px; text-align:left; }"
        "QPushButton:hover, QPushButton:focus { background:%4; border-color:%5; }"
        "QPushButton:pressed { background:%3; }")
        .arg(Theme::bgCard(), Theme::textBright(), Theme::border(),
             Theme::bgHover(), Theme::primary());
    auto makeButton = [this, &buttonStyle](const QString &label, const QString &hint,
                                          const std::function<void()> &action) {
        auto *button = new QPushButton(label);
        button->setStyleSheet(buttonStyle);
        button->setCursor(Qt::PointingHandCursor);
        button->setToolTip(hint);
        button->setAccessibleDescription(hint);
        connect(button, &QPushButton::clicked, this, action);
        return button;
    };
    auto *prefsBtn = makeButton(tr("Preferences"), tr("Preferences"), [this, preferences]() {
        preferences();
        for (const auto &record : std::as_const(m_workspaceViews))
            if (record.content) record.content->update();
    });
    const auto setWelcomeIcon = [](QPushButton *button, UI::Glyph glyph) {
        button->setIcon(UI::icon(glyph, QColor(Theme::textPrimary()), 17));
        button->setIconSize(QSize(17, 17));
    };
    setWelcomeIcon(prefsBtn, UI::Glyph::Settings);
    topLay->addWidget(prefsBtn);
    auto *trainingBtn = makeButton(tr("ECU Training"),
                                  tr("Learn ECU calibration and rehearse flashing with a sample."),
                                  [this]() { showTraining(); });
    trainingBtn->setObjectName(QStringLiteral("welcomeTraining"));
    setWelcomeIcon(trainingBtn, UI::Glyph::Book);
    topLay->addWidget(trainingBtn);
    auto *helpBtn = makeButton(tr("Help"), tr("Documentation"), openDocumentation);
    setWelcomeIcon(helpBtn, UI::Glyph::Help);
    topLay->addWidget(helpBtn);
    root->addWidget(topBar);

    auto *scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setStyleSheet("QScrollArea { background:transparent; border:none; }");
    scroll->viewport()->setAutoFillBackground(false);

    auto *scrollHost = new QWidget;
    auto *scrollLayout = new QHBoxLayout(scrollHost);
    scrollLayout->setContentsMargins(kWelcomeGutter, 22, kWelcomeGutter, 18);
    auto *body = new QWidget;
    body->setMaximumWidth(kWelcomeWidth);
    scrollLayout->addStretch(1);
    scrollLayout->addWidget(body, 100);
    scrollLayout->addStretch(1);

    auto *hostLay = new QVBoxLayout(body);
    hostLay->setContentsMargins(0, 0, 0, 0);
    hostLay->setSpacing(0);

    auto addSectionDivider = [](QVBoxLayout *layout, int spaceAbove, int spaceBelow) {
        layout->addSpacing(spaceAbove);
        auto *divider = new QFrame;
        divider->setFixedHeight(1);
        divider->setStyleSheet(QString("background:%1; border:none;").arg(Theme::border()));
        layout->addWidget(divider);
        layout->addSpacing(spaceBelow);
    };

    auto makeHeading = [](const QString &text) {
        auto *label = new QLabel(text);
        label->setStyleSheet(QString(
            "color:%1; background:transparent; font-size:13pt; font-weight:600;")
            .arg(Theme::textBright()));
        return label;
    };

    auto *banner = new WelcomeBanner;
    banner->setMinimumHeight(252);
    auto *bannerLayout = new QHBoxLayout(banner);
    bannerLayout->setContentsMargins(26, 18, 22, 18);
    auto *launchPane = new QWidget(banner);
    launchPane->setMaximumWidth(386);
    launchPane->setStyleSheet("background:transparent;");
    bannerLayout->addWidget(launchPane, 1);
    bannerLayout->addStretch(1);

    auto *heroLayout = new QVBoxLayout(launchPane);
    heroLayout->setContentsMargins(0, 0, 0, 0);
    heroLayout->setSpacing(7);
    heroLayout->setAlignment(Qt::AlignVCenter);

    auto *title = new QLabel(tr("ECU Calibration"));
    title->setStyleSheet("color:#eef7f5; background:transparent;");
    title->setFont(UI::uiFont(28, QFont::DemiBold));
    heroLayout->addWidget(title);

    auto *subtitle = new QLabel(tr("Inspect ROM files, review calibration maps, and compare versions."));
    subtitle->setWordWrap(true);
    subtitle->setMaximumWidth(345);
    subtitle->setStyleSheet("color:#b9cbca; background:transparent; font-size:11pt;");
    heroLayout->addWidget(subtitle);
    heroLayout->addSpacing(12);

    auto *heroActions = new QHBoxLayout;
    heroActions->setSpacing(8);
    const auto newProject = [this]() { actNewProject(); };
    auto *newButton = makeButton(tr("New Project…"),
        tr("Start a project from a ROM file read from the ECU."), newProject);
    newButton->setStyleSheet(
        "QPushButton { background:#7bd5c3; color:#10201f; border:1px solid #7bd5c3;"
        " border-radius:6px; padding:8px 16px; font-size:10pt; font-weight:600; }"
        "QPushButton:hover { background:#bceedd; }"
        "QPushButton:focus { border-color:white; }"
        "QPushButton:pressed { background:#72b9aa; }");
    newButton->setMinimumHeight(38);
    newButton->setIcon(UI::icon(UI::Glyph::NewFile, QColor("#10201f"), 17));
    heroActions->addWidget(newButton, 1);

    auto *openButton = makeButton(tr("Open Project…"),
        tr("Continue working on a saved RX14 project."), [this]() { actOpenProject(); });
    openButton->setStyleSheet(
        "QPushButton { background:#19282b; color:#eef7f5; border:1px solid #607476;"
        " border-radius:6px; padding:8px 16px; font-size:10pt; }"
        "QPushButton:hover, QPushButton:focus { background:#2a4040; border-color:#98e1ce; }"
        "QPushButton:pressed { background:#34494a; }");
    openButton->setMinimumHeight(38);
    openButton->setIcon(UI::icon(UI::Glyph::FolderOpen, QColor("#eef7f5"), 17));
    heroActions->addWidget(openButton, 1);
    heroLayout->addLayout(heroActions);
    heroLayout->addSpacing(6);

    auto *dropZone = makeButton(tr("Drop a ROM or click to start importing"),
        tr("ROM is the program and calibration data read from the ECU."), newProject);
    dropZone->setObjectName("welcomeDropZone");
    dropZone->setIcon(UI::icon(UI::Glyph::Import, QColor("#e8f3f0"), 17));
    dropZone->setMinimumHeight(46);
    dropZone->setStyleSheet(
        "QPushButton { background:#18282d; color:#e8f3f0; border:1px dashed #769193;"
        " border-radius:7px; padding:7px 12px; text-align:left; font-weight:600; }"
        "QPushButton:hover, QPushButton:focus { background:#20383b; border-color:#a4e3d3; }"
        "QPushButton:pressed { background:#28484a; }");
    heroLayout->addWidget(dropZone);
    auto *formats = new QLabel(tr("Supported: .hex .bin .rom .ori .s19 .mpc"));
    formats->setWordWrap(true);
    formats->setStyleSheet("color:#b1c3c3; background:transparent; font-size:9pt;");
    heroLayout->addWidget(formats);
    hostLay->addWidget(banner);
    hostLay->addSpacing(10);

    auto *startHint = new QLabel(tr("ECU is the vehicle’s electronic control unit. A ROM is the program and calibration data read from it."));
    startHint->setWordWrap(true);
    startHint->setStyleSheet(QString("color:%1; background:transparent; font-size:10pt;")
                             .arg(Theme::textPrimary()));
    hostLay->addWidget(startHint);

    hostLay->addSpacing(16);
    auto *dashboard = new QBoxLayout(QBoxLayout::LeftToRight);
    dashboard->setSpacing(kWelcomeColumnGap);

    auto *activityPane = UI::makeCard();
    auto *activityLayout = new QVBoxLayout(activityPane);
    activityLayout->setContentsMargins(14, 12, 14, 14);
    activityLayout->setSpacing(8);
    dashboard->addWidget(activityPane, 1, Qt::AlignTop);

    auto *quickPane = UI::makeCard();
    auto *quickLayout = new QVBoxLayout(quickPane);
    quickLayout->setContentsMargins(14, 12, 14, 14);
    quickLayout->setSpacing(8);
    quickLayout->addWidget(makeHeading(tr("Quick Actions")));
    auto *quickGrid = new QGridLayout;
    quickGrid->setSpacing(6);
    quickLayout->addLayout(quickGrid);
    dashboard->addWidget(quickPane, 0, Qt::AlignTop);
    hostLay->addLayout(dashboard);

    const QVector<QPushButton *> quickButtons{
        makeButton(tr("Project Manager"), tr("Browse and manage your saved projects."),
                   [this]() { actProjectManager(); }),
        makeButton(tr("Find a Command"), tr("Search for a menu command or tool by name."),
                   [this]() { actShowCommandPalette(); }),
        makeButton(tr("About"), tr("About"), [this]() { AboutDialog dlg(this); dlg.exec(); })
    };
    const UI::Glyph quickIcons[]{UI::Glyph::Library, UI::Glyph::Search, UI::Glyph::Info};
    for (qsizetype i = 0; i < quickButtons.size(); ++i) {
        setWelcomeIcon(quickButtons[i], quickIcons[i]);
        quickButtons[i]->setMinimumHeight(31);
    }
    auto reflowDashboard = [dashboard, banner, title, quickPane, quickButtons, quickGrid,
                            wide = -1, compact = -1](int width) mutable {
        const bool compactHero = width < 920;
        if (compact != compactHero) {
            compact = compactHero;
            banner->setMinimumHeight(compactHero ? 244 : 268);
            title->setFont(UI::uiFont(compactHero ? 27 : 31, QFont::DemiBold));
        }
        const bool sideBySide = width >= kWelcomeWideViewport;
        if (wide == sideBySide) return;
        wide = sideBySide;
        dashboard->setDirection(sideBySide ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom);
        quickPane->setMinimumWidth(sideBySide ? kWelcomeRailWidth : 0);
        quickPane->setMaximumWidth(sideBySide ? kWelcomeRailWidth : QWIDGETSIZE_MAX);
        const int columns = sideBySide ? 1 : 2;
        for (auto *button : quickButtons) quickGrid->removeWidget(button);
        for (int index = 0; index < quickButtons.size(); ++index)
            quickGrid->addWidget(quickButtons[index], index / columns, index % columns);
    };
    reflowDashboard(scroll->viewport()->width());
    scroll->viewport()->installEventFilter(
        new WelcomeResizeFilter(scroll->viewport(), std::move(reflowDashboard)));

    // ── 3. Recent projects (always rendered; empty state if no entries) ────
    const auto entries = ProjectRegistry::instance().entries();
    if (!entries.isEmpty()) {
        auto *recentHdrWrap = new QWidget();
        recentHdrWrap->setAttribute(Qt::WA_TranslucentBackground);
        auto *hdrLay = new QHBoxLayout(recentHdrWrap);
        hdrLay->setContentsMargins(0, 0, 0, 0);
        hdrLay->setSpacing(0);

        hdrLay->addWidget(makeHeading(tr("Recent projects")));
        hdrLay->addStretch(1);
        hdrLay->addWidget(makeButton(tr("View all  \u2192"), tr("Project Manager"),
                                    [this]() { actProjectManager(); }));
        activityLayout->addWidget(recentHdrWrap);
        activityLayout->addSpacing(3);

        // Sort + cap to last 12
        QVector<ProjectEntry> sorted = entries;
        std::sort(sorted.begin(), sorted.end(),
                  [](const ProjectEntry &a, const ProjectEntry &b) {
                      return a.changedAt > b.changedAt;
                  });
        if (sorted.size() > 12) sorted.resize(12);

        // Relative-time formatter (today / yesterday / N days/weeks/months ago)
        auto relativeTime = [this](const QDateTime &when) -> QString {
            if (!when.isValid()) return QString();
            const qint64 secs = when.secsTo(QDateTime::currentDateTime());
            const qint64 days = secs / 86400;
            if (days <= 0) return tr("today");
            if (days == 1) return tr("yesterday");
            if (days < 7) return tr("%n days ago", "", int(days));
            if (days < 30) {
                const int w = int(days / 7);
                return tr("%n weeks ago", "", w);
            }
            const int m = int(days / 30);
            return tr("%n months ago", "", m);
        };

        auto makeRow = [](const QString &name, const QString &vehicle, const QString &file,
                          const QString &time, QWidget *parent) {
            auto *layout = new QHBoxLayout(parent);
            layout->setContentsMargins(10, 0, 10, 0);
            layout->setSpacing(10);
            auto *nameLabel = new RecentProjectLabel(name, parent);
            nameLabel->setFont(UI::uiFont(10, QFont::DemiBold));
            layout->addWidget(nameLabel, 6);
            layout->addWidget(new RecentProjectLabel(vehicle, parent), 4);
            auto *fileLabel = new RecentProjectLabel(file, parent);
            fileLabel->setObjectName(QStringLiteral("welcomeRecentFile"));
            layout->addWidget(fileLabel, 3);
            auto *modified = new QLabel(time, parent);
            modified->setAttribute(Qt::WA_TransparentForMouseEvents);
            modified->setMinimumWidth(modified->fontMetrics().horizontalAdvance(time) + Theme::spaceS);
            modified->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
            layout->addWidget(modified);
        };

        auto *tableHeader = new QWidget(activityPane);
        tableHeader->setObjectName("recentProjectHeader");
        tableHeader->setFixedHeight(28);
        makeRow(tr("Project"), tr("Vehicle / ECU"), tr("File"), tr("Last modified"), tableHeader);
        activityLayout->addWidget(tableHeader);

        for (const auto &entry : sorted) {
            const QFileInfo fileInfo(entry.path);
            const QString fileName = fileInfo.fileName();
            const QString name = entry.name.isEmpty() ? fileName : entry.name;
            auto *row = new QPushButton(activityPane);
            row->setObjectName("recentProjectRow");
            row->setCursor(Qt::PointingHandCursor);
            row->setMinimumHeight(34);
            row->setAccessibleName(name);
            QStringList vehicleParts;
            if (!entry.brand.isEmpty()) vehicleParts << entry.brand;
            if (!entry.model.isEmpty()) vehicleParts << entry.model;
            if (!entry.ecuType.isEmpty()) vehicleParts << entry.ecuType;
            const QString vehicle = vehicleParts.join(QStringLiteral(" · "));
            const QDateTime modified = entry.changedAt.isValid() ? entry.changedAt : fileInfo.lastModified();
            QStringList rowDetails{name, entry.path};
            if (!vehicle.isEmpty()) rowDetails.append(vehicle);
            if (modified.isValid()) rowDetails.append(QLocale().toString(modified.toLocalTime(), QLocale::ShortFormat));
            row->setToolTip(rowDetails.join(QLatin1Char('\n')));
            row->setAccessibleDescription(rowDetails.mid(1).join(QStringLiteral(" · ")));
            makeRow(name, vehicle, fileName, relativeTime(modified), row);

            connect(row, &QPushButton::clicked, this, [this, path = entry.path]() {
                if (path.isEmpty()) return;
                QString error;
                if (!openProjectFile(path, &error)) reportProjectOpenFailure(path, error);
            });
            activityLayout->addWidget(row);
        }
        const auto showFiles = [activityPane](int width) {
            for (auto *file : activityPane->findChildren<QLabel *>(QStringLiteral("welcomeRecentFile")))
                file->setVisible(width >= 660);
        };
        activityPane->installEventFilter(new WelcomeResizeFilter(activityPane, showFiles));
        showFiles(activityPane->width());
    } else {
        activityLayout->addWidget(makeHeading(tr("Recent projects")));
        activityLayout->addSpacing(8);
        auto *empty = new QLabel(tr("No projects yet \u2014 drop a ROM above to begin."));
        empty->setWordWrap(true);
        empty->setStyleSheet(QString("color:%1; background:transparent;")
                             .arg(Theme::textMuted()));
        activityLayout->addWidget(empty);
    }

    // ── 4. Recent Maps chip strip (only when ≥1 entry) ─────────────────────
    if (!m_recentMaps.isEmpty()) {
        addSectionDivider(activityLayout, 12, 8);

        activityLayout->addWidget(makeHeading(tr("Recent maps")));
        activityLayout->addSpacing(8);

        auto *chipsHost = new QWidget();
        chipsHost->setAttribute(Qt::WA_TranslucentBackground);
        chipsHost->setMaximumWidth(640);
        auto *chipsLay = new QHBoxLayout(chipsHost);
        chipsLay->setContentsMargins(0, 0, 0, 0);
        chipsLay->setSpacing(8);
        chipsLay->setAlignment(Qt::AlignLeft);

        const int kMaxChips = 5;
        int added = 0;
        for (const auto &entry : m_recentMaps) {
            if (added >= kMaxChips) break;
            Project *proj = entry.first;
            const QString name = entry.second;
            if (!proj || !m_projects.contains(proj)) continue;

            QString shown = name;
            if (shown.size() > 14)
                shown = shown.left(13) + QStringLiteral("\u2026");

            auto *chip = new QFrame();
            chip->setCursor(Qt::PointingHandCursor);
            chip->setAttribute(Qt::WA_Hover, true);
            chip->setFixedHeight(32);
            chip->setMinimumWidth(104);
            chip->setStyleSheet(QString(
                "QFrame {"
                "  background:%1; border:1px solid %2; border-radius:16px;"
                "}"
                "QFrame:hover {"
                "  background:%4; border:1px solid %3;"
                "}").arg(Theme::bgCard(), Theme::border(), Theme::primary(), Theme::bgHover()));
            chip->setToolTip(name + QStringLiteral("  \u2014  ")
                             + proj->displayName());

            auto *cl = new QHBoxLayout(chip);
            cl->setContentsMargins(12, 0, 14, 0);
            cl->setSpacing(6);
            cl->setAlignment(Qt::AlignVCenter);

            auto *mapIcon = new QLabel(chip);
            mapIcon->setAttribute(Qt::WA_TransparentForMouseEvents);
            mapIcon->setStyleSheet(QStringLiteral("background:transparent;border:none;"));
            mapIcon->setPixmap(UI::icon(UI::Glyph::Table, QColor(Theme::accent()), 14)
                .pixmap(QSize(14, 14), devicePixelRatioF()));
            cl->addWidget(mapIcon);

            auto *tl = new QLabel(shown);
            tl->setAttribute(Qt::WA_TransparentForMouseEvents);
            {
                QFont f = tl->font();
                f.setPointSize(11);
                f.setWeight(QFont::DemiBold);
                tl->setFont(f);
            }
            tl->setStyleSheet(QString("color:%1; background:transparent;")
                              .arg(Theme::textBright()));
            cl->addWidget(tl);

            chip->installEventFilter(new WelcomeClickRelay(chip,
                [this, proj, name]() {
                    if (!m_projects.contains(proj)) return;
                    for (const auto &m : proj->maps) {
                        if (m.name == name) {
                            onMapActivated(m, proj);
                            return;
                        }
                    }
                    for (const auto &m : proj->autoDetectedMaps) {
                        if (m.name == name) {
                            onMapActivated(m, proj);
                            return;
                        }
                    }
                }));

            chipsLay->addWidget(chip);
            ++added;
        }

        if (added > 0) {
            activityLayout->addWidget(chipsHost);
        } else {
            // All recent-map entries pointed at unloaded projects; hide host
            chipsHost->deleteLater();
        }
    }

    activityLayout->addStretch(1);

    // ── 5. Footer (single muted line, always shown) ────────────────────────
    hostLay->addSpacing(28);
    hostLay->addStretch(1);
    hostLay->addSpacing(12);
    auto *footer = new QLabel(
        tr("CT14 Garage \u00B7 Bangkok, Thailand \u00B7 \u00A9 2026"));
    footer->setAlignment(Qt::AlignLeft);
    footer->setAttribute(Qt::WA_TranslucentBackground);
    {
        QFont f = footer->font();
        f.setPointSize(8);
        footer->setFont(f);
    }
    footer->setStyleSheet(QString("color:%1; background:transparent;")
                          .arg(Theme::textDim()));
    hostLay->addWidget(footer);
    hostLay->addSpacing(12);

    scroll->setWidget(scrollHost);
    root->addWidget(scroll, 1);
}

void MainWindow::refreshProjectTree()
{
    // Debounced entry point: collapse bursts of calls into one rebuild.
    if (m_treeRefreshTimer) m_treeRefreshTimer->start();
    else refreshProjectTreeNow();
    updateCentralPage();
}

void MainWindow::updateCentralPage()
{
    if (!m_centralStack) return;
    const bool hasProjects = !m_projects.isEmpty();
    m_centralStack->setCurrentIndex(hasProjects ? 1 : 0);
    if (m_formatToolbar) m_formatToolbar->setVisible(hasProjects);
    updateTrainingGuide();
}

void MainWindow::refreshProjectTreeNow()
{
    QElapsedTimer __rpt; __rpt.start();
    qCInfo(catFind) << "refreshProjectTreeNow start; projects="
                    << m_projects.size();
    // ── Save expand-state for EVERY level of the tree, not just two
    // levels.  Old code captured only top-level groups + their direct
    // children, so deeper A2L sub-groups (Engine → Fuel → Injection → …)
    // collapsed on every dataChanged() emit.  We now key by the full path
    // ("Project / My maps / Engine / Fuel" etc.) so every previously open
    // node is restored exactly where it was.
    //
    // Backwards-compatibility: still emit the legacy sentinel-keys so the
    // existing `expandedGroups.contains("__linkedroms__")` and
    // `contains(g.name)` checks below keep working.
    QSet<QString> expandedGroups;
    QSet<QString> expandedPaths;
    QString       currentPath;          // re-select this item after rebuild

    auto pathOf = [](QTreeWidgetItem *it) {
        QStringList segs;
        for (auto *p = it; p; p = p->parent())
            segs.prepend(p->text(0));
        return segs.join(QStringLiteral(" / "));
    };
    std::function<void(QTreeWidgetItem*)> collectExpanded;
    collectExpanded = [&](QTreeWidgetItem *it) {
        if (it->isExpanded())
            expandedPaths.insert(pathOf(it));
        for (int k = 0; k < it->childCount(); ++k)
            collectExpanded(it->child(k));
    };
    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i) {
        auto *proj = m_projectTree->topLevelItem(i);
        collectExpanded(proj);
        // Legacy keys
        for (int j = 0; j < proj->childCount(); ++j) {
            auto *child = proj->child(j);
            if (!child->isExpanded()) continue;
            const QString txt = child->text(0);
            if (txt.startsWith(tr("Linked ROMs")))
                expandedGroups.insert("__linkedroms__");
            else if (txt.startsWith(tr("Versions")))
                expandedGroups.insert("__versions__");
            for (int k = 0; k < child->childCount(); ++k) {
                auto *grp = child->child(k);
                if (grp->isExpanded())
                    expandedGroups.insert(grp->text(0).section("  ", 0, 0));
            }
        }
    }
    if (auto *cur = m_projectTree->currentItem())
        currentPath = pathOf(cur);

    // Rebuilding restores the current item.  Suppress currentItemChanged so
    // that restoration cannot be mistaken for a user map-navigation event.
    const QSignalBlocker treeSignalBlocker(m_projectTree);
    m_projectTree->setUpdatesEnabled(false);
    m_projectTree->clear();
    m_mapTreeItems.clear();

    const int headerSize = m_treeFontSize;
    const int leafSize   = m_treeFontSize;

    const QFont leafFont = UI::uiFont(leafSize);
    const QFont boldFont = UI::uiFont(headerSize, QFont::DemiBold);
    const QFont monoFont = UI::fixedFont(qMax(7, leafSize - 1));
    m_projectTree->setFont(leafFont);

    QHash<int, QIcon> icons;
    const auto setIcon = [&icons](QTreeWidgetItem *item, UI::Glyph glyph) {
        setTreeGlyph(item, glyph, cachedTreeIcon(icons, glyph));
    };
    const auto setFolderIcon = [&setIcon](QTreeWidgetItem *item) {
        setIcon(item, item->isExpanded() ? UI::Glyph::FolderOpen : UI::Glyph::Folder);
    };

    // Render "My maps (N)" tree for any Project under the given tree item.
    // Shared by top-level projects AND sub-projects (multi-Version .ols
    // imports), so the 6000+ maps that live on each child are visible in
    // the tree without having to open every document dock manually.
    auto renderMapsFor = [&](Project *p, QTreeWidgetItem *under) {
        if (!p || !under) return;
        const bool isLargeProject = p->maps.size() > 5000;
        const bool forceExpandAll = m_expandAllOnNextBuild.contains(p)
                                    && !isLargeProject;

        auto addLeaf = [&](QTreeWidgetItem *parentItem, const MapInfo &m) {
            // mapHasChanges is a single memcmp on map bytes — keep it
            // active even on huge projects (6000+ maps × ~256 bytes ≈ 1.5 MB
            // total memcmp, ~few ms).  Without it, the "modified" highlight
            // and the filter-modified button silently fail on big OLS-imported
            // ROMs (the original ~5000-map gate hid this).
            const bool changed = mapHasChanges(p, m);
            const bool starred = isProjectMapStarred(*p, m);
            auto *mi = new QTreeWidgetItem(parentItem);
            const auto glyph = m.type == "MAP" ? UI::Glyph::Table
                             : m.type == "CURVE" ? UI::Glyph::Curve
                             : m.type == "VAL_BLK" ? UI::Glyph::Block : UI::Glyph::Value;
            setIcon(mi, glyph);
            const TranslationResult *tx = m_translations.contains(m.name)
                                          ? &m_translations[m.name] : nullptr;
            // Prefer the normalized technical ID when available. Until the parser
            // enhancement is merged, imported KP maps expose the named ID as kpIdName.
            // Keep the legacy identifier and map name as compatibility fallbacks.
            QString mapIdentifier = m.getSideProp(QStringLiteral("kpTechnicalId")).toString();
            if (mapIdentifier.isEmpty())
                mapIdentifier = m.getSideProp(QStringLiteral("kpIdName")).toString();
            if (mapIdentifier.isEmpty())
                mapIdentifier = m.getSideProp(QStringLiteral("kpMapIdentifier")).toString();
            if (mapIdentifier.isEmpty())
                mapIdentifier = m.name;
            QString displayName = m.name;
            if (AppConfig::instance().showLongMapNames
                && !m.description.isEmpty() && m.description != m.name)
                displayName += "  " + m.description;
            if (changed)                displayName.prepend("\u25cf ");
            if (!m.userNotes.isEmpty()) displayName.prepend("\u270e ");
            if (starred)                displayName.prepend("\u2605 ");
            mi->setText(0, displayName);
            // Keep an unadorned label so the open/active editor marker can
            // be applied and removed without disturbing modified/star/note
            // prefixes or translated names.
            mi->setData(0, Qt::UserRole + 15, displayName);
            mi->setText(1, QStringLiteral("0x%1")
                .arg(m.address, 8, 16, QChar('0')).toUpper());
            mi->setText(2, mapIdentifier);
            mi->setText(3, m.type);
            mi->setText(4, QStringLiteral("%1x%2")
                .arg(m.dimensions.x).arg(m.dimensions.y));
            mi->setFont(0, leafFont);
            mi->setFont(1, monoFont);
            mi->setTextAlignment(4, Qt::AlignRight | Qt::AlignVCenter);
            QColor mapColor;
            if (starred)
                mapColor = changed ? QColor("#ff7b72") : QColor("#d4a017");
            else if (changed)
                mapColor = QColor("#ff7b72");
            else if (!m.userNotes.isEmpty())
                mapColor = QColor("#d29a22");
            else if (!tx)
                mapColor = QColor(AppConfig::instance().colors.uiTextDim);
            if (mapColor.isValid()) {
                for (int column = 0; column < mi->columnCount(); ++column)
                    mi->setForeground(column, mapColor);
            }
            mi->setData(0, Qt::UserRole + 3, changed);
            mi->setData(0, Qt::UserRole + 1,
                        QVariant::fromValue(static_cast<void *>(p)));
            mi->setData(0, Qt::UserRole + 2, QVariant::fromValue(m));
            m_mapTreeItems.insert(mapTreeKey(p, m), mi);
        };

        const bool hasFolderPaths = std::any_of(
            p->maps.cbegin(), p->maps.cend(),
            [](const MapInfo &m) { return !m.folderPath.isEmpty(); });
        const int unfiledMapCount = std::count_if(
            p->maps.cbegin(), p->maps.cend(),
            [](const MapInfo &m) { return m.folderPath.isEmpty(); });

        // My maps is always present at the project root. Imported folder
        // paths are its siblings; only maps without a folder live inside it.
        auto *myMaps = new QTreeWidgetItem(under);
        const int mapCount = hasFolderPaths ? unfiledMapCount : p->maps.size();
        myMaps->setText(0, tr("My maps  (%1)").arg(mapCount));
        myMaps->setData(0, kTreeFolderRole, true);
        myMaps->setFont(0, boldFont);
        myMaps->setForeground(0, QColor("" + AppConfig::instance().colors.uiText.name() + ""));
        myMaps->setExpanded(!isLargeProject);
        setFolderIcon(myMaps);
        myMaps->setFlags(myMaps->flags() & ~Qt::ItemIsSelectable);

        // ── Auto-detected maps (overlay layer while no A2L is imported) ──
        // Rendered as a SEPARATE sibling group so the user can tell real
        // maps from scan-suggested ones. Same addLeaf() wiring so clicks
        // open the overlay and the left-panel counts stay accurate.
        if (p->maps.isEmpty() && !p->autoDetectedMaps.isEmpty()
            && !p->hideAutoDetectedMaps) {
            auto *autoGroup = new QTreeWidgetItem(under);
            autoGroup->setText(0, tr("Auto-detected  (%1)")
                                      .arg(p->autoDetectedMaps.size()));
            autoGroup->setData(0, kTreeFolderRole, true);
            autoGroup->setFont(0, boldFont);
            autoGroup->setForeground(0, QColor("#d29922"));   // amber
            autoGroup->setExpanded(!isLargeProject);
            setFolderIcon(autoGroup);
            autoGroup->setFlags(autoGroup->flags() & ~Qt::ItemIsSelectable);
            for (const auto &m : p->autoDetectedMaps) addLeaf(autoGroup, m);
        }

        if (hasFolderPaths) {
            // KP schema-750 stores the actual folder path on every
            // map.  It takes precedence over Project::groups, which may be
            // legacy A2L data or the former name-prefix heuristic.  Render it
            // directly so nesting and identically named maps are preserved.
            QHash<QString, QTreeWidgetItem *> folderNodes;
            std::function<QTreeWidgetItem *(const QString &)> folderFor =
                [&](const QString &path) -> QTreeWidgetItem * {
                if (path.isEmpty()) return myMaps;
                if (auto it = folderNodes.constFind(path); it != folderNodes.cend())
                    return it.value();
                const int slash = path.lastIndexOf(QLatin1Char('/'));
                const QString parentPath = slash < 0 ? QString() : path.left(slash);
                const QString name = slash < 0 ? path : path.mid(slash + 1);
                auto *node = new QTreeWidgetItem(
                    parentPath.isEmpty() ? under : folderFor(parentPath));
                node->setText(0, name);
                node->setData(0, kTreeFolderRole, true);
                node->setToolTip(0, tr("Folder — use the arrow to expand or collapse"));
                node->setFont(0, boldFont);
                node->setExpanded(forceExpandAll || !isLargeProject);
                setFolderIcon(node);
                node->setFlags(node->flags() & ~Qt::ItemIsSelectable);
                folderNodes.insert(path, node);
                return node;
            };

            QVector<int> order(p->maps.size());
            std::iota(order.begin(), order.end(), 0);
            std::sort(order.begin(), order.end(), [p](int a, int b) {
                const MapInfo &ma = p->maps[a], &mb = p->maps[b];
                return ma.folderPath == mb.folderPath
                    ? ma.address < mb.address : ma.folderPath < mb.folderPath;
            });
            for (int i : order)
                addLeaf(folderFor(p->maps[i].folderPath), p->maps[i]);

            // A folder count represents every map below it, not merely its
            // direct children, making nested folders useful at a glance.
            std::function<int(QTreeWidgetItem *)> countMaps =
                [&](QTreeWidgetItem *node) -> int {
                int count = 0;
                for (int child = 0; child < node->childCount(); ++child) {
                    QTreeWidgetItem *item = node->child(child);
                    if (item->data(0, Qt::UserRole + 2).isValid()) ++count;
                    else count += countMaps(item);
                }
                return count;
            };
            for (auto it = folderNodes.cbegin(); it != folderNodes.cend(); ++it) {
                QTreeWidgetItem *node = it.value();
                node->setText(0, QStringLiteral("%1  (%2)")
                    .arg(node->text(0)).arg(countMaps(node)));
            }
        } else if (p->groups.isEmpty()) {
            for (const auto &m : p->maps) addLeaf(myMaps, m);
        } else {
            QMultiHash<QString, int> lookup;
            lookup.reserve(p->maps.size());
            for (int mi = 0; mi < p->maps.size(); mi++)
                lookup.insert(p->maps[mi].name, mi);
            for (const auto &g : p->groups) {
                auto *gi = new QTreeWidgetItem(myMaps);
                gi->setText(0, g.name + QString("  (%1)").arg(g.characteristics.size()));
                gi->setData(0, kTreeFolderRole, true);
                gi->setFont(0, boldFont);
                gi->setExpanded(forceExpandAll || expandedGroups.contains(g.name));
                setFolderIcon(gi);
                gi->setFlags(gi->flags() & ~Qt::ItemIsSelectable);
                QSet<int> rendered;
                for (const auto &cn : g.characteristics) {
                    auto range = lookup.equal_range(cn);
                    for (auto it = range.first; it != range.second; ++it)
                        if (!rendered.contains(it.value())) {
                            rendered.insert(it.value());
                            addLeaf(gi, p->maps[it.value()]);
                        }
                }
            }
        }
    };

    for (auto *project : m_projects) {
        // ── Project root ──────────────────────────────────────────────
        auto *projItem = new QTreeWidgetItem(m_projectTree);
        {
            // ── Status badge (color-blind safe: glyph + tooltip) ─────
            // Priority order: scanning > linked-reference > linked-child
            // > modified > saved.
            UI::Glyph badge = UI::Glyph::Check;
            QString badgeTip = tr("Saved");
            if (m_mapScanWatchers.contains(project)) {
                badge = UI::Glyph::Search;
                badgeTip = tr("Scanning\u2026");
            } else if (project->isLinkedRom && project->isLinkedReference) {
                badge = UI::Glyph::Target;
                badgeTip = tr("Linked-ROM reference (ORI)");
            } else if (project->isLinkedRom) {
                badge = UI::Glyph::Link;
                badgeTip = tr("Linked-ROM child");
            } else if (project->modified) {
                badge = UI::Glyph::Edit;
                badgeTip = tr("Modified");
            }
            setIcon(projItem, badge);

            QString rootLabel = project->listLabel() + "  " + fmtSize(project->currentData.size());
            if (project->isLinkedRom && project->isLinkedReference)
                rootLabel.prepend(QStringLiteral("[") + tr("ORI") + QStringLiteral("]  "));
            projItem->setText(0, rootLabel);

            // Full state line in tooltip — uses autosave state when relevant.
            QString fullTip = badgeTip;
            if (m_mapScanWatchers.contains(project)) {
                // already says "Scanning…"
            } else if (project->modified) {
                if (m_autoSaveTimer && m_autoSaveTimer->isActive()) {
                    const int ms = m_autoSaveTimer->remainingTime();
                    if (ms > 0)
                        fullTip = tr("Modified \u2014 autosave in %1s")
                                      .arg((ms + 999) / 1000);
                }
            } else if (m_lastAutoSaveTime.isValid()) {
                const qint64 secs = m_lastAutoSaveTime.secsTo(
                                        QDateTime::currentDateTime());
                if (secs < 5)
                    fullTip = tr("Saved");
                else if (secs < 60)
                    fullTip = tr("Saved \u00B7 %1s ago").arg(secs);
                else if (secs < 3600)
                    fullTip = tr("Saved \u00B7 %1m ago").arg(secs / 60);
                else
                    fullTip = tr("Saved \u00B7 %1h ago").arg(secs / 3600);
            }
            projItem->setToolTip(0, fullTip);
        }
        projItem->setData(0, Qt::UserRole,
                          QVariant::fromValue(static_cast<void *>(project)));
        projItem->setFont(0, boldFont);
        projItem->setForeground(0, project->isLinkedReference
                                    ? QColor("#3fb950") : QColor("" + AppConfig::instance().colors.uiAccent.lighter(140).name() + ""));
        projItem->setExpanded(true);

        // ECU info row
        if (!project->ecuType.isEmpty() || project->year > 0) {
            auto *ecuItem = new QTreeWidgetItem(projItem);
            QString ecuText = project->ecuType;
            if (project->year > 0) ecuText += "  " + QString::number(project->year);
            ecuItem->setText(0, ecuText);
            setIcon(ecuItem, UI::Glyph::Chip);
            QFont ef("Segoe UI", qMax(7, headerSize - 2)); ef.setItalic(true);
            ecuItem->setFont(0, ef);
            ecuItem->setForeground(0, QColor("" + AppConfig::instance().colors.uiTextDim.name() + ""));
            ecuItem->setFlags(ecuItem->flags() & ~Qt::ItemIsSelectable);
        }

        // Hexdump entry
        {
            auto *hexItem = new QTreeWidgetItem(projItem);
            hexItem->setText(0, tr("Hexdump  ") + fmtSize(project->currentData.size()));
            hexItem->setFont(0, UI::uiFont(qMax(7, headerSize - 2)));
            hexItem->setForeground(0, QColor("" + AppConfig::instance().colors.uiTextDim.name() + ""));
            setIcon(hexItem, UI::Glyph::Code);
            hexItem->setData(0, Qt::UserRole,
                             QVariant::fromValue(static_cast<void *>(project)));
        }


        // ── Linked ROMs ───────────────────────────────────────────────
        if (!project->linkedRoms.isEmpty()) {
            auto *linksItem = new QTreeWidgetItem(projItem);
            linksItem->setText(0, tr("Linked ROMs  (%1)").arg(project->linkedRoms.size()));
            setIcon(linksItem, UI::Glyph::Link);
            linksItem->setFont(0, boldFont);
            linksItem->setForeground(0, QColor("" + AppConfig::instance().colors.uiText.name() + ""));
            linksItem->setExpanded(expandedGroups.contains("__linkedroms__"));
            linksItem->setFlags(linksItem->flags() & ~Qt::ItemIsSelectable);
            for (const auto &lr : project->linkedRoms) {
                auto *lrItem = new QTreeWidgetItem(linksItem);
                QString lbl = lr.isReference
                    ? QString("[ORI]  ") + lr.label
                    : lr.label;
                lrItem->setText(0, lbl);
                lrItem->setFont(0, leafFont);
                lrItem->setForeground(0, lr.isReference
                    ? QColor("#3fb950")   // green for ORI
                    : QColor("" + AppConfig::instance().colors.uiText.name() + ""));
                setIcon(lrItem, lr.isReference ? UI::Glyph::Target : UI::Glyph::Link);
                lrItem->setFlags(lrItem->flags() & ~Qt::ItemIsSelectable);
            }
        }

        // ── Versions ──────────────────────────────────────────────────
        if (!project->versions.isEmpty()) {
            auto *versItem = new QTreeWidgetItem(projItem);
            versItem->setText(0, tr("Versions  (%1)").arg(project->versions.size()));
            setIcon(versItem, UI::Glyph::Snapshot);
            versItem->setFont(0, boldFont);
            versItem->setForeground(0, QColor("" + AppConfig::instance().colors.uiText.name() + ""));
            versItem->setExpanded(expandedGroups.contains("__versions__"));
            versItem->setFlags(versItem->flags() & ~Qt::ItemIsSelectable);
            for (int vi = 0; vi < project->versions.size(); ++vi) {
                const auto &v = project->versions[vi];
                auto *vItem = new QTreeWidgetItem(versItem);
                vItem->setText(0, v.name + "  "
                    + v.created.toString("dd/MM/yy HH:mm"));
                vItem->setFont(0, leafFont);
                vItem->setForeground(0, QColor("" + AppConfig::instance().colors.uiTextDim.name() + ""));
                setIcon(vItem, UI::Glyph::Clock);
                // Clickable: Qt::UserRole carries the Project*, UserRole+4
                // flags this as a ProjectVersion snapshot with its index
                // so onTreeItemClicked can call restoreVersion().
                vItem->setData(0, Qt::UserRole,
                               QVariant::fromValue(static_cast<void *>(project)));
                vItem->setData(0, Qt::UserRole + 4, vi);
            }
        }

        // ── My maps ───────────────────────────────────────────────────
        renderMapsFor(project, projItem);

        // ── Potential maps ────────────────────────────────────────────
        auto *potMaps = new QTreeWidgetItem(projItem);
        potMaps->setText(0, tr("Potential maps  (0)"));
        potMaps->setFont(0, boldFont);
        potMaps->setForeground(0, QColor("#7d8590"));
        potMaps->setExpanded(false);
        potMaps->setDisabled(true);
    }

    // ── Restore expand state for every previously-open node + the
    // previous selection (using the full-path key collected above).
    {
        std::function<void(QTreeWidgetItem*)> restore;
        restore = [&](QTreeWidgetItem *it) {
            const QString p = pathOf(it);
            if (expandedPaths.contains(p))
                it->setExpanded(true);
            for (int k = 0; k < it->childCount(); ++k)
                restore(it->child(k));
        };
        QTreeWidgetItem *toSelect = nullptr;
        std::function<QTreeWidgetItem*(QTreeWidgetItem*)> findSelected;
        findSelected = [&](QTreeWidgetItem *it) -> QTreeWidgetItem* {
            if (!currentPath.isEmpty() && pathOf(it) == currentPath) return it;
            for (int k = 0; k < it->childCount(); ++k) {
                if (auto *r = findSelected(it->child(k))) return r;
            }
            return nullptr;
        };
        for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i) {
            auto *top = m_projectTree->topLevelItem(i);
            restore(top);
            if (!toSelect) toSelect = findSelected(top);
        }
        if (toSelect) {
            m_projectTree->setCurrentItem(toSelect);
            m_projectTree->scrollToItem(toSelect, QAbstractItemView::PositionAtCenter);
        }
    }

    m_projectTree->setUpdatesEnabled(true);
    m_projectTree->doItemsLayout();                // recalc scroll range after bulk add
    updateMapTreeEditorAccents();
    applyTreeFilter();
    updateTrainingGuide();

    // Consume the auto-expand intent — only expand on the FIRST rebuild after
    // openProject(); subsequent rebuilds preserve whatever the user has done.
    m_expandAllOnNextBuild.clear();
    qCInfo(catFind) << "refreshProjectTreeNow done in" << __rpt.elapsed() << "ms";
}

void MainWindow::updateMapTreeEditorAccents()
{
    if (!m_projectTree) return;

    // Blend opaque tints so light and dark palettes keep readable name text.
    const auto &colors = AppConfig::instance().colors;
    const auto treeTint = [&colors](qreal amount) {
        const auto blend = [amount](qreal base, qreal accent) {
            return base + (accent - base) * amount;
        };
        return QColor::fromRgbF(
            blend(colors.treeBg.redF(), colors.uiAccent.redF()),
            blend(colors.treeBg.greenF(), colors.uiAccent.greenF()),
            blend(colors.treeBg.blueF(), colors.uiAccent.blueF()));
    };
    const QColor openTint = treeTint(0.14);
    const QColor activeTint = treeTint(0.32);

    for (auto it = m_mapTreeItems.cbegin(); it != m_mapTreeItems.cend(); ++it) {
        QTreeWidgetItem *item = it.value();
        if (!item) continue;
        const auto mapVar = item->data(0, Qt::UserRole + 2);
        auto *project = static_cast<Project *>(
            item->data(0, Qt::UserRole + 1).value<void *>());
        if (!project || !mapVar.isValid()) continue;

        const MapInfo map = mapVar.value<MapInfo>();
        bool isOpen = false;
        bool isActive = false;
        const MapEditorKey key = mapEditorKey(map);
        for (const auto &record : m_workspaceViews) {
            if (record.project != project
                || record.kind != WorkspaceViewRecord::Kind::MapEditor
                || !(record.mapKey == key) || !record.dock) {
                continue;
            }
            isOpen = true;
            isActive = record.dock == m_activeWorkspaceDock;
            break;
        }

        const QBrush tint = isActive ? QBrush(activeTint)
                            : isOpen ? QBrush(openTint) : QBrush();
        for (int column = 0; column < item->columnCount(); ++column)
            item->setBackground(column, tint);
        const QString baseLabel = item->data(0, Qt::UserRole + 15).toString();
        item->setText(0, baseLabel);
        item->setData(0, Qt::AccessibleDescriptionRole,
                      isActive ? tr("Active calibration map")
                               : isOpen ? tr("Open calibration map") : QString());
        QFont font = item->font(0);
        font.setBold(isActive);
        item->setFont(0, font);
        item->setData(0, Qt::UserRole + 14,
                      isActive ? 2 : isOpen ? 1 : 0);
    }
    m_projectTree->viewport()->update();
}

void MainWindow::applyTreeFilter()
{
    const QString txt      = m_filterEdit ? m_filterEdit->text() : QString();
    const bool changedOnly = m_filterChangedBtn && m_filterChangedBtn->isChecked();
    const bool noFilter    = txt.isEmpty() && !changedOnly && m_panelFilter == PanelFilter::All;

    // Fast path: no filter active → show everything, skip recursion
    if (noFilter) {
        for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i) {
            std::function<void(QTreeWidgetItem*)> showAll = [&](QTreeWidgetItem *it) {
                it->setHidden(false);
                for (int j = 0; j < it->childCount(); ++j)
                    showAll(it->child(j));
            };
            showAll(m_projectTree->topLevelItem(i));
        }
        return;
    }

    std::function<bool(QTreeWidgetItem *)> apply = [&](QTreeWidgetItem *it) -> bool {
        bool anyChildVisible = false;
        for (int i = 0; i < it->childCount(); ++i)
            anyChildVisible |= apply(it->child(i));

        // Leaf map items carry UserRole+2 (MapInfo) — non-map items (headers, etc.) always show
        bool isMapLeaf = it->data(0, Qt::UserRole + 2).isValid();
        if (!isMapLeaf) {
            it->setHidden(!anyChildVisible && it->childCount() > 0 && !noFilter);
            if (!noFilter && anyChildVisible) it->setExpanded(true);
            return anyChildVisible || noFilter;
        }

        // Fuzzy text matching: substring, separator-stripped, or subsequence
        bool textMatch = true;
        if (!txt.isEmpty()) {
            QString itemText;
            for (int column = 0; column < m_projectTree->columnCount(); ++column)
                itemText += QLatin1Char(' ') + it->text(column);
            itemText = itemText.toLower();
            QString queryLow = txt.toLower();
            if (itemText.contains(queryLow)) {
                textMatch = true;
            } else {
                // Strip separators and try again
                auto strip = [](const QString &s) {
                    QString n; n.reserve(s.size());
                    for (auto c : s)
                        if (c != '_' && c != '.' && c != '-' && c != ' ')
                            n.append(c);
                    return n;
                };
                QString itemNorm = strip(itemText);
                QString queryNorm = strip(queryLow);
                if (itemNorm.contains(queryNorm)) {
                    textMatch = true;
                } else {
                    textMatch = false;
                }
            }
        }
        bool changedMatch = !changedOnly || it->data(0, Qt::UserRole + 3).toBool();

        // Panel filter mode
        auto mapVar = it->data(0, Qt::UserRole + 2);
        auto m = mapVar.value<MapInfo>();
        auto *proj = static_cast<Project*>(it->data(0, Qt::UserRole + 1).value<void*>());
        const bool starred  = proj && isProjectMapStarred(*proj, m);
        const bool isRecent = m_recentMaps.contains({proj, m.name});
        bool modeMatch = true;
        switch (m_panelFilter) {
        case PanelFilter::Modified:  modeMatch = it->data(0, Qt::UserRole + 3).toBool(); break;
        case PanelFilter::Starred:   modeMatch = starred; break;
        case PanelFilter::Recent:    modeMatch = isRecent; break;
        case PanelFilter::TypeValue: modeMatch = m.type == "VALUE" || m.type == "VAL_BLK"; break;
        case PanelFilter::TypeCurve: modeMatch = m.type == "CURVE"; break;
        case PanelFilter::TypeMap:   modeMatch = m.type == "MAP"; break;
        default: modeMatch = true; break;
        }

        bool show = textMatch && changedMatch && modeMatch;

        it->setHidden(!show);
        return show;
    };

    for (int i = 0; i < m_projectTree->topLevelItemCount(); ++i)
        apply(m_projectTree->topLevelItem(i));
}

// ── File slots ─────────────────────────────────────────────────────────────────

void MainWindow::actProjectManager()
{
    showProjectManager();
}

void MainWindow::showProjectManager(const QString &selectedPath, const QString &error)
{
    ProjectManagerDialog dlg(this);
    dlg.selectProject(selectedPath);
    if (!error.isEmpty()) dlg.showProjectError(selectedPath, error);
    connect(&dlg, &ProjectManagerDialog::openProjectRequested,
            this, [this, &dlg](const QString &path) {
        QString error;
        if (openProjectFile(path, &error)) dlg.accept();
        else dlg.showProjectError(path, error);
    });
    connect(&dlg, &ProjectManagerDialog::recoveryRequested,
            this, [this, &dlg](const QString &path) {
        const auto *previous = activeProject();
        showRecoveryCopies(path);
        if (activeProject() != previous) dlg.accept();
    });
    connect(&dlg, &ProjectManagerDialog::newProjectRequested,
            this, &MainWindow::actNewProject);
    connect(&dlg, &ProjectManagerDialog::buildSimilarityIndexRequested,
            this, &MainWindow::actBuildSimilarityIndex);
    connect(&dlg, &ProjectManagerDialog::openOlsRequested,
            this, [this](const QString &path) {
        // Replicate actImportOlsProject minus the QFileDialog.
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            QMessageBox::critical(this, tr("Error"),
                tr("Cannot open file: %1").arg(path));
            return;
        }
        QByteArray fileData = f.readAll();
        f.close();
        ols::OlsImportResult result =
            ols::OlsImporter::importFromBytes(fileData);
        if (!result.error.isEmpty()) {
            QMessageBox::critical(this, tr("Import Error"), result.error);
            return;
        }
        QVector<Project*> projects =
            ols::buildProjectsFromOlsImport(result, path, this);
        if (projects.isEmpty()) {
            QMessageBox::critical(this, tr("Import Error"),
                tr("No Versions found in WinOLS file."));
            return;
        }
        for (Project *p : projects) {
            m_projects.append(p);
            openProject(p);
        }
        broadcastAvailableProjects();
        refreshProjectTree();
    });
    dlg.exec();
}

void MainWindow::actNewProject()
{
    QString directory;
    for (;;) {
        const QString path = QFileDialog::getOpenFileName(this, tr("Select ROM file"), directory,
            tr("ROM files (*.bin *.hex *.rom *.ori *.bbf *.mot *.s19 *.mpc);;All files (*)"));
        if (path.isEmpty()) return;
        if (auto *project = readNewRomProject(path)) {
            reviewRomImport(project);
            return;
        }
        directory = QFileInfo(path).absolutePath();
    }
}

Project *MainWindow::readNewRomProject(const QString &romPath)
{
    auto *project = new Project(this);
    project->createdAt = QDateTime::currentDateTime();
    project->createdBy = qEnvironmentVariable("USERNAME",
                             qEnvironmentVariable("USER", "Unknown"));
    if (loadROMIntoProject(project, romPath)) return project;
    delete project;
    return nullptr;
}

void MainWindow::reviewRomImport(Project *project)
{
    ProjectPropertiesDialog dlg(project, this);
    dlg.setWindowTitle(tr("New Project — Import"));
    if (dlg.exec() != QDialog::Accepted) {
        // User cancelled — kill the in-flight map auto-scan so we don't
        // burn CPU on a project that's about to be deleted.
        cancelMapScan(project);
        delete project;
        return;
    }

    const QDir directory(ProjectRegistry::defaultProjectDir());
    QDir().mkpath(directory.path());
    QString path = directory.filePath(suggestedProjectBasename(project) + ".rx14proj");
    const auto choosePath = [this](const QString &suggested) {
        return QFileDialog::getSaveFileName(this, tr("Save Project As"), suggested,
            tr("RX14 Projects (*.rx14proj);;All Files (*)"));
    };
    if (QFileInfo::exists(path)) {
        path = choosePath(path);
        if (path.isEmpty()) { cancelMapScan(project); delete project; return; }
    }

    for (;;) {
        QString error;
        if (project->saveAs(path, &error)) {
            ProjectRegistry::instance().registerProject(path, project);
            statusBar()->showMessage(tr("Project saved: ") + path);
            break;
        }
        const QString failure = tr("Could not save %1.\n%2").arg(QDir::toNativeSeparators(path), error);
        QMessageBox message(QMessageBox::Warning, tr("Save failed"), failure, QMessageBox::NoButton, this);
        message.setTextFormat(Qt::PlainText);
        message.setInformativeText(tr("The imported project is in memory. Retry, choose another location, or keep it open and save it later."));
        auto *retry = message.addButton(tr("Retry"), QMessageBox::ActionRole);
        auto *saveAs = message.addButton(tr("Save Project As"), QMessageBox::ActionRole);
        auto *keep = message.addButton(tr("Keep Open Without Saving"), QMessageBox::RejectRole);
        message.setDefaultButton(saveAs);
        message.setEscapeButton(keep);
        message.exec();
        if (message.clickedButton() == retry) continue;
        if (message.clickedButton() == saveAs) {
            const QString chosen = choosePath(path);
            if (!chosen.isEmpty()) {
                path = chosen;
                continue;
            }
        }
        project->modified = true;
        m_saveFailures.insert(project, failure);
        m_promptedFirstSave.insert(project);
        break;
    }

    openProject(project);
}

void MainWindow::actOpenProject()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Open RX14 Project"), {},
        tr("RX14 Projects (*.rx14proj);;All Files (*)"));
    if (path.isEmpty()) return;
    QString error;
    if (!openProjectFile(path, &error, true)) reportProjectOpenFailure(path, error);
}

bool MainWindow::openProjectFile(const QString &path, QString *error, bool registerInList)
{
    const QString canonicalPath = QFileInfo(path).canonicalFilePath();
    for (auto *project : m_projects) {
        if (!project) continue;
        if (project->filePath == path || (!canonicalPath.isEmpty()
            && QFileInfo(project->filePath).canonicalFilePath() == canonicalPath)) {
            openProject(project);
            return true;
        }
    }
    auto *project = Project::open(path, this, error);
    if (!project) return false;
    if (registerInList) ProjectRegistry::instance().registerProject(path, project);
    openProject(project);
    return true;
}

void MainWindow::reportProjectOpenFailure(const QString &path, const QString &error)
{
    const auto entries = ProjectRegistry::instance().entries();
    if (std::any_of(entries.cbegin(), entries.cend(), [&path](const ProjectEntry &e) { return e.path == path; })) {
        showProjectManager(path, error);
        return;
    }
    QMessageBox message(QMessageBox::Warning, tr("Open RX14 Project"), error, QMessageBox::Close, this);
    message.setTextFormat(Qt::PlainText);
    message.setInformativeText(QDir::toNativeSeparators(path));
    auto *recovery = message.addButton(tr("Recovery Copies"), QMessageBox::ActionRole);
    message.exec();
    if (message.clickedButton() == recovery) showRecoveryCopies(path);
}

void MainWindow::actSaveProject()
{
    saveProject(activeProject());
}

void MainWindow::actSaveProjectAs()
{
    saveProject(activeProject(), true);
}

bool MainWindow::saveProject(Project *project, bool saveAs, bool automatic)
{
    if (!project)
        return false;
    const QString previousPath = project->filePath;
    QString path = previousPath;
    if (saveAs || path.isEmpty()) {
        const QString defaultDir = previousPath.isEmpty()
            ? ProjectRegistry::defaultProjectDir() : QFileInfo(previousPath).absolutePath();
        QDir().mkpath(defaultDir);
        path = QFileDialog::getSaveFileName(this,
            automatic ? tr("Auto-save: choose a location for this project") : tr("Save Project As"),
            QDir(defaultDir).filePath(suggestedProjectBasename(project) + ".rx14proj"),
            tr("RX14 Projects (*.rx14proj);;All Files (*)"));
        if (path.isEmpty())
            return false;
    }
    const auto protectedPaths = m_recoverySourcePaths.value(project);
    if (!protectedPaths.isEmpty()) {
        const auto fileIdentity = [](const QString &file) {
            const QFileInfo info(file);
            const QString canonical = info.canonicalFilePath();
            return canonical.isEmpty() ? info.absoluteFilePath() : canonical;
        };
        const auto destination = fileIdentity(path);
        for (const auto &protectedPath : protectedPaths) {
            if (fileIdentity(protectedPath) == destination) {
                QMessageBox::warning(this, tr("Save Recovered Project"),
                    tr("Choose a different file name to preserve the original project and its recovery copy."));
                return false;
            }
        }
    }

    QString backupWarning;
    const QFileInfo destination(path);
    if (destination.isFile()) {
        const QString backupName = destination.completeBaseName().left(72) + QLatin1Char('-')
            + projectRecoveryKey(path) + QStringLiteral("-previous.rx14proj");
        const QDir recovery = projectRecoveryDirectory();
        if (!QDir().mkpath(recovery.path())
            || !Project::copyFileAtomically(path, recovery.filePath(backupName))) {
            backupWarning = tr("The project was saved, but its previous version could not be copied to recovery.");
        }
    }

    QString error;
    if (!project->saveAs(path, &error)) {
        bool recovered = false;
        if (project->modified)
            recovered = preservePendingProject(project);
        QString failure = tr("Could not save %1.\n%2").arg(QDir::toNativeSeparators(path), error);
        if (recovered)
            failure += QLatin1Char('\n') + tr("A recovery copy is available from the Project menu.");
        else if (project->modified)
            failure += QLatin1Char('\n') + tr("A recovery copy could not be written. Keep this project open to retain the changes.");
        m_saveFailures.insert(project, failure);
        updateAutoSaveStatus();
        if (!automatic) {
            QMessageBox message(QMessageBox::Critical, tr("Save failed"), failure, QMessageBox::Ok, this);
            message.setTextFormat(Qt::PlainText);
            auto *open = recovered ? message.addButton(tr("Recovery Copies"), QMessageBox::ActionRole) : nullptr;
            message.exec();
            if (open && message.clickedButton() == open)
                showRecoveryCopies(m_pendingRecoveryPaths.value(project));
        }
        return false;
    }

    if (path != previousPath) {
        for (auto *child : m_projects)
            if (child->isLinkedRom && child->parentProject == project)
                child->linkedToProjectPath = path;
        if (m_savepoints && m_savepoints->project() == project
            && !m_savepoints->all().isEmpty() && !m_savepoints->save()) {
            backupWarning = tr("The project was saved, but its tuning branches could not be copied to the new folder.");
        }
    }
    forgetPendingProject(project);
    if (auto *dock = projectDock(project))
        dock->setWindowTitle(project->fullTitle());
    ProjectRegistry::instance().registerProject(path, project);
    m_lastAutoSaveTime = QDateTime::currentDateTime();
    updateAutoSaveStatus();
    if (!backupWarning.isEmpty())
        statusBar()->showMessage(backupWarning, 8000);
    else if (!automatic)
        statusBar()->showMessage(tr("Project saved: ") + path);
    return true;
}

bool MainWindow::preservePendingProject(Project *project)
{
    const QDir recovery = projectRecoveryDirectory();
    if (!QDir().mkpath(recovery.path()))
        return false;
    QString path = m_pendingRecoveryPaths.value(project);
    if (path.isEmpty()) {
        QString fileName = suggestedProjectBasename(project).left(72);
        if (!project->filePath.isEmpty())
            fileName += QLatin1Char('-') + projectRecoveryKey(project->filePath);
        fileName += QLatin1Char('-') + QUuid::createUuid().toString(QUuid::WithoutBraces)
            + QStringLiteral("-unsaved.rx14proj");
        path = recovery.filePath(fileName);
    }
    if (!project->writeCopy(path))
        return false;
    m_pendingRecoveryPaths.insert(project, path);
    return true;
}

void MainWindow::forgetPendingProject(Project *project)
{
    const QString pending = m_pendingRecoveryPaths.take(project);
    if (!pending.isEmpty())
        QFile::remove(pending);
    m_saveFailures.remove(project);
    m_recoverySourcePaths.remove(project);
}

void MainWindow::openRecoveryCopy()
{
    showRecoveryCopies(m_pendingRecoveryPaths.value(activeProject()));
}

void MainWindow::showRecoveryCopies(const QString &preferredPath)
{
    QScopedValueRollback guard(m_pauseAutoSave, true);
    const QDir recovery = projectRecoveryDirectory();
    QHash<QString, ProjectEntry> projects;
    for (const auto &entry : ProjectRegistry::instance().entries())
        projects.insert(projectRecoveryKey(entry.path), entry);

    struct Copy {
        QFileInfo file;
        QString name;
        QString sourcePath;
        QString kind;
    };
    QVector<Copy> copies;
    const auto appendCopies = [&](const QString &filter, const QRegularExpression &pattern, const QString &kind) {
        const auto files = recovery.entryInfoList({filter}, QDir::Files, QDir::Time);
        for (const auto &file : files) {
            const auto match = pattern.match(file.completeBaseName());
            const auto project = projects.value(match.captured(2));
            const auto fromName = match.hasMatch() ? match.captured(1) : file.completeBaseName();
            copies.append({file, project.name.isEmpty() ? fromName : project.name, project.path, kind});
        }
    };
    appendCopies(QStringLiteral("*-unsaved.rx14proj"),
        QRegularExpression(QStringLiteral("\\A(.*?)(?:-([0-9a-f]{16}))?-[0-9a-f]{8}(?:-[0-9a-f]{4}){3}-[0-9a-f]{12}-unsaved\\z")),
        tr("Unsaved changes"));
    appendCopies(QStringLiteral("*-previous.rx14proj"),
        QRegularExpression(QStringLiteral("\\A(.*)-([0-9a-f]{16})-previous\\z")),
        tr("Previously saved version"));

    QDialog dialog(this);
    dialog.setObjectName(QStringLiteral("projectRecoveryDialog"));
    dialog.setWindowTitle(tr("Recovery Copies"));
    dialog.resize(740, 450);
    auto *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    layout->setSpacing(Theme::spaceM);
    layout->addWidget(UI::makeDialogIntro(dialog.windowTitle(),
        tr("Choose a copy to open as a new unsaved project. Use Save As to keep the recovered changes in a separate file."), &dialog));

    auto *table = new QTableWidget(copies.size(), 3, &dialog);
    table->setObjectName(QStringLiteral("projectRecoveryList"));
    table->setAccessibleName(tr("Available recovery copies"));
    table->setHorizontalHeaderLabels({tr("Project"), tr("Copy type"), tr("Copy time")});
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->hide();
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    int preferredRow = -1;
    for (int row = 0; row < copies.size(); ++row) {
        const auto &copy = copies.at(row);
        auto *name = new QTableWidgetItem(copy.name);
        name->setToolTip(copy.sourcePath.isEmpty() ? copy.file.fileName() : copy.sourcePath);
        table->setItem(row, 0, name);
        table->setItem(row, 1, new QTableWidgetItem(copy.kind));
        table->setItem(row, 2, new QTableWidgetItem(QLocale().toString(copy.file.lastModified(), QLocale::ShortFormat)));
        if (copy.file.absoluteFilePath() == preferredPath || (preferredRow < 0 && copy.sourcePath == preferredPath))
            preferredRow = row;
    }
    if (copies.isEmpty()) {
        table->hide();
        layout->addWidget(UI::makeHelpLabel(tr("No recovery copies are listed. Browse for a copy saved elsewhere."), &dialog));
        layout->addStretch();
    } else {
        layout->addWidget(table, 1);
    }

    auto *details = UI::makeHelpLabel({}, &dialog);
    details->setObjectName(QStringLiteral("projectRecoveryDetails"));
    details->setTextFormat(Qt::PlainText);
    details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    details->setVisible(!copies.isEmpty());
    layout->addWidget(details);
    auto *actions = new QHBoxLayout;
    auto *browse = UI::makeSecondaryButton(tr("Browse for a Copy…"), &dialog);
    browse->setObjectName(QStringLiteral("projectRecoveryBrowse"));
    actions->addWidget(browse);
    actions->addStretch();
    auto *close = UI::makeSecondaryButton(tr("Close"), &dialog);
    actions->addWidget(close);
    auto *open = UI::makePrimaryButton(tr("Open as Separate Project"), &dialog);
    open->setObjectName(QStringLiteral("projectRecoveryOpen"));
    actions->addWidget(open);
    layout->addLayout(actions);

    Project *project = nullptr;
    QStringList protectedPaths;
    const auto load = [&](const QString &path, const QString &source) {
        // Read the exact copy, without activating project migration or replacing a project on disk.
        QFile file(path);
        QString error;
        project = file.open(QIODevice::ReadOnly) ? Project::loadFromStream(&file, this, &error) : nullptr;
        if (!project) {
            QMessageBox::warning(&dialog, dialog.windowTitle(),
                tr("Could not read the recovery copy.\n%1").arg(error.isEmpty() ? file.errorString() : error));
            return;
        }
        protectedPaths = {path};
        if (!source.isEmpty())
            protectedPaths.append(source);
        dialog.accept();
    };
    const auto updateSelection = [&] {
        const int row = table->currentRow();
        open->setEnabled(row >= 0);
        if (row < 0)
            return;
        const auto &copy = copies.at(row);
        details->setText(copy.sourcePath.isEmpty()
            ? tr("Recovery file: %1").arg(copy.file.fileName())
            : tr("Original project: %1").arg(QDir::toNativeSeparators(copy.sourcePath)));
    };
    const auto openSelection = [&] {
        const int row = table->currentRow();
        if (row >= 0) {
            const auto &copy = copies.at(row);
            load(copy.file.absoluteFilePath(), copy.sourcePath);
        }
    };
    connect(table, &QTableWidget::itemSelectionChanged, &dialog, updateSelection);
    connect(table, &QTableWidget::itemDoubleClicked, &dialog, openSelection);
    connect(open, &QPushButton::clicked, &dialog, openSelection);
    connect(close, &QPushButton::clicked, &dialog, &QDialog::reject);
    connect(browse, &QPushButton::clicked, &dialog, [&] {
        const QString path = QFileDialog::getOpenFileName(&dialog, dialog.windowTitle(),
            recovery.exists() ? recovery.path() : ProjectRegistry::defaultProjectDir(),
            tr("Recovery projects (*.rx14proj *.autosave *.tmp);;All Files (*)"));
        if (path.isEmpty())
            return;
        for (const auto &copy : std::as_const(copies)) {
            if (copy.file.absoluteFilePath() == QFileInfo(path).absoluteFilePath()) {
                load(path, copy.sourcePath);
                return;
            }
        }
        load(path, {});
    });
    if (!copies.isEmpty())
        table->setCurrentCell(qMax(0, preferredRow), 0);
    updateSelection();
    if (dialog.exec() != QDialog::Accepted || !project)
        return;

    project->name = tr("%1 (recovered)").arg(project->displayName());
    project->isLinkedRom = false;
    project->linkedToProjectPath.clear();
    m_recoverySourcePaths.insert(project, protectedPaths);
    m_promptedFirstSave.insert(project);
    openProject(project);
    project->modified = true;
    updateAutoSaveStatus();
    statusBar()->showMessage(tr("Recovery copy opened. Save it as a separate project to keep the recovered changes."), 10000);
}

bool MainWindow::confirmProjectClose(Project *project)
{
    if (!project->modified)
        return true;

    QMessageBox message(this);
    message.setWindowTitle(tr("Close Project"));
    message.setIcon(QMessageBox::Warning);
    message.setText(QStringLiteral("<b>%1</b>").arg(project->fullTitle().toHtmlEscaped()));
    message.setInformativeText(tr("This project has unsaved changes."));
    auto *save = message.addButton(tr("Save && Close"), QMessageBox::AcceptRole);
    auto *discard = message.addButton(tr("Close without saving"), QMessageBox::DestructiveRole);
    message.addButton(QMessageBox::Cancel);
    message.setDefaultButton(save);
    message.exec();
    return message.clickedButton() == discard
        || (message.clickedButton() == save && saveProject(project));
}

void MainWindow::actGoHome()
{
    // Close every open project (prompting to save modified ones), then
    // return to the welcome page. If the user cancels any save prompt,
    // abort the whole operation.
    QScopedValueRollback guard(m_pauseAutoSave, true);
    const QVector<Project *> projects = m_projects;
    for (Project *proj : projects)
        if (!confirmProjectClose(proj))
            return;

    // All prompts answered — close everything.
    // The prompts above already made the save/discard decision. Suppress the
    // per-document close policy while the selected project docks are removed.
    for (Project *proj : projects)
        m_forceProjectClose.insert(proj);

    // 1. Close every map-editor dock before the project documents disappear.
    closeMapEditors(nullptr);

    // 2. Close all document docks. The project list was already save-checked.
    const auto records = m_workspaceViews;
    for (const auto &record : records)
        if (record.dock) record.dock->closeDockWidget();

    // 3. Clean up project objects
    for (Project *proj : projects) {
        forgetPendingProject(proj);
        m_promptedFirstSave.remove(proj);
        proj->deleteLater();
    }
    m_projects.clear();
    m_forceProjectClose.clear();
    m_recentMaps.clear();
    m_translations.clear();
    if (m_savepoints)
        m_savepoints->attachTo(nullptr);

    refreshProjectTree();       // triggers updateCentralPage → welcome shows
    refreshRecentMapsStrip();
    broadcastAvailableProjects();
}

void MainWindow::actCloseProject()
{
    auto *proj = activeProject();
    if (!proj) return;

    QScopedValueRollback guard(m_pauseAutoSave, true);
    if (!confirmProjectClose(proj))
        return;
    for (auto *child : std::as_const(m_projects))
        if (child->parentProject == proj && !confirmProjectClose(child))
            return;

    // File → Close Project is the explicit document-close command. Unlike
    // closing a Hex view, it tears down every dependent map editor too.
    requestProjectFinalization(proj, CloseIntent::ExplicitProjectClose);
}

void MainWindow::actImportA2L(const QString &droppedPath)
{
    auto *proj = activeProject();
    if (!proj) {
        QMessageBox::information(this, tr("No project"),
            tr("Open or create a project first."));
        return;
    }
    QString path = droppedPath;
    if (path.isEmpty())
        path = QFileDialog::getOpenFileName(this, tr("Import A2L / DAMOS File"), {},
            tr("A2L / DAMOS (*.a2l *.dam *.damos);;A2L Files (*.a2l);;All Files (*)"));
    if (!path.isEmpty())
        loadA2LIntoProject(proj, path);
}

void MainWindow::actAddVersion()
{
    auto *view = activeView();
    if (view) view->onAddVersion();
}

namespace {

struct RomChecksumCheck {
    ChecksumDllInfo algorithm;
    ChecksumResult status = ChecksumResult::Unsupported;
    QString detail;
};

RomChecksumCheck checkRomChecksum(const QByteArray &data, const QString &ecuType)
{
    if (data.isEmpty()) return {};
    auto *manager = ChecksumManager::instance();
    RomChecksumCheck check;
    check.algorithm = manager->autoDetect(data, ecuType);
    if (check.algorithm.devNum != 0)
        check.status = manager->verify(data, check.algorithm, check.detail);
    return check;
}

QString checksumSummary(const RomChecksumCheck &check)
{
    if (check.algorithm.devNum == 0)
        return MainWindow::tr("Not verified — no checksum algorithm identified.");
    switch (check.status) {
    case ChecksumResult::OK:
        return MainWindow::tr("Verified — checksum passed.");
    case ChecksumResult::Mismatch:
        return MainWindow::tr("Mismatch — checksum did not pass.");
    case ChecksumResult::Unsupported:
        return MainWindow::tr("Not verified — this checksum is unsupported on this platform.");
    case ChecksumResult::Error:
        return MainWindow::tr("Verification failed — the checksum could not be read.");
    }
    return {};
}

QString checksumDescription(const RomChecksumCheck &check)
{
    QString state = checksumSummary(check);
    if (!check.algorithm.description.isEmpty())
        state += QStringLiteral("\n") + check.algorithm.description;
    if (check.status != ChecksumResult::OK && !check.detail.isEmpty())
        state += QStringLiteral("\n") + check.detail;
    return state;
}

QString romSha256(const QByteArray &data)
{
    return data.isEmpty() ? QString()
         : QString::fromLatin1(QCryptographicHash::hash(data, QCryptographicHash::Sha256).toHex());
}

bool writeAtomicFile(const QString &path, const QByteArray &data, QString &error)
{
    QSaveFile output(path);
    if (!output.open(QIODevice::WriteOnly) || output.write(data) != data.size()
        || !output.commit()) {
        error = output.errorString();
        return false;
    }
    return true;
}

tunereport::Options tuneReportOptions(const Project &project, const QByteArray &baseline,
                                    const QByteArray &tuned)
{
    tunereport::Options opt;
    opt.projectName = project.displayName();
    opt.vehicle = QStringList{project.brand, project.model, project.vehicleModel}
                      .join(QLatin1Char(' ')).simplified();
    opt.ecuName = QStringList{project.ecuProducer, project.ecuType}
                      .join(QLatin1Char(' ')).simplified();
    opt.hardwareNumber = project.ecuNrEcu;
    opt.softwareVersion = QStringList{project.ecuSwNumber, project.ecuSwVersion}
                              .join(QLatin1Char(' ')).simplified();
    opt.author = project.clientName;
    opt.generatedAt = QDateTime::currentDateTime().toString(Qt::ISODate);
    opt.stockSha256 = romSha256(baseline);
    opt.tunedSha256 = romSha256(tuned);
    opt.tunedSize = tuned.size();
    opt.logEvidence = project.logEvidenceSummary(tuned);
    return opt;
}

} // namespace

void MainWindow::actExportROM()
{
    QPointer<Project> proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) return;

    // --- Let the user choose which ROM version to export -----------------------
    //  Index -1 = current working ROM; 0..N = project->versions[idx]
    int selectedIdx = -1;

    if (!proj->versions.isEmpty()) {
        QDialog dlg(this);
        dlg.setWindowTitle(tr("Export ROM"));
        dlg.setMinimumWidth(400);
        auto *layout = new QVBoxLayout(&dlg);
        layout->setContentsMargins(16, 16, 16, 16);
        layout->setSpacing(10);
        layout->addWidget(UI::makeDialogIntro(dlg.windowTitle(),
            tr("Choose the current working ROM or a saved version before selecting the output file.")));

        auto *label = new QLabel(tr("Select ROM version to export:"));
        auto *combo = new QComboBox;
        label->setBuddy(combo);
        combo->addItem(tr("Current ROM (working)"));
        for (const auto &ver : proj->versions)
            combo->addItem(ver.name);
        layout->addWidget(label);
        layout->addWidget(combo);

        auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        bb->button(QDialogButtonBox::Ok)->setText(tr("Export"));
        connect(bb, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
        connect(bb, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
        layout->addWidget(bb);

        if (dlg.exec() != QDialog::Accepted || !proj)
            return;

        // combo index 0 = current ROM, 1..N = versions[0..N-1]
        selectedIdx = combo->currentIndex() - 1;
    }

    QByteArray data = selectedIdx >= 0 ? proj->versions[selectedIdx].data : proj->currentData;
    if (data.isEmpty()) {
        QMessageBox::warning(this, tr("Export ROM"), tr("This version contains no ROM data."));
        return;
    }
    const QString version = selectedIdx >= 0 ? proj->versions[selectedIdx].name : tr("Current ROM (working)");
    const QByteArray baseline = proj->originalData;
    const bool haveBaseline = !baseline.isEmpty() && baseline.size() == data.size();
    const auto maps = proj->maps;
    const auto byteOrder = proj->byteOrder;
    auto options = tuneReportOptions(*proj, baseline, data);
    options.tunedLabel = version;
    const QString ecuType = proj->ecuType;
    const QString sourcePath = proj->romPath;
    const QString projectPath = proj->filePath;
    auto checksum = checkRomChecksum(data, ecuType);

    QDialog review(this);
    review.setObjectName(QStringLiteral("romExportReview"));
    review.setWindowTitle(tr("ROM export review"));
    review.resize(740, 610);
    auto *layout = new QVBoxLayout(&review);
    layout->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    layout->setSpacing(Theme::spaceS);
    layout->addWidget(UI::makeDialogIntro(review.windowTitle(),
        tr("Save a ROM copy for later review or prepare a delivery folder with the exact BIN and its report."), &review));

    auto *checksumCard = UI::makeCard(&review);
    auto *checksumLayout = new QVBoxLayout(checksumCard);
    checksumLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    checksumLayout->setSpacing(Theme::spaceXS);
    auto *checksumTop = new QHBoxLayout();
    checksumTop->addWidget(UI::makeSectionHeader(tr("Checksum"), checksumCard));
    auto *checksumPill = UI::makePill({}, QStringLiteral("neutral"), checksumCard);
    checksumPill->setObjectName(QStringLiteral("romExportChecksumState"));
    checksumTop->addWidget(checksumPill);
    checksumTop->addStretch(1);
    auto *correct = UI::makeSecondaryButton(tr("Correct and verify the export copy"), checksumCard);
    correct->setObjectName(QStringLiteral("romExportCorrect"));
    checksumTop->addWidget(correct);
    checksumLayout->addLayout(checksumTop);
    auto *status = UI::makeHelpLabel({}, checksumCard);
    status->setObjectName(QStringLiteral("romExportChecksum"));
    checksumLayout->addWidget(status);
    layout->addWidget(checksumCard);

    auto *scroll = new QScrollArea(&review);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *panel = new QWidget(scroll);
    auto *details = new QVBoxLayout(panel);
    details->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceS);
    details->setSpacing(Theme::spaceM);
    auto detailRow = [](QVBoxLayout *section, const QString &title, const QString &name) {
        section->addWidget(UI::makeSectionHeader(title));
        auto *label = UI::makeHelpLabel({});
        label->setObjectName(name);
        label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
        label->setTextInteractionFlags(Qt::TextSelectableByMouse);
        section->addWidget(label);
        return label;
    };
    auto *facts = new QHBoxLayout();
    facts->setSpacing(Theme::spaceM);
    auto *identitySection = new QVBoxLayout();
    auto *changesSection = new QVBoxLayout();
    identitySection->setSpacing(Theme::spaceXS);
    changesSection->setSpacing(Theme::spaceXS);
    facts->addLayout(identitySection, 1);
    facts->addLayout(changesSection, 1);
    details->addLayout(facts);
    auto *identity = detailRow(identitySection, tr("Version and controller"), QStringLiteral("romExportIdentity"));
    identity->setText(tr("Version: %1\nHardware: %2\nSoftware: %3")
        .arg(version, options.hardwareNumber.isEmpty() ? tr("Unknown") : options.hardwareNumber,
             options.softwareVersion.isEmpty() ? tr("Unknown") : options.softwareVersion));
    identitySection->addStretch();
    auto *difference = detailRow(changesSection, tr("Changes versus baseline"), QStringLiteral("romExportDiff"));
    changesSection->addStretch();

    auto *hashCard = UI::makeCard(panel);
    auto *hashes = new QGridLayout(hashCard);
    hashes->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    hashes->setHorizontalSpacing(Theme::spaceM);
    hashes->setVerticalSpacing(Theme::spaceXS);
    auto *files = UI::makeHelpLabel({}, hashCard);
    files->setObjectName(QStringLiteral("romExportHashes"));
    files->setWordWrap(false);
    files->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    hashes->addWidget(UI::makeSectionHeader(tr("File fingerprints"), hashCard), 0, 0);
    hashes->addWidget(files, 0, 1);
    auto newHash = [&](int row, const QString &name, const QString &objectName) {
        auto *entry = new QLineEdit(hashCard);
        entry->setObjectName(objectName);
        entry->setReadOnly(true);
        entry->setFont(UI::fixedFont());
        entry->setMinimumWidth(0);
        auto *label = new QLabel(name, hashCard);
        label->setBuddy(entry);
        entry->setAccessibleName(name);
        hashes->addWidget(label, row, 0);
        hashes->addWidget(entry, row, 1);
        return entry;
    };
    auto *outputHash = newHash(1, tr("Output"), QStringLiteral("romExportOutputHash"));
    auto *baselineHash = newHash(2, tr("Rollback baseline"), QStringLiteral("romExportBaselineHash"));
    baselineHash->setPlaceholderText(tr("No comparable rollback baseline."));
    details->addWidget(hashCard);

    auto *evidence = detailRow(details, tr("Log evidence for this version"), QStringLiteral("romExportLogEvidence"));
    auto *algorithmDetail = UI::makeHelpLabel({}, panel);
    algorithmDetail->setObjectName(QStringLiteral("romExportChecksumDetails"));
    algorithmDetail->setTextInteractionFlags(Qt::TextSelectableByMouse);
    details->addWidget(algorithmDetail);
    auto *target = new QLineEdit(panel);
    target->setObjectName(QStringLiteral("romExportCalId"));
    target->setAccessibleName(tr("Target calibration ID"));
    target->setPlaceholderText(tr("Target calibration ID from the supported flashing tool"));
    details->addWidget(UI::makeFormField(tr("Target calibration ID"), target,
        tr("Use the identifier shown by the compatible reader/writer."), false, panel));
    auto *confirmed = new QCheckBox(tr("I verified the target hardware, software and calibration ID, "
                                      "and identified the rollback file."), panel);
    confirmed->setObjectName(QStringLiteral("romExportConfirmed"));
    details->addWidget(confirmed);
    auto *reviewed = new QCheckBox(tr("I reviewed the file differences and the available log evidence."), panel);
    reviewed->setObjectName(QStringLiteral("romExportEvidenceReviewed"));
    details->addWidget(reviewed);
    details->addStretch();
    scroll->setWidget(panel);
    layout->addWidget(scroll, 1);

    auto *gate = UI::makeHelpLabel({}, &review);
    gate->setObjectName(QStringLiteral("romExportDeliveryReason"));
    layout->addWidget(gate);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Cancel, &review);
    auto *copy = buttons->addButton(tr("Save ROM copy…"), QDialogButtonBox::ActionRole);
    copy->setObjectName(QStringLiteral("romExportCopy"));
    auto *release = buttons->addButton(tr("Save delivery folder…"), QDialogButtonBox::ActionRole);
    release->setObjectName(QStringLiteral("romExportRelease"));
    Theme::setLocalStyleSheet(release, QStringLiteral(
        "QPushButton#romExportRelease:enabled { background:${uiAccent}; color:${uiOnAccent}; border-color:${uiAccent}; font-weight:600; }"
        "QPushButton#romExportRelease:enabled:hover, QPushButton#romExportRelease:enabled:focus { border-color:${uiOnAccent}; }"));
    layout->addWidget(buttons);

    auto updateRelease = [&] {
        QString reason;
        if (checksum.status == ChecksumResult::Mismatch)
            reason = tr("Correct and verify the copy to unlock delivery.");
        else if (checksum.status != ChecksumResult::OK)
            reason = tr("Delivery requires a passing checksum. You can still save a ROM copy.");
        else if (!haveBaseline)
            reason = tr("Delivery requires a rollback baseline of the same size.");
        else if (options.hardwareNumber.trimmed().isEmpty() || options.softwareVersion.trimmed().isEmpty())
            reason = tr("Add the controller hardware and software IDs in Project Properties.");
        else if (target->text().trimmed().isEmpty())
            reason = tr("Enter the target calibration ID to continue.");
        else if (!confirmed->isChecked() || !reviewed->isChecked())
            reason = tr("Confirm the controller, rollback file and reviewed evidence to continue.");
        release->setEnabled(reason.isEmpty());
        gate->setText(reason.isEmpty()
            ? tr("Ready to save the BIN and its matching report.") : reason);
        release->setAccessibleDescription(gate->text());
    };
    auto updateReview = [&] {
        options.tunedSha256 = romSha256(data);
        options.tunedSize = data.size();
        options.checksumNote = checksumDescription(checksum);
        options.logEvidence = proj ? proj->logEvidenceSummary(data) : QStringList{};
        options.rollbackSource = haveBaseline ? tr("Original ROM snapshot embedded in this project") : QString();
        files->setText(tr("%1 bytes · SHA-256").arg(QLocale().toString(data.size())));
        outputHash->setText(options.tunedSha256);
        outputHash->setCursorPosition(0);
        baselineHash->setText(haveBaseline ? options.stockSha256 : QString());
        baselineHash->setCursorPosition(0);
        status->setText(checksumSummary(checksum));
        QString pillText;
        QString pillKind;
        switch (checksum.status) {
        case ChecksumResult::OK:
            pillText = tr("Passed");
            pillKind = QStringLiteral("success");
            break;
        case ChecksumResult::Mismatch:
            pillText = tr("Mismatch");
            pillKind = QStringLiteral("warning");
            break;
        case ChecksumResult::Unsupported:
            pillText = tr("Unverified");
            pillKind = QStringLiteral("neutral");
            break;
        case ChecksumResult::Error:
            pillText = tr("Verification error");
            pillKind = QStringLiteral("danger");
            break;
        }
        checksumPill->setText(pillText);
        checksumPill->setProperty("kind", pillKind);
        checksumPill->style()->unpolish(checksumPill);
        checksumPill->style()->polish(checksumPill);
        correct->setVisible(checksum.status == ChecksumResult::Mismatch);
        QString detail = checksum.algorithm.description.isEmpty() ? QString()
            : tr("Algorithm: %1").arg(checksum.algorithm.description);
        if (checksum.status != ChecksumResult::OK && !checksum.detail.isEmpty()) {
            if (!detail.isEmpty()) detail += QLatin1Char('\n');
            detail += checksum.detail;
        }
        algorithmDetail->setText(detail);
        algorithmDetail->setVisible(!detail.isEmpty());
        evidence->setText(options.logEvidence.isEmpty() ? tr("No log evidence is linked to these exact ROM bytes.")
            : options.logEvidence.join(QLatin1Char('\n')));
        const auto bytes = haveBaseline ? tunereport::analyzeBytes(maps, baseline, data) : tunereport::ByteChanges{};
        if (haveBaseline) {
            QString summary = tr("%1 changed bytes · %2 outside known map cells")
                .arg(bytes.changed).arg(bytes.outsideMapCells);
            if (!bytes.outsideRanges.isEmpty()) {
                const auto first = bytes.outsideRanges.first();
                summary += QStringLiteral("\n") + tr("First outside range: 0x%1–0x%2")
                    .arg(first.first, 0, 16).arg(first.second, 0, 16);
            }
            difference->setText(summary);
        } else {
            difference->setText(tr("Changes cannot be checked without a baseline of the same size."));
        }
        reviewed->setChecked(false);
        updateRelease();
    };
    connect(confirmed, &QCheckBox::toggled, &review, updateRelease);
    connect(reviewed, &QCheckBox::toggled, &review, updateRelease);
    connect(target, &QLineEdit::textChanged, &review, [&] {
        confirmed->setChecked(false);
        updateRelease();
    });
    connect(correct, &QPushButton::clicked, &review, [&] {
        QByteArray candidate = data;
        QString error;
        auto *manager = ChecksumManager::instance();
        if (manager->correct(candidate, checksum.algorithm, error) != ChecksumResult::OK) {
            QMessageBox::warning(&review, tr("Checksum"), tr("Correction failed: %1").arg(error));
            return;
        }
        if (candidate.size() != data.size()) {
            QMessageBox::warning(&review, tr("Checksum"),
                tr("Correction returned a different file size. The existing export copy is still selected."));
            return;
        }
        const auto verified = manager->verify(candidate, checksum.algorithm, error);
        if (verified != ChecksumResult::OK) {
            QMessageBox::warning(&review, tr("Checksum"), tr("The corrected copy did not pass verification: %1").arg(error));
            return;
        }
        data = std::move(candidate);
        checksum.status = verified;
        checksum.detail.clear();
        confirmed->setChecked(false);
        updateReview();
    });
    QString baseName = sourcePath.isEmpty() ? options.projectName : QFileInfo(sourcePath).completeBaseName();
    if (selectedIdx >= 0) baseName += QStringLiteral(" [%1]").arg(version);
    baseName.replace(QLatin1Char('/'), QLatin1Char('_'));
    baseName.replace(QLatin1Char('\\'), QLatin1Char('_'));
    connect(buttons, &QDialogButtonBox::rejected, &review, &QDialog::reject);
    connect(release, &QPushButton::clicked, &review, [&] {
        updateRelease();
        if (!release->isEnabled()) return;
        QString path = QFileDialog::getSaveFileName(&review, tr("Choose a new delivery folder name"),
            baseName + QStringLiteral(".rx14-delivery"), tr("Delivery folder (*.rx14-delivery)"));
        if (path.isEmpty()) return;
        if (!path.endsWith(QStringLiteral(".rx14-delivery"), Qt::CaseInsensitive))
            path += QStringLiteral(".rx14-delivery");
        const QFileInfo destination(path);
        if (destination.exists()) {
            QMessageBox::warning(&review, tr("Export ROM"), tr("The delivery destination already exists. Choose a new name."));
            return;
        }
        options.calibrationId = target->text().trimmed();
        const auto changes = tunereport::analyze(maps, baseline, data, byteOrder);
        const auto bytes = tunereport::analyzeBytes(maps, baseline, data);
        const auto html = tunereport::renderHtml(changes, bytes, options).toUtf8();
        QTemporaryDir staging(destination.dir().filePath(QStringLiteral(".rx14-delivery-XXXXXX")));
        QString error;
        if (!staging.isValid()
            || !writeAtomicFile(QDir(staging.path()).filePath(QStringLiteral("calibration.bin")), data, error)
            || !writeAtomicFile(QDir(staging.path()).filePath(QStringLiteral("report.html")), html, error)
            || !QDir().rename(staging.path(), destination.absoluteFilePath())) {
            QMessageBox::critical(&review, tr("Export ROM"), tr("Could not create the delivery folder. %1").arg(error));
            return;
        }
        statusBar()->showMessage(tr("Delivery files saved to %1").arg(path), 8000);
        review.accept();
    });

    connect(copy, &QPushButton::clicked, &review, [&] {
        const QString path = QFileDialog::getSaveFileName(&review, tr("Export ROM"), baseName + QStringLiteral(".bin"),
            tr("ROM Files (*.bin *.rom);;All Files (*)"));
        if (path.isEmpty()) return;
        const QString canonical = QFileInfo(path).canonicalFilePath();
        if (!canonical.isEmpty() && (canonical == QFileInfo(sourcePath).canonicalFilePath()
                                     || canonical == QFileInfo(projectPath).canonicalFilePath())) {
            QMessageBox::warning(&review, tr("Export ROM"),
                tr("Choose a new file to keep the source ROM and project intact."));
            return;
        }
        QString error;
        if (!writeAtomicFile(path, data, error)) {
            QMessageBox::critical(&review, tr("Export ROM"), tr("Could not write %1.\n%2").arg(path, error));
            return;
        }
        statusBar()->showMessage(tr("Exported ROM to: ") + path);
        review.accept();
    });
    updateReview();
    review.exec();
}

// ── WinOLS export ─────────────────────────────────────────────────────────────

void MainWindow::actExportOlsProject()
{
    auto *proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Export WinOLS"),
            tr("Open a project with ROM data first."));
        return;
    }

    // ── HEX/BIN-import refusal ─────────────────────────────────────────
    // OLS export only produces a WinOLS-loadable file when the project
    // was originally imported from an .ols file — that import path
    // captures the per-segment WinOLS BinInfo metadata (the 26-byte
    // pre-descriptor blocks WinOLS validates on load) into
    // project.olsSegments / project.versions[i].olsSegments.
    //
    // For HEX/BIN/SREC imports there is no captured BinInfo; only ONE
    // of the 6 internal pointers per preamble has a known formula
    // (u32[3] = (flash_end+1) | 0x80000000), the other 5 reference
    // WinOLS's internal map/code-region pointer table which we cannot
    // synthesise from raw ROM bytes. Producing the file would silently
    // yield bytes WinOLS rejects with the cryptic "OLS-ser~589" error.
    //
    // Until we reverse-engineer enough of the BinInfo format to fake
    // those pointers (separate, multi-week task), refuse cleanly with
    // a clear explanation + suggested alternatives.
    bool hasOlsMetadata = !proj->olsSegments.isEmpty();
    for (const auto &v : proj->versions)
        if (!v.olsSegments.isEmpty()) { hasOlsMetadata = true; break; }
    if (!hasOlsMetadata) {
        QMessageBox box(this);
        box.setIcon(QMessageBox::Warning);
        box.setWindowTitle(tr("Cannot Export to WinOLS"));
        box.setText(tr("This project cannot be exported to a WinOLS .ols "
                       "file."));
        box.setInformativeText(tr(
            "WinOLS export requires the per-segment metadata that is only "
            "captured when importing an existing .ols file. This project "
            "was created from a raw ROM (HEX / BIN / SREC), so that "
            "metadata isn't available — WinOLS would reject the resulting "
            "file as corrupt.\n\n"
            "Alternatives:\n"
            "  • Save Project (.rx14proj) — preserves all your edits, "
            "maps and A2L data\n"
            "  • Export ROM (.bin) — writes the raw ROM bytes you can "
            "flash directly\n"
            "  • Re-import an existing .ols file as your starting point, "
            "then OLS export will work end-to-end"));
        box.setStandardButtons(QMessageBox::Ok);
        box.exec();
        return;
    }

    // Build default filename
    QString baseName = proj->name.isEmpty()
        ? QStringLiteral("export")
        : proj->name;
    QString defaultPath = baseName + QStringLiteral(".ols");

    QString path = QFileDialog::getSaveFileName(this,
        tr("Export WinOLS Project"), defaultPath,
        tr("WinOLS files (*.ols);;All files (*)"));
    if (path.isEmpty()) return;

    // Run the exporter
    ols::OlsExportResult result = ols::OlsExporter::exportProject(*proj);

    if (!result.error.isEmpty()) {
        QMessageBox::critical(this, tr("Export Error"), result.error);
        return;
    }

    // Write to disk
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Could not write file: %1").arg(path));
        return;
    }
    f.write(result.fileData);
    f.close();

    QString msg = tr("Exported WinOLS project to: %1 (%2 bytes, %3 maps)")
        .arg(QFileInfo(path).fileName())
        .arg(result.fileData.size())
        .arg(proj->maps.size());

    if (!result.warnings.isEmpty()) {
        msg += tr(" — %1 warning(s)").arg(result.warnings.size());
    }
    statusBar()->showMessage(msg);
}

// ── Window slots ───────────────────────────────────────────────────────────────

void MainWindow::actTileWindows() { retileWindows(); }

void MainWindow::actCascadeWindows()
{
    actSaveWorkspacePerspective();
}

void MainWindow::actSaveWorkspacePerspective()
{
    if (!m_dockManager) return;
    const QString name = UI::promptText(this, tr("Save Workspace Layout"), tr("Layout name:"),
        tr("Give the current arrangement of panels and document tabs a name."));
    if (name.trimmed().isEmpty()) return;
    saveWorkspacePerspective(name.trimmed());
}

void MainWindow::retileWindows()
{
    if (!m_dockManager) return;
    // A predictable recovery layout: one tab group per project, rooted in
    // its Hex view.  Unlike restoring a stale serialized ADS state, this
    // keeps dynamically opened maps alive and safely re-docks floating views.
    for (const auto &record : m_workspaceViews) {
        if (record.kind != WorkspaceViewRecord::Kind::HexView || !record.dock)
            continue;
        record.dock->toggleView(true);
    }
    for (const auto &record : m_workspaceViews) {
        if (record.kind != WorkspaceViewRecord::Kind::MapEditor || !record.dock)
            continue;
        if (auto *hex = projectDock(record.project))
            m_dockManager->addDockWidget(ads::CenterDockWidgetArea, record.dock,
                                         hex->dockAreaWidget());
        else
            m_dockManager->addDockWidget(ads::CenterDockWidgetArea, record.dock);
        record.dock->toggleView(true);
    }
    if (m_activeWorkspaceDock) m_activeWorkspaceDock->raise();
}

void MainWindow::actRestoreWorkspaceLayout()
{
    retileWindows();
}

void MainWindow::actLoadWorkspacePerspective()
{
    const QSettings &settings = rx14::appSettings();
    QStringList names;
    const QString prefix = QStringLiteral("workspace/perspective/");
    for (const QString &key : settings.allKeys()) {
        if (key.startsWith(prefix)) names.append(key.mid(prefix.size()));
    }
    names.removeDuplicates();
    std::sort(names.begin(), names.end(), [](const QString &a, const QString &b) {
        return a.localeAwareCompare(b) < 0;
    });
    if (names.isEmpty()) {
        statusBar()->showMessage(tr("No saved workspace layouts."), 2500);
        return;
    }
    bool accepted = false;
    const QString name = UI::promptItem(this, tr("Load Workspace Layout"), tr("Layout:"),
        tr("Choose a saved arrangement of panels and document tabs."), names, &accepted);
    if (accepted) restoreWorkspacePerspective(name);
}

void MainWindow::saveWorkspacePerspective(const QString &name)
{
    if (!m_dockManager || name.isEmpty()) return;
    m_dockManager->addPerspective(name);
    rx14::appSettings().setValue(QStringLiteral("workspace/perspective/%1").arg(name),
                                 m_dockManager->saveState());
    if (!rx14::appSettings().contains(QStringLiteral("workspace/perspective/Default")))
        rx14::appSettings().setValue(QStringLiteral("workspace/perspective/Default"),
                                     m_dockManager->saveState());
    statusBar()->showMessage(tr("Saved workspace layout ‘%1’").arg(name), 2500);
}

void MainWindow::restoreWorkspacePerspective(const QString &name)
{
    if (!m_dockManager) return;
    const QByteArray state = rx14::appSettings()
        .value(QStringLiteral("workspace/perspective/%1").arg(name)).toByteArray();
    if (!state.isEmpty() && m_dockManager->restoreState(state)) {
        statusBar()->showMessage(tr("Restored workspace layout ‘%1’").arg(name), 2500);
        return;
    }
    // A default state might predate newly-opened dynamic editors. Do not
    // discard them: simply bring the active document forward.
    if (m_activeWorkspaceDock) {
        m_activeWorkspaceDock->toggleView(true);
        m_activeWorkspaceDock->raise();
    }
}

void MainWindow::actCompareProjects()
{
    const auto views = projectViews();
    if (views.size() < 2) {
        QMessageBox::information(this, tr("Compare"),
            tr("Open at least two projects to compare."));
        return;
    }
    auto *w1 = projectDock(views[views.size() - 2]->project());
    auto *w2 = projectDock(views[views.size() - 1]->project());
    if (w1 && w2) {
        m_dockManager->addDockWidget(ads::RightDockWidgetArea, w2,
                                     w1->dockAreaWidget());
        w1->toggleView(true);
        w2->toggleView(true);
        w1->raise();
        w2->raise();
    }

    // Compare implies "I want them moving together" — auto-enable Sync
    // Cursors so dragging a scrollbar in one window slides the other.
    // The user can still toggle it off afterwards if they want
    // independent navigation.
    if (m_actSyncCursors && !m_actSyncCursors->isChecked())
        m_actSyncCursors->setChecked(true);
}

// ── Navigation ─────────────────────────────────────────────────────────────────

void MainWindow::actPrevMap()
{
    auto *proj = activeProject();
    if (!proj || proj->maps.isEmpty()) return;
    if (m_currentMapIdx <= 0) m_currentMapIdx = proj->maps.size();
    --m_currentMapIdx;
    const auto &m = proj->maps[m_currentMapIdx];
    if (auto *v = activeView()) v->showMap(m);
    onMapActivated(m, proj);
}

void MainWindow::actNextMap()
{
    auto *proj = activeProject();
    if (!proj || proj->maps.isEmpty()) return;
    ++m_currentMapIdx;
    if (m_currentMapIdx >= proj->maps.size()) m_currentMapIdx = 0;
    const auto &m = proj->maps[m_currentMapIdx];
    if (auto *v = activeView()) v->showMap(m);
    onMapActivated(m, proj);
}

// ── 2D view scroll sync ────────────────────────────────────────────────────────

// ── Alignment-aware sync helpers ────────────────────────────────────────────
//
// When a (A, B [, C]) triple has an alignment map (set via DiffPanel), the
// Sync Cursors mechanism must scroll each view to its own offset-adjusted
// position rather than to the raw byte address from the source.  Without
// this, nudging the offset only changes the diff list — the user wants
// to physically see B's waveform slide left/right on screen.
//
// Identify the "source project" from the sender widget; ask DiffPanel to
// translate the source-side address into the target-side address; fall
// back to identity if either project is outside the alignment.

static Project *projectOfWaveform(WaveformWidget *w, const QList<ProjectView *> &views) {
    if (!w) return nullptr;
    for (auto *pv : views)
        if (pv && pv->waveformWidget() == w) return pv->project();
    return nullptr;
}

static Project *projectOfHex(HexWidget *h, const QList<ProjectView *> &views) {
    if (!h) return nullptr;
    for (auto *pv : views)
        if (pv && pv->hexWidget() == h) return pv->project();
    return nullptr;
}

void MainWindow::onWaveSyncScroll(int scrollOffset)
{
    auto *source = qobject_cast<WaveformWidget *>(sender());
    const auto views = projectViews();
    Project *srcProj = projectOfWaveform(source, views);

    for (auto *pv : views) {
        auto *ww = pv->waveformWidget();
        if (!ww || ww == source) continue;

        qint64 target = scrollOffset;       // identity fallback
        if (m_diffPanel && srcProj && pv->project()) {
            qint64 t = m_diffPanel->translate(srcProj, scrollOffset, pv->project());
            if (t >= 0) target = t;
        }
        ww->syncScrollTo(static_cast<int>(target));
    }
}

void MainWindow::onHexSyncScroll(int byteOffset)
{
    auto *source = qobject_cast<HexWidget *>(sender());
    const auto views = projectViews();
    Project *srcProj = projectOfHex(source, views);

    for (auto *pv : views) {
        auto *hw = pv->hexWidget();
        if (!hw || hw == source) continue;

        qint64 target = byteOffset;
        if (m_diffPanel && srcProj && pv->project()) {
            qint64 t = m_diffPanel->translate(srcProj, byteOffset, pv->project());
            if (t >= 0) target = t;
        }
        hw->syncScrollTo(static_cast<int>(target));
    }
}

void MainWindow::onWaveSyncZoom(int sliderValue)
{
    // The user dragged one waveform's zoom slider — apply the same zoom
    // to every other waveform so side-by-side compare keeps both at the
    // same scale (otherwise the shapes drift apart visually as the user
    // zooms only one window).
    auto *source = qobject_cast<WaveformWidget *>(sender());
    for (auto *pv : projectViews()) {
        auto *ww = pv->waveformWidget();
        if (ww && ww != source) ww->syncZoomTo(sliderValue);
    }
}

void MainWindow::onSyncViewSwitch(int index)
{
    // Fan out the view change to every other open ProjectView (skip the sender)
    auto *source = qobject_cast<ProjectView *>(sender());
    for (auto *pv : projectViews()) {
        if (pv == source) continue;
        pv->switchView(index);
    }
}

void MainWindow::onProjectDataChangedForDiff()
{
    if (m_diffPanel && m_diffDock && m_diffDock->isVisible())
        m_diffPanel->setProjects(m_projects);
}

// Build a copy of @p src such that result[i] == src[i + delta], padding with
// zeros where the source is out of range.  Used so a pair of compared ROMs
// each see the *other* one's bytes lined up in their own coordinate space —
// this is what brings back the colour overlay on the waveform (the "I can
// see what changed" feedback) when offsets are non-zero.
static QByteArray shiftedCopy(const QByteArray &src, qint64 delta, qint64 targetSize)
{
    QByteArray r(targetSize, '\0');
    if (src.isEmpty() || targetSize <= 0) return r;
    qint64 iStart = qMax<qint64>(0,             -delta);
    qint64 iEnd   = qMin<qint64>(targetSize,    src.size() - delta);
    if (iEnd > iStart)
        std::memcpy(r.data() + iStart,
                    src.constData() + iStart + delta,
                    iEnd - iStart);
    return r;
}

void MainWindow::onDiffComparisonChanged()
{
    // Push project B's bytes (offset-shifted) into A's hex+waveform as
    // comparisonData, and vice-versa.  This is what lights up the colour
    // overlays the user expects from a "compare two projects" workflow:
    // without comparisonData, WaveformWidget falls back to the plain
    // single-curve render and loses the diff strip / change markers.
    if (!m_diffPanel || !m_diffDock || !m_diffDock->isVisible()) return;
    Project *pA = m_diffPanel->projectA();
    Project *pB = m_diffPanel->projectB();
    if (!pA || !pB || pA == pB) return;

    const qint64 deltaB = m_diffPanel->globalDeltaToA(pB);
    if (deltaB == -1) return;   // no global region yet

    // For A's view, comparison = B shifted by deltaB so that B[i+deltaB]
    // sits at A's index i.  For B's view, comparison = A shifted by
    // -deltaB.  C is left untouched — its compare-source is the user's
    // dropdown choice on its own ProjectView.
    QByteArray cmpForA = shiftedCopy(pB->currentData,  deltaB, pA->currentData.size());
    QByteArray cmpForB = shiftedCopy(pA->currentData, -deltaB, pB->currentData.size());

    for (auto *pv : projectViews()) {
        Project *p = pv->project();
        if (p == pA) {
            if (auto *ww = pv->waveformWidget()) ww->setComparisonData(cmpForA);
            if (auto *hw = pv->hexWidget())      hw->setComparisonData(cmpForA);
        } else if (p == pB) {
            if (auto *ww = pv->waveformWidget()) ww->setComparisonData(cmpForB);
            if (auto *hw = pv->hexWidget())      hw->setComparisonData(cmpForB);
        }
    }
}

void MainWindow::onDiffAlignmentChanged()
{
    // Alignment also affects which bytes the comparison overlay should show
    // — recompute the shifted copies first, *then* slide the views.
    onDiffComparisonChanged();
    // Alignment offsets just changed (◀ ▶ nudge, spinbox edit, or Reset).
    // Re-run sync from A's current waveform/hex position so B and C slide
    // to their new aligned positions without the user having to scroll
    // anything.  This is what makes the panel's offset controls *feel*
    // like sliding the waveform on screen.
    if (!m_diffPanel) return;
    Project *pA = m_diffPanel->projectA();
    if (!pA) return;
    // Locate A's ProjectView
    ProjectView *vA = nullptr;
    for (auto *pv : projectViews())
        if (pv->project() == pA) { vA = pv; break; }
    if (!vA) return;

    // For each other view, translate A's current position via the
    // alignment map and apply.  Both waveform and hex are kept in sync
    // independently — whichever the user is looking at, the move will
    // be visible.
    auto *waveA = vA->waveformWidget();
    auto *hexA  = vA->hexWidget();
    const int waveAOff = waveA ? waveA->scrollOffset() : 0;
    const int hexAOff  = hexA
        ? hexA->verticalScrollBar()->value() * hexA->bytesPerRow()
        : 0;

    for (auto *pv : projectViews()) {
        if (pv == vA) continue;
        Project *pT = pv->project();
        if (!pT) continue;
        if (auto *ww = pv->waveformWidget()) {
            qint64 t = m_diffPanel->translate(pA, waveAOff, pT);
            if (t >= 0) ww->syncScrollTo(static_cast<int>(t));
        }
        if (auto *hw = pv->hexWidget()) {
            qint64 t = m_diffPanel->translate(pA, hexAOff, pT);
            if (t >= 0) hw->syncScrollTo(static_cast<int>(t));
        }
    }
}

void MainWindow::onDiffRowActivated(quint32 addressA)
{
    // The diff table's address is in A's coordinate space.  Each sibling
    // project (B and the optional target C) lives at its own delta
    // determined by the alignment map, so we translate per-project before
    // navigating.  Without this step, picking a row would jump A correctly
    // but land B/C on stale (mis-aligned) data.
    if (!m_diffPanel) return;
    Project *pA = m_diffPanel->projectA();
    Project *pB = m_diffPanel->projectB();
    Project *pC = m_diffPanel->projectC();
    const qint64 addrA = static_cast<qint64>(addressA);
    const qint64 addrB = m_diffPanel->mapAtoB(addrA);
    const qint64 addrC = m_diffPanel->mapAtoC(addrA);

    for (auto *pv : projectViews()) {
        Project *p = pv->project();
        qint64 target = -1;
        if      (p == pA) target = addrA;
        else if (p == pB) target = addrB;
        else if (p == pC) target = addrC;
        else continue;
        if (target < 0) continue;
        if (auto *hw = pv->hexWidget())      hw->goToAddress(static_cast<quint32>(target));
        if (auto *ww = pv->waveformWidget()) ww->goToAddress(static_cast<quint32>(target));
    }
}

// ── Display format ─────────────────────────────────────────────────────────────

void MainWindow::onDataSizeChanged()
{
    if      (m_act8bit->isChecked())  { m_dataSize = 1; m_dataFloat = false; }
    else if (m_act16bit->isChecked()) { m_dataSize = 2; m_dataFloat = false; }
    else if (m_act32bit->isChecked()) { m_dataSize = 4; m_dataFloat = false; }
    else if (m_actFloat->isChecked()) { m_dataSize = 4; m_dataFloat = true;  }
    applyDisplayFormat();
}

void MainWindow::onDisplayFmtChanged()
{
    if      (m_actDec->isChecked()) m_displayFmt = 0;
    else if (m_actHex->isChecked()) m_displayFmt = 1;
    else if (m_actBin->isChecked()) m_displayFmt = 2;
    else if (m_actPct->isChecked()) m_displayFmt = 3;
    applyDisplayFormat();
    if (m_displayFmt == 3)
        statusBar()->showMessage(tr("Percentages are shown in the Differences panel. The ROM table displays hexadecimal bytes."), 6000);
}

void MainWindow::onByteOrderChanged()
{
    m_byteOrder = m_actLo->isChecked()
                  ? ByteOrder::LittleEndian : ByteOrder::BigEndian;
    applyDisplayFormat();
}

void MainWindow::onSignChanged()
{
    m_signed = m_actSigned->isChecked();
    applyDisplayFormat();
}

void MainWindow::applyDisplayFormat()
{
    // The Differences panel has its own format enumeration and percentage mode.
    const int hexFormat = m_displayFmt == 0 ? 1 : (m_displayFmt == 2 ? 2 : 0);
    for (auto *pv : projectViews())
        pv->setDisplayParams(m_dataSize, m_byteOrder, hexFormat, m_signed);

    // Push full format params to open overlays
    for (auto *editor : mapEditorViews())
        editor->setDisplayParams(m_dataSize, m_byteOrder, m_heightColors);

    if (m_diffPanel)
        m_diffPanel->setDisplayParams(m_dataSize, m_byteOrder,
                                      m_displayFmt, m_signed);
}

// ── Event handlers ─────────────────────────────────────────────────────────────

void MainWindow::onWorkspaceDockActivated()
{
    updateTrainingGuide();
    updateRomUndoActions();
    // Auto-save mode: onFocusChange — fire when the active dock changes.
    if (rx14::appSettings().value("autoSaveMode", "afterDelay")
            .toString() == "onFocusChange") {
        autoSaveAll();
    }
    auto *pv = activeProjectView();
    Project *project = activeProject();
    if (!project) {
        // Last workspace dock closed — reset to bare app title with version.
#ifdef RX14_PRO_BUILD
        setWindowTitle(QStringLiteral("romHEX 14  \u2014  v") + qApp->applicationVersion());
#else
        setWindowTitle(QStringLiteral("romHEX 14 Community  \u2014  v") + qApp->applicationVersion());
#endif
        if (m_savepoints)
            m_savepoints->attachTo(nullptr);
        return;
    }
    // Refresh the control-module (BCM) dock for the newly-active project so it
    // auto-reveals when the active project holds a recognized module dump.
    refreshModulePanel();

    // Sync byte-order toolbar to this project
    {
        m_byteOrder = project->byteOrder;
        m_actLo->blockSignals(true); m_actHi->blockSignals(true);
        m_actLo->setChecked(m_byteOrder == ByteOrder::LittleEndian);
        m_actHi->setChecked(m_byteOrder == ByteOrder::BigEndian);
        m_actLo->blockSignals(false); m_actHi->blockSignals(false);
    }

    setWindowTitle(project->fullTitle() + QStringLiteral("  —  romHEX 14 v")
                   + qApp->applicationVersion());

    // Update AI assistant project context
    if (m_aiAssistant) {
        m_aiAssistant->setProject(project);
        m_aiAssistant->setAllProjects(m_projects);
    }

    // Re-bind the savepoint manager to the now-active project so the
    // Tuning Branches panel always reflects the project the user is
    // editing.  Sidecar JSON for the previous project is auto-saved
    // by SavepointManager::attachTo().
    if (m_savepoints)
        m_savepoints->attachTo(project);

    // Apply current toolbar display params and font size to the newly activated view
    applyDisplayFormat();
    if (auto *v = activeView()) v->setFontSize(m_fontSize);
}

void MainWindow::openMapEditor(const QByteArray &romData, const MapInfo &map,
                               ByteOrder byteOrder, Project *project)
{
    // A map is represented by one editor per project. Reusing its existing
    // dock keeps edits, undo context, and 3D/text state together instead of
    // creating competing windows for the same ROM cells.
    if (project && activateMapEditor(project, map))
        return;

    // Unresolvable 1×1 VALUE: neighbours disagreed, address is a pure guess.
    // Showing the overlay would display data from a likely-wrong address — be honest instead.
    const bool isValue      = (map.type == "VALUE" ||
                               (map.dimensions.x <= 1 && map.dimensions.y <= 1));
    const bool unresolvable = (map.linkConfidence == 40);
    if (isValue && unresolvable) {
        QMessageBox info(this);
        info.setWindowTitle(tr("Value not located — %1").arg(map.name));
        info.setIcon(QMessageBox::Warning);

        // Read original value from the reference ROM if available (project->originalData)
        QString origVal;
        if (project && !project->originalData.isEmpty() &&
            (int)map.address + map.dataSize <= project->originalData.size())
        {
            const uchar *p = reinterpret_cast<const uchar *>(
                                 project->originalData.constData()) + map.address;
            uint32_t raw = 0;
            if (byteOrder == ByteOrder::BigEndian) {
                for (int b = 0; b < map.dataSize; ++b) raw = (raw << 8) | p[b];
            } else {
                for (int b = map.dataSize - 1; b >= 0; --b) raw = (raw << 8) | p[b];
            }
            origVal = tr("Reference ROM value: <b>%1</b> (0x%2)")
                          .arg(raw).arg(raw, 0, 16);
        }

        info.setText(tr("<b>%1</b> could not be located in the linked ROM.")
                         .arg(map.name));
        info.setInformativeText(
            tr("The surrounding maps disagreed on the address shift, so RomHEX 14 "
               "cannot safely determine where this value lives in the target ROM.\n\n"
               "%1\n\n"
               "Description: %2")
                .arg(origVal.isEmpty() ? tr("(Reference ROM not available)") : origVal)
                .arg(map.description.isEmpty() ? map.name : map.description));
        info.setStandardButtons(QMessageBox::Ok);
        info.exec();
        return;
    }

    // MapEditorView owns only editor content. ADS owns the document frame,
    // drag targets, floating container and re-docking behaviour.
    auto *ov = new MapEditorView(this);
    ov->setAutoSaveMode(rx14::appSettings().value("autoSaveMode", "afterDelay").toString(),
                        m_autoSaveTimer->interval() / 1000);
    connect(ov, &MapEditorView::activated, this, [this](MapEditorView *overlay) {
        if (auto *dock = mapEditorDock(overlay))
            m_activeWorkspaceDock = dock;
        onWorkspaceDockActivated();
        updateMapTreeEditorAccents();
    });

    // Project-backed overlays submit their byte transactions directly to the
    // shared Project ROM document.  The document broadcasts the repaint and
    // dirty-state notifications to every bound view.
    if (project) {
        QPointer<Project> projPtr(project);

        // addressCorrected — user manually confirmed the correct address
        connect(ov, &MapEditorView::addressCorrected,
                this, [projPtr, this, ov](const QString &mapName, uint32_t newAddress) {
            if (!projPtr) return;
            // Update the map in the project and persist the confidence override
            for (auto &m : projPtr->maps) {
                if (m.name == mapName) {
                    m.address         = newAddress;
                    m.linkConfidence  = 95;
                    projPtr->modified = true;
                    updateMapEditorKey(projPtr, ov, m);
                    break;
                }
            }
            refreshProjectTree();
        });

        // The overlay reads/writes the same project ROM transaction stream as
        // every other view; it does not borrow a widget-local editor.
        ov->setProject(project);
        connect(ov, &MapEditorView::editOpRequested,
                this, &MainWindow::onEditOpRequestedFromView);
        // Propagate map property changes back to the project
        auto applyMapUpdate = [projPtr, this, ov](const MapInfo &updated, bool isFinal) {
            if (!projPtr) return;
            for (auto &m : projPtr->maps) {
                if ((m.address > 0 && m.address == updated.address)
                    || (!m.id.isEmpty() && !updated.id.isEmpty() && m.id == updated.id)
                    || m.name == updated.name) {
                    m = updated;
                    updateMapEditorKey(projPtr, ov, m);
                    if (isFinal) {
                        projPtr->modified = true;
                        emit projPtr->dataChanged();
                    }
                    refreshProjectTreeNow();
                    break;
                }
            }
        };
        connect(ov, &MapEditorView::mapInfoPreview,
                this, [applyMapUpdate](const MapInfo &preview) {
            applyMapUpdate(preview, false);
        });
        connect(ov, &MapEditorView::mapInfoChanged,
                this, [applyMapUpdate](const MapInfo &updated, ByteOrder) {
            applyMapUpdate(updated, true);
        });
    }
    // Apply AI translation to map description if available
    MapInfo displayMap = map;
    if (m_translations.contains(map.name)) {
        const auto &tx = m_translations[map.name];
        if (!tx.translation.isEmpty())
            displayMap.description = tx.translation;
        if (!tx.description.isEmpty() && displayMap.description != tx.description)
            displayMap.description += "  —  " + tx.description;
    }
    ov->setParameterHelpProvider([this, originalDescription = map.description,
                                   initialDescription = displayMap.description](const MapInfo &info) {
        MapInfo source = info;
        if (source.description == initialDescription)
            source.description = originalDescription;
        return mapParameterHelp(source, false);
    });
    ov->showMap(romData, displayMap, byteOrder,
                project ? project->originalData : QByteArray{});

    if (project) {
        const QString &desc = displayMap.description;
        QString title = desc.isEmpty() || desc == displayMap.name
                          ? displayMap.name
                          : displayMap.name + QStringLiteral("  \u2014  ") + desc;
        ov->setWindowTitle(title);
    }

    auto *dock = new ads::CDockWidget(m_dockManager, ov->windowTitle());
    dock->setObjectName(QStringLiteral("mapEditor_%1")
                            .arg(mapTreeKey(project, map)));
    dock->setFeatures(ads::CDockWidget::DefaultDockWidgetFeatures
                      | ads::CDockWidget::DockWidgetDeleteOnClose
                      | ads::CDockWidget::CustomCloseHandling);
    dock->setMinimumSize(480, 320);
    dock->setWidget(ov, ads::CDockWidget::ForceNoScrollArea);
    connect(ov, &QWidget::windowTitleChanged,
            dock, &ads::CDockWidget::setWindowTitle);
    connect(ov, &MapEditorView::closeRequested,
            dock, &ads::CDockWidget::requestCloseDockWidget);
    connect(ov, &MapEditorView::floatToggleRequested,
            dock, &ads::CDockWidget::setFloating);
    connect(ov, &MapEditorView::redockRequested, this, [this, dock]() {
        redockWorkspaceDock(dock);
    });

    ads::CDockAreaWidget *tabArea = nullptr;
    if (auto *hex = project ? projectDock(project) : nullptr)
        tabArea = hex->dockAreaWidget();
    for (const auto &record : m_workspaceViews) {
        if (record.project == project
            && record.kind == WorkspaceViewRecord::Kind::MapEditor
            && record.dock) {
            tabArea = record.dock->dockAreaWidget();
            break;
        }
    }
    if (tabArea)
        m_dockManager->addDockWidget(ads::CenterDockWidgetArea, dock, tabArea);
    else
        m_dockManager->addDockWidget(ads::CenterDockWidgetArea, dock);

    registerWorkspaceDock(project, dock, ov, WorkspaceViewRecord::Kind::MapEditor,
                          mapEditorKey(map));

    dock->toggleView(true);
    dock->raise();
    ov->focusEditor();
    m_activeWorkspaceDock = dock;
    updateMapTreeEditorAccents();
}

ads::CDockWidget *MainWindow::mapEditorDock(const MapEditorView *editor) const
{
    if (!editor) return nullptr;
    for (const auto &record : m_workspaceViews) {
        if (record.kind == WorkspaceViewRecord::Kind::MapEditor
            && record.content.data() == editor && record.dock) {
            return record.dock.data();
        }
    }
    return nullptr;
}

bool MainWindow::activateMapEditor(Project *project, const MapInfo &map)
{
    if (!project) return false;
    for (auto *editor : mapEditorViews(project)) {
        if (editor->targetProject() != project
            || !editor->displaysMap(map)) {
            continue;
        }
        if (auto *dock = mapEditorDock(editor)) {
            dock->show();
            dock->raise();
        }
        editor->focusEditor();
        m_activeWorkspaceDock = mapEditorDock(editor);
        updateMapTreeEditorAccents();
        return true;
    }
    return false;
}

void MainWindow::closeMapEditor(MapEditorView *editor)
{
    if (!editor) return;
    if (auto *dock = mapEditorDock(editor)) {
        closeWorkspaceDock(dock);
        return;
    }
    editor->deleteLater();
}

void MainWindow::closeMapEditors(Project *project, const MapInfo *map)
{
    const auto editors = mapEditorViews();
    for (auto *editor : editors) {
        if ((project && editor->targetProject() != project)
            || (map && !editor->displaysMap(*map))) {
            continue;
        }
        closeMapEditor(editor);
    }
}



void MainWindow::onMapActivated(const MapInfo &map, Project *project)
{
    // Track recent maps
    if (project) {
        m_recentMaps.removeIf([&](const QPair<Project*,QString> &p){
            return p.first == project && p.second == map.name;
        });
        m_recentMaps.prepend({project, map.name});
        if (m_recentMaps.size() > 20) m_recentMaps.resize(20);
        refreshRecentMapsStrip();
    }

    // Update current map index
    if (project) {
        m_currentMapIdx = project->maps.indexOf(map);
        // Update data-size toolbar AND m_dataSize to match this map's cell size
        const int ds = map.dataSize;
        m_dataSize = ds;  // sync global state so applyDisplayFormat() uses the right size
        m_dataFloat = false;
        m_act8bit->blockSignals(true);  m_act8bit->setChecked(ds == 1);  m_act8bit->blockSignals(false);
        m_act16bit->blockSignals(true); m_act16bit->setChecked(ds == 2); m_act16bit->blockSignals(false);
        m_act32bit->blockSignals(true); m_act32bit->setChecked(ds >= 4); m_act32bit->blockSignals(false);
        m_actFloat->blockSignals(true); m_actFloat->setChecked(false);   m_actFloat->blockSignals(false);
    }
    // Sync byte order from project
    if (project) {
        m_byteOrder = project->byteOrder;
        if (m_actLo) {
            m_actLo->blockSignals(true);
            m_actLo->setChecked(m_byteOrder == ByteOrder::LittleEndian);
            m_actLo->blockSignals(false);
        }
        if (m_actHi) {
            m_actHi->blockSignals(true);
            m_actHi->setChecked(m_byteOrder == ByteOrder::BigEndian);
            m_actHi->blockSignals(false);
        }
    }

    // Show WinOLS-compatible address: file offset of data start (after inline axes)
    statusBar()->showMessage(
        tr("%1  |  %2  |  Addr: %3  |  %4×%5")
            .arg(map.name, map.type)
            .arg(map.address + map.mapDataOffset, 0, 16).toUpper()
            .arg(map.dimensions.x).arg(map.dimensions.y));

    // Feed selected map context to AI assistant
    if (m_aiAssistant) m_aiAssistant->setSelectedMap(map);

    // Sync the tree directly through the cache built with its leaves; this
    // avoids an O(all map nodes) search after every hex/tree activation.
    if (m_projectTree && project) {
        if (auto *item = m_mapTreeItems.value(mapTreeKey(project, map))) {
            QSignalBlocker blocker(m_projectTree);
            for (QTreeWidgetItem *parent = item->parent(); parent;
                 parent = parent->parent())
                parent->setExpanded(true);
            m_projectTree->setCurrentItem(item);
            m_projectTree->scrollToItem(item);
        }
    }
    updateTrainingGuide();
}

void MainWindow::openMapViewer(Project *project, const MapInfo &map)
{
    if (!project) return;
    const int len = map.length > 0 ? map.length
              : map.dimensions.x * map.dimensions.y * map.dataSize;
    const int dataLen = qMax(map.dataSize, len);
    const int endOffset = static_cast<int>(map.address + map.mapDataOffset) + dataLen;
    if (map.address > static_cast<uint32_t>(INT_MAX)
        || endOffset > project->currentData.size()) {
        statusBar()->showMessage(
            tr("Map \"%1\" address 0x%2 is outside ROM bounds — skipped")
                .arg(map.name).arg(map.address, 0, 16).toUpper(), 5000);
        return;
    }
    openMapEditor(project->currentData, map, project->byteOrder, project);
}

// Keep the most recent map one click away and the full history in the menu.
void MainWindow::refreshRecentMapsStrip()
{
    if (!m_recentMapsButton) return;
    auto *menu = m_recentMapsButton->menu();
    menu->clear();

    constexpr int maxRecentMaps = 5;
    const auto recentGlyph = mapSidebarIcon(UI::Glyph::Table, 13);
    int count = 0;
    for (const auto &entry : m_recentMaps) {
        if (count >= maxRecentMaps) break;
        Project *proj = entry.first;
        const QString &name = entry.second;
        if (!proj || !m_projects.contains(proj)) continue;

        const QString description = name + QStringLiteral("  \u2014  ") + proj->displayName();
        QString menuName = name;
        auto *action = menu->addAction(recentGlyph, menuName.replace(QLatin1Char('&'), QStringLiteral("&&")));
        action->setToolTip(description);
        if (count == 0) {
            const QString visible = m_recentMapLatest->fontMetrics().elidedText(name, Qt::ElideRight, 128);
            QString buttonText = visible;
            m_recentMapLatest->setText(buttonText.replace(QLatin1Char('&'), QStringLiteral("&&")));
            m_recentMapLatest->setAccessibleName(name);
            m_recentMapLatest->setToolTip(description);
        }

        // Activating a map rebuilds the history, so let the menu finish
        // dispatching the action before replacing its entries.
        connect(action, &QAction::triggered, this, [this, proj, name]() {
            if (!m_projects.contains(proj)) return;
            for (const auto &m : proj->maps) {
                if (m.name == name) {
                    onMapActivated(m, proj);
                    return;
                }
            }
            // Fall back to auto-detected list if not found in maps
            for (const auto &m : proj->autoDetectedMaps) {
                if (m.name == name) {
                    onMapActivated(m, proj);
                    return;
                }
            }
        }, Qt::QueuedConnection);
        ++count;
    }
    m_recentMapsButton->setEnabled(count > 0);
    m_recentMapLatest->setVisible(count > 0);
    m_recentMapsEmpty->setVisible(count == 0);
}

void MainWindow::onStatusMessage(const QString &msg)
{
    statusBar()->showMessage(msg);
}

void MainWindow::actBuildSimilarityIndex()
{
    auto *cfg = new winols::Config();
    QStringList roots = cfg->scanFallback();

    // First-run convenience: auto-import paths from ols.cfg if user
    // hasn't configured any roots yet.  Same logic ProjectManagerDlg
    // uses on its WinOLS tab.
    if (roots.isEmpty()) {
        const auto found = winols::OlsCfgParser::extractScanRoots();
        if (!found.isEmpty()) {
            cfg->setScanFallback(found);
            roots = found;
        }
    }
    // dbRoots may also contain Cache_*.db's parent dir which often
    // sits next to the actual .ols folders — include them as scan
    // candidates too.
    for (const QString &r : cfg->dbRoots()) {
        if (!roots.contains(r)) roots << r;
    }

    if (roots.isEmpty()) {
        QMessageBox::warning(this, tr("Similarity index"),
            tr("No scan roots configured.\n\nOpen Project Manager "
               "→ WinOLS Catalog → Settings to import paths from "
               "WinOLS' ols.cfg first."));
        delete cfg;
        return;
    }

    // Confirmation: list the roots, total file count estimate, ETA.
    QString rootsList;
    for (const QString &r : roots) rootsList += "  " + r + "\n";
    auto reply = QMessageBox::question(this, tr("Build similarity index"),
        tr("Scan the following %1 folder(s) recursively for .ols / "
           ".kp / .bin / .rom files and build the similarity index?\n\n"
           "%2\n"
           "This may take a while (potentially hours for terabyte "
           "collections).  You can pause or cancel at any point — "
           "already-processed files are kept.")
            .arg(roots.size())
            .arg(rootsList),
        QMessageBox::Ok | QMessageBox::Cancel,
        QMessageBox::Ok);
    if (reply != QMessageBox::Ok) {
        delete cfg;
        return;
    }

    auto *idx = new winols::SimilarityIndex(this);
    QString err;
    if (!idx->open(&err)) {
        QMessageBox::critical(this, tr("Similarity index"),
            tr("Could not open index database:\n%1").arg(err));
        delete idx;
        delete cfg;
        return;
    }
    winols::BuildIndexProgressDlg dlg(idx, roots, this);
    dlg.exec();
    delete idx;
    delete cfg;
    statusBar()->showMessage(tr("Similarity index ready"), 4000);
}

void MainWindow::actFindSimilarFiles()
{
    Project *p = activeProject();
    if (!p || p->currentData.isEmpty()) {
        statusBar()->showMessage(
            tr("Open a project first to find similar files."), 4000);
        return;
    }
    // Compare against originalData if it differs from currentData
    // (a virgin / un-edited ROM gives the cleanest fingerprint), but
    // fall back to currentData if the project has no separate baseline.
    const QByteArray &needleBytes = !p->originalData.isEmpty()
        ? p->originalData : p->currentData;
    auto *dlg = new winols::SimilarFilesDlg(
        p->filePath.isEmpty() ? p->name : p->filePath, needleBytes, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    connect(dlg, &winols::SimilarFilesDlg::openSimilarRequested,
            this, [this](const QString &path) {
        qCInfo(catFind) << "openSimilarRequested path=" << path;
        QElapsedTimer total; total.start();
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            qCWarning(catFind) << "  cannot open file:" << f.errorString();
            QMessageBox::warning(this, tr("Open similar"),
                tr("Could not read file: %1").arg(f.errorString()));
            return;
        }
        QElapsedTimer step; step.start();
        QByteArray fileData = f.readAll();
        f.close();
        qCInfo(catFind) << "  read" << fileData.size() << "B in"
                        << step.elapsed() << "ms";

        step.restart();
        ols::OlsImportResult result;
        try {
            result = ols::OlsImporter::importFromBytes(fileData);
        } catch (const std::exception &e) {
            qCCritical(catFind) << "  importFromBytes threw:" << e.what();
            QMessageBox::critical(this, tr("Import error"),
                tr("OLS import threw: %1").arg(QString::fromUtf8(e.what())));
            return;
        } catch (...) {
            qCCritical(catFind) << "  importFromBytes threw unknown";
            QMessageBox::critical(this, tr("Import error"),
                tr("OLS import threw an unknown exception"));
            return;
        }
        qCInfo(catFind) << "  importFromBytes done in" << step.elapsed()
                        << "ms; error=" << result.error
                        << " warnings=" << result.warnings.size()
                        << " versions=" << result.versions.size();
        if (!result.error.isEmpty()) {
            QMessageBox::critical(this, tr("Import error"), result.error);
            return;
        }
        step.restart();
        QVector<Project*> projects =
            ols::buildProjectsFromOlsImport(result, path, this);
        qCInfo(catFind) << "  buildProjectsFromOlsImport in"
                        << step.elapsed() << "ms →"
                        << projects.size() << "projects";
        for (Project *p : projects) {
            m_projects.append(p);
            QElapsedTimer t; t.start();
            openProject(p);
            qCInfo(catFind) << "  openProject in" << t.elapsed()
                            << "ms (project mapCount="
                            << p->maps.size() << ")";
        }
        // openProject() already runs broadcastAvailableProjects() + refreshProjectTree()
        // internally; calling them again here is redundant and just slows the open.
        qCInfo(catFind) << "openSimilarRequested done; total="
                        << total.elapsed() << "ms";
    });

    // "Open as comparison" — same import flow as Open, then pop the
    // existing Compare-Hex dialog so the user lands directly in diff view.
    connect(dlg, &winols::SimilarFilesDlg::compareWithRequested,
            this, [this](const QString &path) {
        qCInfo(catFind) << "compareWithRequested path=" << path;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, tr("Open as comparison"),
                tr("Could not read file: %1").arg(f.errorString()));
            return;
        }
        const QByteArray fileData = f.readAll();
        f.close();
        if (fileData.isEmpty()) {
            QMessageBox::warning(this, tr("Open as comparison"),
                tr("File is empty: %1").arg(path));
            return;
        }
        ols::OlsImportResult result;
        try { result = ols::OlsImporter::importFromBytes(fileData); }
        catch (const std::exception &e) {
            QMessageBox::critical(this, tr("Import error"),
                tr("OLS import threw: %1").arg(QString::fromUtf8(e.what())));
            return;
        } catch (...) {
            QMessageBox::critical(this, tr("Import error"),
                tr("OLS import threw an unknown exception"));
            return;
        }
        if (!result.error.isEmpty()) {
            QMessageBox::critical(this, tr("Import error"), result.error);
            return;
        }
        const auto projects =
            ols::buildProjectsFromOlsImport(result, path, this);
        Project *justOpened = nullptr;
        for (Project *p : projects) {
            m_projects.append(p);
            openProject(p);
            if (!justOpened) justOpened = p;
        }
        // Auto-pop HexCompareDlg with the active project on the left and
        // the newly-opened file on the right.
        if (justOpened) {
            // Defer the HexCompareDlg until dock insertion from openProject()
            // settles. Showing a top-level dialog during document creation
            // used to trigger re-entrant layout work on some builds.
            QPointer<MainWindow> self = this;
            QPointer<Project>    rightP = justOpened;
            QTimer::singleShot(0, this, [self, rightP]() {
                if (!self || !rightP) return;
                Project *leftP = nullptr;
                for (Project *p : self->m_projects)
                    if (p && p != rightP) { leftP = p; break; }
                auto *cmp = new HexCompareDlg(
                    QList<Project *>(self->m_projects.begin(),
                                     self->m_projects.end()),
                    leftP, self.data(), rightP.data());
                cmp->setAttribute(Qt::WA_DeleteOnClose);
                cmp->show();
                cmp->raise();
                cmp->activateWindow();
            });
        }
        statusBar()->showMessage(
            tr("Opened %1 as comparison.").arg(QFileInfo(path).fileName()),
            4000);
    });

    dlg->show();
    dlg->raise();
    dlg->activateWindow();
}

void MainWindow::onCloneVersionRequested(Project *parent, int versionIndex)
{
    if (!parent) return;

    // Snapshot bytes for the chosen version.  versionIndex == -1 means
    // "current working copy" (Project::currentData).  Anything >= 0
    // indexes into Project::versions[].
    QByteArray bytes;
    QString    label;
    if (versionIndex < 0) {
        bytes = parent->currentData;
        label = tr("Current");
    } else if (versionIndex < parent->versions.size()) {
        const auto &v = parent->versions[versionIndex];
        bytes = v.data;
        label = v.name.isEmpty()
                  ? tr("Version %1").arg(versionIndex + 1) : v.name;
    } else {
        QMessageBox::warning(this, tr("Open version"),
            tr("Version index %1 out of range").arg(versionIndex));
        return;
    }
    if (bytes.isEmpty()) {
        QMessageBox::warning(this, tr("Open version"),
            tr("That version has no ROM data."));
        return;
    }

    // Build an ephemeral sibling Project mirroring the parent's
    // metadata but with the chosen version's bytes as currentData.
    // No filePath -> autosave will not overwrite the parent's file;
    // user can Save As to persist.
    auto *clone = new Project(this);
    clone->name           = parent->name + QStringLiteral(" — ") + label;
    clone->brand          = parent->brand;
    clone->model          = parent->model;
    clone->vehicleType    = parent->vehicleType;
    clone->ecuType        = parent->ecuType;
    clone->ecuProducer    = parent->ecuProducer;
    clone->ecuSwNumber    = parent->ecuSwNumber;
    clone->ecuNrEcu       = parent->ecuNrEcu;
    clone->ecuNrProd      = parent->ecuNrProd;
    clone->year           = parent->year;
    clone->byteOrder      = parent->byteOrder;
    clone->baseAddress    = parent->baseAddress;
    clone->createdAt      = QDateTime::currentDateTime();
    clone->createdBy      = parent->createdBy;
    clone->maps           = parent->maps;
    clone->groups         = parent->groups;
    clone->a2lContent     = parent->a2lContent;
    clone->starredMaps    = parent->starredMaps;
    clone->currentData    = bytes;
    clone->originalData   = bytes;     // each clone is its own baseline
    clone->modified       = false;

    m_projects.append(clone);
    openProject(clone);
    broadcastAvailableProjects();
    refreshProjectTree();
    statusBar()->showMessage(
        tr("Opened %1 alongside %2").arg(label, parent->name), 5000);
}

void MainWindow::onTreeItemClicked(QTreeWidgetItem *item, int)
{
    // Version-snapshot click → ask to restore that version in the owning
    // project's Hex dock. UserRole+4 holds the snapshot index.
    auto versionVar = item->data(0, Qt::UserRole + 4);
    auto projRootVar = item->data(0, Qt::UserRole);
    auto mapVar      = item->data(0, Qt::UserRole + 2);
    if (versionVar.isValid() && projRootVar.isValid() && !mapVar.isValid()) {
        auto *proj = static_cast<Project *>(projRootVar.value<void *>());
        const int vIdx = versionVar.toInt();
        if (proj && vIdx >= 0 && vIdx < proj->versions.size()) {
            // Raise the project's Hex dock first so any confirmation
            // dialog is centered on the right window.
            openProject(proj);
            const QString vname = proj->versions[vIdx].name;
            auto res = QMessageBox::question(this, tr("Switch Version"),
                tr("Switch to version <b>%1</b>?<br>"
                   "Unsaved changes to the current ROM will be lost.")
                    .arg(vname),
                QMessageBox::Yes | QMessageBox::Cancel);
            if (res == QMessageBox::Yes) {
                proj->restoreVersion(vIdx);
                statusBar()->showMessage(
                    tr("Switched to version %1").arg(vname), 3000);
            }
        }
        return;
    }

    // Project root click → show or reopen its Hex dock
    if (projRootVar.isValid() && !mapVar.isValid()) {
        auto *proj = static_cast<Project *>(projRootVar.value<void *>());
        if (proj) openProject(proj);   // openProject already handles re-show
        return;
    }

    // Folder/group nodes deliberately have no map payload.  Toggle them when
    // the user clicks anywhere on the row, including the folder icon; relying
    // only on QTreeWidget's small disclosure arrow is too easy to miss.
    if (!mapVar.isValid()) {
        if (item->childCount() > 0)
            item->setExpanded(!item->isExpanded());
        return;
    }

    // Map leaves are handled by currentItemChanged, which also covers
    // keyboard navigation without duplicating mouse activation.
}

void MainWindow::activateTreeMapItem(QTreeWidgetItem *item)
{
    if (!item) return;
    const auto mapVar = item->data(0, Qt::UserRole + 2);
    if (!mapVar.isValid()) return;
    const auto map = mapVar.value<MapInfo>();
    auto *project = static_cast<Project *>(
        item->data(0, Qt::UserRole + 1).value<void *>());
    if (!project) return;

    m_currentMapIdx = project->maps.indexOf(map);
    onMapActivated(map, project);
    // Tree navigation must not create a new editor. It only focuses the
    // already-open one; Enter/double-click still opens a missing editor.
    activateMapEditor(project, map);
}

// ── Misc ───────────────────────────────────────────────────────────────────────

void MainWindow::editProjectInfo()
{
    auto *proj = activeProject();
    if (!proj) return;
    ProjectPropertiesDialog dlg(proj, this);
    if (dlg.exec() == QDialog::Accepted)
        refreshProjectTree();
}

// ── Auto-detect Maps (WinOLS-style scanner) ──────────────────────────────────
// Wires ols::MapAutoDetect into the Misc menu. If a project is open we
// scan its currentData; otherwise we fall back to a file-picker. Results are
// shown in a sortable table dialog with "Add selected to project" wired to
// create new MapInfo entries on the active project.
void MainWindow::actAutoDetectMaps()
{
    Project *proj = activeProject();
    QByteArray romBytes;
    quint32    baseAddr = 0;
    QString    sourceLabel;

    if (proj && !proj->currentData.isEmpty()) {
        romBytes    = proj->currentData;
        baseAddr    = proj->baseAddress;
        sourceLabel = proj->displayName();
    } else {
        // Fallback: file picker (no project loaded)
        QString path = QFileDialog::getOpenFileName(
            this, tr("Select ROM to scan"),
            QString(), tr("ROM files (*.bin *.hex *.rom *.mpc);;All files (*)"));
        if (path.isEmpty()) return;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, tr("Auto-detect Maps"),
                                 tr("Could not open file:\n%1").arg(path));
            return;
        }
        romBytes    = f.readAll();
        sourceLabel = QFileInfo(path).fileName();
    }
    if (romBytes.isEmpty()) {
        QMessageBox::information(this, tr("Auto-detect Maps"),
                                 tr("ROM is empty — nothing to scan."));
        return;
    }

    // ── Run the scan with a busy progress dialog (it may take 5-30s) ────
    QProgressDialog progress(
        tr("Scanning ROM for map candidates…\nSource: %1\nSize: %2 KB")
            .arg(sourceLabel).arg(romBytes.size() / 1024),
        QString(), 0, 0, this);
    progress.setWindowTitle(tr("Auto-detect Maps"));
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(300);
    progress.setValue(0);
    progress.show();
    QApplication::processEvents();

    QFutureWatcher<QVector<ols::MapCandidate>> watcher;
    QEventLoop loop;
    connect(&watcher,
            &QFutureWatcher<QVector<ols::MapCandidate>>::finished,
            &loop, &QEventLoop::quit);
    QFuture<QVector<ols::MapCandidate>> fut = QtConcurrent::run(
        [romBytes, baseAddr]() {
            ols::MapAutoDetectOptions opts;
            opts.topN = 500;   // strict mode: top candidates only (#25)
            return ols::MapAutoDetect::scan(romBytes, baseAddr, opts);
        });
    watcher.setFuture(fut);
    loop.exec();
    progress.close();

    QVector<ols::MapCandidate> candidates = fut.result();
    if (candidates.isEmpty()) {
        QMessageBox::information(this, tr("Auto-detect Maps"),
            tr("No map candidates found in the ROM."));
        return;
    }

    // ── Result dialog: sortable table + Add/Cancel ─────────────────────
    QDialog dlg(this);
    dlg.setWindowTitle(tr("Auto-detected Map Candidates — %1 (%2)")
                           .arg(sourceLabel).arg(candidates.size()));
    dlg.resize(900, 600);

    auto *layout = new QVBoxLayout(&dlg);
    layout->addWidget(UI::makeDialogIntro(tr("Candidate maps"),
        tr("These locations were inferred from the ROM. Check the address and dimensions before adding them.")));
    auto *info = UI::makeHelpLabel(tr("Found %1 candidate map(s). Select rows and click "
        "“Add selected” to create them in the active project.").arg(candidates.size()), &dlg);
    layout->addWidget(info);

    auto *table = new QTableWidget(candidates.size(), 6, &dlg);
    table->setHorizontalHeaderLabels(
        QStringList() << tr("Name") << tr("Address") << tr("W × H")
                      << tr("Bits") << tr("Score") << tr("Reason"));
    table->horizontalHeaderItem(2)->setToolTip(tr("Number of columns × rows in the proposed table."));
    table->horizontalHeaderItem(4)->setToolTip(tr("The score reflects how strongly the byte pattern resembles a calibration map."));
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setAlternatingRowColors(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSortingEnabled(false);    // populate first, then enable
    table->verticalHeader()->setVisible(false);

    for (int i = 0; i < candidates.size(); ++i) {
        const auto &c = candidates[i];
        auto *nameItem = new QTableWidgetItem(c.name);
        nameItem->setData(Qt::UserRole, i);     // back-ref into vector
        table->setItem(i, 0, nameItem);

        auto *addrItem = new QTableWidgetItem(
            QStringLiteral("0x%1").arg(c.romAddress, 8, 16, QLatin1Char('0')).toUpper());
        addrItem->setData(Qt::UserRole, c.romAddress);   // numeric sort key
        table->setItem(i, 1, addrItem);

        auto *dimItem = new QTableWidgetItem(QStringLiteral("%1 × %2")
                                                 .arg(c.width).arg(c.height));
        dimItem->setData(Qt::UserRole, int(c.width * c.height));
        table->setItem(i, 2, dimItem);

        auto *bitsItem = new QTableWidgetItem(
            QString::number(int(c.cellBytes) * 8) +
            (c.cellSigned ? QStringLiteral(" s") : QStringLiteral(" u")));
        bitsItem->setData(Qt::UserRole, int(c.cellBytes));
        table->setItem(i, 3, bitsItem);

        auto *scoreItem = new QTableWidgetItem(
            QString::number(c.score, 'f', 3));
        scoreItem->setData(Qt::UserRole, c.score);
        table->setItem(i, 4, scoreItem);

        table->setItem(i, 5, new QTableWidgetItem(c.reason));
    }
    table->setSortingEnabled(true);
    table->sortByColumn(4, Qt::DescendingOrder);   // best score first
    table->resizeColumnsToContents();
    layout->addWidget(table, 1);

    auto *btnRow = new QHBoxLayout();
    auto *addBtn = new QPushButton(tr("Add selected to project"), &dlg);
    auto *cancelBtn = new QPushButton(tr("Close"), &dlg);
    addBtn->setDefault(true);
    addBtn->setEnabled(proj != nullptr);
    if (!proj) {
        addBtn->setToolTip(tr("Open or create a project to import these maps."));
    }
    btnRow->addStretch(1);
    btnRow->addWidget(addBtn);
    btnRow->addWidget(cancelBtn);
    layout->addLayout(btnRow);

    QObject::connect(cancelBtn, &QPushButton::clicked, &dlg, &QDialog::reject);
    QObject::connect(addBtn,    &QPushButton::clicked, &dlg, [&]() {
        if (!proj) { dlg.accept(); return; }
        QSet<int> rows;
        for (auto *it : table->selectedItems()) rows.insert(it->row());
        if (rows.isEmpty()) {
            QMessageBox::information(&dlg, tr("Auto-detect Maps"),
                tr("No rows selected."));
            return;
        }
        int added = 0;
        for (int row : rows) {
            QTableWidgetItem *first = table->item(row, 0);
            if (!first) continue;
            int idx = first->data(Qt::UserRole).toInt();
            if (idx < 0 || idx >= candidates.size()) continue;
            const auto &c = candidates[idx];
            MapInfo m;
            m.name           = c.name;
            m.description    = tr("Auto-detected: %1").arg(c.reason);
            m.type           = (c.height <= 1) ? QStringLiteral("CURVE")
                                               : QStringLiteral("MAP");
            m.rawAddress     = c.romAddress;
            m.address        = (c.romAddress >= proj->baseAddress)
                                 ? c.romAddress - proj->baseAddress : c.romAddress;
            m.dimensions.x   = int(c.width);
            m.dimensions.y   = int(c.height);
            m.dataSize       = c.cellBytes;
            m.dataSigned     = c.cellSigned;
            m.length         = m.dimensions.x * m.dimensions.y * m.dataSize;
            m.cellDataType   = (c.cellBytes == 1) ? 1 : (c.bigEndian ? 2 : 3);
            m.cellBigEndian  = c.bigEndian;
            m.linkConfidence = 100;
            // Skip if a map with same name+address already exists.
            bool dup = false;
            for (const auto &ex : proj->maps) {
                if (ex.name == m.name && ex.address == m.address) { dup = true; break; }
            }
            if (!dup) { proj->maps.append(m); ++added; }
        }
        if (added > 0) {
            proj->modified = true;
            emit proj->dataChanged();
            refreshProjectTree();
        }
        QMessageBox::information(&dlg, tr("Auto-detect Maps"),
            tr("Added %1 new map(s) to the project.").arg(added));
        dlg.accept();
    });

    dlg.exec();
}

// ── Helpers ───────────────────────────────────────────────────────────────────

MainWindow::MapEditorKey MainWindow::mapEditorKey(const MapInfo &map)
{
    return {map.id.trimmed(), map.cellDataStart()};
}

ads::CDockWidget *MainWindow::projectDock(Project *project) const
{
    return project ? m_projectDocks.value(project).data() : nullptr;
}

QList<ProjectView *> MainWindow::projectViews() const
{
    QList<ProjectView *> views;
    for (const auto &record : m_workspaceViews) {
        if (record.kind != WorkspaceViewRecord::Kind::HexView || !record.content)
            continue;
        if (auto *view = qobject_cast<ProjectView *>(record.content.data()))
            views.append(view);
    }
    return views;
}

ProjectView *MainWindow::projectViewAt(int index) const
{
    const auto views = projectViews();
    return index >= 0 && index < views.size() ? views.at(index) : nullptr;
}

ProjectView *MainWindow::activeProjectView() const
{
    if (m_activeWorkspaceDock) {
        for (const auto &record : m_workspaceViews) {
            if (record.dock != m_activeWorkspaceDock) {
                continue;
            }
            if (record.kind == WorkspaceViewRecord::Kind::HexView) {
                if (auto *view = qobject_cast<ProjectView *>(record.content.data()))
                    return view;
            }
            for (const auto &hexRecord : m_workspaceViews) {
                if (hexRecord.project != record.project
                    || hexRecord.kind != WorkspaceViewRecord::Kind::HexView) {
                    continue;
                }
                if (auto *view = qobject_cast<ProjectView *>(hexRecord.content.data()))
                    return view;
            }
            return nullptr;
        }
    }
    const auto views = projectViews();
    return views.isEmpty() ? nullptr : views.constLast();
}

QList<MapEditorView *> MainWindow::mapEditorViews(Project *project) const
{
    QList<MapEditorView *> editors;
    for (const auto &record : m_workspaceViews) {
        if (record.kind != WorkspaceViewRecord::Kind::MapEditor
            || (project && record.project != project) || !record.content) {
            continue;
        }
        if (auto *editor = qobject_cast<MapEditorView *>(record.content.data()))
            editors.append(editor);
    }
    return editors;
}

MapEditorView *MainWindow::activeMapEditor() const
{
    if (!m_activeWorkspaceDock) return nullptr;
    for (const auto &record : m_workspaceViews) {
        if (record.dock != m_activeWorkspaceDock
            || record.kind != WorkspaceViewRecord::Kind::MapEditor) {
            continue;
        }
        return qobject_cast<MapEditorView *>(record.content.data());
    }
    return nullptr;
}

ads::CDockWidget *MainWindow::findMapEditorDock(Project *project, const MapInfo &map) const
{
    const MapEditorKey key = mapEditorKey(map);
    for (const auto &record : m_workspaceViews) {
        if (record.project == project && record.kind == WorkspaceViewRecord::Kind::MapEditor
            && record.mapKey == key && record.dock) {
            return record.dock.data();
        }
    }
    return nullptr;
}

void MainWindow::updateMapEditorKey(Project *project, MapEditorView *editor,
                                    const MapInfo &map)
{
    for (auto &record : m_workspaceViews) {
        if (record.project == project
            && record.kind == WorkspaceViewRecord::Kind::MapEditor
            && record.content == editor) {
            record.mapKey = mapEditorKey(map);
            return;
        }
    }
}

void MainWindow::registerWorkspaceDock(Project *project, ads::CDockWidget *dock,
                                       QWidget *content, WorkspaceViewRecord::Kind kind,
                                       const MapEditorKey &key)
{
    if (!project || !dock || !content) return;
    dock->installEventFilter(this);
    m_workspaceViews.append({project, dock, content, kind, key});
    if (kind == WorkspaceViewRecord::Kind::HexView)
        m_projectDocks.insert(project, dock);

    connect(dock, &ads::CDockWidget::viewToggled, &m_workspaceConnections,
            [this, dock](bool open) {
        if (!open) return;
        m_activeWorkspaceDock = dock;
        onWorkspaceDockActivated();
        updateMapTreeEditorAccents();
    });
    connect(dock, &ads::CDockWidget::closeRequested, &m_workspaceConnections, [this, dock]() {
        closeWorkspaceDock(dock);
    });
    connect(dock, &QObject::destroyed, &m_workspaceConnections, [this, project, dock, kind]() {
        unregisterWorkspaceDock(dock);
        if (kind == WorkspaceViewRecord::Kind::HexView
            && m_projectDocks.value(project) == dock) {
            m_projectDocks.remove(project);
        }
        if (m_activeWorkspaceDock == dock)
            m_activeWorkspaceDock = nullptr;
        requestProjectFinalization(project, CloseIntent::UnreferencedViewClose);
        updateMapTreeEditorAccents();
    });
}

void MainWindow::unregisterWorkspaceDock(ads::CDockWidget *dock)
{
    m_workspaceViews.removeIf([dock](const WorkspaceViewRecord &record) {
        return record.dock.data() == dock || !record.dock;
    });
}

void MainWindow::redockWorkspaceDock(ads::CDockWidget *dock)
{
    if (!m_dockManager || !dock || !dock->isFloating())
        return;

    const WorkspaceViewRecord *source = nullptr;
    for (const auto &record : m_workspaceViews) {
        if (record.dock == dock) {
            source = &record;
            break;
        }
    }
    if (!source)
        return;

    // Prefer an existing document of the same project. This returns a map to
    // its Hex tab group and keeps cross-project arrangements independent.
    ads::CDockAreaWidget *targetArea = nullptr;
    if (auto *hex = projectDock(source->project); hex && hex != dock
        && !hex->isFloating()) {
        targetArea = hex->dockAreaWidget();
    }
    if (!targetArea) {
        for (const auto &record : m_workspaceViews) {
            if (record.project == source->project && record.dock
                && record.dock != dock && !record.dock->isFloating()) {
                targetArea = record.dock->dockAreaWidget();
                break;
            }
        }
    }

    if (targetArea)
        m_dockManager->addDockWidget(ads::CenterDockWidgetArea, dock, targetArea);
    else
        m_dockManager->addDockWidget(ads::CenterDockWidgetArea, dock);

    dock->toggleView(true);
    dock->raise();
    m_activeWorkspaceDock = dock;
    onWorkspaceDockActivated();
    updateMapTreeEditorAccents();
}

bool MainWindow::closeWorkspaceDock(ads::CDockWidget *dock)
{
    if (!dock)
        return false;

    Project *project = nullptr;
    for (const auto &record : m_workspaceViews) {
        if (record.dock == dock)
            project = record.project;
    }
    if (!project)
        return false;

    int liveViewCount = 0;
    for (const auto &record : m_workspaceViews)
        if (record.project == project && record.dock)
            ++liveViewCount;

    const bool forceDocumentClose = m_forceProjectClose.contains(project);
    if (!forceDocumentClose && liveViewCount <= 1 && qgetenv("RX14_LUA_TEST") != "1") {
        QScopedValueRollback guard(m_pauseAutoSave, true);
        if (!confirmProjectClose(project))
            return false;
        for (auto *child : std::as_const(m_projects))
            if (child->parentProject == project && !confirmProjectClose(child))
                return false;
    }

    // Force-close bypasses ADS's CustomCloseHandling guard after the above
    // policy has allowed it. Destruction unregisters the record and schedules
    // document finalization if this was the final visible document.
    dock->closeDockWidget();
    return true;
}

void MainWindow::requestProjectFinalization(Project *project, CloseIntent intent)
{
    if (!project || !m_projects.contains(project)) return;
    if (intent == CloseIntent::ExplicitProjectClose) {
        m_forceProjectClose.insert(project);
        const auto records = m_workspaceViews;
        for (const auto &record : records)
            if (record.project == project && record.dock)
                record.dock->closeDockWidget();
    }
    finalizeProjectWhenUnreferenced(project);
}

// Cleanup helper invoked after ADS dock destruction has unwound.  Mutating
// document ownership during a dock close causes re-entrant relayout/close
// work, so model teardown remains deferred to the next event-loop turn.
void MainWindow::finalizeClosedProject(Project *p)
{
    if (!p) return;
    m_finalizationScheduled.remove(p);
    m_forceProjectClose.remove(p);
    forgetPendingProject(p);
    m_promptedFirstSave.remove(p);
    qCInfo(catFind) << "finalizeClosedProject:" << p->name;
    cancelMapScan(p);
    luaClearLastCreatedMap(p);
    if (m_savepoints && m_savepoints->project() == p)
        m_savepoints->attachTo(nullptr);
    m_projects.removeAll(p);
    m_recentMaps.removeIf([p](const QPair<Project *, QString> &e) {
        return e.first == p;
    });
    // Explicit finalization owns every remaining dock. Normally this list is
    // empty; it is non-empty for a forced project close or linked children.
    const auto records = m_workspaceViews;
    for (const auto &record : records)
        if (record.project == p && record.dock)
            record.dock->closeDockWidget();
    // If this is a parent, also close any still-open linked-ROM children
    if (!p->isLinkedRom) {
        QVector<Project *> children;
        for (Project *c : m_projects) {
            if (c->isLinkedRom && c->parentProject == p)
                children.append(c);
        }
        for (Project *c : children) {
            cancelMapScan(c);
            forgetPendingProject(c);
            m_promptedFirstSave.remove(c);
            if (m_savepoints && m_savepoints->project() == c)
                m_savepoints->attachTo(nullptr);
            m_projects.removeAll(c);
            const auto childRecords = m_workspaceViews;
            for (const auto &record : childRecords)
                if (record.project == c && record.dock)
                    record.dock->closeDockWidget();
            c->deleteLater();
        }
    }
    p->deleteLater();
    refreshProjectTree();
    refreshRecentMapsStrip();
    broadcastAvailableProjects();
}

QString MainWindow::mapParameterHelp(const MapInfo &map, bool changed) const
{
    const QString description = map.description.trimmed() == map.name.trimmed()
        ? QString() : map.description.trimmed();
    // Match both identifiers and source descriptions. Imported identifiers can
    // be reused, so the name alone cannot establish a parameter's meaning.
    static constexpr struct {
        const char *name;
        const char *description;
        const char *explanation;
    } glossary[] = {
        {"BOOST_REQUEST", "Boost pressure target",
         QT_TR_NOOP("Target boost pressure. The ECU uses engine speed and load to look up the boost pressure it is aiming for. The table shows a target, which can differ from measured pressure.")},
        {"DIAGNOSTIC_THRESHOLD", "Diagnostic threshold",
         QT_TR_NOOP("Diagnostic threshold. The diagnostic logic compares a reading with this limit. The source definition identifies the reading.")},
        {"DRIVER_WISH_PEDAL", "Driver wish pedal position",
         QT_TR_NOOP("Accelerator pedal demand. This shows the driving request the ECU reads from the pedal input.")},
        {"EGR_RATE", "AGR EGR rate reference",
         QT_TR_NOOP("Exhaust gas recirculation reference. This describes how much exhaust is routed back to the engine intake.")},
        {"IDLE_SPEED_REQUEST", "Idle speed",
         QT_TR_NOOP("Idle speed target. This is the speed the ECU aims to maintain when the engine is idling.")},
        {"IGNITION_ADVANCE", "Ignition spark angle example",
         QT_TR_NOOP("Ignition timing example. This shows when the spark plug fires in the engine cycle.")},
        {"INJECTION_QUANTITY", "Injection duration example",
         QT_TR_NOOP("Injection duration example. This demo shows how long a fuel injection lasts.")},
        {"LAMBDA_TARGET", "Lambda air-fuel target",
         QT_TR_NOOP("Target lambda. This is the desired air-to-fuel ratio relative to the theoretical ratio. A value of 1 is the theoretical ratio.")},
        {"NOX_MODEL", "NOx model (fictional)",
         QT_TR_NOOP("Nitrogen oxides model. This is a fictional example of values used by an emissions model.")},
        {"RAIL_PRESSURE_REQUEST", "Rail pressure request",
         QT_TR_NOOP("Fuel rail pressure target. This is the pressure the common-rail fuel system aims to reach.")},
        {"SMOKE_LIMITER", "Smoke limiter",
         QT_TR_NOOP("Smoke limit. This table limits fueling to reduce excessive black smoke.")},
        {"THERMAL_PROTECTION", "Temperature protection",
         QT_TR_NOOP("Temperature protection. These values are used by temperature protection logic.")},
        {"TORQUE_MAX", "Torque limiter",
         QT_TR_NOOP("Torque limit. This shows the maximum requested torque allowed for the listed conditions.")},
        {"WASTEGATE_REQUEST", "Wastegate turbo control",
         QT_TR_NOOP("Turbo wastegate request. This is a request for the valve that lets exhaust bypass the turbine.")},
    };
    const bool chineseUi = AppConfig::languageDefaultsToLongNames();
    static const QRegularExpression han(QStringLiteral("\\p{Han}"));
    const auto inUiLanguage = [chineseUi](const QString &s) {
        return !s.isEmpty() && (!chineseUi || s.contains(han));
    };

    QString explanation;
    const auto *known = std::find_if(std::begin(glossary), std::end(glossary), [&](const auto &entry) {
        return map.name == QLatin1String(entry.name)
            && description.compare(QLatin1String(entry.description), Qt::CaseInsensitive) == 0;
    });
    if (known != std::end(glossary))
        explanation = tr(known->explanation);
    else if (inUiLanguage(description))
        explanation = description;

    QString translatedName;
    const auto translation = m_translations.constFind(map.name);
    if (translation != m_translations.cend()) {
        const QString translatedDescription = translation->description.trimmed();
        if (explanation.isEmpty() && inUiLanguage(translatedDescription))
            explanation = translatedDescription;
        const QString name = translation->translation.trimmed();
        if (inUiLanguage(name) && name != map.name && name != explanation)
            translatedName = name;
    }

    const auto html = [](const QString &plain) {
        return plain.toHtmlEscaped().replace(QLatin1Char('\n'), QStringLiteral("<br>"));
    };
    QStringList sections;
    sections << QStringLiteral("<b>%1</b>").arg(html(map.name));
    if (!translatedName.isEmpty())
        sections << html(translatedName);
    if (explanation.isEmpty()) {
        explanation = chineseUi
            ? tr("No confirmed Chinese explanation is available for this parameter. Refer to the source definition.")
            : tr("No description is available for this parameter.");
    }
    sections << html(explanation);

    QString shape;
    if (map.type == QLatin1String("MAP"))
        shape = tr("Calibration table · %1 columns × %2 rows").arg(map.dimensions.x).arg(map.dimensions.y);
    else if (map.type == QLatin1String("CURVE"))
        shape = tr("Calibration curve · %1 points").arg(qMax(map.dimensions.x, map.dimensions.y));
    else if (map.type == QLatin1String("VALUE"))
        shape = tr("Single calibration value");
    else if (map.type == QLatin1String("VAL_BLK"))
        shape = tr("Calibration value block");

    const auto address = [](quint64 value) {
        return QStringLiteral("0x%1").arg(QString::number(value, 16).toUpper().rightJustified(8, QLatin1Char('0')));
    };
    QStringList locations;
    if (!shape.isEmpty())
        locations << html(shape);
    if (map.mapDataOffset > 0)
        locations << html(tr("Definition starts at ROM offset %1").arg(address(map.address)));
    locations << html(tr("First data cell starts at ROM offset %1")
                          .arg(address(quint64(map.address) + map.mapDataOffset)));
    const QString unit = map.scaling.unit.trimmed();
    const QString unitHint = html(unit.isEmpty() ? tr("Parameter unit is not defined.")
                                                 : tr("Parameter unit: %1").arg(unit));
    locations << unitHint;
    sections << locations.join(QStringLiteral("<br>"));
    if (!description.isEmpty() && description != explanation)
        sections << QStringLiteral("<b>%1</b><br>%2").arg(html(tr("Original description")), html(description));
    if (!map.userNotes.trimmed().isEmpty())
        sections << QStringLiteral("<b>%1</b><br>%2").arg(html(tr("Project note")), html(map.userNotes.trimmed()));
    if (changed)
        sections << html(tr("Map values differ from the original ROM."));
    return sections.join(QStringLiteral("<br>"));
}

bool MainWindow::eventFilter(QObject *obj, QEvent *ev)
{
    if (ev->type() == QEvent::ToolTip && m_projectTree && obj == m_projectTree->viewport()) {
        const auto *help = static_cast<QHelpEvent *>(ev);
        if (const auto *item = m_projectTree->itemAt(help->pos())) {
            const QVariant data = item->data(0, Qt::UserRole + 2);
            if (data.canConvert<MapInfo>()) {
                QWidget *viewport = m_projectTree->viewport();
                const QRect row = m_projectTree->visualItemRect(item);
                const auto tip = QStringLiteral("<table width='306' cellspacing='0' cellpadding='0'><tr><td>%1</td></tr></table>")
                                     .arg(mapParameterHelp(data.value<MapInfo>(), item->data(0, Qt::UserRole + 3).toBool()));
                QToolTip::showText(help->globalPos(), tip,
                                   viewport, QRect(0, row.top(), viewport->width(), row.height()));
                return true;
            }
        }
    }

    ads::CDockWidget *dock = qobject_cast<ads::CDockWidget *>(obj);
    if (!dock && obj) dock = qobject_cast<ads::CDockWidget *>(obj->parent());

    if (dock && (ev->type() == QEvent::FocusIn || ev->type() == QEvent::WindowActivate)) {
        m_activeWorkspaceDock = dock;
        onWorkspaceDockActivated();
        updateMapTreeEditorAccents();
    }
    return QMainWindow::eventFilter(obj, ev);
}

ProjectView *MainWindow::activeView() const
{
    return activeProjectView();
}

Project *MainWindow::activeProject() const
{
    if (m_activeWorkspaceDock) {
        for (const auto &record : m_workspaceViews) {
            if (record.dock == m_activeWorkspaceDock && record.project)
                return record.project;
        }
    }
    auto *v = activeView();
    return v ? v->project() : nullptr;
}

bool MainWindow::hasOpenMapEditors(Project *project) const
{
    for (const auto &record : m_workspaceViews)
        if (record.project == project && record.kind == WorkspaceViewRecord::Kind::MapEditor
            && record.dock) return true;
    return false;
}

bool MainWindow::hasVisibleProjectView(Project *project) const
{
    return projectDock(project) != nullptr;
}

void MainWindow::finalizeProjectWhenUnreferenced(Project *project)
{
    if (!project || !m_projects.contains(project)
        || hasOpenMapEditors(project) || hasVisibleProjectView(project)
        || m_finalizationScheduled.contains(project)) {
        return;
    }

    m_finalizationScheduled.insert(project);
    const QPointer<Project> projectGuard(project);
    QTimer::singleShot(0, this, [this, projectGuard]() {
        if (!projectGuard) return;
        Project *project = projectGuard.data();
        m_finalizationScheduled.remove(project);
        if (!m_projects.contains(project) || hasOpenMapEditors(project)
            || hasVisibleProjectView(project)) {
            return;
        }
        finalizeClosedProject(project);
    });
}

// ── Drag & drop ───────────────────────────────────────────────────────────────

void MainWindow::dragEnterEvent(QDragEnterEvent *e)
{
    if (e->mimeData()->hasUrls()) e->acceptProposedAction();
}

void MainWindow::dropEvent(QDropEvent *e)
{
    for (const auto &url : e->mimeData()->urls()) {
        QString path = url.toLocalFile();
        // Route by file extension: overlays (KP/A2L/XDF/CSV) apply to the
        // active project; a project file opens; everything else is a ROM.
        const QString ext = QFileInfo(path).suffix().toLower();
        if (ext == QLatin1String("rx14proj")) {
            QString error;
            if (!openProjectFile(path, &error)) reportProjectOpenFailure(path, error);
        } else if (ext == QLatin1String("a2l") || ext == QLatin1String("dam")
                   || ext == QLatin1String("damos")) {
            actImportA2L(path);
        } else if (ext == QLatin1String("kp")) {
            actImportKP(path);
        } else if (ext == QLatin1String("xdf")) {
            actImportXdf(path);
        } else if (ext == QLatin1String("json")) {
            actImportOlsJson(path);
        } else if (ext == QLatin1String("csv")) {
            if (auto *proj = activeProject())
                MapPackDlg::importPack(proj, this, /*preferCsv=*/true, path);
            else
                QMessageBox::information(this, tr("Import Map List"),
                    tr("Open a project with ROM data first to import a map list."));
        } else {
            if (auto *project = readNewRomProject(path)) reviewRomImport(project);
        }
    }
}

void MainWindow::applyUiTheme()
{
    const AppColors &c = AppConfig::instance().colors;

    qApp->setStyleSheet(Theme::applicationStyleSheet());
    Theme::refreshLocalStyleSheets();
    updateToolbarIcons();

    // Dock chrome follows the theme too (rebuilds ADS's sheet from scratch,
    // so repeated re-themes never stack overrides).
    applyDockManagerTheme();

    // Left panel & tree
    m_treeFontDecrease->setIcon(UI::icon(UI::Glyph::Minus, c.uiText, 14));
    m_treeFontIncrease->setIcon(UI::icon(UI::Glyph::Plus, c.uiText, 14));
    m_filterChangedBtn->setIcon(modifiedFilterIcon(m_filterChangedBtn->isChecked()));
    for (const auto &[button, glyph] : {
         std::pair{m_chipAll, UI::Glyph::Library},
         std::pair{m_chipModified, UI::Glyph::Edit},
         std::pair{m_chipStarred, UI::Glyph::Star},
         std::pair{m_chipRecent, UI::Glyph::History},
         std::pair{m_chipValue, UI::Glyph::Value},
         std::pair{m_chipCurve, UI::Glyph::Curve},
         std::pair{m_chipMap, UI::Glyph::Table}}) {
        button->setIcon(mapSidebarIcon(glyph, 16));
    }
    m_btnTranslateAll->setIcon(mapSidebarIcon(UI::Glyph::Assistant, 12));
    m_recentMapsButton->setIcon(mapSidebarIcon(UI::Glyph::History, 13));
    m_recentMapLatest->setIcon(mapSidebarIcon(UI::Glyph::Table, 13));
    for (auto *action : m_recentMapsButton->menu()->actions())
        action->setIcon(m_recentMapLatest->icon());
    QHash<int, QIcon> treeIcons;
    for (QTreeWidgetItemIterator it(m_projectTree); *it; ++it) {
        const auto glyph = (*it)->data(0, kTreeGlyphRole);
        if (glyph.isValid())
            (*it)->setIcon(0, cachedTreeIcon(treeIcons, static_cast<UI::Glyph>(glyph.toInt())));
    }

    auto hex = [](const QColor &col) { return col.name(); };
    auto rgba = [](const QColor &col) {
        return QString("rgba(%1,%2,%3,%4)")
            .arg(col.red()).arg(col.green()).arg(col.blue())
            .arg(QString::number(col.alphaF(), 'f', 2));
    };
    m_projectTree->setStyleSheet(QString(
        "QTreeWidget { background:%1; color:%2;"
        "  border:1px solid transparent; alternate-background-color:%3; }"
        "QTreeWidget:focus { border-color:%8; }"
        "QTreeWidget::item { padding-top:0; padding-bottom:0; min-height:18px; }"
        "QTreeWidget::item:selected { background:%4; color:%2; }"
        "QTreeWidget::branch { background:%1; }"
        "QHeaderView::section { background:%5; color:%6; font-size:8pt; font-weight:600;"
        "  border:none; border-bottom:1px solid %7; padding:4px 6px; }")
        .arg(hex(c.treeBg))
        .arg(hex(c.uiText))
        .arg(hex(c.uiPanel))
        .arg(rgba(c.treeSelected))
        .arg(hex(c.uiPanel))
        .arg(hex(c.uiTextDim))
        .arg(hex(c.uiBorder))
        .arg(c.uiAccent.lighter(140).name()));
    updateMapTreeEditorAccents();

    // Update bar
    if (m_updateBar) {
        m_updateBar->setStyleSheet(QString(
            "QFrame{background:qlineargradient(x1:0,y1:0,x2:1,y2:0,"
            "stop:0 rgba(%1,0.15), stop:0.5 rgba(%1,0.08), stop:1 rgba(%1,0.15));"
            "border-bottom:1px solid rgba(%1,0.4);padding:0}")
            .arg(QString("%1,%2,%3").arg(c.uiAccent.red()).arg(c.uiAccent.green()).arg(c.uiAccent.blue())));
        if (m_updateLabel)
            m_updateLabel->setStyleSheet("color:" + c.uiText.name() + ";font-size:9pt;font-weight:500");
        if (auto *close = m_updateBar->findChild<QPushButton *>(QStringLiteral("updateBarClose")))
            close->setIcon(UI::icon(UI::Glyph::Close, c.uiTextDim, 15));
    }

    // Force full repaint on all open views — schedule a deferred
    // repaint so the stylesheet changes have fully propagated.
    QTimer::singleShot(0, this, [this]() {
        for (const auto &record : std::as_const(m_workspaceViews)) {
            if (!record.content) continue;
            record.content->setStyleSheet(record.content->styleSheet());
            record.content->update();
            // Recurse into child widgets (waveform, hex, overlay)
            for (auto *child : record.content->findChildren<QWidget*>())
                child->update();
        }
        // Also repaint the welcome page if visible
        if (m_welcomePage) {
            m_welcomePage->setStyleSheet(m_welcomePage->styleSheet());
            m_welcomePage->update();
            for (auto *child : m_welcomePage->findChildren<QWidget*>())
                child->update();
        }
    });
}

// ── Auto-detect ECU (73-detector chain port) ─────────────────────────────────
// Wires ols::EcuAutoDetect into the Misc menu. Uses the active project's
// ROM if one is loaded, otherwise opens a file picker for raw .bin/.hex/.s19.
// Result is shown in a modal dialog with HW/SW/family/data-area summary.
void MainWindow::actAutoDetectEcu()
{
    Project *proj = activeProject();
    QByteArray romBytes;
    QString    sourceLabel;
    QString    sourcePath;     // for filename-based HEX/SREC sniffing

    if (proj && !proj->currentData.isEmpty()) {
        romBytes    = proj->currentData;
        sourceLabel = proj->displayName();
    } else {
        // Fallback: file picker (no project loaded)
        const QString path = QFileDialog::getOpenFileName(
            this, tr("Select ROM to identify"),
            QString(),
            tr("ECU dumps (*.bin *.hex *.rom *.s19 *.srec *.s28 *.s37 *.mpc);;"
               "All files (*)"));
        if (path.isEmpty()) return;
        QFile f(path);
        if (!f.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, tr("Auto-detect ECU"),
                                 tr("Could not open file:\n%1").arg(path));
            return;
        }
        romBytes    = f.readAll();
        sourcePath  = path;
        sourceLabel = QFileInfo(path).fileName();
    }
    if (romBytes.isEmpty()) {
        QMessageBox::information(this, tr("Auto-detect ECU"),
                                 tr("ROM is empty — nothing to detect."));
        return;
    }

    // If the file looks like Intel-HEX or SREC (ASCII envelope), decode it
    // to a flat binary first. This is done unconditionally because some
    // .bin files are actually misnamed HEX, and decode_rom() is a no-op
    // when the bytes are already binary.
    QByteArray flat = ols::EcuAutoDetect::decodeRom(romBytes, sourcePath);
    const bool decoded = flat.size() != romBytes.size();

    // Long flashes (8-19 MB after HEX decode) may take a noticeable beat;
    // a brief busy dialog is friendlier than a frozen UI.
    QProgressDialog progress(
        tr("Identifying ECU…\nSource: %1\nSize: %2 KB%3")
            .arg(sourceLabel).arg(flat.size() / 1024)
            .arg(decoded ? tr(" (decoded from %1 to %2 KB)")
                              .arg(romBytes.size() / 1024)
                              .arg(flat.size() / 1024)
                         : QString()),
        QString(), 0, 0, this);
    progress.setWindowTitle(tr("Auto-detect ECU"));
    progress.setWindowModality(Qt::WindowModal);
    progress.setMinimumDuration(300);
    progress.setValue(0);
    progress.show();
    QApplication::processEvents();

    QFutureWatcher<ols::EcuDetectionResult> watcher;
    QEventLoop loop;
    connect(&watcher,
            &QFutureWatcher<ols::EcuDetectionResult>::finished,
            &loop, &QEventLoop::quit);
    QFuture<ols::EcuDetectionResult> fut = QtConcurrent::run(
        [flat]() { return ols::EcuAutoDetect::detect(flat); });
    watcher.setFuture(fut);
    loop.exec();
    progress.close();

    const ols::EcuDetectionResult res = fut.result();

    if (!res.ok) {
        QMessageBox::information(
            this, tr("Auto-detect ECU"),
            tr("No detector matched. The flash does not contain any of the "
               "73 known ECU family anchors. (See "
               "RE/winOLS/winols_analysis/ECU_PATTERN_DB.json for the catalog.)"));
        return;
    }

    // Build a human-readable summary: family / detector / id-block / fields.
    QStringList lines;
    auto add = [&](const QString &k, const QString &v) {
        if (!v.isEmpty())
            lines << QStringLiteral("<b>%1:</b> %2").arg(k.toHtmlEscaped(),
                                                         v.toHtmlEscaped());
    };
    add(tr("Family"),         res.family);
    add(tr("Detector"),       res.detector);
    add(tr("HW number"),      res.hwNumber);
    add(tr("SW number"),      res.swNumber);
    add(tr("SW version"),     res.swVersion);
    add(tr("Production no."), res.productionNo);
    add(tr("HW alt number"),  res.hwAltNumber);
    add(tr("Engine code"),    res.engineCode);
    if (res.idBlockOffset >= 0) {
        add(tr("ID block offset"),
            QStringLiteral("0x%1").arg(res.idBlockOffset, 0, 16));
    }
    if (!res.dataAreas.isEmpty()) {
        lines << QStringLiteral("<br><b>%1:</b><br><tt>%2</tt>")
                     .arg(tr("Data areas").toHtmlEscaped())
                     .arg(res.dataAreas.join("<br>").toHtmlEscaped());
    }
    if (!res.rawIdBlock.isEmpty()) {
        const QString snippet = QString::fromLatin1(res.rawIdBlock.left(160));
        lines << QStringLiteral("<br><b>%1:</b><br><tt>%2</tt>")
                     .arg(tr("Raw ID block").toHtmlEscaped())
                     .arg(snippet.toHtmlEscaped());
    }

    QDialog dialog(this);
    dialog.setWindowTitle(tr("Auto-detect ECU — %1").arg(sourceLabel));
    dialog.resize(560, 400);
    auto *layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(10);
    layout->addWidget(UI::makeDialogIntro(res.family,
        tr("Review the identifiers found in the selected ROM.")));
    auto *details = new QTextBrowser(&dialog);
    details->setOpenLinks(false);
    details->setHtml(lines.join("<br>"));
    layout->addWidget(details, 1);
    auto *buttons = new QDialogButtonBox(QDialogButtonBox::Ok, &dialog);
    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    layout->addWidget(buttons);
    dialog.exec();
}

// ── ROM linking / compare slots ───────────────────────────────────────────────

void MainWindow::actLinkRom()
{
    auto *proj = activeProject();
    if (!proj) {
        QMessageBox::information(this, tr("No project"),
            tr("Please open a project with maps before linking a ROM."));
        return;
    }
    if (proj->maps.isEmpty()) {
        QMessageBox::warning(this, tr("No maps in active project"),
            tr("The currently active project has no map definitions to "
               "match against.\n\n"
               "Link ROM to Project works by taking the maps from the "
               "ACTIVE project (the reference) and locating them in the "
               "ROM you select.  So the active project must be the one "
               "WITH metadata — typically the .ols / .kp file, or a "
               "project that already has an A2L imported.\n\n"
               "Workflow:\n"
               "  1. Open the reference .ols / .kp / A2L project first "
               "(it provides the map names, addresses, scaling).\n"
               "  2. Make sure that project is the active one.\n"
               "  3. Then Project → Link ROM to Project… and pick the "
               "raw .bin you want to map onto it."));
        return;
    }

    RomLinkDialog dlg(proj, this);
    if (dlg.exec() != QDialog::Accepted) return;

    LinkedRom lr = dlg.result();

    // ── Store link result on the reference project ─────────────────────
    lr.sourceProjectPath = proj->filePath;  // Track where this linked ROM comes from
    proj->linkedRoms.append(lr);
    const int linkedIndex = proj->linkedRoms.size() - 1;
    proj->modified = true;
    emit proj->linkedRomsChanged();

    spawnLinkedRomSubwindowsFor(proj, linkedIndex);

    // Reset visible documents to the standard dock arrangement.
    QTimer::singleShot(0, this, [this, project = QPointer<Project>(proj)]() {
        if (!project || !m_projects.contains(project)) return;
        auto *proj = project.data();
        retileWindows();

        // Auto-enable sync cursors for linked ROMs
        if (m_actSyncCursors && !m_actSyncCursors->isChecked())
            m_actSyncCursors->setChecked(true);

        // Step 1: Find first MAP in the original project
        const MapInfo *firstMap = nullptr;
        for (const auto &m : proj->maps) {
            if (m.type == "MAP") { firstMap = &m; break; }
        }
        if (!firstMap && !proj->maps.isEmpty())
            firstMap = &proj->maps.first();

        uint32_t syncAddress = firstMap ? firstMap->address : 0;

        // Step 2: Set up ALL views (load ROM, set maps, switch to 2D) WITHOUT navigating
        QVector<WaveformWidget*> allWaves;
        for (auto *pv : projectViews()) {
            if (!pv->project()) continue;
            auto *ww = pv->waveformWidget();
            if (!pv->project()->currentData.isEmpty())
                ww->showROM(pv->project()->currentData, pv->hexWidget()->getOriginalData());
            ww->setMaps(pv->project()->maps);
            if (firstMap) {
                for (const auto &m : pv->project()->maps) {
                    if (m.name == firstMap->name) {
                        ww->setCurrentMap(m);
                        break;
                    }
                }
            }
            pv->switchView(1);  // 2D view (tab bar updated)
            allWaves.append(ww);
        }

        // Step 3: Navigate ALL views to the SAME offset AFTER all are set up.
        // Use syncScrollTo (no re-emit) to avoid feedback loops.
        for (auto *ww : allWaves)
            ww->syncScrollTo((int)syncAddress);
    });

    // Show a floating notification near the sync button
    QTimer::singleShot(800, this, [this]() {
        if (!m_actSyncCursors) return;

        // Find the toolbar button widget
        QWidget *btn = nullptr;
        for (auto *tb : findChildren<QToolBar *>()) {
            btn = tb->widgetForAction(m_actSyncCursors);
            if (btn) break;
        }
        if (!btn) return;

        // Create a floating label below the button
        auto *tip = new QLabel(tr("  \u21d4  Cursors are now synchronized.\n"
                                  "       Click this button to unlink them."), this);
        tip->setStyleSheet(
            "QLabel { background:#1f3a6e; color:" + AppConfig::instance().colors.uiText.name() + "; border:1px solid " + AppConfig::instance().colors.uiAccent.lighter(140).name() + ";"
            "  border-radius:6px; padding:8px 14px; font-size:9pt; }");
        tip->setWindowFlags(Qt::ToolTip);
        tip->setAttribute(Qt::WA_DeleteOnClose);
        tip->adjustSize();

        QPoint pos = btn->mapToGlobal(QPoint(btn->width() / 2 - tip->width() / 2, btn->height() + 4));
        tip->move(pos);
        tip->show();

        // Auto-hide after 6 seconds
        QTimer::singleShot(6000, tip, &QLabel::close);

        // Also close on click
        tip->installEventFilter(tip);
    });

    statusBar()->showMessage(tr("Linked ROM '%1' opened — %2/%3 maps located.")
        .arg(lr.label)
        .arg(lr.mapOffsets.size())
        .arg(proj->maps.size()));
}

void MainWindow::actImportLinkedVersion()
{
    auto *proj = activeProject();
    if (!proj) {
        QMessageBox::information(this, tr("No project"), tr("No active project."));
        return;
    }

    // Pick a ROM file and give it a version label
    QString path = QFileDialog::getOpenFileName(this, tr("Import ROM as Version"),
        QString(), tr("ROM files (*.bin *.hex *.rom *.ori *.mpc);;All files (*)"));
    if (path.isEmpty()) return;

    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot open file:\n%1").arg(path));
        return;
    }
    QByteArray data = f.readAll();
    f.close();

    bool ok;
    QString name = UI::promptText(this, tr("Version Label"),
        tr("Enter a name for this ROM version:"),
        tr("The label identifies this imported ROM in the version list."),
        QFileInfo(path).baseName(), &ok);
    if (!ok || name.trimmed().isEmpty()) return;

    ProjectVersion v;
    v.name    = name.trimmed();
    v.created = QDateTime::currentDateTime();
    v.data    = data;
    proj->versions.append(v);
    const int newIdx = proj->versions.size() - 1;
    proj->modified = true;
    emit proj->versionsChanged();

    // Also open the imported version as its own sibling project window, so it
    // is a first-class, comparable entity — visible in the tree and usable in
    // the Differences panel (which compares open projects, not in-project
    // version snapshots).  This mirrors how a multi-version .ols opens each
    // version in its own window.  The snapshot stays in the parent's Version
    // dropdown for quick restore.
    onCloneVersionRequested(proj, newIdx);

    statusBar()->showMessage(tr("Version '%1' imported from %2  (%3 bytes).")
        .arg(v.name).arg(QFileInfo(path).fileName()).arg(data.size()));
}

void MainWindow::actCompareRoms()
{
    auto *proj = activeProject();
    if (!proj) {
        QMessageBox::information(this, tr("No project"), tr("No active project."));
        return;
    }
    if (proj->currentData.isEmpty()) {
        QMessageBox::warning(this, tr("No ROM"), tr("The active project has no ROM data loaded."));
        return;
    }

    // Build a menu of candidates: linked ROMs + saved versions
    QStringList labels;
    QVector<QByteArray> roms;
    QVector<QMap<QString, uint32_t>> offsetMaps;

    for (const auto &lr : proj->linkedRoms) {
        labels << tr("[Linked] %1").arg(lr.label);
        roms   << lr.data;
        offsetMaps << adoptedLinkedOffsets(proj->maps, lr);
    }
    for (const auto &v : proj->versions) {
        labels << tr("[Version] %1  (%2)").arg(v.name)
                    .arg(v.created.toString("yyyy-MM-dd HH:mm"));
        roms   << v.data;
        offsetMaps << QMap<QString, uint32_t>{};  // same offsets as current
    }

    if (labels.isEmpty()) {
        QMessageBox::information(this, tr("Nothing to compare"),
            tr("No linked ROMs or saved versions found.\n"
               "Use 'Link ROM to Project…' or 'Import ROM as Version…' first."));
        return;
    }

    bool ok;
    QString chosen = UI::promptItem(this, tr("Compare ROM"),
        tr("Select a ROM to compare against the current data:"),
        tr("Choose a linked ROM or a saved version as the comparison source."), labels, &ok);
    if (!ok || chosen.isEmpty()) return;

    int idx = labels.indexOf(chosen);
    if (idx < 0) return;

    auto *dlg = new RomCompareDlg(proj, roms[idx], chosen, offsetMaps[idx], this,
                                 idx < proj->linkedRoms.size());
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

void MainWindow::actCompareHex()
{
    if (m_projects.isEmpty()) {
        QMessageBox::information(this, tr("No project"), tr("No active project."));
        return;
    }

    auto *dlg = new HexCompareDlg(QList<Project *>(m_projects.begin(), m_projects.end()),
                                  activeProject(), this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

void MainWindow::scheduleAutoSave()
{
    if (!m_autoSaveTimer) return;
    // Update the status indicator immediately so the user sees "Modified"
    // the moment they make a change, before the debounced save fires.
    updateAutoSaveStatus();
    const QString mode = rx14::appSettings()
                            .value("autoSaveMode", "afterDelay").toString();
    if (mode == "afterDelay")
        m_autoSaveTimer->start();   // debounce each call
    // off / onFocusChange / onWindowDeactivate handled elsewhere
}

void MainWindow::autoSaveAll()
{
    const QString mode = rx14::appSettings().value("autoSaveMode", "afterDelay").toString();
    if (mode == QStringLiteral("off"))
        return;
    if (m_pauseAutoSave) {
        if (mode == QStringLiteral("afterDelay"))
            m_autoSaveTimer->start();
        return;
    }

    Project *firstNeedsPrompt = nullptr;
    for (auto *project : std::as_const(m_projects)) {
        if (!project->modified)
            continue;
        if (!project->filePath.isEmpty()) {
            saveProject(project, false, true);
            continue;
        }
        preservePendingProject(project);
        if (!firstNeedsPrompt && !m_promptedFirstSave.contains(project))
            firstNeedsPrompt = project;
    }

    if (firstNeedsPrompt) {
        m_promptedFirstSave.insert(firstNeedsPrompt);
        saveProject(firstNeedsPrompt, true, true);
    }
}

// Refresh the status-bar "Saved · Ns ago" / "Modified" indicator.
// Called on every save and on a 1Hz tick so the elapsed-time string
// stays current.
void MainWindow::updateAutoSaveStatus()
{
    if (!m_saveStatusLabel) return;
    m_recoveryButton->setVisible(m_hasEarlierRecovery || !m_saveFailures.isEmpty() || !m_pendingRecoveryPaths.isEmpty());
    auto setStatus = [this](UI::Glyph glyph, const QColor &tone, const QString &text) {
        const auto icon = UI::icon(glyph, tone, 13);
        m_saveStatusIcon->setPixmap(icon.pixmap(QSize(13, 13), m_saveStatusIcon->devicePixelRatioF()));
        m_saveStatusIcon->show();
        m_saveStatusLabel->setText(text.trimmed());
        m_saveStatusLabel->setStyleSheet(QStringLiteral("color:%1;").arg(tone.name()));
    };
    if (!m_saveFailures.isEmpty()) {
        setStatus(UI::Glyph::Edit, QColor(Theme::resolveStyleSheet("${uiDanger}")), tr("Save failed"));
        m_saveStatusLabel->setToolTip(m_saveFailures.values().join(QStringLiteral("\n\n")));
        return;
    }
    m_saveStatusLabel->setToolTip({});
    bool anyModified = false;
    for (Project *p : m_projects) if (p->modified) { anyModified = true; break; }
    if (anyModified) {
        setStatus(UI::Glyph::Edit, QColor(Theme::resolveStyleSheet("${uiWarning}")),
                  tr("\u25CF  Modified").remove(QChar(0x25CF)));
        return;
    }
    if (!m_lastAutoSaveTime.isValid()) {
        m_saveStatusLabel->clear();
        m_saveStatusIcon->hide();
        return;
    }
    const qint64 secs = m_lastAutoSaveTime.secsTo(QDateTime::currentDateTime());
    QString text;
    if (secs < 5)         text = tr("\u2713  Saved");
    else if (secs < 60)   text = tr("\u2713  Saved %1s ago").arg(secs);
    else if (secs < 3600) text = tr("\u2713  Saved %1m ago").arg(secs / 60);
    else                  text = tr("\u2713  Saved %1h ago").arg(secs / 3600);
    setStatus(UI::Glyph::Check, QColor(Theme::resolveStyleSheet("${uiSuccess}")),
              text.remove(QChar(0x2713)));
}

void MainWindow::closeEvent(QCloseEvent *e)
{
    QScopedValueRollback guard(m_pauseAutoSave, true);
    QVector<Project *> unsaved;
    QString names;
    for (auto *project : std::as_const(m_projects)) {
        if (!project->modified)
            continue;
        unsaved.append(project);
        names += QStringLiteral("<li><b>%1</b></li>").arg(project->listLabel().toHtmlEscaped());
    }

    if (!unsaved.isEmpty()) {
        QMessageBox box(this);
        box.setWindowTitle(tr("Unsaved Changes"));
        box.setIcon(QMessageBox::Warning);
        box.setText(tr("The following projects have unsaved changes:"));
        box.setInformativeText(QStringLiteral("<ul>%1</ul>").arg(names));
        auto *saveAll = box.addButton(tr("Save All && Exit"), QMessageBox::AcceptRole);
        auto *discard = box.addButton(tr("Exit Without Saving"), QMessageBox::DestructiveRole);
        box.addButton(QMessageBox::Cancel);
        box.setDefaultButton(saveAll);
        box.exec();

        if (box.clickedButton() == saveAll) {
            for (auto *project : std::as_const(unsaved)) {
                if (!saveProject(project)) {
                    e->ignore();
                    return;
                }
            }
        } else if (box.clickedButton() != discard) {
            e->ignore();
            return;
        }
    }

    for (auto *project : std::as_const(m_projects))
        forgetPendingProject(project);

    // Remember which screen we lived on so the next launch can pick the
    // right auto UI scale for it (see UiScale::startupScale).
    if (QScreen *scr = screen())
        rx14::appSettings().setValue(QString::fromUtf8(UiScale::kLastScreenKey),
                                     scr->geometry());

    e->accept();
}

void MainWindow::showEvent(QShowEvent *e)
{
    QMainWindow::showEvent(e);
    if (!m_screenWatchConnected && windowHandle()) {
        m_screenWatchConnected = true;
        connect(windowHandle(), &QWindow::screenChanged,
                this, &MainWindow::onScreenChanged);
    }
}

void MainWindow::applyDockManagerTheme()
{
    if (!m_dockManager)
        return;
    const AppColors &c = AppConfig::instance().colors;

    // Pick the ADS light/dark bundle from the theme's background, not the
    // (unused) application palette.
    const bool light = c.uiBg.lightness() >= 128;
    m_dockManager->setColorSchemeMode(
        light ? ads::CDockManager::ColorSchemeMode::Light
              : ads::CDockManager::ColorSchemeMode::Dark);

    // Rebuild the pristine bundled sheet ourselves (mirrors ADS's private
    // loadStylesheet file choice) so re-theming never stacks duplicate
    // overrides on top of an already-overridden sheet.
    QString cssFile = QStringLiteral(":ads/stylesheets/");
    cssFile += ads::CDockManager::testConfigFlag(
                   ads::CDockManager::FocusHighlighting)
                   ? QStringLiteral("focus_highlighting")
                   : QStringLiteral("default");
#if defined(Q_OS_UNIX) && !defined(Q_OS_MACOS)
    cssFile += QStringLiteral("_linux");
#endif
    if (!light)
        cssFile += QStringLiteral("_dark");
    cssFile += QStringLiteral(".css");

    QString base;
    QFile f(cssFile);
    if (f.open(QIODevice::ReadOnly))
        base = QString::fromUtf8(f.readAll());
    // ADS's bundled icon properties otherwise override its public provider.
    static const QRegularExpression bundledIcon(QStringLiteral("\\bqproperty-icon\\s*:[^;}]+;?"));
    base.remove(bundledIcon);
    QHash<QString, QIcon> dockIcons;
    for (const auto &binding : kDockButtonGlyphs) {
        const QIcon icon = UI::icon(binding.glyph, c.uiText, 16);
        ads::CDockManager::iconProvider().registerCustomIcon(binding.role, icon);
        dockIcons.insert(QLatin1String(binding.objectName), icon);
    }

    // ADS's bundled css paints tab chrome from QPalette gradients; this app
    // themes via stylesheet so the palette is meaningless. Flatten the dock
    // chrome with the theme's own colors instead of hardcoded dark ones.
    const QString dockStyle = base + QString(
        "\nads--CDockWidgetTab { background:%1; border-right:1px solid %2; border-top:2px solid transparent; }"
        "\nads--CDockWidgetTab[activeTab=\"true\"] { background:%3; border-top-color:%6; }"
        "\nads--CDockWidgetTab QLabel { color:%4; }"
        "\nads--CDockWidgetTab[activeTab=\"true\"] QLabel { color:%5; }"
        "\nads--CDockAreaTitleBar { background:%1; border-bottom:1px solid %2; }"
        "\nads--CDockWidget { background:%1; border-top:1px solid %2; }"
        "\nads--CDockContainerWidget { background:%1; }"
        "\nads--CDockAreaWidget { background:%1; }")
        .arg(c.uiBg.name(), c.uiBorder.name(), c.uiPanel.name(),
             c.uiTextDim.name(), c.uiText.name(), c.uiAccent.lighter(140).name());
    const auto applyDockStyle = [&dockIcons, &dockStyle](QWidget *host) {
        host->setStyleSheet(dockStyle);
        for (auto *button : host->findChildren<QAbstractButton *>()) {
            const auto icon = dockIcons.constFind(button->objectName());
            if (icon != dockIcons.cend())
                button->setIcon(icon.value());
        }
    };
    applyDockStyle(m_dockManager);
    for (auto *floating : m_dockManager->floatingWidgets())
        applyDockStyle(floating);
}

void MainWindow::onScreenChanged(QScreen *scr)
{
    if (!scr)
        return;
    // Keep the stored screen current even if we never prompt — a plain
    // relaunch should already adapt to wherever the window sits now.
    rx14::appSettings().setValue(QString::fromUtf8(UiScale::kLastScreenKey),
                                 scr->geometry());

    if (UiScale::mode() != QLatin1String("auto"))
        return;
    const double recommended = UiScale::recommendedForScreen(scr);
    if (std::abs(recommended - UiScale::appliedScale()) < 0.24)
        return;                                  // close enough — stay put
    if (m_scalePromptedScreens.contains(scr->name()))
        return;
    m_scalePromptedScreens.insert(scr->name());

    auto *box = new QMessageBox(QMessageBox::Question,
        tr("Display Changed"),
        tr("This display looks best at an interface scale of %1%. "
           "Restart romHEX14 now to apply it?")
            .arg(qRound(recommended * 100)),
        QMessageBox::NoButton, this);
    QAbstractButton *restartBtn =
        box->addButton(tr("Restart Now"), QMessageBox::AcceptRole);
    box->addButton(tr("Later"), QMessageBox::RejectRole);
    box->setAttribute(Qt::WA_DeleteOnClose);
    connect(box, &QMessageBox::buttonClicked, this,
            [restartBtn](QAbstractButton *b) {
        if (b == restartBtn)
            UiScale::requestRestart();
    });
    box->open();                                 // non-modal — don't block work
}

// ── Map pack / patch script ───────────────────────────────────────────────────

void MainWindow::actImportMapPack()
{
    Project *proj = activeProject();
    if (!proj) {
        QMessageBox::information(this, tr("No project"),
            tr("Open a project before importing a map pack."));
        return;
    }
    MapPackDlg::importPack(proj, this);
}

void MainWindow::actOpenPatchEditor()
{
    // Works with or without an open project.
    // When no project is open, only "Apply to ROM file…" is available.
    Project *proj = activeProject();
    auto *ed = new PatchEditorDlg(proj, this);
    ed->setAttribute(Qt::WA_DeleteOnClose);
    ed->show();
}

// ── shared helper: show dialog and get DLL selection ─────────────────────────
static ChecksumDllInfo checksumPickDll(Project* proj, QWidget* parent, const QString& title)
{
    ChecksumSelectDlg dlg(proj->currentData, proj->ecuType, parent);
    dlg.setWindowTitle(title);
    if (dlg.exec() != QDialog::Accepted) return {};
    return dlg.selectedDll();
}

void MainWindow::actVerifyChecksum()
{
    auto *proj = activeProject();
    if (!proj) { QMessageBox::information(this, tr("Verify Checksum"), tr("Open a project first.")); return; }
    if (proj->currentData.isEmpty()) { QMessageBox::information(this, tr("Verify Checksum"), tr("No ROM data loaded.")); return; }

    const ChecksumDllInfo dll = checksumPickDll(proj, this, tr("Verify Checksum"));
    if (dll.devNum == 0) return; // user cancelled

    QString errorMsg;
    const ChecksumResult result = ChecksumManager::instance()->verify(proj->currentData, dll, errorMsg);

    switch (result) {
    case ChecksumResult::OK:
        QMessageBox::information(this, tr("Verify Checksum"),
            tr("✓ Checksum OK\n\nECU: %1\nAlgorithm: %2\n\nAll checksum blocks are valid and match.").arg(proj->ecuType, dll.description));
        statusBar()->showMessage(
            tr("Checksum OK — %1 (%2)").arg(proj->ecuType, dll.description), 5000);
        break;
    case ChecksumResult::Mismatch:
        QMessageBox::warning(this, tr("Verify Checksum"),
            tr("✗ Checksum mismatch\n\nECU: %1\nAlgorithm: %2\n\nUse \"Correct Checksum\" to fix it before flashing.").arg(proj->ecuType, dll.description));
        break;
    case ChecksumResult::Unsupported:
        QMessageBox::information(this, tr("Verify Checksum"),
#ifdef Q_OS_WIN
            tr("Checksum verification is not supported for this ECU.\n\nECU: %1").arg(proj->ecuType)
#else
            tr("Native checksum verification unavailable for this ECU on macOS/Linux.\n\nECU: %1").arg(proj->ecuType)
#endif
        );
        break;
    case ChecksumResult::Error:
        QMessageBox::critical(this, tr("Verify Checksum"), tr("Checksum error: %1").arg(errorMsg));
        break;
    }
}

void MainWindow::actCorrectChecksum()
{
    auto *proj = activeProject();
    if (!proj) { QMessageBox::information(this, tr("Correct Checksum"), tr("Open a project first.")); return; }
    if (proj->currentData.isEmpty()) { QMessageBox::information(this, tr("Correct Checksum"), tr("No ROM data loaded.")); return; }

    const ChecksumDllInfo dll = checksumPickDll(proj, this, tr("Correct Checksum"));
    if (dll.devNum == 0) return;

    if (QMessageBox::question(this, tr("Correct Checksum"),
            tr("Recalculate and write checksum for:\n\nECU: %1\nAlgorithm: %2\n\nThis changes the working ROM and can be undone. With autosave on, RX14 will also save the project.").arg(proj->ecuType, dll.description),
            QMessageBox::Yes | QMessageBox::Cancel) != QMessageBox::Yes) return;

    QByteArray romCopy = proj->currentData;
    QString errorMsg;
    const ChecksumResult result = ChecksumManager::instance()->correct(romCopy, dll, errorMsg);

    switch (result) {
    case ChecksumResult::OK: {
        if (romCopy.size() != proj->currentData.size()) {
            QMessageBox::critical(this, tr("Correct Checksum"), tr("Checksum correction changed the ROM size."));
            break;
        }
        QString verifyError;
        if (ChecksumManager::instance()->verify(romCopy, dll, verifyError) != ChecksumResult::OK) {
            QMessageBox::critical(this, tr("Correct Checksum"),
                tr("The corrected copy did not pass verification: %1").arg(verifyError));
            break;
        }
        QVector<QPair<int, QByteArray>> patches;
        for (int offset = 0; offset < romCopy.size();) {
            if (romCopy.at(offset) == proj->currentData.at(offset)) {
                ++offset;
                continue;
            }
            const int start = offset++;
            while (offset < romCopy.size() && romCopy.at(offset) != proj->currentData.at(offset))
                ++offset;
            patches.append({start, romCopy.mid(start, offset - start)});
        }
        if (!patches.isEmpty() && !proj->applyRomPatches(patches, tr("Correct Checksum"))) {
            QMessageBox::critical(this, tr("Correct Checksum"), tr("Could not apply the corrected checksum to the project."));
            break;
        }
        statusBar()->showMessage(
            tr("Checksum corrected — %1 (%2)").arg(proj->ecuType, dll.description), 5000);
        break;
    }
    case ChecksumResult::Unsupported:
        QMessageBox::information(this, tr("Correct Checksum"),
#ifdef Q_OS_WIN
            tr("Checksum correction is not supported for this ECU.\n\nECU: %1").arg(proj->ecuType)
#else
            tr("Native checksum correction unavailable for this ECU on macOS/Linux.\n\nECU: %1").arg(proj->ecuType)
#endif
        );
        break;
    case ChecksumResult::Error:
        QMessageBox::critical(this, tr("Correct Checksum"), tr("Checksum correction failed: %1").arg(errorMsg));
        break;
    default: break;
    }
}

void MainWindow::actOBDUnlock()
{
    auto *proj = activeProject();
    if (!proj) { QMessageBox::information(this, tr("OBD Unlock (MG1)"), tr("Open a project first.")); return; }
    if (proj->currentData.isEmpty()) { QMessageBox::information(this, tr("OBD Unlock (MG1)"), tr("No ROM data loaded.")); return; }

    const ObdUnlock::Detection det = ObdUnlock::detect(proj->currentData);
    if (det.kind == ObdUnlock::Kind::None) {
        QMessageBox::information(this, tr("OBD Unlock (MG1)"),
            tr("No MG1/MEVD17 OBD-unlock signature found in this ROM.\n\n"
               "Supported: Gen1 MG1, Gen2 MG1 (post-2020), Gen2 MG1 (pre-2020), MEVD17.2.G."));
        return;
    }
    if (det.kind == ObdUnlock::Kind::Mevd172G && !det.canPatch) {
        QMessageBox::warning(this, tr("OBD Unlock (MG1)"),
            tr("MEVD17.2.G detected but this ECU version is not supported\n"
               "(too many patch sites contain unexpected bytes)."));
        return;
    }
    if (det.alreadyPatched) {
        QMessageBox::information(this, tr("OBD Unlock (MG1)"),
            tr("This ROM is already OBD unlocked.\n\nECU: %1").arg(det.describe()));
        return;
    }

    if (QMessageBox::question(this, tr("OBD Unlock (MG1)"),
            tr("Apply the OBD unlock patch to the ROM?\n\n"
               "ECU: %1\n\nThis modifies ROM data in memory (not saved until export).")
               .arg(det.describe()),
            QMessageBox::Yes | QMessageBox::Cancel) != QMessageBox::Yes) return;

    QByteArray romCopy = proj->currentData;
    const ObdUnlock::ApplyReport rep = ObdUnlock::applyUnlock(romCopy, det);

    if (rep.success) {
        proj->currentData = romCopy;
        proj->modified = true;
        emit proj->dataChanged();
        statusBar()->showMessage(
            tr("OBD unlock applied — %1").arg(det.describe()), 5000);
        if (!rep.messages.isEmpty())
            QMessageBox::information(this, tr("OBD Unlock (MG1)"),
                tr("OBD unlock applied.\n\nECU: %1\n\n%2")
                    .arg(det.describe(), rep.messages.join(QLatin1Char('\n'))));
        return;
    }

    QMessageBox::critical(this, tr("OBD Unlock (MG1)"),
        tr("OBD unlock could not be fully applied:\n\n%1")
            .arg(rep.messages.join(QLatin1Char('\n'))));
}

// ── Command palette (Cmd/Ctrl+K) ──────────────────────────────────────────────
//
// Builds a fresh PaletteEntry list every invocation so the palette never
// shows stale projects/maps after the user closes a project.
void MainWindow::actShowCommandPalette()
{
    QVector<PaletteEntry> entries;
    const bool chineseUi = AppConfig::languageDefaultsToLongNames();

    // ── 1. Maps (across every open project) ───────────────────────────
    QSet<QString> openProjectPaths;
    for (Project *proj : m_projects) {
        if (!proj) continue;
        openProjectPaths.insert(proj->filePath);
        const QString projDisp = proj->displayName().isEmpty()
                                     ? QFileInfo(proj->filePath).baseName()
                                     : proj->displayName();
        for (const MapInfo &m : proj->maps) {
            PaletteEntry e;
            e.kind     = PaletteEntry::Kind::Map;
            e.name     = m.name.isEmpty() ? m.id : m.name;
            e.project  = proj;
            e.mapName  = m.name;
            e.mapId    = m.id;
            e.mapOffset = m.cellDataStart();
            const QString hexOffset = QString::number(e.mapOffset, 16).toUpper();
            const QString address = QStringLiteral("0x") + hexOffset;
            const QStringList topics = TrainingLocator::searchAliases(m);
            QStringList sub{tr("File offset %1").arg(address)};
            if (chineseUi && !topics.isEmpty()) sub << topics.first();
            if (!projDisp.isEmpty()) sub << projDisp;
            if (!m.folderPath.isEmpty()) sub << m.folderPath;
            if (!m.type.isEmpty())   sub << m.type;
            if (m.dimensions.x > 1 || m.dimensions.y > 1)
                sub << QString("%1×%2").arg(m.dimensions.x).arg(m.dimensions.y);
            e.subtitle = sub.join(QStringLiteral(" · "));
            QStringList aliases{m.id, m.description, m.userNotes,
                QStringLiteral("0x") + hexOffset.rightJustified(8, QLatin1Char('0'))};
            aliases.append(topics);
            const auto translation = m_translations.constFind(m.name);
            if (translation != m_translations.cend())
                aliases << translation->translation << translation->description;
            e.searchAliases = aliases.join(QLatin1Char('\n'));
            entries.push_back(std::move(e));
        }
    }

    // ── 2. Projects (every entry in the registry) ─────────────────────
    for (const ProjectEntry &pe : ProjectRegistry::instance().entries()) {
        PaletteEntry e;
        e.kind = PaletteEntry::Kind::Project;
        const QString fname = QFileInfo(pe.path).fileName();
        e.name = fname.isEmpty() ? pe.name : fname;
        QStringList sub;
        if (pe.customName) sub << pe.name;
        if (!pe.brand.isEmpty())   sub << pe.brand;
        if (!pe.model.isEmpty())   sub << pe.model;
        if (!pe.ecuType.isEmpty()) sub << pe.ecuType;
        if (openProjectPaths.contains(pe.path))
            sub.prepend(tr("open"));
        e.subtitle    = sub.join(QStringLiteral(" · "));
        e.projectPath = pe.path;
        entries.push_back(std::move(e));
    }

    // ── 3. Settings (hardcoded common preferences) ────────────────────
    auto addSetting = [&](const QString &id, const QString &label,
                          const QString &subtitle) {
        PaletteEntry e;
        e.kind      = PaletteEntry::Kind::Setting;
        e.name      = label;
        e.subtitle  = subtitle;
        e.settingId = id;
        entries.push_back(std::move(e));
    };
    addSetting(QStringLiteral("language"),  tr("Language"),
               tr("Change UI language"));
    const QVector<QAction *> autoSaveModes{m_actAutoSaveOff, m_actAutoSaveDelay,
        m_actAutoSaveFocus, m_actAutoSaveDeact};
    QString autoSaveMode;
    for (auto *mode : autoSaveModes) {
        if (mode && mode->isChecked()) {
            autoSaveMode = mode->text();
            break;
        }
    }
    addSetting(QStringLiteral("autosave"),  tr("Auto Save Mode"),
               tr("Current mode: %1. Open to choose when edits are saved.").arg(autoSaveMode));
    addSetting(QStringLiteral("byteOrder"), tr("Byte Order"),
               tr("Little Endian / Big Endian"));
    addSetting(QStringLiteral("theme"),     tr("Theme & Colors"),
               tr("Open Preferences → Colors"));

    // ── 4. Menu actions ───────────────────────────────────────────────
    // Iterate every QAction owned by this window. Skip the palette's own
    // action (would be a no-op) and anything without a label.
    QSet<QAction *> seen;
    const QList<QAction *> all = findChildren<QAction *>();
    for (QAction *a : all) {
        if (!a || a == m_actCmdPalette) continue;
        if (autoSaveModes.contains(a)) continue;
        if (seen.contains(a)) continue;
        if (!a->isVisible() || !a->isEnabled()) continue;
        if (a->isSeparator()) continue;
        const QString text = a->text().remove(QChar('&'));
        if (text.trimmed().isEmpty()) continue;
        seen.insert(a);

        PaletteEntry e;
        e.kind     = PaletteEntry::Kind::Action;
        e.name     = text;
        e.subtitle = a->toolTip() != text ? a->toolTip() : QString();
        const QKeySequence ks = a->shortcut();
        if (!ks.isEmpty())
            e.shortcut = ks.toString(QKeySequence::NativeText);
        e.action = a;
        entries.push_back(std::move(e));
    }

    // ── Show the palette ──────────────────────────────────────────────
    if (!m_cmdPalette) {
        m_cmdPalette = new CommandPalette(this);
        connect(m_cmdPalette, &CommandPalette::activated,
                this, [this](const PaletteEntry &chosen) {
            switch (chosen.kind) {
                case PaletteEntry::Kind::Project: {
                    if (chosen.projectPath.isEmpty()) return;
                    QString error;
                    if (!openProjectFile(chosen.projectPath, &error))
                        reportProjectOpenFailure(chosen.projectPath, error);
                    break;
                }
                case PaletteEntry::Kind::Map: {
                    Project *proj = chosen.project;
                    if (!proj) return;
                    const auto selected = std::find_if(proj->maps.cbegin(), proj->maps.cend(),
                        [&chosen](const MapInfo &m) {
                            return m.cellDataStart() == chosen.mapOffset
                                && m.id == chosen.mapId && m.name == chosen.mapName;
                        });
                    if (selected == proj->maps.cend()) {
                        statusBar()->showMessage(tr("This calibration map has changed. Search again to open it."), 6000);
                        return;
                    }
                    const MapInfo map = *selected;
                    openProject(proj);
                    openMapEditor(proj->currentData, map, proj->byteOrder, proj);
                    break;
                }
                case PaletteEntry::Kind::Action: {
                    if (chosen.action) chosen.action->trigger();
                    break;
                }
                case PaletteEntry::Kind::Setting: {
                    const QString &id = chosen.settingId;
                    if (id == QStringLiteral("language")) {
                        if (m_menuLang)
                            m_menuLang->exec(QCursor::pos());
                    } else if (id == QStringLiteral("autosave")) {
                        const QVector<QAction *> modes{m_actAutoSaveOff, m_actAutoSaveDelay,
                            m_actAutoSaveFocus, m_actAutoSaveDeact};
                        QStringList labels;
                        int current = 0;
                        for (auto *mode : modes) {
                            if (!mode) return;
                            if (mode->isChecked()) current = labels.size();
                            labels << QStringLiteral("%1 — %2").arg(mode->text(), mode->toolTip());
                        }
                        bool confirmed = false;
                        const QString choice = QInputDialog::getItem(this, tr("Auto Save Mode"),
                            tr("Choose when RX14 writes changes to the project. Cancel keeps the current mode."),
                            labels, current, false, &confirmed);
                        const int index = labels.indexOf(choice);
                        if (confirmed && index >= 0 && index != current)
                            modes.at(index)->trigger();
                    } else if (id == QStringLiteral("byteOrder")) {
                        // Toggle between LE and BE
                        if (m_actLo && m_actHi) {
                            if (m_actLo->isChecked()) m_actHi->setChecked(true);
                            else                       m_actLo->setChecked(true);
                            onByteOrderChanged();
                        }
                    } else if (id == QStringLiteral("theme")) {
                        ConfigDialog dlg(this);
                        dlg.exec();
        refreshProjectTree();
        for (const auto &record : std::as_const(m_workspaceViews))
                            if (record.content) record.content->update();
                    }
                    break;
                }
            }
        });
    }

    m_cmdPalette->setEntries(entries);
    m_cmdPalette->show();
    m_cmdPalette->raise();
    m_cmdPalette->activateWindow();
}

// ─────────────────────────────────────────────────────────────────────────────
//  Selection / map editing dispatcher (Sprint A)
//
//  All edit operations funnel through here.  The dispatcher's job:
//    1. Resolve the active view's selection (waveform or hex)
//    2. Find that view's WaveformEditor (single per ProjectView, owns
//       the undo stack the user expects Ctrl+Z to drive)
//    3. Translate (op, params) into the right WaveformEditor method call
//    4. Cache (op, params) for F4 "Again"
//
//  3D view: no per-cell selection, so the operation runs over the entire
//  current map's byte range.  Hex view: HexWidget has its own selection
//  mechanism (selStart()/selEnd()) — we read those bytes and feed them
//  to the same WaveformEditor.
// ─────────────────────────────────────────────────────────────────────────────

#include "edit/SliderEditDlg.h"
#include "waveformeditor.h"

namespace {

// Resolve (start, end) byte range from the active ProjectView.  Priority:
// waveform selection > hex selection > whole-map range when 3D view is
// active and a map is loaded.  Returns false if nothing actionable.
bool resolveActiveRange(MainWindow * /*mw*/, ProjectView *pv,
                        int *outStart, int *outEnd, QString *outWhy)
{
    if (!pv) { *outWhy = QObject::tr("No active project view."); return false; }

    if (auto *ww = pv->waveformWidget(); ww && ww->hasSelection()) {
        *outStart = static_cast<int>(ww->selectionStart());
        *outEnd   = static_cast<int>(ww->selectionEnd()) + 1; // inclusive → exclusive
        return *outEnd > *outStart;
    }
    if (auto *hw = pv->hexWidget(); hw && hw->hasSelection()) {
        *outStart = hw->selStart();
        *outEnd   = hw->selEnd() + 1;
        return *outEnd > *outStart;
    }
    // Fall back to "whole currently-shown map".  3D view has no per-cell
    // selection, so right-clicking it should operate on the entire map.
    // We also accept this path from waveform/hex when no selection has
    // been drawn — it's "do this to the whole map" semantics.
    const MapInfo &m = pv->selectedMap();
    if (m.length > 0) {
        *outStart = static_cast<int>(m.address);
        *outEnd   = static_cast<int>(m.address + m.length);
        return *outEnd > *outStart;
    }
    *outWhy = QObject::tr("Select a map (or drag a range in the waveform / "
                          "hex view) first.");
    return false;
}

} // namespace

void MainWindow::onEditOpRequestedFromView(int code)
{
    onEditOpFromMenu(static_cast<EditOp>(code));
}

void MainWindow::onToggleDiffOriginal(bool on)
{
    m_showOriginalDiff = on;
    rx14::appSettings().setValue("view/showOriginalDiff", on);
    // Propagate to every open ProjectView so hex / waveform / 3D each
    // pick up the flag and repaint.
    for (auto *pv : projectViews()) pv->setShowOriginalDiffOverlay(on);
}

// ── Sprint C: annotation slots ─────────────────────────────────────────────

MainWindow::AnnoCtx MainWindow::resolveAnnoCtx()
{
    AnnoCtx c;
    auto *v = activeView();
    {
        const auto views = projectViews();
        // If the active view (or first if no active) has no annotations
        // but another document dock does, prefer that one — it is what the
        // user just edited.  Also covers the unfocused-RPC case where
        // activeView() is null.
        auto hasAnnos = [](ProjectView *pv) {
            return pv && pv->project()
                   && !pv->project()->annotations()->all().isEmpty();
        };
        if (!hasAnnos(v)) {
            for (auto *pv : views) {
                if (hasAnnos(pv)) { v = pv; break; }
            }
        }
        // Final fallback: first ProjectView so F5 still works on a
        // project with no annotations yet.
        if (!v) {
            if (!views.isEmpty()) v = views.first();
        }
    }
    if (!v || !v->project()) return c;
    c.view    = v;
    c.project = v->project();
    c.store   = c.project->annotations();
    if (!c.store) return c;

    // Priority: hex selection start → hex caret → waveform selection start → 0
    if (v->hexWidget()->hasSelection())
        c.offset = v->hexWidget()->selStart();
    else if (v->hexWidget()->currentOffset() >= 0)
        c.offset = v->hexWidget()->currentOffset();
    else if (v->waveformWidget()->hasSelection())
        c.offset = static_cast<qint64>(v->waveformWidget()->selectionStart());
    else
        c.offset = 0;
    if (c.offset < 0) c.offset = 0;
    c.ok = true;
    return c;
}

void MainWindow::onInsertComment()
{
    auto ctx = resolveAnnoCtx();
    if (!ctx.ok) {
        statusBar()->showMessage(tr("Open a project first."), 4000);
        return;
    }
    bool ok = false;
    const QString text = QInputDialog::getMultiLineText(
        this, tr("Insert comment"),
        tr("Comment for offset 0x%1:")
            .arg(ctx.offset, 8, 16, QChar('0')).toUpper(),
        {}, &ok);
    if (!ok || text.isEmpty()) return;
    qint64 length = 1;
    if (ctx.view && ctx.view->hexWidget()->hasSelection())
        length = qMax(1, ctx.view->hexWidget()->selEnd()
                            - ctx.view->hexWidget()->selStart() + 1);
    ctx.store->add(ctx.offset, text, length);
    statusBar()->showMessage(
        tr("Comment added at 0x%1").arg(ctx.offset, 8, 16, QChar('0')).toUpper(),
        4000);
}

void MainWindow::onInsertMarker()
{
    auto ctx = resolveAnnoCtx();
    if (!ctx.ok) {
        statusBar()->showMessage(tr("Open a project first."), 4000);
        return;
    }
    ctx.store->add(ctx.offset, QString(), 1);
    statusBar()->showMessage(
        tr("Marker added at 0x%1").arg(ctx.offset, 8, 16, QChar('0')).toUpper(),
        4000);
}

void MainWindow::onDeleteComment()
{
    auto ctx = resolveAnnoCtx();
    if (!ctx.ok) return;
    if (!ctx.store->removeAt(ctx.offset)) {
        for (const Annotation &a : ctx.store->all()) {
            if (ctx.offset >= a.addr && ctx.offset < a.addr + a.length) {
                ctx.store->removeAt(a.addr);
                break;
            }
        }
    }
}

void MainWindow::exportMapListCsv()
{
    auto *p = activeProject();
    if (!p || p->maps.isEmpty()) {
        QMessageBox::information(this, tr("Export map list"),
            tr("Open a project with at least one map first."));
        return;
    }
    const QString suggested = QDir::homePath() + "/" + p->displayName() + ".csv";
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export map list as CSV"), suggested,
        tr("CSV (*.csv)"));
    if (path.isEmpty()) return;
    QString err;
    if (!MapListExporter::toCsv(*p, path, &err)) {
        QMessageBox::warning(this, tr("Export failed"), err);
        return;
    }
    statusBar()->showMessage(tr("Wrote %1 maps to %2")
                                 .arg(p->maps.size()).arg(path), 6000);
}

void MainWindow::exportMapListJson()
{
    auto *p = activeProject();
    if (!p || p->maps.isEmpty()) {
        QMessageBox::information(this, tr("Export map list"),
            tr("Open a project with at least one map first."));
        return;
    }
    const QString suggested = QDir::homePath() + "/" + p->displayName() + ".json";
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export map list as JSON"), suggested,
        tr("JSON (*.json)"));
    if (path.isEmpty()) return;
    QString err;
    if (!MapListExporter::toJson(*p, path, &err)) {
        QMessageBox::warning(this, tr("Export failed"), err);
        return;
    }
    statusBar()->showMessage(tr("Wrote %1 maps to %2")
                                 .arg(p->maps.size()).arg(path), 6000);
}

void MainWindow::exportTuningReport()
{
    auto *p = activeProject();
    if (!p || p->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Tuning Report"),
            tr("Open a project with ROM data first. The report compares the current ROM to a baseline."));
        return;
    }

    const QByteArray tuned = p->currentData;
    QString baselineLabel = tr("Original ROM snapshot embedded in this project");
    // Prefer the project's original snapshot; if it's missing or a different
    // size, ask the user to point at the baseline ROM to diff against.
    QByteArray stock = p->originalData;
    if (stock.isEmpty() || stock.size() != tuned.size()) {
        const QString basePath = QFileDialog::getOpenFileName(this,
            tr("Select the original (baseline) ROM to compare against"),
            QDir::homePath(), tr("ROM files (*.bin *.rom *.ori *.hex);;All files (*)"));
        if (basePath.isEmpty()) return;
        const ParsedROM baseline = parseROMFile(basePath);
        if (!baseline.ok) {
            QMessageBox::warning(this, tr("Tuning Report"),
                tr("Could not open %1.\n%2").arg(basePath, baseline.error));
            return;
        }
        stock = baseline.data;
        baselineLabel = QFileInfo(basePath).fileName();
        if (stock.size() != tuned.size()) {
            QMessageBox::warning(this, tr("Tuning Report"),
                tr("The baseline ROM (%1 bytes) is a different size from the "
                   "current ROM (%2 bytes); they must match to compare maps.")
                   .arg(stock.size()).arg(tuned.size()));
            return;
        }
    }

    auto opt = tuneReportOptions(*p, stock, tuned);
    opt.rollbackSource = baselineLabel;
    opt.checksumNote = checksumDescription(checkRomChecksum(tuned, p->ecuType));

    const auto changes = tunereport::analyze(p->maps, stock, tuned, p->byteOrder);
    const auto bytes = tunereport::analyzeBytes(p->maps, stock, tuned);
    int changedMaps = 0;
    for (const auto &c : changes) if (c.changed) changedMaps++;
    if (bytes.changed == 0) {
        QMessageBox::information(this, tr("Tuning Report"),
            tr("No differences found between the current ROM and the baseline — "
               "nothing to report."));
        return;
    }

    const QString html = tunereport::renderHtml(changes, bytes, opt);
    const QString suggested = QDir::homePath() + "/" + p->displayName()
                              + tr("-tuning-report") + ".html";
    const QString path = QFileDialog::getSaveFileName(this,
        tr("Save Tuning Report"), suggested, tr("HTML report (*.html)"));
    if (path.isEmpty()) return;

    QString error;
    if (!writeAtomicFile(path, html.toUtf8(), error)) {
        QMessageBox::warning(this, tr("Tuning Report"),
            tr("Could not write %1.\n%2").arg(path, error));
        return;
    }

    statusBar()->showMessage(
        tr("Tuning report: %1 changed maps written to %2").arg(changedMaps).arg(path), 8000);
    if (QMessageBox::question(this, tr("Tuning Report"),
            tr("Report saved with %1 changed maps.\n\nOpen it now?").arg(changedMaps))
            == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(path));
    }
}

void MainWindow::actFindValue()
{
    auto *proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Find Value"),
            tr("Open a project with ROM data first."));
        return;
    }
    auto *dlg = new ValueSearchDlg(proj->currentData, proj->byteOrder, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    connect(dlg, &ValueSearchDlg::goToAddressRequested, this, [this](uint32_t a) {
        if (auto *v = activeView()) v->goToAddress(a);
    });
    connect(dlg, &ValueSearchDlg::createMapRequested, this, [this](uint32_t addr, int cellSize) {
        auto *pv = activeView();
        if (!pv || !pv->project()) return;
        CreateMapDlg d(addr, cellSize, cellSize, this);
        if (d.exec() != QDialog::Accepted) return;
        MapInfo m = d.resultMap();
        pv->project()->maps.append(m);
        pv->project()->modified = true;
        emit pv->project()->dataChanged();
        pv->goToMap(m);
    });
    dlg->show();
}

void MainWindow::actImportFrf()
{
    const QString path = QFileDialog::getOpenFileName(this,
        tr("Import VAG FRF / ODX"), {},
        tr("VAG flash containers (*.frf *.sgo *.odx *.zip);;All files (*)"));
    if (path.isEmpty()) return;

    auto *dlg = new FrfImportDlg(path, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    connect(dlg, &FrfImportDlg::openRomRequested,
            this, &MainWindow::openExtractedRom);
    dlg->show();
}

void MainWindow::openExtractedRom(const QByteArray &romBytes, const QString &suggestedName)
{
    if (romBytes.isEmpty()) return;

    // Stage the extracted block to a temp .bin so the normal ROM-load path
    // (format parse, ECU detect, auto-scan) runs unchanged.
    QString safe = suggestedName;
    safe.replace(QRegularExpression(QStringLiteral("[^A-Za-z0-9_.-]")), QStringLiteral("_"));
    if (safe.isEmpty()) safe = QStringLiteral("frf_block");
    const QString tmp = QDir(QDir::tempPath()).filePath(safe + ".bin");
    QFile f(tmp);
    if (!f.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, tr("Import FRF / ODX"),
            tr("Could not stage the extracted ROM to a temporary file."));
        return;
    }
    f.write(romBytes);
    f.close();

    auto *project = new Project(this);
    project->createdAt = QDateTime::currentDateTime();
    project->createdBy = qEnvironmentVariable("USERNAME",
                             qEnvironmentVariable("USER", "Unknown"));
    if (!loadROMIntoProject(project, tmp)) { delete project; return; }

    project->name = suggestedName;
    project->romPath.clear();   // temp file — force an explicit Save As later
    openProject(project);
    broadcastAvailableProjects();
    refreshProjectTree();
    statusBar()->showMessage(
        tr("Opened extracted ROM: %1 (%2 bytes)").arg(suggestedName).arg(romBytes.size()), 5000);
}

void MainWindow::actImportXdf(const QString &droppedPath)
{
    auto *proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Import XDF"),
            tr("Open a project with ROM data first. XDF definitions are added "
               "on top of an existing ROM (the same way A2L files are)."));
        return;
    }
    QString path = droppedPath;
    if (path.isEmpty())
        path = QFileDialog::getOpenFileName(this,
            tr("Import XDF definition"), {}, tr("TunerPro XDF (*.xdf);;All files (*)"));
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot open file: %1").arg(path));
        return;
    }
    const QByteArray data = f.readAll();
    f.close();

    auto res = xdf::importFromXml(data);
    if (!res.error.isEmpty()) {
        QMessageBox::critical(this, tr("Import XDF"), res.error);
        return;
    }
    if (res.maps.isEmpty()) {
        QMessageBox::information(this, tr("Import XDF"),
            tr("No maps with addresses were found in this XDF."));
        return;
    }

    // De-dupe against existing maps by (name + address), then apply. XDF carries
    // its own folder (CATEGORY) per map, so the tree groups itself.
    QSet<QPair<QString, uint32_t>> existing;
    for (const auto &m : proj->maps)
        existing.insert({m.name, m.address});
    const int romSize = proj->currentData.size();
    int added = 0, skipped = 0, outOfBounds = 0;
    for (auto &m : res.maps) {
        if (m.address >= (uint32_t)romSize
            || m.address + (uint32_t)m.length > (uint32_t)romSize) { ++outOfBounds; continue; }
        if (existing.contains({m.name, m.address})) { ++skipped; continue; }
        proj->maps.append(m);
        existing.insert({m.name, m.address});
        ++added;
    }

    if (added == 0) {
        QMessageBox::information(this, tr("Import XDF"),
            tr("No new maps were added (%1 already present, %2 outside the ROM).")
                .arg(skipped).arg(outOfBounds));
        return;
    }
    proj->modified = true;
    emit proj->dataChanged();   // tree refresh + autosave
    QString msg = tr("Imported %1 maps from XDF").arg(added);
    if (skipped)     msg += tr(", %1 already present").arg(skipped);
    if (outOfBounds) msg += tr(", %1 outside ROM").arg(outOfBounds);
    msg += tr(" · ROM data unchanged.");
    statusBar()->showMessage(msg, 8000);
}

void MainWindow::actExportXdf()
{
    auto *p = activeProject();
    if (!p || p->maps.isEmpty()) {
        QMessageBox::information(this, tr("Export XDF"),
            tr("Open a project with at least one map first."));
        return;
    }
    const QString suggested = QDir::homePath() + "/" + p->displayName() + ".xdf";
    const QString path = QFileDialog::getSaveFileName(this,
        tr("Export XDF (TunerPro)"), suggested, tr("TunerPro XDF (*.xdf)"));
    if (path.isEmpty()) return;

    xdf::ExportOptions opt;
    opt.romSize = static_cast<uint32_t>(qMax(0, p->currentData.size()));
    opt.description = p->displayName();
    const QByteArray xml = xdf::exportToXml(p->maps, opt);

    QFile out(path);
    if (!out.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("Export XDF"), tr("Could not write %1").arg(path));
        return;
    }
    out.write(xml);
    out.close();
    statusBar()->showMessage(tr("Exported %1 maps to %2").arg(p->maps.size()).arg(path), 6000);
}

void MainWindow::actImportOlsJson(const QString &droppedPath)
{
    auto *proj = activeProject();
    if (!proj || proj->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Import OLS map pack"),
            tr("Open a project with ROM data first. OLS map-pack JSON files carry "
               "map definitions that are added on top of an existing ROM."));
        return;
    }
    QString path = droppedPath;
    if (path.isEmpty())
        path = QFileDialog::getOpenFileName(this,
            tr("Import OLS map pack (JSON)"), {}, tr("OLS map pack (*.json);;All files (*)"));
    if (path.isEmpty()) return;
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot open file: %1").arg(path));
        return;
    }
    const QByteArray data = f.readAll();
    f.close();

    if (!olsjson::looksLikeOlsMapJson(data)) {
        QMessageBox::warning(this, tr("Import OLS map pack"),
            tr("%1 is not an OLS map-pack JSON file (expected a top-level \"maps\" array "
               "with OLS map properties).").arg(QFileInfo(path).fileName()));
        return;
    }
    auto res = olsjson::importFromJson(data);
    if (!res.error.isEmpty()) {
        QMessageBox::critical(this, tr("Import OLS map pack"), res.error);
        return;
    }
    if (res.maps.isEmpty()) {
        QMessageBox::information(this, tr("Import OLS map pack"),
            tr("No usable maps were found in this file."));
        return;
    }

    // De-dupe against existing maps by (name + address), then apply. Each
    // entry carries its own FolderName, so the tree groups itself.
    QSet<QPair<QString, uint32_t>> existing;
    for (const auto &m : proj->maps)
        existing.insert({m.name, m.address});
    const int romSize = proj->currentData.size();
    int added = 0, skipped = 0, outOfBounds = 0;
    for (auto &m : res.maps) {
        if (m.address >= (uint32_t)romSize
            || m.address + (uint32_t)m.length > (uint32_t)romSize) { ++outOfBounds; continue; }
        if (existing.contains({m.name, m.address})) { ++skipped; continue; }
        proj->maps.append(m);
        existing.insert({m.name, m.address});
        ++added;
    }

    if (added == 0) {
        QMessageBox::information(this, tr("Import OLS map pack"),
            tr("No new maps were added (%1 already present, %2 outside the ROM).")
                .arg(skipped).arg(outOfBounds));
        return;
    }
    proj->modified = true;
    emit proj->dataChanged();   // tree refresh + autosave
    QString msg = tr("Imported %1 maps from OLS map pack").arg(added);
    if (skipped)     msg += tr(", %1 already present").arg(skipped);
    if (outOfBounds) msg += tr(", %1 outside ROM").arg(outOfBounds);
    if (!res.warnings.isEmpty()) msg += tr(", %1 warnings").arg(res.warnings.size());
    statusBar()->showMessage(msg, 8000);
}

void MainWindow::actExportOlsJson()
{
    auto *p = activeProject();
    if (!p || p->maps.isEmpty()) {
        QMessageBox::information(this, tr("Export OLS map pack"),
            tr("Open a project with at least one map first."));
        return;
    }
    const QString suggested = QDir::homePath() + "/" + p->displayName() + ".json";
    const QString path = QFileDialog::getSaveFileName(this,
        tr("Export OLS map pack (JSON)"), suggested, tr("OLS map pack (*.json)"));
    if (path.isEmpty()) return;

    olsjson::ExportOptions opt;
    opt.projectByteOrder = p->byteOrder;
    const QByteArray json = olsjson::exportToJson(p->maps, opt);

    QFile out(path);
    if (!out.open(QIODevice::WriteOnly)) {
        QMessageBox::warning(this, tr("Export OLS map pack"), tr("Could not write %1").arg(path));
        return;
    }
    out.write(json);
    out.close();
    statusBar()->showMessage(tr("Exported %1 maps to %2").arg(p->maps.size()).arg(path), 6000);
}

void MainWindow::onJumpMarker(bool forward)
{
    auto ctx = resolveAnnoCtx();
    if (!ctx.ok) return;
    if (ctx.store->all().isEmpty()) {
        statusBar()->showMessage(tr("No annotations in this project."), 4000);
        return;
    }
    const qint64 next = forward ? ctx.store->nextAfter(ctx.offset)
                                : ctx.store->prevBefore(ctx.offset);
    if (next < 0) return;
    if (ctx.view) ctx.view->goToAddress(static_cast<uint32_t>(next));
    statusBar()->showMessage(
        tr("→ 0x%1").arg(next, 8, 16, QChar('0')).toUpper(), 4000);
}

void MainWindow::onEditOpFromMenu(EditOp op)
{
    // The top-level Edit menu belongs to MainWindow, while a map grid is a
    // separate tool window. Its selection survives opening the menu, but the
    // generic ProjectView resolver cannot see it and would edit the full map.
    // Let the active grid claim +/- first, using its keyboard-identical math.
    if (auto *editor = activeMapEditor();
        (op == EditOp::ValuePlus1 || op == EditOp::ValueMinus1)
        && editor->targetProject() == activeProject()
        && editor->incrementGridSelectionFromMenu(
               op == EditOp::ValuePlus1 ? +1 : -1)) {
        return;
    }

    EditParams p;
    bool ok = false;

    switch (op) {
    case EditOp::ValuePlus1:
    case EditOp::ValueMinus1:
    case EditOp::Original:
    case EditOp::Interpolate:
    case EditOp::Smooth:
    case EditOp::Flatten:
        // No params needed; dispatcher uses the op alone.
        applyEditOp(op, p);
        return;

    case EditOp::Absolute: {
        double v = QInputDialog::getDouble(this, tr("Change absolute"),
            tr("Set every selected cell to:"), 0.0, -1e9, 1e9, 4, &ok);
        if (!ok) return;
        p.value = v;
        applyEditOp(op, p);
        return;
    }
    case EditOp::Relative: {
        // Two-mode: enter "+5" → addDelta(5); "*1.05" → scale(1.05);
        // "5%" → scale(1.05).
        QString s = QInputDialog::getText(this, tr("Change relative"),
            tr("Enter delta (e.g. +5, -3, *1.10, +5%):"),
            QLineEdit::Normal, QStringLiteral("+1"), &ok);
        if (!ok || s.trimmed().isEmpty()) return;
        s = s.trimmed();
        if (s.endsWith('%')) {
            double pct = s.chopped(1).toDouble(&ok);
            if (!ok) return;
            p.isScale = true;
            p.scaleVal = 1.0 + pct / 100.0;
        } else if (s.startsWith('*')) {
            double f = s.mid(1).toDouble(&ok);
            if (!ok) return;
            p.isScale = true;
            p.scaleVal = f;
        } else {
            double d = s.toDouble(&ok);
            if (!ok) return;
            p.delta = d;
        }
        applyEditOp(op, p);
        return;
    }
    case EditOp::Slider: {
        // The dialog itself drives applyEditOp via setAbsolute previews —
        // we don't go through dispatcher for it.
        ProjectView *pv = activeView();
        int start, end; QString why;
        if (!resolveActiveRange(this, pv, &start, &end, &why)) {
            QMessageBox::information(this, tr("Selection"), why);
            return;
        }
        WaveformEditor *ed = pv->waveformWidget()
                                 ? pv->waveformWidget()->editor()
                                 : nullptr;
        if (!ed) return;
        // Reasonable default range: 0 to 2^(8*cellSize)-1 for unsigned,
        // ±half for signed.  We don't know per-view cellSize cheaply, so
        // use a generous range; users can type in spinbox.
        SliderEditDlg dlg(ed, start, end, ed->readValue(start),
                          0, 65535, this);
        if (dlg.exec() == QDialog::Accepted) {
            p.value  = dlg.committedValue();
            m_lastEditOp     = EditOp::Slider;
            m_lastEditParams = p;
            m_haveLastEdit   = true;
        }
        return;
    }
    case EditOp::RoundLimit: {
        // Three-input mini-dialog using QInputDialog series — keeps it
        // light without a full custom widget.
        int mult = QInputDialog::getInt(this, tr("Round / limit"),
            tr("Round to nearest multiple of:"), 1, 0, 1000000, 1, &ok);
        if (!ok) return;
        double mn = QInputDialog::getDouble(this, tr("Round / limit"),
            tr("Minimum allowed value:"), 0.0, -1e9, 1e9, 4, &ok);
        if (!ok) return;
        double mx = QInputDialog::getDouble(this, tr("Round / limit"),
            tr("Maximum allowed value:"), 65535.0, -1e9, 1e9, 4, &ok);
        if (!ok) return;
        p.multiple = mult;
        p.minVal   = mn;
        p.maxVal   = mx;
        applyEditOp(op, p);
        return;
    }
    }
}

void MainWindow::applyEditOp(EditOp op, const EditParams &p)
{
    ProjectView *pv = activeView();
    if (!pv) {
        QMessageBox::information(this, tr("Selection"),
            tr("No active project view."));
        return;
    }
    WaveformWidget *ww = pv->waveformWidget();
    WaveformEditor *ed = ww ? ww->editor() : nullptr;
    if (!ed) {
        QMessageBox::information(this, tr("Selection"),
            tr("Editor not ready for this view."));
        return;
    }

    int start = 0, end = 0;
    QString why;
    if (!resolveActiveRange(this, pv, &start, &end, &why)) {
        QMessageBox::information(this, tr("Selection"), why);
        return;
    }

    switch (op) {
    case EditOp::ValuePlus1:   ed->increment(start, end, +1); break;
    case EditOp::ValueMinus1:  ed->increment(start, end, -1); break;
    case EditOp::Absolute:     ed->setAbsolute(start, end, p.value); break;
    case EditOp::Relative:
        if (p.isScale) ed->scale(start, end, p.scaleVal);
        else           ed->addDelta(start, end, p.delta);
        break;
    case EditOp::Slider:       ed->setAbsolute(start, end, p.value); break;
    case EditOp::RoundLimit:
        ed->roundLimit(start, end, p.multiple, p.minVal, p.maxVal);
        break;
    case EditOp::Original:     ed->restoreOriginal(start, end); break;
    case EditOp::Interpolate:  ed->interpolate(start, end); break;
    case EditOp::Smooth:       ed->smooth(start, end, 3); break;
    case EditOp::Flatten:      ed->flatten(start, end); break;
    }

    m_lastEditOp     = op;
    m_lastEditParams = p;
    m_haveLastEdit   = true;
}

// ── Sprint F: find similar maps dispatcher ─────────────────────────────────

void MainWindow::runFindSimilar(const MapInfo &reference)
{
    auto *p = activeProject();
    if (!p || p->maps.size() < 2) {
        QMessageBox::information(this, tr("Find similar"),
            tr("Need at least 2 maps in the project to compare."));
        return;
    }
    auto *dlg = new FindSimilarMapsDlg(p, reference, this);
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    connect(dlg, &FindSimilarMapsDlg::goToRequested,
            this, [this](const MapInfo &m) {
                if (auto *v = activeView()) v->goToMap(m);
            });
    dlg->show();
}

// ── Sprint E: bulk edit dispatcher ──────────────────────────────────────────

void MainWindow::runBulkEdit(const QVector<MapInfo> &maps)
{
    if (maps.size() < 2) return;
    ProjectView *pv = activeView();
    if (!pv) return;
    WaveformEditor *ed = pv->waveformWidget()
                             ? pv->waveformWidget()->editor() : nullptr;
    if (!ed) return;

    // Operation picker (subset of EditOp that makes sense for whole-map ranges)
    QStringList opNames = {
        tr("Value +1"), tr("Value −1"),
        tr("Change absolute"), tr("Change relative (delta)"),
        tr("Change relative (scale ×)"),
        tr("Round / limit"),
        tr("Restore original"),
    };
    bool ok = false;
    const QString chosen = UI::promptItem(
        this, tr("Bulk edit %1 maps").arg(maps.size()), tr("Operation:"),
        tr("Select an operation for the chosen calibration maps."), opNames, &ok);
    if (!ok) return;
    int opIdx = opNames.indexOf(chosen);
    if (opIdx < 0) return;

    auto readParameter = [this](const QString &label, QInputDialog::InputMode mode,
                                const auto &setup, bool &accepted) {
        QInputDialog dialog(this);
        dialog.setWindowTitle(tr("Bulk edit"));
        dialog.setInputMode(mode);
        dialog.setLabelText(label);
        setup(dialog);
        UI::styleInputPrompt(dialog, tr("Enter the value for the chosen operation."));
        accepted = dialog.exec() == QDialog::Accepted;
        return mode == QInputDialog::IntInput
            ? static_cast<double>(dialog.intValue()) : dialog.doubleValue();
    };
    auto readDecimal = [&](const QString &label, double value, double min, double max, int decimals) {
        return readParameter(label, QInputDialog::DoubleInput, [&](QInputDialog &dialog) {
            dialog.setDoubleDecimals(decimals);
            dialog.setDoubleRange(min, max);
            dialog.setDoubleValue(value);
        }, ok);
    };

    EditParams p;
    EditOp op = EditOp::Original;
    switch (opIdx) {
    case 0: op = EditOp::ValuePlus1;  break;
    case 1: op = EditOp::ValueMinus1; break;
    case 2: {
        op = EditOp::Absolute;
        p.value = readDecimal(tr("Absolute value:"), 0.0, -1e9, 1e9, 3);
        if (!ok) return;
        break;
    }
    case 3: {
        op = EditOp::Relative;
        p.delta = readDecimal(tr("Add delta (raw):"), 0.0, -1e9, 1e9, 3);
        if (!ok) return;
        p.isScale = false;
        break;
    }
    case 4: {
        op = EditOp::Relative;
        p.scaleVal = readDecimal(tr("Scale factor (1.05 = +5%):"), 1.0, -1e3, 1e3, 4);
        if (!ok) return;
        p.isScale = true;
        break;
    }
    case 5: {
        op = EditOp::RoundLimit;
        p.multiple = static_cast<int>(readParameter(tr("Round to multiple of:"),
            QInputDialog::IntInput, [](QInputDialog &dialog) {
                dialog.setIntRange(1, 1000000);
                dialog.setIntStep(1);
                dialog.setIntValue(1);
            }, ok));
        if (!ok) return;
        p.minVal = readDecimal(tr("Min:"), 0.0, -1e9, 1e9, 3);
        if (!ok) return;
        p.maxVal = readDecimal(tr("Max:"), 65535.0, -1e9, 1e9, 3);
        if (!ok) return;
        break;
    }
    case 6: op = EditOp::Original; break;
    }

    qint64 totalCells = 0;
    for (const auto &m : maps) totalCells += m.length;
    auto reply = QMessageBox::question(
        this, tr("Bulk edit"),
        tr("This will modify %1 byte ranges across %2 maps. Proceed?")
            .arg(totalCells).arg(maps.size()),
        QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) return;

    for (const MapInfo &m : maps) {
        const int start = static_cast<int>(m.address);
        const int end   = static_cast<int>(m.address + m.length);
        if (start < 0 || end <= start) continue;
        switch (op) {
        case EditOp::ValuePlus1:   ed->increment(start, end, +1); break;
        case EditOp::ValueMinus1:  ed->increment(start, end, -1); break;
        case EditOp::Absolute:     ed->setAbsolute(start, end, p.value); break;
        case EditOp::Relative:
            if (p.isScale) ed->scale(start, end, p.scaleVal);
            else           ed->addDelta(start, end, p.delta);
            break;
        case EditOp::RoundLimit:
            ed->roundLimit(start, end, p.multiple, p.minVal, p.maxVal);
            break;
        case EditOp::Original:     ed->restoreOriginal(start, end); break;
        default: break;
        }
    }
    statusBar()->showMessage(
        tr("Bulk edit applied to %1 maps").arg(maps.size()), 6000);
}

// ── Sprint L Lua bridge ─────────────────────────────────────────────────────
Project *MainWindow::luaActiveProject() const
{
    return activeProject();   // delegate to existing private impl
}

int MainWindow::luaWindowCount() const
{
    return projectViews().size();
}

int MainWindow::luaActiveWindowIndex() const
{
    const auto views = projectViews();
    ProjectView *active = activeProjectView();
    return active ? views.indexOf(active) : -1;
}

bool MainWindow::luaActivateWindow(int zeroBasedIndex)
{
    ProjectView *view = projectViewAt(zeroBasedIndex);
    if (!view) return false;
    ads::CDockWidget *dock = projectDock(view->project());
    if (!dock) return false;
    dock->show();
    dock->raise();
    m_activeWorkspaceDock = dock;
    onWorkspaceDockActivated();
    return true;
}

void MainWindow::luaNewProject()
{
    // Headless equivalent of "File → New Project": create a Project,
    // add it to MainWindow's project list, and open a Hex dock for it.
    // Lua's projectImport(file) then operates on this freshly created project.
    auto *p = new Project(this);
    p->name = QStringLiteral("LuaNewProject");
    p->createdAt = QDateTime::currentDateTime();
    p->changedAt = p->createdAt;
    openProject(p);
}

int MainWindow::luaSaveAllProjects()
{
    int saved = 0;
    for (Project *p : m_projects) {
        if (!p) continue;
        if (p->filePath.isEmpty()) continue;   // skip in-memory projects
        if (p->save()) ++saved;
    }
    return saved;
}

int MainWindow::luaCloseAllProjects()
{
    int count = m_workspaceViews.size();
    const auto records = m_workspaceViews;
    for (const auto &record : records)
        if (record.dock) record.dock->closeDockWidget();
    return count;
}

bool MainWindow::luaCloseActiveProject(bool deleteFile)
{
    // Non-interactive document close for the Lua harness.
    auto *proj = activeProject();
    if (!proj) return false;

    const QString path = proj->filePath;
    proj->modified = false;
    requestProjectFinalization(proj, CloseIntent::ExplicitProjectClose);

    if (deleteFile && !path.isEmpty()) {
        QTimer::singleShot(0, this, [path]{
            if (QFile::exists(path)) QFile::remove(path);
        });
    }
    return true;
}

// ── Lua bridge helpers ──────────────────────────────────────────────────────

void MainWindow::luaRememberLastCreatedMap(Project *project, int mapIndex)
{
    if (!project || mapIndex < 0 || mapIndex >= project->maps.size()) {
        luaClearLastCreatedMap();
        return;
    }
    m_luaLastCreatedMapProject = project;
    m_luaLastCreatedMapIndex = mapIndex;
}

MapInfo *MainWindow::luaLastCreatedMap(Project *project) const
{
    if (!project || m_luaLastCreatedMapProject.isNull())
        return nullptr;
    if (m_luaLastCreatedMapProject.data() != project)
        return nullptr;
    if (m_luaLastCreatedMapIndex < 0 || m_luaLastCreatedMapIndex >= project->maps.size())
        return nullptr;
    return &project->maps[m_luaLastCreatedMapIndex];
}

void MainWindow::luaClearLastCreatedMap(Project *project)
{
    if (project && !m_luaLastCreatedMapProject.isNull()
        && m_luaLastCreatedMapProject.data() != project) {
        return;
    }
    m_luaLastCreatedMapProject.clear();
    m_luaLastCreatedMapIndex = -1;
}

// ── Datalog menu wiring ─────────────────────────────────────────────────────

#include "datalog/CompareLogsDialog.h"
#include "lua/LuaEngine.h"

QStringList MainWindow::datalogRecent() const
{
    return rx14::appSettings().value(QStringLiteral("datalog/recent")).toStringList();
}

void MainWindow::datalogPushRecent(const QString &path)
{
    QStringList list = datalogRecent();
    list.removeAll(path);
    list.prepend(path);
    while (list.size() > 10) list.removeLast();
    rx14::appSettings().setValue(QStringLiteral("datalog/recent"), list);
    rebuildDatalogMenu();
}

void MainWindow::openDatalog()
{
    QString p = QFileDialog::getOpenFileName(
        this, tr("Open datalog"), QString(),
        tr("Datalog CSV — VehiCAL / Autotuner / VCDS (*.csv);;All files (*)"));
    if (p.isEmpty()) return;

    auto *w = new datalog::LogViewerWindow(this);
    w->setAttribute(Qt::WA_DeleteOnClose);
    QString err;
    if (!w->openFile(p, &err)) {
        QMessageBox::warning(this, tr("Open datalog"),
                             tr("Failed to open %1:\n%2").arg(p, err));
        w->deleteLater();
        return;
    }
    datalogPushRecent(p);
    w->show();
}

void MainWindow::compareDatalogs()
{
    auto *dlg = new datalog::CompareLogsDialog(this);
    dlg->setProject(activeProject());
    dlg->setAttribute(Qt::WA_DeleteOnClose);
    dlg->show();
}

void MainWindow::rebuildDatalogMenu()
{
    if (!m_menuDatalog) return;
    m_menuDatalog->clear();

    auto *openAct = m_menuDatalog->addAction(tr("&Open Log…"));
    openAct->setShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+L")));
    connect(openAct, &QAction::triggered, this, &MainWindow::openDatalog);

    auto *cmpAct = m_menuDatalog->addAction(tr("&Compare Logs…"));
    connect(cmpAct, &QAction::triggered, this, &MainWindow::compareDatalogs);

    // Sprint L — run an external Lua script through the embedded engine.
    m_menuDatalog->addSeparator();
    auto *luaAct = m_menuDatalog->addAction(tr("Run &Lua Script…"));
    luaAct->setEnabled(!lua::LuaEngine::instance().isScriptRunning());
    connect(&lua::LuaEngine::instance(),
            &lua::LuaEngine::scriptRunningChanged,
            luaAct,
            [luaAct](bool running) { luaAct->setEnabled(!running); });
    connect(luaAct, &QAction::triggered, this, [this]() {
        QString path = QFileDialog::getOpenFileName(this,
            tr("Run Lua Script"), QString(),
            tr("Lua scripts (*.lua);;All files (*)"));
        if (path.isEmpty()) return;

        // P0-3 consent gate.  Even with the sandbox in place (P0-1) and
        // the HTTP allowlist (P0-2), a Lua script can still touch project
        // bytes, query the catalog, and make file-write side effects
        // inside the project tree.  Treat a fresh script the same way a
        // browser treats a fresh executable: require explicit consent.
        //
        // Repeat runs of the same exact content are silent — we key
        // trust on SHA-256 so a malicious edit re-prompts even if the
        // filename is unchanged.
        QFile probe(path);
        if (!probe.open(QIODevice::ReadOnly)) {
            QMessageBox::warning(this, tr("Run Lua Script"),
                tr("Could not open %1").arg(path));
            return;
        }
        QCryptographicHash hasher(QCryptographicHash::Sha256);
        hasher.addData(&probe);
        probe.close();
        const QString hash = QString::fromLatin1(hasher.result().toHex());

        QSettings settings;
        const QString key = QStringLiteral("luaScriptTrust/") + hash;
        if (!settings.value(key, false).toBool()) {
            QMessageBox dlg(this);
            dlg.setIcon(QMessageBox::Warning);
            dlg.setWindowTitle(tr("Run Lua Script — consent required"));
            dlg.setObjectName("scriptConsent");
            Theme::setLocalStyleSheet(&dlg,
                "QMessageBox#scriptConsent { background:${uiBg}; }"
                "QMessageBox#scriptConsent QLabel#qt_msgbox_label {"
                "  background:${uiPanel}; border:1px solid ${uiBorder}; border-radius:6px;"
                "  color:${uiText}; padding:8px 10px; }"
                "QMessageBox#scriptConsent QLabel#qt_msgbox_informativelabel {"
                "  color:${uiText}; }");
            dlg.setText(tr("<b>About to execute:</b><br><code>%1</code>")
                            .arg(path.toHtmlEscaped()));
            dlg.setInformativeText(tr(
                "This Lua script will run with privileges to:"
                "<ul>"
                "<li>read and modify the active project's ROM bytes;</li>"
                "<li>read, write, and delete files inside the project tree "
                "    and the system temp directory;</li>"
                "<li>make HTTP requests to allowlisted hosts;</li>"
                "<li>query the WOLS similarity catalog.</li>"
                "</ul>"
                "Code-execution paths (<code>os.execute</code>, <code>io.popen</code>, "
                "loading native libraries, <code>dofile</code>) are <b>blocked</b> "
                "by the sandbox.<br><br>"
                "<b>Only run scripts from sources you trust.</b><br>"
                "SHA-256: <code>%1…</code>")
                .arg(hash.left(16)));
            auto *runOnce = dlg.addButton(tr("Run once"),
                                          QMessageBox::AcceptRole);
            auto *runAlways = dlg.addButton(tr("Trust this script"),
                                            QMessageBox::AcceptRole);
            dlg.addButton(QMessageBox::Cancel);
            dlg.setDefaultButton(QMessageBox::Cancel);
            dlg.exec();
            auto *clicked = dlg.clickedButton();
            if (clicked == runAlways) {
                settings.setValue(key, true);
            } else if (clicked != runOnce) {
                return;     // Cancelled.
            }
        }

        auto &engine = lua::LuaEngine::instance();
        auto *conn = new QMetaObject::Connection;
        *conn = connect(&engine, &lua::LuaEngine::scriptFinished, this,
                        [this, conn](const QJsonObject &r) {
            QObject::disconnect(*conn);
            delete conn;
            if (!r.value(QStringLiteral("ok")).toBool()) {
                QMessageBox::warning(this, tr("Lua error"),
                                     r.value(QStringLiteral("error")).toString());
            } else {
                QString out = r.value(QStringLiteral("output")).toString();
                if (!out.isEmpty()) {
                    QMessageBox::information(this, tr("Lua output"), out);
                }
            }
        });
        engine.runFileAsync(path);
    });

    QStringList list = datalogRecent();
    if (!list.isEmpty()) {
        m_menuDatalog->addSeparator();
        auto *recentMenu = m_menuDatalog->addMenu(tr("&Recent"));
        for (const QString &p : list) {
            auto *a = recentMenu->addAction(QFileInfo(p).fileName());
            a->setToolTip(p);
            const QString path = p;
            connect(a, &QAction::triggered, this, [this, path]() {
                auto *w = new datalog::LogViewerWindow(this);
                w->setAttribute(Qt::WA_DeleteOnClose);
                QString err;
                if (!w->openFile(path, &err)) {
                    QMessageBox::warning(this, tr("Open datalog"),
                                         tr("Failed to open %1:\n%2").arg(path, err));
                    w->deleteLater();
                    return;
                }
                datalogPushRecent(path);
                w->show();
            });
        }
        recentMenu->addSeparator();
        auto *clearAct = recentMenu->addAction(tr("&Clear list"));
        connect(clearAct, &QAction::triggered, this, [this]() {
            rx14::appSettings().remove(QStringLiteral("datalog/recent"));
            rebuildDatalogMenu();
        });
    }
}

#ifdef RX14_DEBUG_RPC
// ─────────────────────────────────────────────────────────────────────────────
//  Debug RPC entry points
//
//  Called by DebugRpc on the Qt main thread.  Each method is a thin facade
//  over private state so the RPC layer doesn't have to grow as new private
//  fields appear in MainWindow.
// ─────────────────────────────────────────────────────────────────────────────

QJsonObject MainWindow::debugStateSnapshot() const
{
    QJsonObject root;

    QJsonArray projects;
    for (Project *p : m_projects) {
        if (!p) continue;
        QJsonObject pj;
        pj.insert("path",        p->filePath);
        pj.insert("title",       p->fullTitle());
        pj.insert("modified",    p->modified);
        pj.insert("isLinkedRom", p->isLinkedRom);
        pj.insert("mapCount",    int(p->maps.size()));
        pj.insert("dataSize",    int(p->currentData.size()));
        projects.append(pj);
    }
    root.insert("projects", projects);

    QJsonArray subs;
    const auto views = projectViews();
    for (int i = 0; i < views.size(); ++i) {
            ProjectView *pv = views.at(i);
            if (!pv) continue;
            ads::CDockWidget *dock = projectDock(pv->project());
            QJsonObject sj;
            sj.insert("index",   i);
            sj.insert("title",   dock ? dock->windowTitle() : pv->windowTitle());
            sj.insert("active",  pv == activeProjectView());
            QRect g = dock ? dock->geometry() : pv->geometry();
            QJsonObject geom;
            geom.insert("x", g.x()); geom.insert("y", g.y());
            geom.insert("w", g.width()); geom.insert("h", g.height());
            sj.insert("geometry", geom);
            {
                Project *p = pv->project();
                sj.insert("projectPath", p ? p->filePath : QString());
                if (auto *hw = pv->hexWidget()) {
                    QJsonObject hex;
                    int row = hw->verticalScrollBar()->value();
                    int rowMax = hw->verticalScrollBar()->maximum();
                    hex.insert("row",         row);
                    hex.insert("rowMax",      rowMax);
                    hex.insert("bytesPerRow", hw->bytesPerRow());
                    hex.insert("byteOffset",  row * hw->bytesPerRow());
                    hex.insert("selectedOffset", hw->currentOffset());
                    sj.insert("hex", hex);
                }
                if (auto *ww = pv->waveformWidget()) {
                    QJsonObject wave;
                    wave.insert("scrollOffset", ww->scrollOffset());
                    sj.insert("wave", wave);
                }
            }
            subs.append(sj);
    }
    root.insert("subwindows", subs);

    QJsonObject toggles;
    toggles.insert("syncCursors",
                   m_actSyncCursors ? m_actSyncCursors->isChecked() : false);
    toggles.insert("showDiff",         m_showDiff);
    toggles.insert("showOriginalDiff", m_showOriginalDiff);
    toggles.insert("heightColors",     m_heightColors);
    toggles.insert("dataSize",     m_dataSize);
    toggles.insert("displayFmt",   m_displayFmt);
    toggles.insert("byteOrder",
        m_byteOrder == ByteOrder::LittleEndian ? "LE" : "BE");
    root.insert("toggles", toggles);

    return root;
}

bool MainWindow::debugTakeScreenshot(const QString &target,
                                     QString *outPath, QString *outErr)
{
    QWidget *w = nullptr;
    if (target.isEmpty() || target == "main") {
        w = this;
    } else if (target == "active") {
        w = m_activeWorkspaceDock ? m_activeWorkspaceDock.data() : nullptr;
    } else if (target.startsWith("subwindow:")) {
        bool ok = false;
        int idx = target.mid(QStringLiteral("subwindow:").size()).toInt(&ok);
        if (ok)
            if (auto *view = projectViewAt(idx)) w = projectDock(view->project());
    }
    if (!w) {
        if (outErr) *outErr = QStringLiteral("widget not found for target '%1'")
                                  .arg(target);
        return false;
    }

    const QString dir = QStringLiteral("D:/rx14-debug/screenshots");
    QDir().mkpath(dir);
    const QString tag = target.isEmpty() ? QStringLiteral("main")
                                         : QString(target).replace(':','_');
    const QString fname = QString("%1_%2.png")
        .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss_zzz"))
        .arg(tag);
    const QString full = dir + "/" + fname;

    QPixmap pm = w->grab();
    if (pm.isNull() || !pm.save(full, "PNG")) {
        if (outErr) *outErr = QStringLiteral("save failed: %1").arg(full);
        return false;
    }
    if (outPath) *outPath = full;
    qCDebug(catRpc) << "screenshot saved" << full;
    return true;
}

bool MainWindow::debugTriggerAction(const QString &name,
                                    bool *outChecked, QString *outErr)
{
    // Map of names → action pointers.  Only sync/window/navigation toggles
    // are exposed for now — extend as needed.
    struct Entry { const char *name; QAction *MainWindow::*ptr; };
    static const Entry table[] = {
        { "m_actSyncCursors",   &MainWindow::m_actSyncCursors  },
        { "m_actCompare",       &MainWindow::m_actCompare      },
        { "m_actTile",          &MainWindow::m_actTile         },
        { "m_actCascade",       &MainWindow::m_actCascade      },
        { "m_actPrevMap",       &MainWindow::m_actPrevMap      },
        { "m_actNextMap",       &MainWindow::m_actNextMap      },
        { "m_actHome",          &MainWindow::m_actHome         },
        { "m_actCompareRoms",   &MainWindow::m_actCompareRoms  },
        { "m_actCompareHex",    &MainWindow::m_actCompareHex   },
        { "m_actHeightColors",  &MainWindow::m_actHeightColors },
        { "m_actDifference",    &MainWindow::m_actDifference   },
        { "m_actToggleDiff",    &MainWindow::m_actToggleDiff   },
        { "m_actToggleAI",      &MainWindow::m_actToggleAI     },
        { "m_actDiffOriginal",  &MainWindow::m_actDiffOriginal },
        { "m_actToggleSavepoints", &MainWindow::m_actToggleSavepoints },
        { "m_actValPlus1",      &MainWindow::m_actValPlus1     },
        { "m_actValMinus1",     &MainWindow::m_actValMinus1    },
        { "m_actChangeAbs",     &MainWindow::m_actChangeAbs    },
        { "m_actChangeRel",     &MainWindow::m_actChangeRel    },
        { "m_actOriginalVal",   &MainWindow::m_actOriginalVal  },
        { "m_actInterpolate",   &MainWindow::m_actInterpolate  },
        { "m_actAgain",         &MainWindow::m_actAgain        },
        { "m_actInsertComment", &MainWindow::m_actInsertComment },
        { "m_actInsertMarker",  &MainWindow::m_actInsertMarker  },
        { "m_actDeleteComment", &MainWindow::m_actDeleteComment },
        { "m_actNextMarker",    &MainWindow::m_actNextMarker    },
        { "m_actPrevMarker",    &MainWindow::m_actPrevMarker    },
    };
    for (const auto &e : table) {
        if (name == QLatin1String(e.name)) {
            QAction *a = this->*(e.ptr);
            if (!a) {
                if (outErr) *outErr = QStringLiteral("action is null: %1").arg(name);
                return false;
            }
            // Toggle if checkable, else trigger.
            if (a->isCheckable()) a->toggle();
            else                  a->trigger();
            if (outChecked) *outChecked = a->isChecked();
            qCDebug(catRpc) << "triggered" << name
                            << "checked=" << a->isChecked();
            return true;
        }
    }
    if (outErr) *outErr = QStringLiteral("unknown action: %1").arg(name);
    return false;
}

bool MainWindow::debugSetScroll(const QString &target, int subIdx, int value,
                                QString *outErr)
{
    ProjectView *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = QStringLiteral("sub index out of range: %1")
                                  .arg(subIdx);
        return false;
    }
    if (target == "hex") {
        auto *hw = pv->hexWidget();
        if (!hw) { if (outErr) *outErr = "no hex widget"; return false; }
        // value is interpreted as a row number — same units as
        // verticalScrollBar()->value()
        hw->verticalScrollBar()->setValue(value);
        qCDebug(catRpc) << "scroll hex sub" << subIdx << "row=" << value;
        return true;
    }
    if (target == "wave") {
        auto *ww = pv->waveformWidget();
        if (!ww) { if (outErr) *outErr = "no waveform widget"; return false; }
        // value is a byte offset — use syncScrollTo which interprets it.
        ww->syncScrollTo(value);
        qCDebug(catRpc) << "scroll wave sub" << subIdx << "offset=" << value;
        return true;
    }
    if (outErr) *outErr = QStringLiteral("unknown scroll target: %1").arg(target);
    return false;
}

bool MainWindow::debugLoadRom(const QString &romPath, QString *outErr)
{
    QFileInfo fi(romPath);
    if (!fi.exists() || !fi.isReadable()) {
        if (outErr) *outErr = QStringLiteral("file not readable: %1").arg(romPath);
        return false;
    }

    auto *project = new Project(this);
    project->createdAt = QDateTime::currentDateTime();
    project->createdBy = qEnvironmentVariable("USERNAME",
                             qEnvironmentVariable("USER", "Unknown"));
    if (!loadROMIntoProject(project, romPath)) {
        if (outErr) *outErr = QStringLiteral("ROM parse produced no data");
        delete project;
        return false;
    }

    // Skip ProjectPropertiesDialog (modal — would block RPC).  Auto-save
    // to the standard project dir, register, and open its Hex dock.
    QString name = project->displayName();
    if (name.isEmpty()) name = fi.baseName();
    QString dir = ProjectRegistry::defaultProjectDir();
    QDir().mkpath(dir);
    QString savePath = dir + "/" + name + ".rx14proj";
    if (QFileInfo::exists(savePath)) {
        // Append timestamp to avoid clobbering existing project under
        // the same name — important for repeat tests.
        savePath = dir + "/" + name + "_" +
                   QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") +
                   ".rx14proj";
    }
    if (project->saveAs(savePath))
        ProjectRegistry::instance().registerProject(savePath, project);
    openProject(project);
    return true;
}

bool MainWindow::debugApplyEdit(int subIdx, int op, int start, int end,
                                double value, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = QStringLiteral("sub index %1 out of range").arg(subIdx);
        return false;
    }
    auto *ww = pv->waveformWidget();
    auto *ed = ww ? ww->editor() : nullptr;
    if (!ed) { if (outErr) *outErr = "no editor"; return false; }

    switch (static_cast<EditOp>(op)) {
    case EditOp::ValuePlus1:   ed->increment(start, end, +1); break;
    case EditOp::ValueMinus1:  ed->increment(start, end, -1); break;
    case EditOp::Absolute:     ed->setAbsolute(start, end, value); break;
    case EditOp::Relative:     ed->addDelta(start, end, value); break;
    case EditOp::Original:     ed->restoreOriginal(start, end); break;
    case EditOp::Interpolate:  ed->interpolate(start, end); break;
    case EditOp::Smooth:       ed->smooth(start, end, 3); break;
    case EditOp::Flatten:      ed->flatten(start, end); break;
    case EditOp::RoundLimit:
        ed->roundLimit(start, end, 1, 0, value);
        break;
    default:
        if (outErr) *outErr = QStringLiteral("op %1 not supported via RPC").arg(op);
        return false;
    }
    return true;
}

bool MainWindow::debugAddAnnotation(int subIdx, qint64 addr,
                                    const QString &text, qint64 length,
                                    QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = QStringLiteral("sub index out of range: %1").arg(subIdx);
        return false;
    }
    if (!pv || !pv->project()) {
        if (outErr) *outErr = "no project"; return false;
    }
    auto *store = pv->project()->annotations();
    if (!store) { if (outErr) *outErr = "no store"; return false; }
    store->add(addr, text, qMax<qint64>(1, length));
    return true;
}

QJsonArray MainWindow::debugAnnotationList(int subIdx) const
{
    QJsonArray arr;
    auto *pv = projectViewAt(subIdx);
    if (!pv || !pv->project()) return arr;
    auto *store = pv->project()->annotations();
    if (!store) return arr;
    for (const Annotation &a : store->all()) {
        QJsonObject o;
        o.insert("addr",   static_cast<double>(a.addr));
        o.insert("length", static_cast<double>(a.length));
        o.insert("text",   a.text);
        o.insert("isMarker", a.isMarker());
        arr.append(o);
    }
    return arr;
}

bool MainWindow::debugExportMapList(int subIdx, bool csv,
                                    const QString &path, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = "sub idx out of range";
        return false;
    }
    if (!pv || !pv->project()) {
        if (outErr) *outErr = "no project"; return false;
    }
    return csv ? MapListExporter::toCsv(*pv->project(), path, outErr)
               : MapListExporter::toJson(*pv->project(), path, outErr);
}

QJsonArray MainWindow::debugFindSimilar(int subIdx, const QString &refName,
                                        double threshold) const
{
    QJsonArray arr;
    auto *pv = projectViewAt(subIdx);
    if (!pv || !pv->project()) return arr;
    const Project *p = pv->project();
    const MapInfo *ref = nullptr;
    for (const MapInfo &m : p->maps) if (m.name == refName) { ref = &m; break; }
    if (!ref) return arr;
    const auto refFp = MapFingerprintEngine::computeFor(p->currentData,
                                                        *ref, p->byteOrder);
    if (!refFp.isValid()) return arr;
    for (const MapInfo &m : p->maps) {
        if (m.name == refName) continue;
        const auto fp = MapFingerprintEngine::computeFor(p->currentData,
                                                         m, p->byteOrder);
        if (!fp.isValid()) continue;
        const double s = MapFingerprintEngine::similarity(refFp, fp);
        if (s >= threshold) {
            QJsonObject o;
            o.insert("name", m.name);
            o.insert("address", QString("0x%1")
                                    .arg(m.address, 8, 16, QChar('0')).toUpper());
            o.insert("dims", QString("%1x%2").arg(m.dimensions.x).arg(m.dimensions.y));
            o.insert("score", s);
            arr.append(o);
        }
    }
    return arr;
}

QString MainWindow::debugReadBytes(int subIdx, qint64 addr, int len) const
{
    auto *pv = projectViewAt(subIdx);
    if (!pv || !pv->project()) return {};
    const auto &d = pv->project()->currentData;
    len = qBound(1, len, 256);
    if (addr < 0 || addr + len > d.size()) return {};
    return QString::fromLatin1(d.mid(addr, len).toHex());
}

bool MainWindow::debugBulkEdit(int subIdx, const QStringList &mapNames,
                               int op, double v, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = "sub idx out of range"; return false;
    }
    if (!pv || !pv->project()) { if (outErr) *outErr = "no project"; return false; }
    auto *ed = pv->waveformWidget() ? pv->waveformWidget()->editor() : nullptr;
    if (!ed) { if (outErr) *outErr = "no editor"; return false; }

    QHash<QString, const MapInfo *> byName;
    for (const MapInfo &m : pv->project()->maps) byName.insert(m.name, &m);

    int touched = 0;
    for (const QString &name : mapNames) {
        const MapInfo *m = byName.value(name, nullptr);
        if (!m) continue;
        const int s = static_cast<int>(m->address);
        const int e = static_cast<int>(m->address + m->length);
        if (s < 0 || e <= s) continue;
        switch (static_cast<EditOp>(op)) {
        case EditOp::ValuePlus1:   ed->increment(s, e, +1); break;
        case EditOp::ValueMinus1:  ed->increment(s, e, -1); break;
        case EditOp::Absolute:     ed->setAbsolute(s, e, v); break;
        case EditOp::Relative:     ed->addDelta(s, e, v); break;
        case EditOp::Original:     ed->restoreOriginal(s, e); break;
        case EditOp::Interpolate:  ed->interpolate(s, e); break;
        case EditOp::Smooth:       ed->smooth(s, e, 3); break;
        case EditOp::Flatten:      ed->flatten(s, e); break;
        default:
            if (outErr) *outErr = "op not supported in bulk RPC";
            return false;
        }
        ++touched;
    }
    if (outErr && touched == 0) *outErr = "no maps matched";
    return touched > 0;
}

bool MainWindow::debugUndo(int subIdx, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = "sub idx out of range"; return false;
    }
    if (!pv->project()) { if (outErr) *outErr = "no project"; return false; }
    pv->project()->undoRomEdit();
    return true;
}

bool MainWindow::debugRemoveAnnotation(int subIdx, qint64 addr, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = "sub idx out of range"; return false;
    }
    if (!pv || !pv->project()) { if (outErr) *outErr = "no project"; return false; }
    auto *st = pv->project()->annotations();
    if (!st) { if (outErr) *outErr = "no store"; return false; }
    return st->removeAt(addr);
}

bool MainWindow::debugOpenProject(const QString &path, QString *outErr)
{
    Project *p = Project::open(path, this);
    if (!p) {
        if (outErr) *outErr = QStringLiteral("Project::open failed for %1").arg(path);
        return false;
    }
    m_projects.append(p);
    openProject(p);
    return true;
}

QJsonArray MainWindow::debugMapList(int subIdx, int limit) const
{
    QJsonArray arr;
    auto *pv = projectViewAt(subIdx);
    if (!pv || !pv->project()) return arr;
    const auto &maps = pv->project()->maps;
    const int n = (limit > 0) ? qMin(limit, int(maps.size())) : maps.size();
    for (int i = 0; i < n; ++i) {
        const MapInfo &m = maps[i];
        QJsonObject o;
        o.insert("name", m.name);
        o.insert("address", QString("0x%1")
                                .arg(m.address, 8, 16, QChar('0')).toUpper());
        o.insert("addressDec", static_cast<double>(m.address));
        o.insert("length", m.length);
        o.insert("dims", QString("%1x%2").arg(m.dimensions.x).arg(m.dimensions.y));
        o.insert("dataSize", m.dataSize);
        o.insert("type", m.type);
        arr.append(o);
    }
    return arr;
}

bool MainWindow::debugSwitchView(int subIdx, int viewIdx, QString *outErr)
{
    auto *pv = projectViewAt(subIdx);
    if (!pv) {
        if (outErr) *outErr = QStringLiteral("sub index out of range: %1").arg(subIdx);
        return false;
    }
    pv->switchView(viewIdx);
    qCDebug(catRpc) << "switch_view sub" << subIdx << "->" << viewIdx;
    return true;
}

#endif // RX14_DEBUG_RPC

// ── Control-module panel (BCM) ──────────────────────────────────────────────
void MainWindow::refreshModulePanel()
{
    if (!m_modulePanel) return;
    auto *proj = activeProject();
    module::ModuleInfo info;
    if (proj && !proj->currentData.isEmpty())
        info = module::ModuleRegistry::instance().parse(proj->currentData);
    m_modulePanel->setModuleInfo(info);
    // Auto-reveal the pinned dock the first time a module is recognized.
    if (info.detected && m_moduleDock && m_moduleDock->isHidden())
        m_moduleDock->show();
}
