/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "frfimportdlg.h"
#include "uiwidgets.h"
#include "io/vag/FrfExtractor.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QFileDialog>
#include <QFile>
#include <QFileInfo>
#include <QMessageBox>
#include <QSettings>
#include <QLocale>

FrfImportDlg::FrfImportDlg(const QString &containerPath, QWidget *parent)
    : QDialog(parent)
    , m_path(containerPath)
{
    setWindowTitle(tr("Import VAG FRF / ODX"));
    setModal(true);
    resize(660, 550);

    QFile f(m_path);
    if (f.open(QIODevice::ReadOnly)) m_container = f.readAll();

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceM);

    auto *intro = UI::makeDialogIntro(windowTitle(), {}, this);
    auto *source = new QWidget(intro);
    auto *sourceRow = new QHBoxLayout(source);
    sourceRow->setContentsMargins(0, 0, 0, 0);
    auto *sourceLabel = UI::makeHelpLabel(tr("Source file"), source);
    auto *sourceName = new QLineEdit(QFileInfo(m_path).fileName(), source);
    sourceName->setReadOnly(true);
    sourceName->setCursorPosition(0);
    sourceLabel->setBuddy(sourceName);
    UI::setFieldHelp(sourceName, m_path);
    sourceRow->addWidget(sourceLabel);
    sourceRow->addWidget(sourceName, 1);
    sourceRow->addWidget(UI::makeHelpLabel(tr("%1 bytes").arg(QLocale().toString(m_container.size())), source));
    intro->layout()->addWidget(source);
    root->addWidget(intro);

    auto *note = UI::makeHelpLabel(tr(
        "Keys are never shipped with romHEX14. For a raw .frf, supply the VW "
        "frf.key (XOR). Encrypted blocks additionally need a 32-byte AES file "
        "(16-byte key followed by 16-byte IV)."));
    auto *keyPanel = new QGroupBox(tr("Key files"));
    auto *panelLayout = new QVBoxLayout(keyPanel);
    panelLayout->setSpacing(Theme::spaceS);
    panelLayout->addWidget(note);
    auto *grid = new QGridLayout();
    grid->setHorizontalSpacing(Theme::spaceS);
    grid->setVerticalSpacing(Theme::spaceS);
    grid->setColumnStretch(1, 1);

    auto addKeyRow = [&](int row, const QString &label, QLineEdit *&edit,
                         void (FrfImportDlg::*slot)()) {
        auto *lbl = new QLabel(label);
        edit = new QLineEdit();
        edit->setReadOnly(true);
        edit->setFont(UI::fixedFont());
        edit->setPlaceholderText(tr("No file selected"));
        connect(edit, &QLineEdit::textChanged, edit, [edit](const QString &path) {
            edit->setToolTip(path);
            edit->setCursorPosition(0);
        });
        lbl->setBuddy(edit);
        auto *btn = new QPushButton(tr("Browse…"));
        connect(btn, &QPushButton::clicked, this, slot);
        grid->addWidget(lbl,  row, 0);
        grid->addWidget(edit, row, 1);
        grid->addWidget(btn,  row, 2);
    };
    addKeyRow(0, tr("frf.key (XOR):"), m_xorKeyEdit, &FrfImportDlg::browseXorKey);
    addKeyRow(1, tr("AES key+IV:"),    m_aesKeyEdit, &FrfImportDlg::browseAesKey);
    panelLayout->addLayout(grid);

    // Restore remembered key paths.
    QSettings s("CT14", "RX14");
    m_xorKeyEdit->setText(s.value("vag/frfKeyPath").toString());
    m_aesKeyEdit->setText(s.value("vag/aesKeyPath").toString());

    auto *btnExtract = UI::makePrimaryButton(tr("Extract"));
    connect(btnExtract, &QPushButton::clicked, this, &FrfImportDlg::runExtract);
    auto *extractRow = new QHBoxLayout();
    extractRow->addStretch();
    extractRow->addWidget(btnExtract);
    panelLayout->addLayout(extractRow);
    root->addWidget(keyPanel);
    auto *resultsCard = UI::makeCard();
    auto *resultsLayout = new QVBoxLayout(resultsCard);
    resultsLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    resultsLayout->setSpacing(Theme::spaceXS);
    resultsLayout->addWidget(UI::makeSectionHeader(tr("Extracted blocks")));
    m_statusLabel = UI::makeHelpLabel(tr("After extracting, select a decoded block to save it or open it as a project."));
    resultsLayout->addWidget(m_statusLabel);

    m_table = new QTableWidget(0, 4);
    const QStringList headers{tr("Block"), tr("Address"), tr("Size"), tr("Status")};
    m_table->setHorizontalHeaderLabels(headers);
    auto *header = m_table->horizontalHeader();
    header->setSectionResizeMode(QHeaderView::Interactive);
    header->setSectionResizeMode(3, QHeaderView::Stretch);
    m_table->setColumnWidth(0, 226);
    m_table->setColumnWidth(1, 113);
    m_table->setColumnWidth(2, 115);
    m_table->setAlternatingRowColors(true);
    Theme::setLocalStyleSheet(m_table, "QTableWidget { alternate-background-color:${uiPanel}; }");
    m_table->horizontalHeaderItem(1)->setToolTip(tr("Hexadecimal location assigned to the block in the ECU."));
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setTextElideMode(Qt::ElideMiddle);
    m_table->verticalHeader()->setDefaultSectionSize(27);
    m_table->verticalHeader()->setVisible(false);
    resultsLayout->addWidget(m_table, 1);
    m_selectionHint = UI::makeHelpLabel(tr("Select a decoded block to enable Save and Open."), resultsCard);
    m_selectionHint->hide();
    resultsLayout->addWidget(m_selectionHint);
    root->addWidget(resultsCard, 1);

    auto *btnRow = new QHBoxLayout();
    m_btnSave = new QPushButton(tr("Save Block…"));
    m_btnOpen = new QPushButton(tr("Open as Project"));
    m_btnSave->setEnabled(false);
    m_btnOpen->setEnabled(false);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, [this] {
        const bool selected = selectedDecodedRow() >= 0;
        m_btnOpen->setEnabled(selected);
        m_btnSave->setEnabled(selected);
        m_selectionHint->setVisible(!selected && m_table->rowCount() > 0);
    });
    connect(m_btnSave, &QPushButton::clicked, this, &FrfImportDlg::saveSelected);
    connect(m_btnOpen, &QPushButton::clicked, this, &FrfImportDlg::openSelected);
    auto *btnClose = new QPushButton(tr("Close"));
    connect(btnClose, &QPushButton::clicked, this, &QDialog::reject);
    btnRow->addWidget(btnClose);
    btnRow->addStretch();
    btnRow->addWidget(m_btnSave);
    btnRow->addWidget(m_btnOpen);
    root->addLayout(btnRow);
}

void FrfImportDlg::browseXorKey()
{
    QString p = QFileDialog::getOpenFileName(this, tr("Select frf.key"), {},
        tr("Key files (*.key *.bin);;All files (*)"));
    if (p.isEmpty()) return;
    m_xorKeyEdit->setText(p);
    QSettings("CT14", "RX14").setValue("vag/frfKeyPath", p);
}

void FrfImportDlg::browseAesKey()
{
    QString p = QFileDialog::getOpenFileName(this, tr("Select AES key+IV file (32 bytes)"), {},
        tr("Key files (*.key *.bin);;All files (*)"));
    if (p.isEmpty()) return;
    m_aesKeyEdit->setText(p);
    QSettings("CT14", "RX14").setValue("vag/aesKeyPath", p);
}

void FrfImportDlg::runExtract()
{
    m_table->setRowCount(0);
    m_rowData.clear();
    m_rowName.clear();
    m_btnOpen->setEnabled(false);
    m_btnSave->setEnabled(false);
    m_selectionHint->hide();

    if (m_container.isEmpty()) {
        m_statusLabel->setText(tr("Could not read the container file."));
        return;
    }

    auto readFile = [](const QString &p) -> QByteArray {
        if (p.isEmpty()) return {};
        QFile f(p);
        return f.open(QIODevice::ReadOnly) ? f.readAll() : QByteArray();
    };

    vag::FrfExtractor::Keys keys;
    keys.xorKey = readFile(m_xorKeyEdit->text());
    const QByteArray aes = readFile(m_aesKeyEdit->text());
    if (aes.size() >= 32) { keys.aesKey = aes.left(16); keys.aesIv = aes.mid(16, 16); }

    const vag::FrfResult res = vag::FrfExtractor::extract(m_container, keys);

    if (!res.ok) {
        m_statusLabel->setText(tr("Extraction failed at stage “%1”: %2")
                                   .arg(res.stage, res.error));
        return;
    }

    int decoded = 0;
    for (const vag::FrfBlock &b : res.blocks) {
        const int row = m_table->rowCount();
        m_table->insertRow(row);
        auto *name = new QTableWidgetItem(b.id);
        name->setToolTip(b.id);
        m_table->setItem(row, 0, name);
        auto *address = new QTableWidgetItem(
            b.address ? QStringLiteral("0x%1").arg(b.address, 0, 16) : QStringLiteral("—"));
        address->setFont(UI::fixedFont());
        address->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 1, address);
        auto *size = new QTableWidgetItem(
            b.decoded ? tr("%1 bytes").arg(b.data.size()) : QStringLiteral("—"));
        size->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
        m_table->setItem(row, 2, size);
        QString status = b.decoded
            ? tr("Decoded%1%2")
                  .arg(b.encrypted ? tr(" · AES") : QString())
                  .arg(b.compressed ? tr(" · LZSS") : QString())
            : (b.needsKey ? tr("Needs AES key") : (b.note.isEmpty() ? tr("Skipped") : b.note));
        auto *statusItem = new QTableWidgetItem(status);
        statusItem->setToolTip(status);
        m_table->setItem(row, 3, statusItem);

        m_rowData.append(b.decoded ? b.data : QByteArray());
        m_rowName.append(b.id.isEmpty() ? QStringLiteral("block%1").arg(row) : b.id);
        if (b.decoded) ++decoded;
    }
    QString summary = tr("%n block(s) found", nullptr, res.blocks.size());
    summary += tr(" · %n decoded", nullptr, decoded);
    if (res.anyNeedsKey)
        summary += tr(" · some blocks need an AES key/IV");
    m_statusLabel->setText(summary);

    // Auto-select the primary (largest) decoded block.
    const int primary = res.primaryBlockIndex();
    if (primary >= 0) m_table->selectRow(primary);
    else m_selectionHint->setVisible(m_table->rowCount() > 0);
}

int FrfImportDlg::selectedDecodedRow() const
{
    const auto sel = m_table->selectionModel()->selectedRows();
    if (sel.isEmpty()) return -1;
    const int r = sel.first().row();
    if (r < 0 || r >= m_rowData.size() || m_rowData[r].isEmpty()) return -1;
    return r;
}

void FrfImportDlg::openSelected()
{
    const int r = selectedDecodedRow();
    if (r < 0) return;
    const QString base = QFileInfo(m_path).completeBaseName() + "_" + m_rowName[r];
    emit openRomRequested(m_rowData[r], base);
    accept();
}

void FrfImportDlg::saveSelected()
{
    const int r = selectedDecodedRow();
    if (r < 0) return;
    const QString suggested = QFileInfo(m_path).completeBaseName() + "_" + m_rowName[r] + ".bin";
    QString p = QFileDialog::getSaveFileName(this, tr("Save Block"), suggested,
        tr("ROM files (*.bin);;All files (*)"));
    if (p.isEmpty()) return;
    QFile f(p);
    if (f.open(QIODevice::WriteOnly)) {
        f.write(m_rowData[r]);
        m_statusLabel->setText(tr("Saved %1 bytes to %2").arg(m_rowData[r].size()).arg(p));
    } else {
        QMessageBox::warning(this, tr("Save Block"), tr("Could not write the file."));
    }
}
