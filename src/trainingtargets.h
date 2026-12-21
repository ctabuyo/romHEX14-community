/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

namespace Training {

enum class Target {
    MapList,
    MapTable,
    MapSimulation,
    MapOriginal,
    MapDifference,
    MapAdjust,
    HexCompare,
    LogViewer,
    LogTorque,
    LogBoost,
    LogFuel,
    LogIgnition,
    LogProtection,
    GoalBoost,
    GoalTorque,
    GoalFuel,
    GoalIgnition,
    GoalProtection,
};

} // namespace Training
