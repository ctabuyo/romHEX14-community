/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "datalog/LogReader.h"
#include "datalog/PullDetector.h"

#include <QCoreApplication>
#include <QTemporaryFile>

#include <cmath>
#include <cstdio>

namespace {

datalog::LogTable read(const QByteArray &csv, QString *error = nullptr)
{
    QTemporaryFile file;
    if (!file.open() || file.write(csv) != csv.size() || !file.flush())
        return {};
    return datalog::LogReader::read(file.fileName(), error);
}

bool check(bool result, const char *description)
{
    if (!result) std::fprintf(stderr, "%s\n", description);
    return result;
}

} // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    const auto log = read("timestamp (s),Engine speed (rpm),Boost pressure (mbar),"
                          "Ignition withdrawal timing Cylinder 1 (deg)\n"
                          "0,1000,1010,0\n0.5,1500,,0\n1,2000,0,0\n"
                          "1.5,2500,1050,0\n2,3000,1060,0\n2.5,3500,1100,0\n");
    if (!check(log.rowCount() == 6 && log.colCount() == 4, "read six ordinary samples"))
        return 1;

    bool passed = check(log.timeMs.last() == 2500 && log.columns[0].unitRaw == "ms",
                        "2.5 seconds must normalize to 2500 milliseconds");
    passed &= check(std::isnan(log.data[2][1]) && log.data[2][2] == 0.0,
                    "blank pressure and recorded zero must be distinct");
    const auto family = datalog::detectFamily(log);
    const auto pulls = datalog::PullDetector::detect(log, family);
    if (!check(pulls.size() == 1, "detect the seconds-based pull"))
        return 1;
    const auto stats = datalog::PullDetector::statsFor(pulls.first(), log, family);
    passed &= check(std::abs(stats.peakBoostBar - 1.1) < 1e-9 && stats.knockRetardSumDeg == 0.0
                    && std::isnan(stats.peakTorqueNm) && std::isnan(stats.peakIntakeAirTempC),
                    "preserve measured zero and represent unavailable stats");

    QString error;
    const auto backward = read("timestamp (s),Engine speed (rpm)\n1,1500\n0.5,1200\n", &error);
    passed &= check(backward.isEmpty() && !error.isEmpty(), "reject backward time with an explanation");
    const auto microseconds = read("timestamp (us),Engine speed (rpm)\n0,1500\n500000,1200\n");
    passed &= check(microseconds.rowCount() == 2 && microseconds.timeMs.last() == 500,
                    "normalize microseconds");
    const auto gaps = read("timestamp (s),Engine speed (rpm),Throttle valve position (%),"
                           "Ignition withdrawal timing Cylinder 1 (deg)\n"
                           "0,1000,99,2\n1,1500,,\n2,2000,99,2\n3,2500,99,2\n");
    datalog::Pull gapSpan;
    gapSpan.rowEnd = gaps.rowCount() - 1;
    const auto gapStats = datalog::PullDetector::statsFor(gapSpan, gaps, datalog::detectFamily(gaps));
    passed &= check(gapStats.timeAtFullThrottleMs == 1000 && gapStats.knockRetardSumDeg == 2.0,
                    "duration and knock integral must skip both sides of a missing interval");
    const auto gears = read("timestamp (s),Engine speed (rpm),Gear\n"
                            "0,1000,2\n0.5,1600,2\n1,2200,2\n1.5,2800,2\n2,3400,2\n"
                            "2.5,4000,3\n3,4600,3\n3.5,5200,3\n4,5800,3\n4.5,6400,3\n");
    const auto gearPulls = datalog::PullDetector::detect(gears, datalog::detectFamily(gears));
    passed &= check(gearPulls.size() == 2 && gearPulls[0].gearGuess == 2 && gearPulls[1].gearGuess == 3,
                    "do not join acceleration windows separated by a recorded gear change");
    const auto vehical = read("Time;nmot_w\nElapsed time;RPM\ns;rpm\n0;1500\n0,25;0\n0,5;\n");
    passed &= check(vehical.rowCount() == 3 && vehical.timeMs.last() == 500
                    && vehical.data[1][1] == 0 && std::isnan(vehical.data[1][2]),
                    "preserve decimal-comma timestamps and gaps in VehiCAL logs");
    const auto vcds = read(",TIME,RPM,TIME,Load\nMarker,STAMP,rpm,STAMP,%\n"
                           ",0,1000,0.5,20\n,1,,1.5,60\n,2,2000,2.5,80\n");
    passed &= check(vcds.rowCount() == 6 && vcds.colCount() == 3
                    && std::isnan(vcds.data[2].first()) && std::isnan(vcds.data[1].last())
                    && std::isnan(vcds.data[1][1]) && std::isnan(vcds.data[1][2])
                    && std::isnan(vcds.data[1][3]) && vcds.data[1][4] == 2000
                    && vcds.data[2][2] == 40,
                    "interpolate VCDS samples only within valid recorded intervals");
    const auto reset = read(",TIME,RPM\nMarker,STAMP,rpm\n,2,1000\n,1,2000\n", &error);
    passed &= check(reset.isEmpty() && !error.isEmpty(), "reject VCDS time reversal within a group");
    const auto unsupported = read("timestamp (min),Engine speed (rpm)\n0,1200\n", &error);
    passed &= check(unsupported.isEmpty() && !error.isEmpty(), "avoid silently misreading unknown time units");
    const auto missing = read("timestamp (ms),Engine speed (rpm)\n0,1000\n,1200\n", &error);
    passed &= check(missing.isEmpty() && !error.isEmpty(), "reject missing timestamps");
    const auto unknownUnit = read("timestamp (ms),Engine speed (rpm),Boost pressure (raw)\n0,1200,99\n");
    datalog::Pull oneRow;
    passed &= check(unknownUnit.rowCount() == 1
                    && std::isnan(datalog::PullDetector::statsFor(oneRow, unknownUnit, datalog::detectFamily(unknownUnit)).peakBoostBar),
                    "unknown pressure units must not be displayed as bar");
    const auto lambda = read("timestamp (µs),Engine speed (rpm),Boost pressure (kPa),Lambda,Intake air temperature (°C)\n"
                             "0,1500,90,1.0,25\n1000000,2000,125,0.95,32\n");
    datalog::Pull peak;
    peak.rowEnd = 1;
    const auto peakStats = datalog::PullDetector::statsFor(peak, lambda, datalog::detectFamily(lambda));
    passed &= check(lambda.rowCount() == 2 && lambda.timeMs.last() == 1000
                    && peakStats.rpmAtPeakBoost == 2000 && peakStats.peakBoostBar == 1.25
                    && peakStats.lambdaAtPeakBoost == 0.95 && peakStats.peakIntakeAirTempC == 32,
                    "show measured lambda at peak pressure without assuming a fuel-specific AFR");
    return passed ? 0 : 1;
}
