/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "createmapdlg.h"
#include "uiwidgets.h"
#include "appconstants.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QListWidget>
#include <QSettings>
#include <QCloseEvent>

CreateMapDlg::CreateMapDlg(uint32_t startAddress, int selectionLength,
                           int cellSize, QWidget *parent)
    : QDialog(parent)
    , m_startAddress(startAddress)
    , m_selectionLength(selectionLength)
{
    setWindowTitle(tr("Create Map"));
    setMinimumSize(540, 420);
    resize(680, 480);

    auto *lay = new QVBoxLayout(this);
    lay->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    lay->setSpacing(Theme::spaceM);
    lay->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("A calibration map gives a block of ROM data a name and a table shape. Use a template to fill its dimensions.")));
    auto *content = new QHBoxLayout();
    content->setSpacing(Theme::spaceS);

    // ── Preset templates ────────────────────────────────────────────
    auto *presetGroup = new QGroupBox(tr("Map templates"));
    auto *presetLay = new QVBoxLayout(presetGroup);
    presetLay->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    auto *presetList = new QListWidget();
    presetList->setMinimumWidth(132);
    Theme::setLocalStyleSheet(presetList,
        "QListWidget::item { min-height:25px; padding:2px 6px; }");

    struct Preset { QString label; int cols; int rows; };
    QVector<Preset> presets = {
        {tr("1D: %1×1 (curve)").arg(selectionLength / cellSize), selectionLength / cellSize, 1},
        {tr("User 1: 10×10"), 10, 10},
        {tr("User 2: 16×16"), 16, 16},
        {tr("User 3: 20×20"), 20, 20},
        {tr("User 4: 8×8"),   8,  8},
        {tr("User 5: 12×12"), 12, 12},
    };
    for (const auto &p : presets)
        presetList->addItem(p.label);

    presetLay->addWidget(presetList);
    content->addWidget(presetGroup, 1);

    // ── Map properties ──────────────────────────────────────────────
    auto *fields = new QGroupBox(tr("Map layout"));
    auto *grid = new QGridLayout(fields);
    grid->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    grid->setVerticalSpacing(Theme::spaceS);
    grid->setHorizontalSpacing(Theme::spaceM);
    grid->setColumnStretch(1, 1);
    int row = 0;
    const auto fieldLabel = [](const QString &name, QWidget *field) {
        auto *label = new QLabel(name);
        label->setBuddy(field);
        return label;
    };

    // Name
    m_nameEdit = new QLineEdit();
    m_nameEdit->setPlaceholderText(tr("e.g. KFMIOP_Torque_Request"));
    UI::setFieldHelp(m_nameEdit, tr("Use a name you can find later. Leaving it empty uses the starting address in the name."));
    grid->addWidget(fieldLabel(tr("Name:"), m_nameEdit), row, 0);
    grid->addWidget(m_nameEdit, row, 1);
    row++;

    // Start address
    m_addrEdit = new QLineEdit(QString("%1").arg(startAddress, 0, 16).toUpper());
    m_addrEdit->setFont(UI::fixedFont());
    UI::setFieldHelp(m_addrEdit, tr("Hexadecimal position of the first value in the ROM file."));
    grid->addWidget(fieldLabel(tr("Start address:"), m_addrEdit), row, 0);
    grid->addWidget(m_addrEdit, row, 1);
    row++;

    // Columns x Rows
    auto *dimRow = new QHBoxLayout();
    m_colsSpin = new QSpinBox();
    m_colsSpin->setRange(1, 9999);
    m_colsSpin->setValue(16);
    m_rowsSpin = new QSpinBox();
    m_rowsSpin->setRange(1, 9999);
    m_rowsSpin->setValue(qMax(1, selectionLength / (16 * cellSize)));
    m_colsSpin->setAccessibleName(tr("Columns"));
    m_rowsSpin->setAccessibleName(tr("Rows"));
    m_colsSpin->setFont(UI::fixedFont());
    m_rowsSpin->setFont(UI::fixedFont());
    dimRow->addWidget(m_colsSpin, 1);
    dimRow->addWidget(new QLabel("×"));
    dimRow->addWidget(m_rowsSpin, 1);
    grid->addWidget(fieldLabel(tr("Columns × Rows:"), m_colsSpin), row, 0);
    grid->addLayout(dimRow, row, 1);
    row++;

    // Cell size
    m_cellSizeCombo = new QComboBox();
    m_cellSizeCombo->addItem(tr("8-bit (1 byte)"), 1);
    m_cellSizeCombo->addItem(tr("16-bit (2 bytes)"), 2);
    m_cellSizeCombo->addItem(tr("32-bit (4 bytes)"), 4);
    m_cellSizeCombo->setCurrentIndex(cellSize == 1 ? 0 : cellSize == 4 ? 2 : 1);
    UI::setFieldHelp(m_cellSizeCombo, tr("Choose how many bytes make up a single value."));
    grid->addWidget(fieldLabel(tr("Cell size:"), m_cellSizeCombo), row, 0);
    grid->addWidget(m_cellSizeCombo, row, 1);
    row++;

    // Data type
    m_dataTypeCombo = new QComboBox();
    m_dataTypeCombo->addItem(tr("Unsigned"));
    m_dataTypeCombo->addItem(tr("Signed"));
    UI::setFieldHelp(m_dataTypeCombo, tr("Signed values can be negative. Unsigned values start at zero."));
    grid->addWidget(fieldLabel(tr("Data type:"), m_dataTypeCombo), row, 0);
    grid->addWidget(m_dataTypeCombo, row, 1);
    row++;



    // ── Preview ─────────────────────────────────────────────────────
    grid->setRowStretch(row, 1);
    content->addWidget(fields, 2);
    lay->addLayout(content, 1);

    auto *preview = UI::makeCard();
    auto *previewLayout = new QVBoxLayout(preview);
    previewLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    m_previewLabel = new QLabel();
    m_previewLabel->setProperty("dialogRole", "help");
    m_previewLabel->setWordWrap(true);
    previewLayout->addWidget(m_previewLabel);
    lay->addWidget(preview);

    // ── Buttons ─────────────────────────────────────────────────────
    auto *btnRow = new QHBoxLayout();
    auto *okBtn = UI::makePrimaryButton(tr("Create Map"));
    okBtn->setDefault(true);
    auto *cancelBtn = new QPushButton(tr("Cancel"));
    btnRow->addStretch();
    btnRow->addWidget(cancelBtn);
    btnRow->addWidget(okBtn);
    lay->addLayout(btnRow);

    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    // ── Connect signals ─────────────────────────────────────────────
    connect(m_colsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { updatePreview(); });
    connect(m_rowsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [this](int) { updatePreview(); });
    connect(m_cellSizeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) { updatePreview(); });

    connect(presetList, &QListWidget::currentRowChanged, this, [this, presets](int idx) {
        if (idx >= 0 && idx < presets.size()) {
            m_colsSpin->setValue(presets[idx].cols);
            m_rowsSpin->setValue(presets[idx].rows);
        }
    });

    updatePreview();

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/CreateMapDlg").toByteArray());
}

void CreateMapDlg::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/CreateMapDlg", saveGeometry());
    QDialog::closeEvent(event);
}

void CreateMapDlg::updatePreview()
{
    int cs = m_cellSizeCombo->currentData().toInt();
    int cols = m_colsSpin->value();
    int rows = m_rowsSpin->value();
    int totalBytes = cols * rows * cs;

    QString info = tr("Total: %1 cells = %2 bytes").arg(cols * rows).arg(totalBytes);
    if (m_selectionLength > 0) {
        double pct = (double)totalBytes / m_selectionLength * 100.0;
        info += tr("  |  Selection: %1 bytes (%2%)")
            .arg(m_selectionLength)
            .arg(pct, 0, 'f', 0);
    }
    m_previewLabel->setText(info);
}

MapInfo CreateMapDlg::resultMap() const
{
    MapInfo m;
    m.name = m_nameEdit->text().trimmed();
    if (m.name.isEmpty())
        m.name = QString("UserMap_0x%1").arg(m_startAddress, 0, 16).toUpper();

    bool ok;
    m.rawAddress = m_addrEdit->text().toUInt(&ok, 16);
    m.address = m.rawAddress;

    int cs = m_cellSizeCombo->currentData().toInt();
    m.dataSize = cs;
    m.dataSigned = (m_dataTypeCombo->currentIndex() == 1);

    m.dimensions.x = m_colsSpin->value();
    m.dimensions.y = m_rowsSpin->value();

    m.length = m.dimensions.x * m.dimensions.y * cs;

    if (m.dimensions.y <= 1)
        m.type = "CURVE";
    else
        m.type = "MAP";

    m.linkConfidence = 100; // user-created

    return m;
}
