/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "uiicons.h"
#include "checksumelectdlg.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QLabel>
#include <QComboBox>
#include <QPushButton>
#include <QSettings>
#include <QCloseEvent>
#include <algorithm>

ChecksumSelectDlg::ChecksumSelectDlg(const QByteArray& rom, const QString& ecuType, QWidget* parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Select Checksum Algorithm"));
    setMinimumWidth(520);

    // Collect all non-empty DLL entries
    const auto& allDlls = ChecksumManager::instance()->allDlls();
    QVector<ChecksumDllInfo> nonEmpty;
    nonEmpty.reserve(allDlls.size());
    for (const auto& d : allDlls) {
        if (!d.description.isEmpty())
            nonEmpty.append(d);
    }

    // Find best match
    ChecksumDllInfo bestMatch = ChecksumManager::instance()->autoDetect(rom, ecuType);

    // Build sorted list: best match first, then the rest alphabetically
    QVector<ChecksumDllInfo> sorted;
    sorted.reserve(nonEmpty.size());
    if (bestMatch.devNum != 0) {
        sorted.append(bestMatch);
    }
    QVector<ChecksumDllInfo> rest;
    for (const auto& d : nonEmpty) {
        if (d.devNum != bestMatch.devNum)
            rest.append(d);
    }
    std::sort(rest.begin(), rest.end(), [](const ChecksumDllInfo& a, const ChecksumDllInfo& b) {
        return a.description.compare(b.description, Qt::CaseInsensitive) < 0;
    });
    for (const auto& d : rest)
        sorted.append(d);

    m_dlls = sorted;

    // ── Layout ────────────────────────────────────────────────────────────────
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(10);
    layout->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("The checksum helps verify whether a ROM file is intact. The applicable algorithm depends on the ECU family.")));

    auto *summary = UI::makeCard(this);
    auto *summaryLayout = new QVBoxLayout(summary);
    summaryLayout->setContentsMargins(12, 8, 12, 8);
    summaryLayout->setSpacing(5);

    // ECU type label
    const QString ecuDisplay = ecuType.isEmpty() ? tr("(not set)") : ecuType;
    auto* ecuLabel = new QLabel(tr("ECU type: <b>%1</b>").arg(ecuDisplay.toHtmlEscaped()), this);
    ecuLabel->setWordWrap(true);
    summaryLayout->addWidget(ecuLabel);

    // Auto-detected algorithm label
    QString autoDetectText;
    if (bestMatch.devNum != 0) {
        autoDetectText = tr("Suggested algorithm: <b>%1</b>").arg(bestMatch.description.toHtmlEscaped());
    } else {
        autoDetectText = tr("No algorithm was matched automatically.");
    }
    auto* autoLabel = new QLabel(autoDetectText, this);
    autoLabel->setWordWrap(true);
    summaryLayout->addWidget(autoLabel);
    layout->addWidget(summary);

    layout->addSpacing(4);

    // Select algorithm label
    auto* selectLabel = new QLabel(tr("Select algorithm:"), this);
    layout->addWidget(selectLabel);

    // Combo box
    m_combo = new QComboBox(this);
    m_combo->setAccessibleName(tr("Checksum algorithm"));
    m_combo->setPlaceholderText(tr("Choose an algorithm"));
    m_combo->setMinimumContentsLength(20);
    m_combo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    selectLabel->setBuddy(m_combo);
    for (const auto& d : m_dlls) {
        QString text = d.description;
        if (d.hasNative)
            text += tr(" (built-in)");
        m_combo->addItem(text);
        m_combo->setItemData(m_combo->count() - 1, text, Qt::ToolTipRole);
    }
    layout->addWidget(m_combo);
    const QString selectionHelp = m_dlls.isEmpty()
        ? tr("This installation has no checksum algorithms in its list.")
        : tr("Check the ECU model against the algorithm before continuing.");
    layout->addWidget(UI::makeHelpLabel(selectionHelp));

    layout->addSpacing(4);

    // Platform note
#ifndef Q_OS_WIN
    auto *noteRow = new QHBoxLayout;
    noteRow->setSpacing(6);
    auto *noteIcon = new QLabel(this);
    const QColor warningInk(Theme::resolveStyleSheet(QStringLiteral("${uiWarning}")));
    noteIcon->setPixmap(UI::icon(UI::Glyph::Warning, warningInk, 16).pixmap(
        QSize(16, 16), devicePixelRatioF()));
    noteRow->addWidget(noteIcon, 0, Qt::AlignTop);
    auto* noteLabel = new QLabel(
        tr("\xe2\x9a\xa0 Some algorithms are only available on Windows.")
            .remove(QChar(0x26a0)).remove(QChar(0xfe0f)).trimmed(),
        this);
    noteLabel->setProperty("dialogRole", "warning");
    noteLabel->setWordWrap(true);
    noteRow->addWidget(noteLabel, 1);
    layout->addLayout(noteRow);
#endif

    layout->addSpacing(8);

    // OK / Cancel buttons
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    auto *continueButton = buttons->button(QDialogButtonBox::Ok);
    continueButton->setText(tr("Use Selected Algorithm"));
    continueButton->setObjectName(QStringLiteral("primary"));
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons);

    // Only a detected candidate may be preselected. A sorted list does not imply a match.
    m_combo->setCurrentIndex(bestMatch.devNum != 0 ? 0 : -1);
    m_combo->setEnabled(!m_dlls.isEmpty());
    const auto updateSelection = [this, continueButton, selectionHelp](int index) {
        continueButton->setEnabled(index >= 0);
        UI::setFieldHelp(m_combo, index >= 0 ? m_combo->currentText() : selectionHelp);
    };
    connect(m_combo, &QComboBox::currentIndexChanged, this, updateSelection);
    updateSelection(m_combo->currentIndex());

    restoreGeometry(QSettings("CT14", "RX14")
                    .value("dialogGeometry/ChecksumSelectDlg").toByteArray());
}

void ChecksumSelectDlg::closeEvent(QCloseEvent* event)
{
    QSettings("CT14", "RX14")
        .setValue("dialogGeometry/ChecksumSelectDlg", saveGeometry());
    QDialog::closeEvent(event);
}

ChecksumDllInfo ChecksumSelectDlg::selectedDll() const
{
    const int idx = m_combo ? m_combo->currentIndex() : -1;
    if (idx < 0 || idx >= m_dlls.size())
        return {};
    return m_dlls.at(idx);
}
