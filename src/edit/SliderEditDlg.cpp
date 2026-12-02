/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "edit/SliderEditDlg.h"
#include "uiwidgets.h"

#include "waveformeditor.h"

#include <QDialogButtonBox>
#include <QPushButton>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSlider>
#include <QVBoxLayout>
#include <QFrame>

namespace {
constexpr int kSliderTicks = 1000;   // resolution: maxVal-minVal split into 1000

double sliderToValue(int ticks, double minVal, double maxVal)
{
    if (kSliderTicks <= 0) return minVal;
    const double t = static_cast<double>(ticks) / kSliderTicks;
    return minVal + t * (maxVal - minVal);
}

int valueToSlider(double value, double minVal, double maxVal)
{
    if (maxVal <= minVal) return 0;
    const double t = (value - minVal) / (maxVal - minVal);
    return static_cast<int>(qBound(0.0, t, 1.0) * kSliderTicks);
}
}

SliderEditDlg::SliderEditDlg(WaveformEditor *editor, int start, int end,
                             double initialValue, double minVal, double maxVal,
                             QWidget *parent)
    : QDialog(parent), m_editor(editor), m_start(start), m_end(end),
      m_minVal(minVal), m_maxVal(maxVal),
      m_lastValue(qBound(minVal, initialValue, maxVal))
{
    setWindowTitle(tr("Change by slider"));
    setModal(true);
    buildUi(m_lastValue, minVal, maxVal);
}

void SliderEditDlg::buildUi(double initialValue, double minVal, double maxVal)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceM);

    root->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("Drag the slider or enter an exact value. The selection updates as you work. Cancel restores the previous values.")));

    auto *inputs = UI::makeCard();
    auto *inputsLayout = new QVBoxLayout(inputs);
    inputsLayout->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    inputsLayout->setSpacing(Theme::spaceS);
    auto *valueRow = new QHBoxLayout();
    auto *valueLabel = UI::makeSectionHeader(tr("Exact value"));

    auto *row = new QHBoxLayout();
    row->setSpacing(Theme::spaceS);
    auto *minimum = new QLabel(QString::number(minVal));
    minimum->setFont(UI::fixedFont());
    minimum->setProperty("dialogRole", "help");
    minimum->setToolTip(tr("Minimum allowed value"));
    row->addWidget(minimum);
    m_slider = new QSlider(Qt::Horizontal);
    m_slider->setRange(0, kSliderTicks);
    m_slider->setValue(valueToSlider(initialValue, minVal, maxVal));
    m_slider->setAccessibleName(tr("Preview value for selected points"));
    connect(m_slider, &QSlider::valueChanged,
            this, &SliderEditDlg::onSliderChanged);
    row->addWidget(m_slider, 1);
    auto *maximum = new QLabel(QString::number(maxVal));
    maximum->setFont(UI::fixedFont());
    maximum->setProperty("dialogRole", "help");
    maximum->setToolTip(tr("Maximum allowed value"));
    row->addWidget(maximum);

    m_spin = new QDoubleSpinBox();
    m_spin->setFont(UI::fixedFont());
    m_spin->setAlignment(Qt::AlignRight);
    m_spin->setRange(minVal, maxVal);
    m_spin->setDecimals(3);
    m_spin->setValue(initialValue);
    UI::setFieldHelp(m_spin, tr("Enter the same value for every point in the selection."));
    connect(m_spin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &SliderEditDlg::onSpinChanged);
    valueLabel->setBuddy(m_spin);
    valueRow->addWidget(valueLabel);
    valueRow->addWidget(m_spin, 1);
    inputsLayout->addLayout(valueRow);
    inputsLayout->addLayout(row);
    root->addWidget(inputs);

    auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    bb->button(QDialogButtonBox::Ok)->setObjectName("primary");
    connect(bb, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);
    root->addWidget(bb);
}

void SliderEditDlg::applyPreview(double value)
{
    if (!m_editor) return;
    m_editor->setAbsolute(m_start, m_end, value);
    m_lastValue = value;
    ++m_previewCount;
}

void SliderEditDlg::onSliderChanged(int rawTicks)
{
    const double v = sliderToValue(rawTicks, m_minVal, m_maxVal);
    if (m_spin) {
        QSignalBlocker blk(m_spin);
        m_spin->setValue(v);
    }
    applyPreview(v);
}

void SliderEditDlg::onSpinChanged(double v)
{
    if (m_slider) {
        QSignalBlocker blk(m_slider);
        m_slider->setValue(valueToSlider(v, m_minVal, m_maxVal));
    }
    applyPreview(v);
}

void SliderEditDlg::reject()
{
    // Roll back every preview we pushed onto WaveformEditor's undo stack
    // so the user gets exactly the pre-dialog state when they Cancel.
    if (m_editor) {
        while (m_previewCount > 0 && m_editor->canUndo()) {
            m_editor->undo();
            --m_previewCount;
        }
    }
    QDialog::reject();
}
