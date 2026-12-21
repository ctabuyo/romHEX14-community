/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <functional>

class QWidget;

QWidget *createTrainingCases(QWidget *parent, std::function<void()> onPassed);
