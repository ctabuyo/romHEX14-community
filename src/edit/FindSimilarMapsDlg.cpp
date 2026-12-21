/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "edit/FindSimilarMapsDlg.h"
#include "uiwidgets.h"
#include "edit/MapFingerprint.h"
#include "project.h"

#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QFrame>
#include <algorithm>

FindSimilarMapsDlg::FindSimilarMapsDlg(const Project *project,
                                       const MapInfo &reference,
                                       QWidget *parent)
    : QDialog(parent), m_project(project), m_reference(reference)
{
    setWindowTitle(tr("Find similar maps — %1").arg(reference.name));
    resize(640, 460);
    buildUi();
    computeAll();
    rebuildTable();
}

void FindSimilarMapsDlg::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceM);

    root->addWidget(UI::makeDialogIntro(tr("Find similar maps"),
        tr("Set the minimum match score, then double-click a result to open that map.")));
    auto *referencePanel = UI::makeCard();
    auto *referenceLayout = new QVBoxLayout(referencePanel);
    referenceLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    referenceLayout->setSpacing(Theme::spaceS);
    m_summary = new QLabel(referencePanel);
    m_summary->setWordWrap(true);
    m_summary->setProperty("dialogRole", "help");
    referenceLayout->addWidget(m_summary);

    auto *hdr = new QHBoxLayout();
    m_thresholdLb = new QLabel(tr("Threshold: 80%"), this);
    m_thresholdLb->setFont(UI::fixedFont());
    m_threshold = new QSlider(Qt::Horizontal, this);
    m_threshold->setRange(50, 99);
    m_threshold->setValue(80);
    m_thresholdLb->setBuddy(m_threshold);
    UI::setFieldHelp(m_threshold, tr("A higher threshold shows fewer, more similar maps."));
    connect(m_threshold, &QSlider::valueChanged,
            this, &FindSimilarMapsDlg::onThresholdChanged);
    hdr->addWidget(UI::makeSectionHeader(tr("Matching maps")), 1);
    hdr->addWidget(m_thresholdLb);
    m_threshold->setMinimumWidth(124);
    m_threshold->setMaximumWidth(208);
    hdr->addWidget(m_threshold, 1);
    referenceLayout->addLayout(hdr);
    root->addWidget(referencePanel);

    m_table = new QTableWidget(this);
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels(
        {tr("Map"), tr("Address"), tr("Dims"), tr("Match")});
    m_table->setAlternatingRowColors(true);
    Theme::setLocalStyleSheet(m_table, "QTableWidget { alternate-background-color:${uiPanel}; }");
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(26);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_table->setColumnWidth(3, 80);
    connect(m_table, &QTableWidget::cellDoubleClicked,
            this, [this](int row, int) { onRowActivated(row); });
    root->addWidget(m_table, 1);

    auto *btns = new QHBoxLayout();
    auto *goBtn    = UI::makePrimaryButton(tr("Go to map"), this);
    auto *closeBtn = new QPushButton(tr("Close"), this);
    connect(goBtn, &QPushButton::clicked, this, [this]() {
        const int row = m_table->currentRow();
        if (row >= 0) onRowActivated(row);
    });
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    btns->addStretch(1);
    btns->addWidget(closeBtn);
    btns->addWidget(goBtn);
    root->addLayout(btns);
}

void FindSimilarMapsDlg::computeAll()
{
    m_matches.clear();
    if (!m_project) return;
    const auto bo  = m_project->byteOrder;
    const auto &rom = m_project->currentData;
    const auto refFp = MapFingerprintEngine::computeFor(rom, m_reference, bo);
    if (!refFp.isValid()) {
        m_referenceSummary = tr("Reference map could not be fingerprinted "
                                "(invalid bounds or zero data).");
        return;
    }
    m_matches.reserve(m_project->maps.size());
    for (const MapInfo &m : m_project->maps) {
        if (m.name == m_reference.name && m.address == m_reference.address)
            continue;
        const auto fp = MapFingerprintEngine::computeFor(rom, m, bo);
        if (!fp.isValid()) continue;
        const double s = MapFingerprintEngine::similarity(refFp, fp);
        m_matches.append({m, s});
    }
    std::sort(m_matches.begin(), m_matches.end(),
              [](const Match &a, const Match &b) { return a.score > b.score; });
    m_referenceSummary = tr("Reference: <b>%1</b> — %2×%3 cells, %4 bytes.  "
                            "Other maps to compare: %5.")
        .arg(m_reference.name.toHtmlEscaped())
        .arg(m_reference.dimensions.x).arg(m_reference.dimensions.y)
        .arg(m_reference.length)
        .arg(m_matches.size());
}

void FindSimilarMapsDlg::rebuildTable()
{
    const double cutoff = m_threshold->value() / 100.0;
    m_table->setRowCount(0);
    int shown = 0;
    for (const Match &m : m_matches) {
        if (m.score < cutoff) continue;
        const int row = shown++;
        m_table->insertRow(row);
        auto *name = new QTableWidgetItem(m.map.name);
        name->setToolTip(m.map.name);
        m_table->setItem(row, 0, name);
        auto *address = new QTableWidgetItem(
            QString("0x%1").arg(m.map.address, 8, 16, QChar('0')).toUpper());
        address->setFont(UI::fixedFont());
        address->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 1, address);
        auto *dimensions = new QTableWidgetItem(
            QString("%1×%2").arg(m.map.dimensions.x).arg(m.map.dimensions.y));
        dimensions->setFont(UI::fixedFont());
        dimensions->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 2, dimensions);
        auto *score = new QTableWidgetItem(
            QString::number(int(m.score * 100)) + "%");
        score->setFont(UI::fixedFont(10));
        score->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 3, score);
    }
    m_summary->setText(shown == 0
        ? m_referenceSummary + tr(" — no matches at this threshold.")
        : m_referenceSummary);
}

void FindSimilarMapsDlg::onThresholdChanged(int v)
{
    m_thresholdLb->setText(tr("Threshold: %1%").arg(v));
    rebuildTable();
}

void FindSimilarMapsDlg::onRowActivated(int row)
{
    if (row < 0 || row >= m_table->rowCount()) return;
    const QString name = m_table->item(row, 0)->text();
    for (const Match &m : m_matches) {
        if (m.map.name == name) {
            emit goToRequested(m.map);
            return;
        }
    }
}
