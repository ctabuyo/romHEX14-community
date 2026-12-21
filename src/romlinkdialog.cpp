/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "romlinkdialog.h"
#include "uiwidgets.h"
#include "appconstants.h"
#include "romparser.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QFileDialog>
#include <QHeaderView>
#include <QMessageBox>
#include <QFileInfo>
#include <QDialogButtonBox>
#include <QSettings>
#include <QCloseEvent>
#include <algorithm>

RomLinkDialog::RomLinkDialog(Project *project, QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint)
    , m_project(project)
{
    setWindowTitle(tr("Link ROM to Project — %1").arg(project->fullTitle()));
    setMinimumSize(700, 500);
    resize(780, 540);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceS);

    m_stack = new QStackedWidget();
    root->addWidget(m_stack, 1);

    // ── Button row ─────────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    auto *btnCancel = new QPushButton(tr("Cancel"));
    m_btnNext       = UI::makePrimaryButton(tr("Link"));
    m_btnNext->setDefault(true);
    btnRow->addWidget(btnCancel);
    btnRow->addWidget(m_btnNext);
    root->addLayout(btnRow);

    connect(btnCancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_btnNext, &QPushButton::clicked, this, [this]() {
        if (m_stack->currentIndex() == 0) startLink();
        else accept();
    });

    buildPage0();

    m_linker = new RomLinker(this);
    connect(m_linker, &RomLinker::progress, this, &RomLinkDialog::onProgress);
    connect(m_linker, &RomLinker::finished, this, &RomLinkDialog::onFinished);

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/RomLinkDialog").toByteArray());
}

void RomLinkDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/RomLinkDialog", saveGeometry());
    QDialog::closeEvent(event);
}

void RomLinkDialog::buildPage0()
{
    auto *page = new QWidget();
    auto *vl   = new QVBoxLayout(page);
    vl->setSpacing(8);

    // Info label
    vl->addWidget(UI::makeDialogIntro(tr("Select a ROM to link"),
        tr("RX14 searches the target ROM for the calibration maps defined by the project’s A2L.")));

    // Form
    auto *sourcePanel = UI::makeCard();
    auto *sourceLayout = new QVBoxLayout(sourcePanel);
    sourceLayout->setContentsMargins(12, 10, 12, 12);
    sourceLayout->setSpacing(8);
    sourceLayout->addWidget(UI::makeSectionHeader(tr("Target ROM")));
    auto *form = new QFormLayout();
    sourceLayout->addLayout(form);
    form->setLabelAlignment(Qt::AlignLeft);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setHorizontalSpacing(Theme::spaceM);
    form->setVerticalSpacing(Theme::spaceS);

    auto *pathRow = new QHBoxLayout();
    m_pathEdit = new QLineEdit();
    m_pathEdit->setPlaceholderText(tr("Path to .bin / .hex ROM file…"));
    m_pathEdit->setAccessibleName(tr("ROM file:"));
    auto *browseBtn = new QPushButton(tr("Browse…"));
    pathRow->addWidget(m_pathEdit, 1);
    pathRow->addWidget(browseBtn);
    connect(browseBtn, &QPushButton::clicked, this, &RomLinkDialog::browseFile);

    m_labelEdit = new QLineEdit();
    m_labelEdit->setAccessibleName(tr("Label:"));
    m_labelEdit->setPlaceholderText(tr("e.g. Panamera ORI"));
    UI::setFieldHelp(m_labelEdit, tr("A name to recognize this ROM later when choosing a comparison source."));

    m_refCheck = new QCheckBox(tr("Mark as reference / factory ROM"));
    UI::setFieldHelp(m_refCheck, tr("Use this label for a known original ROM you want to recognize when comparing."));

    form->addRow(tr("ROM file:"),  pathRow);
    form->addRow(tr("Label:"),     m_labelEdit);
    form->addRow(QString(),        m_refCheck);
    vl->addWidget(sourcePanel);

    // Progress
    m_progress = new QProgressBar();
    m_progress->setRange(0, 100);
    m_progress->setTextVisible(true);
    m_progress->hide();
    vl->addWidget(m_progress);

    m_log = new QPlainTextEdit();
    m_log->setReadOnly(true);
    m_log->setFont(UI::fixedFont());
    m_log->hide();
    vl->addWidget(m_log, 1);

    vl->addStretch();
    m_stack->addWidget(page);
}

void RomLinkDialog::buildPage1(const RomLinkSession &session)
{
    // Remove old page1 if re-running
    if (m_stack->count() > 1) {
        auto *old = m_stack->widget(1);
        m_stack->removeWidget(old);
        old->deleteLater();
    }

    auto *page = new QWidget();
    auto *vl   = new QVBoxLayout(page);
    vl->setSpacing(8);

    vl->addWidget(UI::makeDialogIntro(tr("Review linked maps"),
        tr("Only adopted addresses appear as maps in the linked ROM. Review estimated addresses against the target definition before editing.")));
    auto *summary = UI::makeCard();
    auto *summaryRow = new QHBoxLayout(summary);
    summaryRow->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    summaryRow->setSpacing(Theme::spaceM);
    summaryRow->addWidget(UI::makeSectionHeader(tr("Link summary")));
    m_summaryL = UI::makeHelpLabel(QString());
    summaryRow->addWidget(m_summaryL, 1);
    vl->addWidget(summary);

    m_table = new QTableWidget();
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({tr("Map"), tr("Status"), tr("Confidence"), tr("Adopted File Offset")});
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->setVisible(false);
    m_table->verticalHeader()->setDefaultSectionSize(25);
    Theme::setLocalStyleSheet(m_table,
        "QTableWidget { alternate-background-color:${uiPanel}; }"
        "QTableWidget::item { padding:0 6px; }");
    m_table->setRowCount(session.results.size());

    const bool light = qGray(AppConfig::instance().colors.uiBg.rgb()) > 128;
    for (int i = 0; i < session.results.size(); ++i) {
        const auto &r = session.results[i];
        auto *nameItem   = new QTableWidgetItem(r.mapName);
        nameItem->setToolTip(tr("%1 · reference file offset 0x%2").arg(r.mapName)
            .arg(r.refAddress, 8, 16, QLatin1Char('0')));
        const bool adopted = m_result.mapOffsets.contains(r.mapName);
        QString statusStr;
        QString explanation;
        QColor  statusCol;
        if (adopted) {
            statusStr = r.status == MapLinkResult::Exact ? tr("Adopted · exact") : tr("Adopted · estimated");
            statusCol = QColor(light ? "#166534" : "#74cf8d");
            explanation = tr("Confidence shows the strength of the match. An estimated address still needs review before editing.");
        } else if (r.status == MapLinkResult::NotFound) {
            statusStr = tr("Not found");
            statusCol = QColor(light ? "#a32122" : "#ff918d");
            explanation = tr("No address could be found for this map in the target file.");
        } else {
            statusStr = tr("Needs review");
            statusCol = QColor(light ? "#854d0e" : "#e9bd74");
            explanation = tr("Candidate offset 0x%1 was not adopted. Check confidence, duplicate map names, and whether all map bytes fit in the target file.")
                .arg(r.linkedAddress, 8, 16, QLatin1Char('0'));
        }
        auto *statusItem = new QTableWidgetItem(statusStr);
        statusItem->setToolTip(explanation);
        statusItem->setForeground(statusCol);
        statusCol.setAlpha(28);
        statusItem->setBackground(statusCol);
        auto *confItem   = new QTableWidgetItem(QString("%1%").arg(r.confidence));
        confItem->setToolTip(explanation);
        confItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        auto *addrItem   = new QTableWidgetItem(
            adopted ? QStringLiteral("0x%1").arg(r.linkedAddress, 8, 16, QLatin1Char('0'))
                    : QStringLiteral("—"));
        addrItem->setToolTip(explanation);

        m_table->setItem(i, 0, nameItem);
        m_table->setItem(i, 1, statusItem);
        m_table->setItem(i, 2, confItem);
        addrItem->setFont(UI::fixedFont());
        m_table->setItem(i, 3, addrItem);
    }
    vl->addWidget(m_table, 1);
    m_stack->addWidget(page);
}

// ── Slots ─────────────────────────────────────────────────────────────────────

void RomLinkDialog::browseFile()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Select ROM File"),
        QString(), tr("ROM files (*.bin *.hex *.rom *.ori *.mpc);;All files (*)"));
    if (!path.isEmpty()) {
        m_pathEdit->setText(path);
        if (m_labelEdit->text().trimmed().isEmpty()) {
            QFileInfo fi(path);
            m_labelEdit->setText(fi.baseName());
        }
    }
}

void RomLinkDialog::startLink()
{
    QString path  = m_pathEdit->text().trimmed();
    QString label = m_labelEdit->text().trimmed();

    if (path.isEmpty()) {
        QMessageBox::warning(this, tr("No file"), tr("Please select a ROM file first."));
        return;
    }
    if (label.isEmpty()) label = QFileInfo(path).baseName();

    if (m_project->currentData.isEmpty()) {
        QMessageBox::warning(this, tr("No reference ROM"),
            tr("The project has no ROM data loaded yet.\n"
               "Please load the reference HEX file into the project first."));
        return;
    }
    const ParsedROM parsed = parseROMFile(path);
    if (!parsed.ok) {
        QMessageBox::critical(this, tr("Error"), tr("Cannot load the target ROM:\n%1\n\n%2").arg(path, parsed.error));
        return;
    }

    // Prepare result struct
    m_result.label       = label;
    m_result.filePath    = path;
    m_result.data        = parsed.data;
    m_result.targetBaseAddress = parsed.format == QStringLiteral("Binary")
        ? m_project->baseAddress : parsed.baseAddress;
    m_result.importedAt  = QDateTime::currentDateTime();
    m_result.isReference = m_refCheck->isChecked();

    // Show progress UI
    m_progress->setValue(0);
    m_progress->show();
    m_log->clear();
    m_log->show();
    m_btnNext->setEnabled(false);

    m_linker->linkAsync(m_project->currentData, m_result.data,
                        m_project->maps, label);
}

void RomLinkDialog::onProgress(const QString &msg, int pct)
{
    m_progress->setValue(pct);
    m_log->appendPlainText(msg);
}

void RomLinkDialog::onFinished(const RomLinkSession &session)
{
    m_session = session;
    applyResult(session);
    buildPage1(session);
    m_stack->setCurrentIndex(1);

    const qsizetype adopted = m_result.mapOffsets.size();
    const auto notFound = std::count_if(session.results.cbegin(), session.results.cend(),
        [](const auto &map) { return map.status == MapLinkResult::NotFound; });
    m_summaryL->setText(tr("Adopted %1 · Needs review %2 · Not found %3")
        .arg(adopted).arg(session.results.size() - adopted - notFound).arg(notFound));
    m_btnNext->setText(adopted ? tr("Link Reviewed ROM") : tr("Link ROM Data Only"));
    m_btnNext->setEnabled(true);
}

void RomLinkDialog::applyResult(const RomLinkSession &session)
{
    QHash<QString, int> occurrences;
    for (const auto &map : m_project->maps) ++occurrences[map.name];
    for (qsizetype i = 0; i < qMin(session.results.size(), m_project->maps.size()); ++i) {
        const auto &r = session.results.at(i);
        const auto &map = m_project->maps.at(i);
        if (occurrences.value(r.mapName) != 1 || r.mapName != map.name || r.refAddress != map.address)
            continue;
        m_result.mapConfidence[r.mapName] = r.confidence;
        const quint64 end = quint64(r.linkedAddress) + map.mapDataOffset + map.cellDataLength();
        if (r.status != MapLinkResult::NotFound && r.confidence >= 50 && end <= quint64(m_result.data.size()))
            m_result.mapOffsets[r.mapName] = r.linkedAddress;
    }
    m_result.axisOffsets = session.axisOffsets;
}


