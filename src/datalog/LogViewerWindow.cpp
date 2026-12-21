#include "uiwidgets.h"
#include "LogViewerWindow.h"

#include "LogReader.h"
#include "ChannelAlias.h"
#include "TimeSeriesPlotWidget.h"
#include "ChannelTreeWidget.h"
#include "CanonicalSignal.h"
#include "trainingcue.h"
#include "appconfig.h"

#include <QDockWidget>
#include <QTableWidget>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QStatusBar>
#include <QLabel>
#include <QToolBar>
#include <QAction>
#include <QFileInfo>
#include <QSizePolicy>
#include <QMessageBox>
#include <QSettings>
#include <QVBoxLayout>
#include <QPushButton>
#include <QMenu>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QCoreApplication>

#include <algorithm>
#include <cmath>

namespace datalog {

namespace {
QString formatLogValue(double value)
{
    if (!std::isfinite(value)) return QStringLiteral("—");
    const double magnitude = std::abs(value);
    return QString::number(value, 'f', magnitude >= 100 ? 1 : magnitude >= 1 ? 2 : 3);
}

QString readableLogUnit(const QString &raw)
{
    if (raw.compare(QStringLiteral("lambda"), Qt::CaseInsensitive) == 0) return QStringLiteral("λ");
    if (raw.compare(QStringLiteral("deg C"), Qt::CaseInsensitive) == 0) return QStringLiteral("°C");
    if (raw.compare(QStringLiteral("deg"), Qt::CaseInsensitive) == 0) return QStringLiteral("°");
    return raw.isEmpty() ? QStringLiteral("—") : raw;
}

void styleLogTable(QTableWidget *table)
{
    Theme::setLocalStyleSheet(table,
        "QTableWidget { alternate-background-color:${uiPanel}; }"
        "QTableWidget::item { padding-left:3px; padding-right:3px; }"
        "QHeaderView::section { padding-left:5px; padding-right:5px; }");
    table->setAlternatingRowColors(true);
    table->verticalHeader()->hide();
    table->verticalHeader()->setDefaultSectionSize(23);
    table->setShowGrid(false);
    table->horizontalHeader()->setMinimumSectionSize(44);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
}

QWidget *logPanelBody(QTableWidget *table, const QString &message, QLabel *&help,
                      QWidget *parent)
{
    auto *body = new QWidget(parent);
    auto *layout = new QVBoxLayout(body);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    help = UI::makeHelpLabel(message, body);
    help->setContentsMargins(8, 6, 8, 6);
    layout->addWidget(help, 0, Qt::AlignTop);
    layout->addWidget(table, 1);
    return body;
}
} // namespace

LogViewerWindow::LogViewerWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(tr("Datalog Viewer"));
    resize(1200, 800);
    buildUi();

    QSettings s;
    restoreGeometry(s.value(QStringLiteral("datalog/viewerGeometry")).toByteArray());
    m_hasRestoredLayout = restoreState(s.value(QStringLiteral("datalog/viewerState")).toByteArray());
}

void LogViewerWindow::buildUi()
{
    Theme::setLocalStyleSheet(this,
        "QDockWidget::title { background:${uiPanel}; color:${uiText}; "
        "border-bottom:1px solid ${uiBorder}; padding:5px 8px; font-weight:600; }"
        "QStatusBar { background:${uiPanel}; border-top:1px solid ${uiBorder}; }");
    m_plot = new TimeSeriesPlotWidget(this);
    m_plot->setObjectName(QStringLiteral("logTimePlot"));
    setCentralWidget(m_plot);
    UI::setFieldHelp(m_plot, tr("Move the pointer over the chart to read the time and channel values. Select channels on the left to change what is plotted."));
    connect(m_plot, &TimeSeriesPlotWidget::crosshairValues,
            this, &LogViewerWindow::onCrosshairValues);

    // Channel tree (left)
    m_tree = new ChannelTreeWidget(this);
    auto *dockTree = new QDockWidget(tr("Channels"), this);
    dockTree->setObjectName(QStringLiteral("dock_channels"));
    dockTree->setWidget(m_tree);
    addDockWidget(Qt::LeftDockWidgetArea, dockTree);
    connect(m_tree, &ChannelTreeWidget::selectionChanged,
            this, &LogViewerWindow::onChannelSelectionChanged);

    // Pull list + stats (right)
    m_pullList = new QTableWidget(this);
    m_pullList->setColumnCount(5);
    m_pullList->setObjectName(QStringLiteral("logAccelerationIntervals"));
    m_pullList->setHorizontalHeaderLabels({tr("#"), tr("Time"), tr("RPM"), tr("Δrpm"), tr("Gear")});
    m_pullList->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_pullList->horizontalHeaderItem(3)->setToolTip(tr("Change in engine speed from the start to the peak of this interval."));
    m_pullList->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_pullList->setSelectionMode(QAbstractItemView::SingleSelection);
    styleLogTable(m_pullList);
    m_pullList->horizontalHeader()->setMinimumSectionSize(28);
    connect(m_pullList, &QTableWidget::cellClicked,
            this, [this](int r, int){ onPullClicked(r); });

    m_pullStatsTable = new QTableWidget(this);
    m_pullStatsTable->setObjectName(QStringLiteral("logIntervalStatistics"));
    m_pullStatsTable->setColumnCount(2);
    m_pullStatsTable->setHorizontalHeaderLabels({tr("Stat"), tr("Value")});
    m_pullStatsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_pullStatsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    styleLogTable(m_pullStatsTable);

    auto *dockPulls = new QDockWidget(tr("Pulls"), this);
    dockPulls->setObjectName(QStringLiteral("dock_pulls"));
    const QString pullHelp = tr("Select an acceleration interval (pull) to focus the chart and see its statistics.");
    UI::setFieldHelp(m_pullList, pullHelp);
    dockPulls->setWidget(logPanelBody(m_pullList, pullHelp, m_pullHelp, dockPulls));
    addDockWidget(Qt::RightDockWidgetArea, dockPulls);

    auto *dockStats = new QDockWidget(tr("Pull stats"), this);
    dockStats->setObjectName(QStringLiteral("dock_pullstats"));
    dockStats->setWidget(logPanelBody(m_pullStatsTable, {}, m_pullStatsEmpty, dockStats));
    addDockWidget(Qt::RightDockWidgetArea, dockStats);

    // Sidecars (bottom)
    m_dtcTable = new QTableWidget(this);
    m_dtcTable->setColumnCount(4);
    m_dtcTable->setHorizontalHeaderLabels({tr("Code"), tr("OBD"), tr("Description"), tr("Status")});
    m_dtcTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    m_dtcTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    styleLogTable(m_dtcTable);
    UI::setFieldHelp(m_dtcTable, tr("DTC means diagnostic trouble code. OBD is the onboard diagnostics code."));

    m_idTable = new QTableWidget(this);
    m_idTable->setColumnCount(2);
    m_idTable->setHorizontalHeaderLabels({tr("Key"), tr("Value")});
    m_idTable->horizontalHeader()->setStretchLastSection(true);
    m_idTable->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    styleLogTable(m_idTable);

    m_dtcDock = new QDockWidget(tr("DTCs"), this);
    m_dtcDock->setObjectName(QStringLiteral("dock_dtc"));
    const QString dtcHelp = tr("No diagnostic trouble codes were read from the companion file. "
                               "The file should be next to the CSV, with the same name followed by _DTC.txt.");
    m_dtcDock->setWidget(logPanelBody(m_dtcTable, dtcHelp, m_dtcEmpty, m_dtcDock));
    addDockWidget(Qt::BottomDockWidgetArea, m_dtcDock);

    m_idDock = new QDockWidget(tr("ECU ID"), this);
    m_idDock->setObjectName(QStringLiteral("dock_ecuid"));
    const QString idHelp = tr("No controller identification was loaded. "
                              "RX14 looks for an ID*.txt file in the same folder as the CSV.");
    m_idDock->setWidget(logPanelBody(m_idTable, idHelp, m_idEmpty, m_idDock));
    addDockWidget(Qt::BottomDockWidgetArea, m_idDock);

    // Toolbar
    auto *tb = addToolBar(tr("View"));
    tb->setObjectName(QStringLiteral("tb_view"));
    auto *heading = UI::makeSectionHeader(tr("Datalog Viewer"));
    heading->setContentsMargins(10, 0, 5, 0);
    tb->addWidget(heading);
    tb->addSeparator();
    m_sourceLabel = UI::makeHelpLabel(QString());
    m_sourceLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_sourceLabel->setWordWrap(false);
    auto *source = new QWidget;
    source->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    auto *sourceLayout = new QHBoxLayout(source);
    sourceLayout->setContentsMargins(5, 0, 10, 0);
    sourceLayout->addWidget(m_sourceLabel);
    tb->addWidget(source);
    auto *panels = UI::makeSecondaryButton(tr("Log panels"), tb);
    panels->setObjectName(QStringLiteral("logPanelsMenu"));
    UI::setFieldHelp(panels, tr("Show or hide the channel, acceleration, and companion-file panels."));
    auto *panelMenu = new QMenu(panels);
    for (auto *dock : {dockTree, dockPulls, dockStats, m_dtcDock, m_idDock})
        panelMenu->addAction(dock->toggleViewAction());
    panels->setMenu(panelMenu);
    tb->addWidget(panels);
    auto *resetAct = tb->addAction(tr("Reset zoom"));
    resetAct->setToolTip(tr("Show the full time span of this log."));
    connect(resetAct, &QAction::triggered, this, &LogViewerWindow::onResetView);

    // Status bar
    m_statusLabel = new QLabel(this);
    m_statusLabel->setObjectName(QStringLiteral("logStatusReadout"));
    m_statusLabel->setTextFormat(Qt::PlainText);
    m_statusLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    statusBar()->addPermanentWidget(m_statusLabel, 1);
    resizeDocks({dockTree, dockPulls}, {228, 266}, Qt::Horizontal);
    resizeDocks({m_dtcDock, m_idDock}, {136, 136}, Qt::Vertical);
    resizeDocks({dockPulls, dockStats}, {180, 180}, Qt::Vertical);
}

void LogViewerWindow::enableTrainingGuide(const QVector<Signal> &requiredSignals)
{
    if (m_trainingFeedback)
        return;
    m_trainingSignals = requiredSignals;
    auto *body = new QWidget(this);
    auto *bodyLayout = new QVBoxLayout(body);
    bodyLayout->setContentsMargins(0, 0, 0, 0);
    bodyLayout->setSpacing(0);
    m_trainingFeedback = UI::makeHelpLabel({}, body);
    m_trainingFeedback->setObjectName(QStringLiteral("trainingLogFeedback"));
    m_trainingFeedback->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    Theme::setLocalStyleSheet(m_trainingFeedback,
        "QLabel#trainingLogFeedback { background:${uiPanel}; color:${uiText};"
        " border-left:2px solid ${uiAccentInk}; }");
    bodyLayout->addWidget(m_trainingFeedback);
    auto *actions = new QHBoxLayout;
    actions->setContentsMargins(Theme::spaceS, Theme::spaceXS, Theme::spaceS, Theme::spaceXS);
    auto *select = UI::makeSecondaryButton(QStringLiteral("勾选本课通道"), body);
    auto *open = UI::makeSecondaryButton(QStringLiteral("打开我的日志"), body);
    auto *example = UI::makeSecondaryButton(QStringLiteral("恢复示例"), body);
    auto *map = UI::makeSecondaryButton(QStringLiteral("在项目找图"), body);
    UI::setFieldHelp(map, QStringLiteral("打开当前项目中与本课主题相关的标定图候选列表。"));
    for (const char *name : {"dock_pulls", "dock_pullstats", "dock_dtc", "dock_ecuid"}) {
        if (auto *panel = findChild<QDockWidget *>(QLatin1String(name)))
            panel->hide();
    }
    actions->addWidget(select);
    actions->addWidget(open);
    actions->addWidget(example);
    actions->addStretch();
    actions->addWidget(map);
    bodyLayout->addLayout(actions);
    connect(open, &QPushButton::clicked, this, &LogViewerWindow::trainingLogRequested);
    connect(example, &QPushButton::clicked, this, &LogViewerWindow::trainingExampleRequested);
    connect(map, &QPushButton::clicked, this, &LogViewerWindow::trainingMapRequested);
    connect(select, &QPushButton::clicked, this, [this] {
        for (int top = 0; top < m_tree->topLevelItemCount(); ++top) {
            auto *group = m_tree->topLevelItem(top);
            for (int row = 0; row < group->childCount(); ++row) {
                auto *item = group->child(row);
                item->setCheckState(0, m_trainingColumns.contains(item->data(0, Qt::UserRole).toInt())
                                    ? Qt::Checked : Qt::Unchecked);
            }
        }
    });
    bodyLayout->addWidget(takeCentralWidget(), 1);
    bodyLayout->addWidget(makeTrainingReadout(body));
    setCentralWidget(body);
    m_statusLabel->hide();
    m_plot->enableSampleNavigation();
    m_plot->setAccessibleName(QStringLiteral("日志采样曲线"));
    UI::setFieldHelp(m_plot, QStringLiteral("鼠标指向曲线可读最近的采样。用 Tab 聚焦这里，按左右键逐点查看，按 Home 或 End 跳到首尾。"));
    if (auto *channelDock = findChild<QDockWidget *>(QStringLiteral("dock_channels"))) {
        channelDock->setFloating(false);
        addDockWidget(Qt::LeftDockWidgetArea, channelDock);
        channelDock->show();
    }
    updateTrainingChannels();
}

QWidget *LogViewerWindow::makeTrainingReadout(QWidget *parent)
{
    auto *card = UI::makeCard(parent);
    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    layout->setSpacing(Theme::spaceXS);

    auto *header = new QHBoxLayout;
    m_sampleTime = UI::makeSectionHeader(QStringLiteral("同一时刻读数"), card);
    m_sampleTime->setObjectName(QStringLiteral("trainingLogSampleTime"));
    header->addWidget(m_sampleTime, 1);
    auto *sampleLabel = new QLabel(QStringLiteral("采样点"), card);
    m_samplePicker = new QSpinBox(card);
    m_samplePicker->setObjectName(QStringLiteral("trainingLogSample"));
    m_samplePicker->setAccessibleName(QStringLiteral("选择采样点序号"));
    m_samplePicker->setSpecialValueText(QStringLiteral("未选择"));
    m_samplePicker->setKeyboardTracking(false);
    m_samplePicker->setMinimumWidth(92);
    sampleLabel->setBuddy(m_samplePicker);
    header->addWidget(sampleLabel);
    header->addWidget(m_samplePicker);
    auto *reopen = UI::makeSecondaryButton(QStringLiteral("返回课程"), card);
    reopen->setObjectName(QStringLiteral("trainingLogCourse"));
    header->addWidget(reopen);
    layout->addLayout(header);

    m_sampleReadout = new QTableWidget(0, 3, card);
    m_sampleReadout->setObjectName(QStringLiteral("trainingLogReadout"));
    m_sampleReadout->setAccessibleName(QStringLiteral("当前采样点的通道读数及单位"));
    m_sampleReadout->setHorizontalHeaderLabels({QStringLiteral("通道"), QStringLiteral("读数"), QStringLiteral("单位")});
    styleLogTable(m_sampleReadout);
    m_sampleReadout->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_sampleReadout->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_sampleReadout->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_sampleReadout->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_sampleReadout->setFixedHeight(m_sampleReadout->horizontalHeader()->sizeHint().height()
                                    + 4 * m_sampleReadout->verticalHeader()->defaultSectionSize() + 2);
    layout->addWidget(m_sampleReadout);

    connect(reopen, &QPushButton::clicked, this, &LogViewerWindow::trainingCourseRequested);
    connect(m_samplePicker, qOverload<int>(&QSpinBox::valueChanged), this, [this](int value) {
        if (value > 0) {
            m_plot->inspectSample(value - 1);
        } else {
            m_plot->clearReadout();
            m_sampleTime->setText(QStringLiteral("同一时刻读数"));
            m_sampleReadout->setRowCount(0);
        }
    });
    connect(m_plot, &TimeSeriesPlotWidget::sampleInspected, this, [this](int row) {
        const QSignalBlocker blocker(m_samplePicker);
        m_samplePicker->setValue(row + 1);
    });
    return card;
}

void LogViewerWindow::setTrainingExampleName(const QString &name)
{
    m_sourceLabel->setText(name);
    m_sourceLabel->setToolTip(name);
}

void LogViewerWindow::updateTrainingChannels()
{
    if (!m_trainingFeedback) return;
    m_trainingStep = TrainingStep::SelectChannel;
    m_firstTrainingSample = -1;
    const QSignalBlocker blocker(m_samplePicker);
    m_samplePicker->setRange(0, m_table.rowCount());
    m_samplePicker->setValue(0);
    m_samplePicker->setSuffix(QStringLiteral(" / %1").arg(m_table.rowCount()));
    m_sampleTime->setText(QStringLiteral("同一时刻读数"));
    m_sampleReadout->setRowCount(0);
    m_trainingColumns.clear();
    m_missingTrainingChannels.clear();
    for (Signal signal : m_trainingSignals) {
        const int col = ChannelAlias::findColumn(m_table, m_family, signal);
        const bool hasSamples = col > 0 && std::any_of(m_table.data[col].cbegin(), m_table.data[col].cend(),
                                                     [](double v) { return std::isfinite(v); });
        if (hasSamples)
            m_trainingColumns.append(col);
        else
            m_missingTrainingChannels.append(signalName(signal));
    }
    onChannelSelectionChanged(m_plot->visibleColumns());
}

void LogViewerWindow::highlightTrainingControl(QWidget *target)
{
    if (m_trainingCue && m_trainingCue->parentWidget() == target)
        return;
    delete m_trainingCue.data();
    m_trainingCue = Training::highlight(target);
}

bool LogViewerWindow::openFile(const QString &path, QString *err)
{
    QString readErr;
    auto table = LogReader::read(path, &readErr);
    if (table.isEmpty()) {
        if (err) *err = readErr;
        return false;
    }

    const bool firstLog = m_table.isEmpty();
    m_table = std::move(table);
    m_family = detectFamily(m_table);
    m_pulls = PullDetector::detect(m_table, m_family);
    m_pullStats = PullDetector::statsForAll(m_pulls, m_table, m_family);
    m_dtc = SidecarLoader::readDtc(path);
    m_id  = SidecarLoader::readId(path);

    m_tree->setTable(&m_table, m_family);
    m_plot->setTable(&m_table);
    m_channelNames.clear();
    for (const auto &column : m_table.columns) {
        const auto match = ChannelAlias::resolve(column.name, m_family);
        QString name = match.signal == Signal::Unknown ? column.name : signalName(match.signal);
        if (match.cylIndex > 0)
            name += QStringLiteral(" · ") + QCoreApplication::translate("datalog::ChannelTreeWidget", "Cylinder %1").arg(match.cylIndex);
        m_channelNames.append(name);
    }
    m_plot->setChannelLabels(m_channelNames);

    QFileInfo fi(path);
    setWindowTitle(tr("Datalog Viewer — %1  [%2]").arg(fi.fileName(), familyName(m_family)));
    m_sourceLabel->setText(fi.fileName());
    m_sourceLabel->setToolTip(fi.absoluteFilePath());

    populatePullList();
    populateSidecars();
    if (firstLog && !m_hasRestoredLayout && !m_trainingFeedback) {
        m_dtcDock->setVisible(m_dtcTable->rowCount() > 0);
        m_idDock->setVisible(m_idTable->rowCount() > 0);
    }
    preselectDefaultChannels();
    updateTrainingChannels();

    const QString summary = tr("%1 rows · %2 channels · %3 pulls · family: %4")
            .arg(m_table.rowCount()).arg(m_table.colCount() - 1)
            .arg(m_pulls.size()).arg(familyName(m_family));
    m_statusLabel->setText(summary);
    m_statusLabel->setToolTip(summary);
    m_statusLabel->setAccessibleName(summary);
    return true;
}

void LogViewerWindow::preselectDefaultChannels()
{
    // Pre-check RPM + Boost + Lambda actual + Throttle if present.
    QVector<int> wanted;
    for (auto sig : { Signal::EngineRpm, Signal::IntakeManifoldPressure,
                      Signal::LambdaActual, Signal::ThrottlePosition,
                      Signal::IgnitionTimingOut }) {
        int c = ChannelAlias::findColumn(m_table, m_family, sig);
        if (c > 0) wanted.push_back(c);
    }
    // Fallback: if cluster unknown — just RPM-like first column
    if (wanted.isEmpty() && m_table.colCount() > 1) wanted.push_back(1);

    for (int top = 0; top < m_tree->topLevelItemCount(); ++top) {
        auto *grp = m_tree->topLevelItem(top);
        for (int j = 0; j < grp->childCount(); ++j) {
            auto *ch = grp->child(j);
            int colIdx = ch->data(0, Qt::UserRole).toInt();
            if (wanted.contains(colIdx))
                ch->setCheckState(0, Qt::Checked);
        }
    }
}

void LogViewerWindow::populatePullList()
{
    const bool hasPulls = !m_pulls.isEmpty();
    m_pullHelp->setText(hasPulls ? m_pullList->toolTip()
                                : tr("No acceleration intervals were detected. You can still select channels to view their curves."));
    m_pullList->setVisible(hasPulls);
    m_pullStatsEmpty->setText(hasPulls ? tr("Select an acceleration interval above to see its statistics.")
                                      : tr("Statistics appear when the log contains a detected acceleration interval."));
    m_pullStatsEmpty->show();
    m_pullStatsTable->hide();
    m_pullList->setRowCount(m_pulls.size());
    for (int i = 0; i < m_pulls.size(); ++i) {
        const Pull &p = m_pulls[i];
        m_pullList->setItem(i, 0, new QTableWidgetItem(QString::number(i + 1)));
        m_pullList->setItem(i, 1, new QTableWidgetItem(
            QStringLiteral("%1–%2 s").arg(p.timeStartMs / 1000.0, 0, 'f', 1)
                                     .arg(p.timeEndMs   / 1000.0, 0, 'f', 1)));
        m_pullList->setItem(i, 2, new QTableWidgetItem(
            QStringLiteral("%1→%2").arg(int(p.rpmStart)).arg(int(p.rpmPeak))));
        m_pullList->setItem(i, 3, new QTableWidgetItem(QString::number(int(p.rpmPeak - p.rpmStart))));
        m_pullList->setItem(i, 4, new QTableWidgetItem(
            (p.gearGuess > 0) ? QString::number(p.gearGuess) : QStringLiteral("?")));
    }
    m_pullList->resizeColumnsToContents();
    m_pullStatsTable->setRowCount(0);
}

void LogViewerWindow::populateSidecars()
{
    m_dtcTable->setRowCount(m_dtc.size());
    for (int i = 0; i < m_dtc.size(); ++i) {
        const DtcEntry &d = m_dtc[i];
        m_dtcTable->setItem(i, 0, new QTableWidgetItem(d.numericCode));
        m_dtcTable->setItem(i, 1, new QTableWidgetItem(d.obdCode));
        m_dtcTable->setItem(i, 2, new QTableWidgetItem(d.description));
        m_dtcTable->setItem(i, 3, new QTableWidgetItem(
            (d.statusFlags.isEmpty() ? d.statusBits : d.statusFlags.join(QStringLiteral("; ")))));
    }
    m_dtcTable->resizeColumnsToContents();

    int rows = m_id.dids.size() + (m_id.vin.isEmpty() ? 0 : 1);
    m_idTable->setRowCount(rows);
    int r = 0;
    if (!m_id.vin.isEmpty()) {
        m_idTable->setItem(r, 0, new QTableWidgetItem(QStringLiteral("VIN")));
        m_idTable->setItem(r, 1, new QTableWidgetItem(m_id.vin));
        ++r;
    }
    for (auto it = m_id.dids.constBegin(); it != m_id.dids.constEnd(); ++it, ++r) {
        m_idTable->setItem(r, 0, new QTableWidgetItem(it.key()));
        m_idTable->setItem(r, 1, new QTableWidgetItem(it.value()));
    }
    m_idTable->resizeColumnsToContents();
    m_dtcEmpty->setVisible(m_dtcTable->rowCount() == 0);
    m_dtcTable->setVisible(m_dtcTable->rowCount() > 0);
    m_idEmpty->setVisible(rows == 0);
    m_idTable->setVisible(rows > 0);
}

void LogViewerWindow::onChannelSelectionChanged(const QVector<int> &cols)
{
    m_plot->setVisibleColumns(cols);
    if (!m_trainingFeedback) return;
    if (m_trainingStep == TrainingStep::Complete) {
        if (m_samplePicker->value() > 0)
            m_plot->inspectSample(m_samplePicker->value() - 1);
        return;
    }
    if (!m_missingTrainingChannels.isEmpty()) {
        m_trainingStep = TrainingStep::SelectChannel;
        m_firstTrainingSample = -1;
        m_trainingFeedback->setText(QStringLiteral("本日志缺少本课要对照的有效通道：%1。请换一份日志，或用示例继续。")
                                    .arg(m_missingTrainingChannels.join(QStringLiteral("、"))));
        highlightTrainingControl(m_tree->findChild<QTreeWidget *>());
    } else if (cols.isEmpty() || !std::all_of(m_trainingColumns.cbegin(), m_trainingColumns.cend(),
                                              [&cols](int col) { return cols.contains(col); })) {
        m_trainingStep = TrainingStep::SelectChannel;
        m_firstTrainingSample = -1;
        QStringList wanted;
        for (Signal signal : m_trainingSignals) wanted.append(signalName(signal));
        m_trainingFeedback->setText(wanted.isEmpty()
            ? QStringLiteral("日志跟练 1 / 2 · 在左侧勾选一个通道，例如转速或负荷。")
            : QStringLiteral("日志跟练 1 / 2 · 勾选 %1。也可以点「勾选本课通道」。").arg(wanted.join(QStringLiteral("、"))));
        highlightTrainingControl(m_tree->findChild<QTreeWidget *>());
    } else {
        m_trainingStep = TrainingStep::ReadChart;
        m_trainingFeedback->setText(QStringLiteral(
            "日志跟练 2 / 2 · 移动鼠标、按曲线上的左右键，或在下方选采样点。查看两个时刻，比较同一时刻的通道读数和单位。"));
        highlightTrainingControl(m_plot);
    }
    if (m_samplePicker->value() > 0)
        m_plot->inspectSample(m_samplePicker->value() - 1);
}

void LogViewerWindow::onPullClicked(int rowInList)
{
    if (rowInList < 0 || rowInList >= m_pulls.size()) return;
    const Pull &p = m_pulls[rowInList];
    // Add 1s padding on each side
    double pad = 1000.0;
    m_plot->setXRangeMs(std::max(0.0, p.timeStartMs - pad), p.timeEndMs + pad);

    const PullStats &s = m_pullStats[rowInList];
    m_pullStatsTable->setRowCount(0);
    auto add = [&](const QString &k, const QString &v){
        int r = m_pullStatsTable->rowCount();
        m_pullStatsTable->insertRow(r);
        auto *label = new QTableWidgetItem(k);
        label->setToolTip(k);
        m_pullStatsTable->setItem(r, 0, label);
        auto *value = new QTableWidgetItem(v);
        value->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_pullStatsTable->setItem(r, 1, value);
    };
    add(tr("Pull duration"),  QStringLiteral("%1 s").arg((p.timeEndMs - p.timeStartMs) / 1000.0, 0, 'f', 2));
    add(tr("RPM range"),      QStringLiteral("%1 → %2").arg(int(p.rpmStart)).arg(int(p.rpmPeak)));
    const auto shown = [](double value, const QString &unit, int digits) {
        if (!std::isfinite(value)) return AppConfig::languageDefaultsToLongNames()
            ? QStringLiteral("缺少有效数据") : QStringLiteral("Unavailable");
        return QString::number(value, 'f', digits) + (unit.isEmpty() ? QString() : " " + unit);
    };
    add(tr("Peak boost"), shown(s.peakBoostBar, "bar", 2));
    add(tr("RPM @ peak boost"), shown(s.rpmAtPeakBoost, "rpm", 0));
    add(tr("Peak torque"), shown(s.peakTorqueNm, "Nm", 1));
    add(tr("Peak IAT"), shown(s.peakIntakeAirTempC, "°C", 1));
    add(AppConfig::languageDefaultsToLongNames() ? QStringLiteral("峰值压力时的 λ")
                                                : QStringLiteral("Lambda at peak pressure"),
        shown(s.lambdaAtPeakBoost, {}, 2));
    add(tr("Knock retard ∑"), shown(s.knockRetardSumDeg, "°·s", 2));
    add(tr("Time @ WOT"), shown(s.timeAtFullThrottleMs / 1000.0, "s", 1));
    if (p.gearGuess > 0) add(tr("Gear"), QString::number(p.gearGuess));
    m_pullStatsEmpty->hide();
    m_pullStatsTable->show();
}

void LogViewerWindow::onCrosshairValues(double timeMs, const QVector<QPair<int,double>> &values)
{
    if (m_trainingFeedback) {
        updateTrainingReadout(timeMs, values);
        if (m_trainingStep != TrainingStep::ReadChart || m_samplePicker->value() < 1) return;

        const auto hasValue = [&](int column) {
            return std::any_of(values.cbegin(), values.cend(), [column](const auto &value) {
                return value.first == column && std::isfinite(value.second);
            });
        };
        const bool completeSample = m_trainingColumns.isEmpty()
            ? std::any_of(values.cbegin(), values.cend(), [](const auto &value) { return std::isfinite(value.second); })
            : std::all_of(m_trainingColumns.cbegin(), m_trainingColumns.cend(), hasValue);
        if (!completeSample) {
            m_trainingFeedback->setText(QStringLiteral("此时刻有本课通道缺测。读数里的「缺测」表示没有记录，请换一个采样点。"));
            return;
        }

        const int row = m_samplePicker->value() - 1;
        const QString time = QString::number(timeMs / 1000.0, 'g', 10);
        const bool hasTarget = m_trainingSignals.contains(Signal::BoostSetpoint)
            || m_trainingSignals.contains(Signal::EngineTorqueSetpoint)
            || m_trainingSignals.contains(Signal::LambdaTarget)
            || m_trainingSignals.contains(Signal::RailPressureSetpoint);
        const bool hasPressure = m_trainingSignals.contains(Signal::BoostSetpoint)
            || m_trainingSignals.contains(Signal::RailPressureSetpoint);
        if (m_firstTrainingSample < 0) {
            m_firstTrainingSample = row;
            QString feedback = hasTarget
                ? QStringLiteral("已读 %1 秒。切到另一个采样点，核对单位，看实际值比目标高还是低。").arg(time)
                : QStringLiteral("已读 %1 秒。切到另一个采样点，查看各通道怎么变化。").arg(time);
            if (hasPressure)
                feedback += QStringLiteral("比较压力时，也要确认两列是同一基准的绝对压或表压。");
            m_trainingFeedback->setText(feedback);
        } else if (m_table.timeMs.at(m_firstTrainingSample) != timeMs) {
            const auto firstTime = QString::number(m_table.timeMs.at(m_firstTrainingSample) / 1000.0, 'g', 10);
            m_trainingStep = TrainingStep::Complete;
            m_trainingFeedback->setText(QStringLiteral("已完成 · 已查看 %1 秒和 %2 秒的实际采样。可继续逐点对照读数。").arg(firstTime, time));
            highlightTrainingControl(nullptr);
        }
        return;
    }

    QStringList parts;
    parts.append(QStringLiteral("t = %1 s").arg(timeMs / 1000.0, 0, 'f', 2));
    for (const auto &v : values) {
        if (v.first < 0 || v.first >= m_table.colCount()) continue;
        const LogColumn &c = m_table.columns[v.first];
        const auto name = m_channelNames.value(v.first, c.name);
        if (!std::isfinite(v.second)) {
            parts.append(QStringLiteral("%1: %2").arg(name, AppConfig::languageDefaultsToLongNames()
                ? QStringLiteral("缺测") : QStringLiteral("No sample")));
            continue;
        }
        parts.append(QStringLiteral("%1: %2 %3")
                     .arg(name, formatLogValue(v.second), c.unitRaw));
    }
    const auto fullReadout = parts.join(QStringLiteral("   "));
    m_statusLabel->setText(m_statusLabel->fontMetrics().elidedText(fullReadout, Qt::ElideRight,
                                                                m_statusLabel->contentsRect().width()));
    m_statusLabel->setToolTip(fullReadout);
    m_statusLabel->setAccessibleName(fullReadout);
}

void LogViewerWindow::updateTrainingReadout(double timeMs, const QVector<QPair<int,double>> &values)
{
    m_sampleTime->setText(QStringLiteral("同一时刻 · %1 秒")
                          .arg(QString::number(timeMs / 1000.0, 'g', 10)));
    m_sampleReadout->setRowCount(values.size());
    for (int row = 0; row < values.size(); ++row) {
        const auto [column, value] = values[row];
        const auto &channel = m_table.columns.at(column);
        const auto name = m_channelNames.value(column, channel.name);
        auto *channelItem = new QTableWidgetItem(name);
        channelItem->setToolTip(QStringLiteral("%1\n原始列名：%2").arg(name, channel.name));
        auto *valueItem = new QTableWidgetItem(std::isfinite(value) ? QString::number(value, 'g', 12) : QStringLiteral("缺测"));
        valueItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        if (!std::isfinite(value))
            valueItem->setToolTip(QStringLiteral("这条通道在此采样点没有有效读数。"));
        auto *unitItem = new QTableWidgetItem(readableLogUnit(channel.unitRaw));
        unitItem->setToolTip(channel.unitRaw.isEmpty() ? QStringLiteral("这份日志未标注单位。")
                             : QStringLiteral("日志原单位：%1").arg(channel.unitRaw));
        m_sampleReadout->setItem(row, 0, channelItem);
        m_sampleReadout->setItem(row, 1, valueItem);
        m_sampleReadout->setItem(row, 2, unitItem);
    }
}

void LogViewerWindow::onResetView()
{
    m_plot->resetView();
}

} // namespace datalog
