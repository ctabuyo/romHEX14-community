#include "PullDetector.h"
#include "UnitNormalizer.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace datalog {

namespace {

int gearAt(const LogTable &table, int column, int row)
{
    if (column < 0) return -1;
    const double gear = table.data[column][row];
    return std::isfinite(gear) && gear >= 1 && gear <= 30 ? qRound(gear) : -1;
}

double maxOf(const QVector<double> &v)
{
    double m = -std::numeric_limits<double>::infinity();
    for (double x : v) if (x > m) m = x;
    return m;
}

} // namespace

QVector<Pull> PullDetector::detect(const LogTable &t, EcuFamily family)
{
    QVector<Pull> out;
    if (t.rowCount() < 5) return out;

    int colTime = 0; // Time always col 0
    int colRpm = ChannelAlias::findColumn(t, family, Signal::EngineRpm);
    if (colRpm < 0 || normalizeUnit(t.columns[colRpm].unitRaw).canonical != CanonicalUnit::Rpm) return out;

    int colLoad     = ChannelAlias::findColumn(t, family, Signal::RelativeLoad);
    int colThrottle = ChannelAlias::findColumn(t, family, Signal::ThrottlePosition);
    int colGear     = ChannelAlias::findColumn(t, family, Signal::Gear);

    const QVector<double> &rpm  = t.data[colRpm];
    const QVector<double> &time = t.data[colTime];

    // Threshold for "loaded": prefer load >= 85% of session max; fallback throttle >= 95.
    double loadThreshold = 0.0;
    if (colLoad >= 0) loadThreshold = 0.85 * maxOf(t.data[colLoad]);
    const bool useLoad = colLoad >= 0 && std::isfinite(loadThreshold);
    double throttleThreshold = 95.0;

    auto loaded = [&](int i) {
        if (useLoad) return t.data[colLoad][i] >= loadThreshold;
        if (colThrottle >= 0) return t.data[colThrottle][i] >= throttleThreshold;
        return true; // no info — accept
    };

    int segStart = -1;
    double segRpmMin = 0, segRpmMax = 0;
    for (int i = 1; i < t.rowCount(); ++i) {
        const int gear = gearAt(t, colGear, i);
        const int previousGear = gearAt(t, colGear, i - 1);
        const bool shifted = gear > 0 && previousGear > 0 && gear != previousGear;
        if (rpm[i] >= rpm[i-1] && loaded(i) && !shifted) {
            if (segStart < 0) {
                segStart  = i;
                segRpmMin = rpm[i];
                segRpmMax = rpm[i];
            }
            if (rpm[i] > segRpmMax) segRpmMax = rpm[i];
        } else {
            if (segStart >= 0) {
                double dRpm = segRpmMax - segRpmMin;
                double dt   = time[i - 1] - time[segStart];
                if (dRpm >= 1500.0 && dt >= 1500.0) {
                    Pull p;
                    p.rowStart   = segStart;
                    p.rowEnd     = i - 1;
                    p.timeStartMs = time[p.rowStart];
                    p.timeEndMs   = time[p.rowEnd];
                    p.rpmStart   = segRpmMin;
                    p.rpmPeak    = segRpmMax;
                    p.gearGuess = gearAt(t, colGear, p.rowStart);
                    out.push_back(p);
                }
                segStart = -1;
            }
        }
    }
    // close trailing segment
    if (segStart >= 0) {
        double dRpm = segRpmMax - segRpmMin;
        double dt   = time.back() - time[segStart];
        if (dRpm >= 1500.0 && dt >= 1500.0) {
            Pull p;
            p.rowStart   = segStart;
            p.rowEnd     = t.rowCount() - 1;
            p.timeStartMs = time[p.rowStart];
            p.timeEndMs   = time[p.rowEnd];
            p.rpmStart   = segRpmMin;
            p.rpmPeak    = segRpmMax;
            p.gearGuess = gearAt(t, colGear, p.rowStart);
            out.push_back(p);
        }
    }
    return out;
}

PullStats PullDetector::statsFor(const Pull &p, const LogTable &t, EcuFamily family)
{
    PullStats s; s.span = p;
    if (p.rowStart < 0 || p.rowEnd < p.rowStart || p.rowEnd >= t.rowCount()) return s;

    int colBoost      = ChannelAlias::findColumn(t, family, Signal::IntakeManifoldPressure);
    int colTorque     = ChannelAlias::findColumn(t, family, Signal::EngineTorque);
    int colIat        = ChannelAlias::findColumn(t, family, Signal::IntakeAirTemp);
    int colLambda     = ChannelAlias::findColumn(t, family, Signal::LambdaActual);
    int colThrottle   = ChannelAlias::findColumn(t, family, Signal::ThrottlePosition);
    int colRpm        = ChannelAlias::findColumn(t, family, Signal::EngineRpm);

    // Per-cylinder knock retard: sum across cyls × time (Δt between samples).
    QVector<int> knockCols;
    for (int i = 0; i < t.colCount(); ++i) {
        AliasMatch m = ChannelAlias::resolve(t.columns[i].name, family);
        if (m.signal == Signal::KnockRetardCyl) knockCols.push_back(i);
    }

    // Resolve units once per channel, including on long comparison windows.
    QVector<UnitInfo> units;
    units.reserve(t.colCount());
    for (const auto &column : t.columns) units.append(normalizeUnit(column.unitRaw));
    const auto valueCanonical = [&](int column, int row, CanonicalUnit expected) {
        if (column < 0 || units[column].canonical != expected) return PullStats::unavailable;
        return t.data[column][row] * units[column].scale;
    };

    double bestBoost = -std::numeric_limits<double>::infinity();
    double peakTorque = -std::numeric_limits<double>::infinity();
    double peakIat    = -std::numeric_limits<double>::infinity();
    double knockSum = 0, fullThrottleMs = 0;
    bool hasKnock = false, hasThrottle = false;
    for (int i = p.rowStart; i <= p.rowEnd; ++i) {
        if (colBoost >= 0) {
            double v = valueCanonical(colBoost, i, CanonicalUnit::PressureBar);
            if (v > bestBoost) {
                bestBoost = v;
                s.rpmAtPeakBoost = valueCanonical(colRpm, i, CanonicalUnit::Rpm);
                s.lambdaAtPeakBoost = valueCanonical(colLambda, i, CanonicalUnit::Dimensionless);
            }
        }
        if (colTorque >= 0) {
            double v = valueCanonical(colTorque, i, CanonicalUnit::Newton);
            if (v > peakTorque) peakTorque = v;
        }
        if (colIat >= 0) {
            double v = valueCanonical(colIat, i, CanonicalUnit::TempC);
            if (v > peakIat) peakIat = v;
        }
        if (i == p.rowStart) continue;
        const double dtMs = t.timeMs[i] - t.timeMs[i - 1];
        if (dtMs <= 0) continue;
        // Accumulate time only between two recorded samples. An empty
        // logger cell or an excluded window breaks the integration.
        if (colThrottle >= 0) {
            const double from = valueCanonical(colThrottle, i - 1, CanonicalUnit::Percent);
            const double to = valueCanonical(colThrottle, i, CanonicalUnit::Percent);
            if (std::isfinite(from) && std::isfinite(to)) {
                hasThrottle = true;
                if (from >= 95.0) fullThrottleMs += dtMs;
            }
        }
        for (int kc : knockCols) {
            const double from = valueCanonical(kc, i - 1, CanonicalUnit::AngleCrankDeg);
            const double to = valueCanonical(kc, i, CanonicalUnit::AngleCrankDeg);
            if (std::isfinite(from) && std::isfinite(to)) {
                hasKnock = true;
                knockSum += (std::abs(from) + std::abs(to)) * 0.5 * (dtMs / 1000.0);
            }
        }
    }

    if (std::isfinite(bestBoost))  s.peakBoostBar       = bestBoost;
    if (std::isfinite(peakTorque)) s.peakTorqueNm       = peakTorque;
    if (std::isfinite(peakIat))    s.peakIntakeAirTempC = peakIat;
    if (hasKnock) s.knockRetardSumDeg = knockSum;
    if (hasThrottle) s.timeAtFullThrottleMs = fullThrottleMs;
    return s;
}

QVector<PullStats> PullDetector::statsForAll(const QVector<Pull> &pulls, const LogTable &t, EcuFamily family)
{
    QVector<PullStats> out;
    out.reserve(pulls.size());
    for (const Pull &p : pulls) out.push_back(statsFor(p, t, family));
    return out;
}

} // namespace datalog
