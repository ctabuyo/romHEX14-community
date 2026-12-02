#include "CompareLogsDialog.h"

#include "LogReader.h"
#include "UnitNormalizer.h"
#include "appconfig.h"
#include "project.h"
#include "uiwidgets.h"

#include <QComboBox>
#include <QCryptographicHash>
#include <QDoubleSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QInputDialog>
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
#include <QTemporaryFile>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <limits>

namespace datalog {
namespace {

bool chinese()
{
    return AppConfig::languageDefaultsToLongNames();
}

QString wording(const char *en, const char *zh)
{
    return QString::fromUtf8(chinese() ? zh : en);
}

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
        return wording("gear %1 · %2 rpm · load %3%", "挡位 %1 · %2 rpm · 负荷 %3%")
            .arg(gearNames.isEmpty() ? QStringLiteral("—") : gearNames.join('/'), rpm.text(), load.text(1));
    }
};

Coverage coverageOf(const LogTable &table, EcuFamily family)
{
    Coverage range;
    const int gear = ChannelAlias::findColumn(table, family, Signal::Gear);
    const int rpm = ChannelAlias::findColumn(table, family, Signal::EngineRpm);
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
        return wording("Gears differ", "挡位没有交集");
    if (a.rpm.disjoint(b.rpm))
        return wording("RPM ranges do not overlap", "转速范围没有交集");
    if (a.load.disjoint(b.load))
        return wording("Load ranges do not overlap", "负荷范围没有交集");
    if (a.gears.size() > 1 || b.gears.size() > 1)
        return wording("Select one common gear", "请筛选同一个挡位");
    if (a.jointSamples != countA || b.jointSamples != countB)
        return wording("Gear, RPM or load is missing in a selected sample", "所选样本缺少挡位、转速或负荷");
    return {};
}

QString formatted(double value, const QString &unit, int precision = 2)
{
    if (!std::isfinite(value)) return wording("Unavailable", "缺少有效数据");
    return QString::number(value, 'f', precision) + (unit.isEmpty() ? QString() : " " + unit);
}

QByteArray clipCsv(const LogTable &table)
{
    QByteArray csv("timestamp (ms)");
    const auto quote = [](QString value) {
        return "\"" + value.replace("\"", "\"\"").toUtf8() + '"';
    };
    for (int col = 1; col < table.colCount(); ++col) {
        const auto &channel = table.columns[col];
        QString heading = channel.name;
        if (!channel.unitRaw.isEmpty()) heading += " (" + channel.unitRaw + ")";
        csv += ',' + quote(heading);
    }
    csv += '\n';
    for (int row = 0; row < table.rowCount(); ++row) {
        csv += QByteArray::number(table.timeMs[row], 'g', 17);
        for (int col = 1; col < table.colCount(); ++col) {
            csv += ',';
            if (std::isfinite(table.data[col][row])) csv += QByteArray::number(table.data[col][row], 'g', 17);
        }
        csv += '\n';
        if (csv.size() > 4 * 1024 * 1024) return {};
    }
    return csv;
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
        setAccessibleName(labels.isEmpty() ? wording("No comparable traces", "暂无可叠加曲线")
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
                       wording("No comparable samples. Check selected channels, units and filters.",
                               "暂无可叠加样本。请核对通道、单位和工况范围。"));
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
            bool started = false;
            for (const auto &point : trace.points) {
                if (!std::isfinite(point.x()) || !std::isfinite(point.y())) {
                    started = false;
                    continue;
                }
                QPointF pos(area.left() + (point.x() - xmin) * area.width() / (xmax - xmin),
                            area.bottom() - (point.y() - ymin) * area.height() / (ymax - ymin));
                if (started) path.lineTo(pos);
                else path.moveTo(pos);
                started = true;
            }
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
    root->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    root->setSpacing(Theme::spaceS);
    root->addWidget(UI::makeDialogIntro(windowTitle(),
        wording("Choose a time window in each log. Filter both by the same conditions, then compare their traces and statistics.",
                "分别圈定两份日志的时间段，再用同一挡位、转速和负荷范围筛选，查看叠加曲线和统计。")));

    auto *sources = new QHBoxLayout;
    for (int i = 0; i < 2; ++i) {
        auto &source = m_sources[i];
        auto *card = UI::makeCard(this);
        auto *form = new QFormLayout(card);
        const QString letter(i == 0 ? "A" : "B");
        source.pick = UI::makeSecondaryButton(wording("Pick log %1…", "选择日志 %1…").arg(letter), card);
        source.pick->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Fixed);
        source.pick->setObjectName("comparePick" + letter);
        source.pick->setAccessibleName(wording("Choose or replace log %1", "选择或替换日志 %1").arg(letter));
        source.segment = new QComboBox(card);
        source.segment->setObjectName("compareSegment" + letter);
        source.start = new QDoubleSpinBox(card);
        source.end = new QDoubleSpinBox(card);
        auto *range = new QHBoxLayout;
        range->setSpacing(Theme::spaceXS);
        range->addWidget(source.start, 1);
        auto *dash = new QLabel(QStringLiteral("–"), card);
        dash->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Preferred);
        range->addWidget(dash);
        range->addWidget(source.end, 1);
        for (auto *spin : {source.start, source.end}) {
            spin->setDecimals(3);
            spin->setSuffix(" s");
            spin->setKeyboardTracking(false);
        }
        source.start->setAccessibleName(wording("Start time", "开始时间") + " " + letter);
        source.end->setAccessibleName(wording("End time", "结束时间") + " " + letter);
        form->addRow(letter, source.pick);
        form->addRow(wording("Preset", "片段"), source.segment);
        form->addRow(wording("Time window", "时间范围"), range);
        sources->addWidget(card, 1);
        connect(source.pick, &QPushButton::clicked, this, [this, i] { pick(m_sources[i]); });
        connect(source.segment, &QComboBox::currentIndexChanged, this,
                [this, i] { applySegment(m_sources[i]); });
        for (auto *spin : {source.start, source.end})
            connect(spin, &QDoubleSpinBox::valueChanged, this, [this] { recompute(); });
        source.segment->setEnabled(false);
        source.start->setEnabled(false);
        source.end->setEnabled(false);
    }
    root->addLayout(sources);

    auto *filters = UI::makeCard(this);
    auto *form = new QFormLayout(filters);
    auto *condition = new QHBoxLayout;
    const auto addFilter = [&](auto *spin, const QString &name, double max, const QString &suffix) {
        spin->setRange(0, max);
        spin->setSpecialValueText(wording("Any", "不限"));
        spin->setSuffix(suffix);
        spin->setAccessibleName(name);
        spin->setToolTip(name);
        spin->setKeyboardTracking(false);
        condition->addWidget(spin, 1);
        return spin;
    };
    condition->addWidget(new QLabel(wording("Gear", "挡位"), filters));
    m_gear = addFilter(new QSpinBox(filters), wording("Gear", "挡位"), 30, QString());
    condition->addWidget(new QLabel(wording("RPM", "转速"), filters));
    m_rpmMin = addFilter(new QSpinBox(filters), wording("Minimum RPM", "最低转速"), 40000, QString());
    condition->addWidget(new QLabel(QStringLiteral("–"), filters));
    m_rpmMax = addFilter(new QSpinBox(filters), wording("Maximum RPM", "最高转速"), 40000, QString());
    condition->addWidget(new QLabel(wording("Load %", "负荷 %"), filters));
    m_loadMin = addFilter(new QDoubleSpinBox(filters), wording("Minimum load", "最低负荷"), 500, QString());
    condition->addWidget(new QLabel(QStringLiteral("–"), filters));
    m_loadMax = addFilter(new QDoubleSpinBox(filters), wording("Maximum load", "最高负荷"), 500, QString());
    m_loadMin->setDecimals(1);
    m_loadMax->setDecimals(1);
    for (auto *spin : {m_gear, m_rpmMin, m_rpmMax})
        connect(spin, &QSpinBox::valueChanged, this, [this] { recompute(); });
    for (auto *spin : {m_loadMin, m_loadMax})
        connect(spin, &QDoubleSpinBox::valueChanged, this, [this] { recompute(); });
    form->addRow(wording("Shared filters", "共同工况"), condition);
    auto *overlay = new QHBoxLayout;
    m_axis = new QComboBox(filters);
    m_axis->addItems({wording("Elapsed time in each window", "片段内经过时间"),
                     wording("Engine speed (rpm)", "发动机转速（rpm）")});
    m_axis->setAccessibleName(wording("Horizontal axis", "横轴"));
    m_channel = new QComboBox(filters);
    m_channel->setAccessibleName(wording("Signal pair", "曲线通道"));
    m_channel->addItems({wording("Manifold pressure", "歧管压力"),
                         wording("Lambda", "混合气 λ"),
                         wording("Fuel rail pressure", "油轨压力"),
                         wording("Torque", "扭矩")});
    overlay->addWidget(m_axis, 1);
    overlay->addWidget(m_channel, 1);
    m_pressureBasis = new QComboBox(filters);
    m_pressureBasis->setObjectName(QStringLiteral("comparePressureBasis"));
    const QString pressureLabel = wording("Manifold pressure reference", "歧管压力基准");
    m_pressureBasis->addItems({wording("Pressure basis unverified", "压力基准待核对"),
                               wording("Both absolute pressure", "两份都是绝对压"),
                               wording("Both gauge pressure", "两份都是表压"),
                               wording("Different pressure bases", "两份压力基准不同")});
    m_pressureBasis->setAccessibleName(pressureLabel);
    m_pressureBasis->setToolTip(wording("Absolute pressure is referenced to vacuum. Gauge pressure is referenced to ambient pressure. Check the target and measured signals in both logs.",
                                       "绝对压以真空为基准，表压以环境压力为基准。请核对两份日志的目标和实测压力通道。"));
    overlay->addWidget(m_pressureBasis, 1);
    form->addRow(wording("Plot and pressure basis", "叠加设置"), overlay);
    root->addWidget(filters);
    connect(m_axis, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_channel, &QComboBox::currentIndexChanged, this, [this] { recompute(); });
    connect(m_pressureBasis, &QComboBox::currentIndexChanged, this, [this] { recompute(); });

    m_summaryLabel = UI::makeHelpLabel({}, this);
    m_summaryLabel->setObjectName(QStringLiteral("compareLogSummary"));
    root->addWidget(m_summaryLabel);
    m_comparisonNote = UI::makeHelpLabel({}, this);
    m_comparisonNote->setObjectName(QStringLiteral("compareConditionNote"));
    root->addWidget(m_comparisonNote);

    auto *results = new QTabWidget(this);
    m_plot = new ComparisonPlot(results);
    m_plot->setObjectName(QStringLiteral("compareLogOverlay"));
    results->addTab(m_plot, wording("Trace overlay", "曲线叠加"));
    m_diffTable = new QTableWidget(results);
    m_diffTable->setObjectName(QStringLiteral("compareLogStats"));
    m_diffTable->setColumnCount(4);
    m_diffTable->setHorizontalHeaderLabels({tr("Metric"), tr("Log A"), tr("Log B"), tr("Δ (B − A)")});
    m_diffTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_diffTable->verticalHeader()->hide();
    m_diffTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_diffTable->setAlternatingRowColors(true);
    results->addTab(m_diffTable, wording("Statistics", "统计对照"));
    root->addWidget(results, 1);

    auto *buttons = new QHBoxLayout;
    m_evidence = UI::makeSecondaryButton(wording("Saved evidence", "已关联片段"), this);
    m_attach = UI::makePrimaryButton(wording("Attach to version", "关联到项目版本"), this);
    auto *close = UI::makeSecondaryButton(tr("Close"), this);
    buttons->addWidget(m_evidence);
    buttons->addStretch();
    buttons->addWidget(m_attach);
    buttons->addWidget(close);
    root->addLayout(buttons);
    connect(m_evidence, &QPushButton::clicked, this, &CompareLogsDialog::openEvidence);
    connect(m_attach, &QPushButton::clicked, this, &CompareLogsDialog::attachEvidence);
    connect(close, &QPushButton::clicked, this, &QDialog::accept);
}

void CompareLogsDialog::setProject(Project *project)
{
    m_project = project;
    if (project) connect(project, &QObject::destroyed, this, [this] {
        if (!m_project) updateEvidenceActions();
    });
    updateEvidenceActions();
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
    m_summaryLabel->setToolTip({});
    source.table = std::move(table);
    source.family = detectFamily(source.table);
    source.pulls = PullDetector::detect(source.table, source.family);
    source.pick->setText(name);
    source.pick->setToolTip(source.table.sourcePath);
    source.pick->setAccessibleDescription(source.table.sourcePath);
    const QSignalBlocker blocked(source.segment);
    source.segment->clear();
    source.segment->addItem(wording("Entire log / manual range", "全段 / 手选时间"));
    for (const auto &pull : source.pulls) {
        source.segment->addItem(QStringLiteral("%1–%2 s · %3–%4 rpm")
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
    const int rpmCol = ChannelAlias::findColumn(table, source.family, Signal::EngineRpm);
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
    bool skipped = false;
    for (int row = 0; row < table.rowCount(); ++row) {
        const double seconds = table.timeMs[row] / 1000;
        if (seconds + 0.0005 < source.start->value() || seconds - 0.0005 > source.end->value())
            continue;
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
    qsizetype countA = 0, countB = 0;
    m_selected = {filtered(m_sources[0], countA), filtered(m_sources[1], countB)};
    const bool rpmAxis = m_axis->currentIndex() == 1;
    const QString xLabel = m_axis->currentText();
    m_plot->showTraces({}, xLabel, {});
    m_comparisonNote->hide();
    updateEvidenceActions();
    if (m_sources[0].table.isEmpty() || m_sources[1].table.isEmpty()) {
        m_summaryLabel->setText(wording("Pick two logs to start.", "先选择两份日志。"));
        return;
    }
    if (m_selected[0].isEmpty() || m_selected[1].isEmpty()) {
        m_summaryLabel->setText(wording("No matching samples in one log. Check the time window, channel availability and filter bounds.",
                                        "至少一份日志没有符合条件的样本。请核对时间范围、工况上下限以及挡位、转速、负荷通道是否存在。"));
        return;
    }

    const auto aCoverage = coverageOf(m_selected[0], m_sources[0].family);
    const auto bCoverage = coverageOf(m_selected[1], m_sources[1].family);
    const auto blocker = conditionBlocker(aCoverage, bCoverage, countA, countB);
    const auto basis = static_cast<PressureBasis>(m_pressureBasis->currentIndex());
    QString pressureBlocker;
    if (basis == PressureBasis::Unverified)
        pressureBlocker = wording("Check pressure basis", "请核对压力基准");
    else if (basis == PressureBasis::Different)
        pressureBlocker = wording("Pressure bases differ", "压力基准不同");
    m_summaryLabel->setText(wording("A: %1 samples · %2\nB: %3 samples · %4",
                                    "A：%1 个样本 · %2\nB：%3 个样本 · %4")
                                    .arg(countA).arg(aCoverage.text()).arg(countB).arg(bCoverage.text()));
    const QString conditionNote = blocker.isEmpty()
        ? wording("Ranges overlap. Differences describe these samples.", "工况范围有交集。差值反映所选样本。")
        : wording("Condition check: %1. Compare traces or refine the selection.",
                  "工况核对：%1。可查看各自曲线，或进一步缩小选区。").arg(blocker);
    m_comparisonNote->setText(pressureBlocker.isEmpty() ? conditionNote
        : conditionNote + " " + pressureBlocker + wording(".", "。"));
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
        const auto &table = m_selected[i];
        const auto family = m_sources[i].family;
        Pull span;
        span.rowEnd = table.rowCount() - 1;
        span.timeStartMs = table.timeMs.first();
        span.timeEndMs = table.timeMs.last();
        const int rpmCol = ChannelAlias::findColumn(table, family, Signal::EngineRpm);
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
            trace.label = (i == 0 ? QStringLiteral("A ") : QStringLiteral("B "))
                + (target ? wording("target", "目标") : wording("actual", "实测"));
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
            const QString shortReason = withheld == blocker ? wording("Check conditions", "工况待核对") : withheld;
            auto *item = new QTableWidgetItem(disabledDelta ? shortReason : formatted(values[i], units, precision));
            if (disabledDelta) item->setToolTip(withheld);
            item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
            m_diffTable->setItem(row, i + 1, item);
        }
    };
    const auto &a = stats[0], &b = stats[1];
    const QString pressureReason = pressureBlocker.isEmpty() ? blocker : pressureBlocker;
    add(wording("Peak manifold pressure", "歧管压力峰值"), a.peakBoostBar, b.peakBoostBar, "bar", 2, pressureReason);
    add(tr("Peak torque"), a.peakTorqueNm, b.peakTorqueNm, "Nm", 1, blocker);
    add(tr("Peak IAT"), a.peakIntakeAirTempC, b.peakIntakeAirTempC, "°C", 1, blocker);
    add(wording("Lambda at peak pressure", "峰值压力时的 λ"), a.lambdaAtPeakBoost, b.lambdaAtPeakBoost, {}, 2, pressureReason);
    add(tr("Knock retard ∑"), a.knockRetardSumDeg, b.knockRetardSumDeg, "°·s", 2, blocker);
    add(wording("Time span", "时间跨度"), (a.span.timeEndMs - a.span.timeStartMs) / 1000,
        (b.span.timeEndMs - b.span.timeStartMs) / 1000, "s", 2, {});
    add(tr("Peak RPM"), peakRpm(aCoverage), peakRpm(bCoverage), "rpm", 0, {});
}

void CompareLogsDialog::updateEvidenceActions()
{
    const bool projectOpen = m_project && !m_project->currentData.isEmpty() && !m_project->isLinkedReference;
    m_attach->setEnabled(projectOpen && !m_selected[0].isEmpty() && !m_selected[1].isEmpty());
    m_attach->setToolTip(projectOpen ? m_project->displayName()
        : wording("Open an editable RX14 project first.", "先打开一个可编辑的 RX14 项目。"));
    m_evidence->setEnabled(m_project && !m_project->logEvidence.isEmpty());
}

void CompareLogsDialog::attachEvidence()
{
    if (!m_project) return;
    QPointer<Project> project = m_project;
    ProjectLogEvidence entry;
    entry.sourceA = m_sources[0].pick->text();
    entry.sourceB = m_sources[1].pick->text();
    entry.pressureBasis = m_pressureBasis->currentIndex();
    entry.clipA = clipCsv(m_selected[0]);
    entry.clipB = clipCsv(m_selected[1]);
    if (entry.clipA.isEmpty() || entry.clipB.isEmpty()
        || entry.clipA.size() + entry.clipB.size() > 4 * 1024 * 1024) {
        QMessageBox::warning(this, windowTitle(),
            wording("The selected excerpts exceed 4 MiB. Select shorter time windows.",
                    "这两个片段合计超过 4 MiB。请缩短时间范围再关联。"));
        return;
    }

    QStringList versions{wording("Current ROM — create a snapshot", "当前 ROM（创建快照）")};
    QVector<QByteArray> fingerprints;
    fingerprints.append(QCryptographicHash::hash(project->currentData, QCryptographicHash::Sha256));
    for (const auto &version : project->versions) {
        versions.append(QStringLiteral("%1 · %2").arg(versions.size()).arg(version.name));
        fingerprints.append(QCryptographicHash::hash(version.data, QCryptographicHash::Sha256));
    }
    bool accepted = false;
    const QString version = QInputDialog::getItem(this, windowTitle(),
        wording("Choose the version these logs validate", "选择这些片段对应的调校版本"),
        versions, 0, false, &accepted);
    if (!accepted || !project) return;
    const int index = versions.indexOf(version);
    if (index < 0 || (index == 0 && fingerprints[0] != QCryptographicHash::hash(project->currentData, QCryptographicHash::Sha256)))
        return;
    entry.romSha256 = fingerprints[index];
    entry.detail = wording("A %1–%2 s, B %3–%4 s · gear %5, RPM %6–%7, load %8–%9%",
                           "A %1–%2 秒，B %3–%4 秒 · 挡位 %5，转速 %6–%7，负荷 %8–%9%")
        .arg(m_selected[0].timeMs.first() / 1000, 0, 'f', 3).arg(m_selected[0].timeMs.last() / 1000, 0, 'f', 3)
        .arg(m_selected[1].timeMs.first() / 1000, 0, 'f', 3).arg(m_selected[1].timeMs.last() / 1000, 0, 'f', 3)
        .arg(m_gear->text(), m_rpmMin->text(), m_rpmMax->text(), m_loadMin->text(), m_loadMax->text());
    entry.detail += QStringLiteral(" · ") + m_pressureBasis->currentText()
        + QStringLiteral(" · ") + m_comparisonNote->text();
    if (!project->attachLogEvidence(std::move(entry))) {
        QMessageBox::warning(this, windowTitle(),
            wording("The project's stored evidence exceeds 32 MiB.", "此项目保存的日志片段总量已超过 32 MiB。"));
        return;
    }
    if (index == 0) project->snapshotVersion(wording("Log validation", "日志验证快照"));
    updateEvidenceActions();
    QMessageBox::information(this, windowTitle(),
        wording("Both excerpts are in the project and matched by ROM fingerprint. Save the project to keep them.",
                "两段日志已按 ROM 指纹关联到项目版本。保存项目后，下次可从「已关联片段」恢复查看。"));
}

void CompareLogsDialog::openEvidence()
{
    if (!m_project) return;
    QStringList labels;
    const auto evidence = m_project->logEvidence;
    QHash<QByteArray, QString> versionNames;
    for (const auto &version : m_project->versions)
        versionNames.insert(QCryptographicHash::hash(version.data, QCryptographicHash::Sha256), version.name);
    for (const auto &entry : evidence) {
        const QString hash = QString::fromLatin1(entry.romSha256.toHex().left(12));
        labels.append(QStringLiteral("%1 · %2 · %3 / %4").arg(labels.size() + 1)
            .arg(versionNames.value(entry.romSha256, hash), entry.sourceA, entry.sourceB));
    }
    bool accepted = false;
    const QString item = QInputDialog::getItem(this, windowTitle(),
        wording("Choose saved excerpts", "选择要重新查看的日志片段"), labels, 0, false, &accepted);
    const int index = labels.indexOf(item);
    if (!accepted || index < 0) return;
    const auto &entry = evidence[index];
    const auto readClip = [](const QByteArray &data) -> LogTable {
        QTemporaryFile file;
        if (!file.open() || file.write(data) != data.size() || !file.flush()) return {};
        return LogReader::read(file.fileName());
    };
    auto a = readClip(entry.clipA), b = readClip(entry.clipB);
    if (a.isEmpty() || b.isEmpty()) {
        QMessageBox::warning(this, windowTitle(), wording("Unable to read these excerpts.", "这两个日志片段无法读取。"));
        return;
    }
    a.sourcePath.clear();
    b.sourcePath.clear();
    for (auto *filter : {m_gear, m_rpmMin, m_rpmMax}) filter->setValue(0);
    m_loadMin->setValue(0);
    m_loadMax->setValue(0);
    setSource(m_sources[0], std::move(a), entry.sourceA);
    setSource(m_sources[1], std::move(b), entry.sourceB);
    m_pressureBasis->setCurrentIndex(qBound(0, entry.pressureBasis, m_pressureBasis->count() - 1));
    m_summaryLabel->setToolTip(wording("Saved excerpt: %1", "原关联记录：%1").arg(entry.detail));
}

} // namespace datalog
