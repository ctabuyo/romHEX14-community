#include "CompareLogsDialog.h"

#include "LogReader.h"
#include "UnitNormalizer.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QPainter>
#include <QPainterPath>
#include <QPushButton>
#include <QSet>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QTableWidget>
#include <QTabWidget>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <limits>

namespace datalog {
namespace {

struct Trace {
    QString label;
    QColor color;
    bool target = false;
    QVector<QPointF> points;
};

enum class PressureBasis { Unverified, BothAbsolute, BothGauge, Different };

struct Range {
    double low = std::numeric_limits<double>::infinity();
    double high = -low;

    void include(double value)
    {
        if (!std::isfinite(value)) return;
        low = qMin(low, value);
        high = qMax(high, value);
    }

    bool hasData() const { return low <= high; }

    bool disjoint(const Range &other) const
    {
        return hasData() && other.hasData() && (high < other.low || other.high < low);
    }

    QString text(int precision = 0) const
    {
        return hasData() ? QStringLiteral("%1–%2").arg(low, 0, 'f', precision).arg(high, 0, 'f', precision)
                         : QStringLiteral("—");
    }
};

struct Coverage {
    QSet<int> gears;
    Range rpm;
    Range load;
    qsizetype jointSamples = 0;

    QString text() const
    {
        QList<int> ordered = gears.values();
        std::sort(ordered.begin(), ordered.end());
        QStringList gearNames;
        for (int gear : ordered) gearNames.append(QString::number(gear));
        return QCoreApplication::translate("Datalog", "gear %1 · %2 rpm · load %3%")
            .arg(gearNames.isEmpty() ? QStringLiteral("—") : gearNames.join('/'), rpm.text(), load.text(1));
    }
};

int rpmColumn(const LogTable &table, EcuFamily family)
{
    const int col = ChannelAlias::findColumn(table, family, Signal::EngineRpm);
    return col >= 0 && normalizeUnit(table.columns[col].unitRaw).canonical == CanonicalUnit::Rpm ? col : -1;
}

Coverage coverageOf(const LogTable &table, EcuFamily family)
{
    Coverage range;
    const int gear = ChannelAlias::findColumn(table, family, Signal::Gear);
    const int rpm = rpmColumn(table, family);
    const int load = ChannelAlias::findColumn(table, family, Signal::RelativeLoad);
    const bool hasLoad = load >= 0 && normalizeUnit(table.columns[load].unitRaw).canonical == CanonicalUnit::Percent;
    for (int row = 0; row < table.rowCount(); ++row) {
        const double g = gear >= 0 ? table.data[gear][row] : PullStats::unavailable;
        const double r = rpm >= 0 ? table.data[rpm][row] : PullStats::unavailable;
        const double l = hasLoad ? table.data[load][row] : PullStats::unavailable;
        const bool validGear = std::isfinite(g) && g >= 1 && g <= 30 && std::abs(g - qRound(g)) < 0.1;
        if (validGear) range.gears.insert(qRound(g));
        if (validGear && std::isfinite(r) && std::isfinite(l)) ++range.jointSamples;
        range.rpm.include(r);
        range.load.include(l);
    }
    return range;
}

QString conditionBlocker(const Coverage &a, const Coverage &b, qsizetype countA, qsizetype countB)
{
    if (!a.gears.isEmpty() && !b.gears.isEmpty() && !a.gears.intersects(b.gears))
        return QCoreApplication::translate("Datalog", "Gears differ");
    if (a.rpm.disjoint(b.rpm))
        return QCoreApplication::translate("Datalog", "RPM ranges do not overlap");
    if (a.load.disjoint(b.load))
        return QCoreApplication::translate("Datalog", "Load ranges do not overlap");
    if (a.gears.size() > 1 || b.gears.size() > 1)
        return QCoreApplication::translate("Datalog", "Select one common gear");
    if (a.jointSamples != countA || b.jointSamples != countB)
        return QCoreApplication::translate("Datalog", "Gear, RPM or load is missing in a selected sample");
    return {};
}

QString formatted(double value, const QString &unit, int precision = 2)
{
    if (!std::isfinite(value)) return QCoreApplication::translate("Datalog", "Unavailable");
    return QString::number(value, 'f', precision) + (unit.isEmpty() ? QString() : " " + unit);
}

} // namespace

class ComparisonPlot final : public QWidget
{
public:
    explicit ComparisonPlot(QWidget *parent) : QWidget(parent) { setMinimumHeight(200); }

    void showTraces(QVector<Trace> traces, const QString &xLabel, const QString &unit)
    {
        m_traces = std::move(traces);
        m_xLabel = xLabel;
        m_unit = unit;
        QStringList labels;
        for (const auto &trace : m_traces) labels.append(trace.label);
        setAccessibleName(labels.isEmpty() ? QCoreApplication::translate("Datalog", "No comparable traces")
                                           : labels.join(QStringLiteral(" / ")));
        update();
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);
        p.fillRect(rect(), palette().base());
        QRectF area = QRectF(rect()).adjusted(55, 34, -18, -38);
        double xmin = std::numeric_limits<double>::infinity(), xmax = -xmin;
        double ymin = xmin, ymax = xmax;
        for (const auto &trace : m_traces) {
            for (const auto &point : trace.points) {
                if (!std::isfinite(point.x()) || !std::isfinite(point.y())) continue;
                xmin = qMin(xmin, point.x());
                xmax = qMax(xmax, point.x());
                ymin = qMin(ymin, point.y());
                ymax = qMax(ymax, point.y());
            }
        }
        p.setPen(palette().color(QPalette::Text));
        if (!std::isfinite(ymin)) {
            p.drawText(rect().adjusted(15, 15, -15, -15), Qt::AlignCenter | Qt::TextWordWrap,
                       QCoreApplication::translate("Datalog", "No comparable samples. Check selected channels, units and filters."));
            return;
        }
        if (xmin == xmax) xmax += 1.0;
        if (ymin == ymax) { ymin -= 0.5; ymax += 0.5; }
        for (int tick = 0; tick <= 4; ++tick) {
            const double f = tick / 4.0;
            const double py = area.bottom() - f * area.height();
            const double px = area.left() + f * area.width();
            p.setPen(QPen(palette().color(QPalette::Mid), 0.6, Qt::DotLine));
            p.drawLine(QPointF(area.left(), py), QPointF(area.right(), py));
            p.drawLine(QPointF(px, area.top()), QPointF(px, area.bottom()));
            p.setPen(palette().color(QPalette::Text));
            p.drawText(QRectF(2, py - 8, 49, 16), Qt::AlignRight | Qt::AlignVCenter,
                       QString::number(ymin + f * (ymax - ymin), 'g', 4));
            p.drawText(QRectF(px - 25, area.bottom() + 2, 50, 16), Qt::AlignHCenter,
                       QString::number(xmin + f * (xmax - xmin), 'g', 5));
        }
        p.drawText(QRectF(2, 5, 50, 19), Qt::AlignRight, m_unit);
        p.drawText(QRectF(area.left(), area.bottom() + 18, area.width(), 18), Qt::AlignCenter, m_xLabel);
        double legendX = area.left();
        for (const auto &trace : m_traces) {
            QPen pen(trace.color, 1.8, trace.target ? Qt::DashLine : Qt::SolidLine);
            p.setPen(pen);
            p.drawLine(QPointF(legendX, 17), QPointF(legendX + 17, 17));
            p.setPen(palette().color(QPalette::Text));
            p.drawText(QPointF(legendX + 22, 21), trace.label);
            legendX += 30 + p.fontMetrics().horizontalAdvance(trace.label);

            QPainterPath path;
            int runLength = 0;
            for (const auto &point : trace.points) {
                if (!std::isfinite(point.x()) || !std::isfinite(point.y())) {
                    if (runLength == 1) path.addEllipse(path.currentPosition(), 1.5, 1.5);
                    runLength = 0;
                    continue;
                }
                QPointF pos(area.left() + (point.x() - xmin) * area.width() / (xmax - xmin),
                            area.bottom() - (point.y() - ymin) * area.height() / (ymax - ymin));
                if (runLength > 0) path.lineTo(pos);
                else path.moveTo(pos);
                ++runLength;
            }
            if (runLength == 1) path.addEllipse(path.currentPosition(), 1.5, 1.5);
            p.save();
            p.setClipRect(area.adjusted(-1, -1, 1, 1));
            p.setPen(pen);
            p.drawPath(path);
            p.restore();
        }
    }
private:
    QVector<Trace> m_traces;
    QString m_xLabel;
    QString m_unit;
};

CompareLogsDialog::CompareLogsDialog(QWidget *parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("compareDatalogs"));
    setWindowTitle(tr("Compare datalogs"));
    resize(850, 680);
    buildUi();
    recompute();
}

void CompareLogsDialog::buildUi()
{
    auto *root = new QVBoxLayout(this);
    auto *intro = new QLabel(tr("Choose a time window in each log and filter both by the same conditions."), this);
    intro->setWordWrap(true);
    root->addWidget(intro);

    auto *sources = new QHBoxLayout;
    for (int i = 0; i < 2; ++i) {
        auto &source = m_sources[i];
        auto *card = new QWidget(this);
        auto *form = new QFormLayout(card);
        const QString letter(i == 0 ? "A" : "B");
        source.pick = new QPushButton(tr("Pick log %1…").arg(letter), card);
        source.pick->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        source.pick->setObjectName("comparePick" + letter);
        source.pick->setAccessibleName(tr("Choose or replace log %1").arg(letter));
        source.segment = new QComboBox(card);
        source.segment->setObjectName("compareSegment" + letter);
        source.start = new QDoubleSpinBox(card);
        source.end = new QDoubleSpinBox(card);
        auto *range = new QHBoxLayout;
        range->setSpacing(4);
        range->addWidget(source.start, 1);
        auto *dash = new QLabel(QStringLiteral("–"), card);
        dash->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        range->addWidget(dash);
        range->addWidget(source.end, 1);
        for (auto *spin : {source.start, source.end}) {
            spin->setDecimals(6);
            spin->setSuffix(" s");
            spin->setKeyboardTracking(false);
        }
        source.start->setAccessibleName(tr("Start time %1").arg(letter));
        source.end->setAccessibleName(tr("End time %1").arg(letter));
        form->addRow(letter, source.pick);
        form->addRow(tr("Preset"), source.segment);
        form->addRow(tr("Time window"), range);
        sources->addWidget(card, 1);
        connect(source.pick, &QPushButton::clicked, this, [this, i] { pick(m_sources[i]); });
        connect(source.segment, &QComboBox::currentIndexChanged, this,
                [this, i] { applySegment(m_sources[i]); });
        for (auto *spin : {source.start, source.end}) {
            connect(spin, &QDoubleSpinBox::valueChanged, this, [this, i] {
                auto *segment = m_sources[i].segment;
                const QSignalBlocker blocked(segment);
                segment->setCurrentIndex(0);
                recompute();
            });
        }
        source.segment->setEnabled(false);
        source.start->setEnabled(false);
        source.end->setEnabled(false);
    }
    root->addLayout(sources);

    auto *filters = new QWidget(this);
    auto *form = new QFormLayout(filters);
    auto *condition = new QHBoxLayout;
    const auto addFilter = [&](auto *spin, const QString &name, int max) {
        spin->setRange(0, max);
        spin->setSpecialValueText(tr("Any"));
        spin->setAccessibleName(name);
        spin->setToolTip(name);
        spin->setKeyboardTracking(false);
        condition->addWidget(spin, 1);
        return spin;
    };
    condition->addWidget(new QLabel(tr("Gear"), filters));
    m_gear = addFilter(new QSpinBox(filters), tr("Gear"), 30);
    condition->addWidget(new QLabel(tr("RPM"), filters));
    m_rpmMin = addFilter(new QSpinBox(filters), tr("Minimum RPM"), 40000);
    condition->addWidget(new QLabel(QStringLiteral("–"), filters));
    m_rpmMax = addFilter(new QSpinBox(filters), tr("Maximum RPM"), 40000);
    condition->addWidget(new QLabel(tr("Load %"), filters));
    m_loadMin = addFilter(new QDoubleSpinBox(filters), tr("Minimum load"), 500);
    condition->addWidget(new QLabel(QStringLiteral("–"), filters));
    m_loadMax = addFilter(new QDoubleSpinBox(filters), tr("Maximum load"), 500);
    m_loadMin->setDecimals(1);
    m_loadMax->setDecimals(1);
    for (auto *spin : {m_gear, m_rpmMin, m_rpmMax})
        connect(spin, &QSpinBox::valueChanged, this, [this] { recompute(); });
    for (auto *spin : {m_loadMin, m_loadMax})
        connect(spin, &QDoubleSpinBox::valueChanged, this, [this] { recompute(); });
    form->addRow(tr("Shared filters"), condition);
    auto *overlay = new QHBoxLayout;
    m_axis = new QComboBox(filters);
    m_axis->addItems({tr("Elapsed time in each window"),
                     tr("Engine speed (rpm)")});
    m_axis->setAccessibleName(tr("Horizontal axis"));
    m_channel = new QComboBox(filters);
    m_channel->setAccessibleName(tr("Signal pair"));
    m_channel->addItems({tr("Manifold pressure"),
                         tr("Lambda"),
                         tr("Fuel rail pressure"),
                         tr("Torque")});
    overlay->addWidget(m_axis, 1);
    overlay->addWidget(m_channel, 1);
    m_pressureBasis = new QComboBox(filters);
    m_pressureBasis->setObjectName(QStringLiteral("comparePressureBasis"));
    const QString pressureLabel = tr("Manifold pressure reference");
    m_pressureBasis->addItems({tr("Pressure basis unverified"),
                               tr("Both absolute pressure"),
                               tr("Both gauge pressure"),
                               tr("Different pressure bases")});
    m_pressureBasis->setAccessibleName(pressureLabel);
    m_pressureBasis->setToolTip(tr("Absolute pressure is referenced to vacuum. Gauge pressure is referenced to ambient pressure. Check the target and measured signals in both logs."));
    overlay->addWidget(m_pressureBasis, 1);
    form->addRow(tr("Plot and pressure basis"), overlay);
    root->addWidget(filters);
    connect(m_axis, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_channel, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_pressureBasis, &QComboBox::currentIndexChanged, this, [this] { recompute(); });

    m_summaryLabel = new QLabel(this);
    m_summaryLabel->setWordWrap(true);
    m_summaryLabel->setObjectName(QStringLiteral("compareLogSummary"));
    root->addWidget(m_summaryLabel);
    m_comparisonNote = new QLabel(this);
    m_comparisonNote->setWordWrap(true);
    m_comparisonNote->setObjectName(QStringLiteral("compareConditionNote"));
    root->addWidget(m_comparisonNote);

    auto *results = new QTabWidget(this);
    m_plot = new ComparisonPlot(results);
    m_plot->setObjectName(QStringLiteral("compareLogOverlay"));
    results->addTab(m_plot, tr("Trace overlay"));
    m_diffTable = new QTableWidget(results);
    m_diffTable->setObjectName(QStringLiteral("compareLogStats"));
    m_diffTable->setColumnCount(4);
    m_diffTable->setHorizontalHeaderLabels({tr("Metric"), tr("Log A"), tr("Log B"), tr("Δ (B − A)")});
    m_diffTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_diffTable->verticalHeader()->hide();
    m_diffTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_diffTable->setAlternatingRowColors(true);
    results->addTab(m_diffTable, tr("Statistics"));
    root->addWidget(results, 1);

    auto *buttons = new QHBoxLayout;
    auto *close = new QPushButton(tr("Close"), this);
    buttons->addStretch();
    buttons->addWidget(close);
    root->addLayout(buttons);
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
}

void CompareLogsDialog::pick(Source &source)
{
    const QString path = QFileDialog::getOpenFileName(this, tr("Open datalog"), {},
        tr("Datalog CSV — VehiCAL / Autotuner / VCDS (*.csv);;All files (*)"));
    if (path.isEmpty()) return;
    QString error;
    LogTable table = LogReader::read(path, &error);
    if (table.isEmpty()) {
        QMessageBox::warning(this, windowTitle(), error);
        return;
    }
    setSource(source, std::move(table), QFileInfo(path).fileName());
}

void CompareLogsDialog::setSource(Source &source, LogTable table, const QString &name)
{
    const QSignalBlocker pressureBlock(m_pressureBasis);
    m_pressureBasis->setCurrentIndex(int(PressureBasis::Unverified));
    source.table = std::move(table);
    source.family = detectFamily(source.table);
    source.pulls = PullDetector::detect(source.table, source.family);
    source.pick->setText(QString(name).replace("&", "&&"));
    source.pick->setToolTip(source.table.sourcePath);
    source.pick->setAccessibleDescription(source.table.sourcePath);
    const QSignalBlocker blocked(source.segment);
    source.segment->clear();
    source.segment->addItem(tr("Entire log / manual range"));
    for (const auto &pull : source.pulls) {
        source.segment->addItem(tr("%1–%2 s · %3–%4 rpm")
            .arg(pull.timeStartMs / 1000, 0, 'f', 2).arg(pull.timeEndMs / 1000, 0, 'f', 2)
            .arg(pull.rpmStart, 0, 'f', 0).arg(pull.rpmPeak, 0, 'f', 0));
    }
    source.segment->setEnabled(true);
    source.start->setEnabled(true);
    source.end->setEnabled(true);
    applySegment(source);
}

bool CompareLogsDialog::loadPair(const QString &pathA, const QString &pathB, QString *err)
{
    auto a = LogReader::read(pathA, err);
    if (a.isEmpty()) return false;
    auto b = LogReader::read(pathB, err);
    if (b.isEmpty()) return false;
    setSource(m_sources[0], std::move(a), QFileInfo(pathA).fileName());
    setSource(m_sources[1], std::move(b), QFileInfo(pathB).fileName());
    return true;
}

void CompareLogsDialog::applySegment(Source &source)
{
    if (source.table.isEmpty()) return;
    const QSignalBlocker startBlock(source.start);
    const QSignalBlocker endBlock(source.end);
    const double first = source.table.timeMs.first() / 1000;
    const double last = source.table.timeMs.last() / 1000;
    const int index = source.segment->currentIndex() - 1;
    source.start->setRange(first, last);
    source.end->setRange(first, last);
    source.start->setValue(index < 0 ? first : source.pulls[index].timeStartMs / 1000);
    source.end->setValue(index < 0 ? last : source.pulls[index].timeEndMs / 1000);
    recompute();
}

LogTable CompareLogsDialog::filtered(const Source &source, qsizetype &sampleCount) const
{
    sampleCount = 0;
    const auto &table = source.table;
    if (table.isEmpty() || source.start->value() > source.end->value()) return {};
    const int rpmCol = rpmColumn(table, source.family);
    const int gearCol = ChannelAlias::findColumn(table, source.family, Signal::Gear);
    const int loadCol = ChannelAlias::findColumn(table, source.family, Signal::RelativeLoad);
    const bool rpmFilter = m_rpmMin->value() > 0 || m_rpmMax->value() > 0;
    const bool loadFilter = m_loadMin->value() > 0 || m_loadMax->value() > 0;
    const bool gearFilter = m_gear->value() > 0;
    if ((rpmFilter && rpmCol < 0) || (gearFilter && gearCol < 0)
        || (loadFilter && (loadCol < 0 || normalizeUnit(table.columns[loadCol].unitRaw).canonical != CanonicalUnit::Percent)))
        return {};
    const auto inside = [](double value, double lo, double hi) {
        return std::isfinite(value) && (lo <= 0 || value >= lo) && (hi <= 0 || value <= hi);
    };
    LogTable result;
    result.columns = table.columns;
    result.data.resize(table.colCount());
    // The selectors display microseconds. Allow half a step at each boundary.
    const double start = source.start->value() * 1000 - 0.0005;
    const double end = source.end->value() * 1000 + 0.0005;
    const auto first = std::lower_bound(table.timeMs.cbegin(), table.timeMs.cend(), start);
    bool skipped = false;
    for (int row = int(first - table.timeMs.cbegin()); row < table.rowCount() && table.timeMs[row] <= end; ++row) {
        const bool anyReading = std::any_of(table.data.cbegin() + 1, table.data.cend(),
                                           [row](const auto &column) { return std::isfinite(column[row]); });
        if (!anyReading
            || (rpmFilter && !inside(table.data[rpmCol][row], m_rpmMin->value(), m_rpmMax->value()))
            || (loadFilter && !inside(table.data[loadCol][row], m_loadMin->value(), m_loadMax->value()))
            || (gearFilter && std::abs(table.data[gearCol][row] - m_gear->value()) > 0.49)
            || (gearFilter && !std::isfinite(table.data[gearCol][row]))) {
            skipped = !result.timeMs.isEmpty();
            continue;
        }
        if (skipped) {
            // A gap marker prevents both plots and integrals from joining disjoint runs.
            const double gap = (result.timeMs.last() + table.timeMs[row]) / 2;
            result.timeMs.append(gap);
            result.data[0].append(gap);
            for (int col = 1; col < table.colCount(); ++col) result.data[col].append(PullStats::unavailable);
            skipped = false;
        }
        result.timeMs.append(table.timeMs[row]);
        for (int col = 0; col < table.colCount(); ++col) result.data[col].append(table.data[col][row]);
        ++sampleCount;
    }
    return result;
}

void CompareLogsDialog::recompute()
{
    m_diffTable->setRowCount(0);
    const bool rpmAxis = m_axis->currentIndex() == 1;
    const QString xLabel = rpmAxis ? m_axis->currentText() : tr("Elapsed time (s)");
    m_plot->showTraces({}, xLabel, {});
    m_comparisonNote->hide();
    if (m_sources[0].table.isEmpty() || m_sources[1].table.isEmpty()) {
        m_summaryLabel->setText(tr("Pick two logs to start."));
        return;
    }
    qsizetype countA = 0, countB = 0;
    const std::array<LogTable, 2> selected{filtered(m_sources[0], countA), filtered(m_sources[1], countB)};
    if (selected[0].isEmpty() || selected[1].isEmpty()) {
        m_summaryLabel->setText(tr("No matching samples in one log. Check the time window, channel availability and filter bounds."));
        return;
    }

    const auto aCoverage = coverageOf(selected[0], m_sources[0].family);
    const auto bCoverage = coverageOf(selected[1], m_sources[1].family);
    const auto blocker = conditionBlocker(aCoverage, bCoverage, countA, countB);
    const auto basis = static_cast<PressureBasis>(m_pressureBasis->currentIndex());
    QString pressureBlocker;
    if (basis == PressureBasis::Unverified)
        pressureBlocker = tr("Check pressure basis");
    else if (basis == PressureBasis::Different)
        pressureBlocker = tr("Pressure bases differ");
    m_summaryLabel->setText(tr("A: %1 samples · %2\nB: %3 samples · %4")
        .arg(countA).arg(aCoverage.text()).arg(countB).arg(bCoverage.text()));
    const QString conditionNote = blocker.isEmpty()
        ? tr("Ranges overlap. Differences describe these samples.")
        : tr("Condition check: %1. Compare traces or refine the selection.").arg(blocker);
    m_comparisonNote->setText(pressureBlocker.isEmpty() ? conditionNote
        : conditionNote + " " + pressureBlocker + QLatin1Char('.'));
    m_comparisonNote->setVisible(true);
    struct Pair { Signal actual, target; CanonicalUnit unit; };
    const Pair pairs[] = {
        {Signal::IntakeManifoldPressure, Signal::BoostSetpoint, CanonicalUnit::PressureBar},
        {Signal::LambdaActual, Signal::LambdaTarget, CanonicalUnit::Dimensionless},
        {Signal::RailPressureActual, Signal::RailPressureSetpoint, CanonicalUnit::PressureBar},
        {Signal::EngineTorque, Signal::EngineTorqueSetpoint, CanonicalUnit::Newton},
    };
    const auto spec = pairs[m_channel->currentIndex()];
    QVector<Trace> traces;
    QString unit;

    std::array<PullStats, 2> stats;
    const auto peakRpm = [](const Coverage &coverage) {
        return coverage.rpm.hasData() ? coverage.rpm.high : PullStats::unavailable;
    };
    for (int i = 0; i < 2; ++i) {
        const auto &table = selected[i];
        const auto family = m_sources[i].family;
        Pull span;
        span.rowEnd = table.rowCount() - 1;
        span.timeStartMs = table.timeMs.first();
        span.timeEndMs = table.timeMs.last();
        const int rpmCol = rpmColumn(table, family);
        stats[i] = PullDetector::statsFor(span, table, family);
        if ((rpmAxis && rpmCol < 0)
            || (spec.actual == Signal::IntakeManifoldPressure && basis == PressureBasis::Different))
            continue;
        for (Signal signal : {spec.actual, spec.target}) {
            const int col = ChannelAlias::findColumn(table, family, signal);
            if (col < 0) continue;
            const UnitInfo scale = normalizeUnit(table.columns[col].unitRaw);
            if (scale.canonical != spec.unit) continue;
            unit = scale.displayUnit;
            const bool target = signal == spec.target;
            Trace trace;
            trace.label = (target ? tr("%1 target") : tr("%1 actual")).arg(i == 0 ? "A" : "B");
            const bool light = palette().color(QPalette::Base).lightness() > 128;
            trace.color = i == 0 ? QColor(light ? "#007974" : "#51d7c2")
                                 : QColor(light ? "#a55314" : "#ffb466");
            trace.target = target;
            trace.points.reserve(table.rowCount());
            for (int row = 0; row < table.rowCount(); ++row) {
                const double x = rpmAxis ? table.data[rpmCol][row]
                                          : (table.timeMs[row] - span.timeStartMs) / 1000;
                trace.points.append(QPointF(x, table.data[col][row] * scale.scale));
            }
            traces.append(std::move(trace));
        }
    }
    m_plot->showTraces(std::move(traces), xLabel, unit.isEmpty() && spec.unit == CanonicalUnit::Dimensionless
                       ? QStringLiteral("λ") : unit);
    const auto add = [&](const QString &label, double a, double b, const QString &units,
                         int precision, const QString &withheld) {
        const int row = m_diffTable->rowCount();
        m_diffTable->insertRow(row);
        m_diffTable->setItem(row, 0, new QTableWidgetItem(label));
        const double values[] = {a, b, b - a};
        for (int i = 0; i < 3; ++i) {
            const bool disabledDelta = i == 2 && !withheld.isEmpty() && std::isfinite(values[i]);
            const QString shortReason = withheld == blocker ? tr("Check conditions") : withheld;
            auto *item = new QTableWidgetItem(disabledDelta ? shortReason : formatted(values[i], units, precision));
            if (disabledDelta) item->setToolTip(withheld);
            item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            m_diffTable->setItem(row, i + 1, item);
        }
    };
    const auto &a = stats[0], &b = stats[1];
    const QString pressureReason = pressureBlocker.isEmpty() ? blocker : pressureBlocker;
    add(tr("Peak manifold pressure"), a.peakBoostBar, b.peakBoostBar, "bar", 2, pressureReason);
    add(tr("Peak torque"), a.peakTorqueNm, b.peakTorqueNm, "Nm", 1, blocker);
    add(tr("Peak IAT"), a.peakIntakeAirTempC, b.peakIntakeAirTempC, "°C", 1, blocker);
    add(tr("Lambda at peak pressure"), a.lambdaAtPeakBoost, b.lambdaAtPeakBoost, {}, 2, pressureReason);
    add(tr("Knock retard ∑"), a.knockRetardSumDeg, b.knockRetardSumDeg, "°·s", 2, blocker);
    add(tr("Time span"), (a.span.timeEndMs - a.span.timeStartMs) / 1000,
        (b.span.timeEndMs - b.span.timeStartMs) / 1000, "s", 2, {});
    add(tr("Peak RPM"), peakRpm(aCoverage), peakRpm(bCoverage), "rpm", 0, {});
}

} // namespace datalog
