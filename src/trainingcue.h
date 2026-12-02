/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

class QWidget;

namespace Training {

// The outline belongs to its target and passes input straight through to it.
QWidget *highlight(QWidget *target);

} // namespace Training
