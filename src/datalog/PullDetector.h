#pragma once
#include "LogTable.h"
#include "EcuFamily.h"
#include "ChannelAlias.h"

#include <QVector>
#include <limits>

namespace datalog {

struct Pull {
    int    rowStart   = 0;
    int    rowEnd     = 0;       // inclusive
    double timeStartMs = 0.0;
    double timeEndMs   = 0.0;
    double rpmStart    = 0.0;
    double rpmPeak     = 0.0;
    int    gearGuess   = -1;
};

struct PullStats {
    static constexpr double unavailable = std::numeric_limits<double>::quiet_NaN();
    Pull   span;
    double peakBoostBar      = unavailable;
    double peakTorqueNm      = unavailable;
    double peakIntakeAirTempC = unavailable;
    double lambdaAtPeakBoost = unavailable;
    double knockRetardSumDeg = unavailable;
    double timeAtFullThrottleMs = unavailable;
    double rpmAtPeakBoost    = unavailable;
};

class PullDetector {
public:
    static QVector<Pull>     detect(const LogTable &t, EcuFamily family);
    static PullStats         statsFor(const Pull &p, const LogTable &t, EcuFamily family);
    static QVector<PullStats> statsForAll(const QVector<Pull> &pulls, const LogTable &t, EcuFamily family);
};

} // namespace datalog
