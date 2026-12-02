/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "valuesearchdlg.h"
#include "uiwidgets.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QCheckBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <cmath>
#include <cstring>

ValueSearchDlg::ValueSearchDlg(const QByteArray &rom, ByteOrder defaultOrder, QWidget *parent)
    : QDialog(parent)
    , m_rom(rom)
{
    setWindowTitle(tr("Find Value in ROM"));
    resize(840, 600);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceM);
    root->addWidget(UI::makeDialogIntro(windowTitle(),
        tr("Search is read-only. Open a match to see where the value is stored in the ROM.")));

    auto *body = new QHBoxLayout();
    body->setSpacing(Theme::spaceM);
    auto *criteria = new QGroupBox(tr("Search criteria"));
    auto *criteriaLayout = new QVBoxLayout(criteria);
    criteriaLayout->setSpacing(Theme::spaceS);
    auto *grid = new QGridLayout();
    grid->setHorizontalSpacing(Theme::spaceS);
    grid->setVerticalSpacing(Theme::spaceXS);
    grid->setColumnStretch(1, 1);
    int r = 0;

    auto label = [](const QString &text, QWidget *field) {
        auto *caption = new QLabel(text);
        caption->setBuddy(field);
        field->setAccessibleName(text.endsWith(u':') || text.endsWith(u'：') ? text.chopped(1) : text);
        return caption;
    };

    m_valueEdit = new QLineEdit();
    m_valueEdit->setFont(UI::fixedFont());
    m_valueEdit->setPlaceholderText(tr("e.g. 6500 or 12.5"));
    grid->addWidget(label(tr("Target value:"), m_valueEdit), r, 0);
    grid->addWidget(m_valueEdit,           r, 1); ++r;

    grid->addWidget(UI::makeSectionHeader(tr("ROM encoding")), r++, 0, 1, 2);
    m_typeCombo = new QComboBox();
    m_typeCombo->addItem(tr("8-bit"),  1);
    m_typeCombo->addItem(tr("16-bit"), 2);
    m_typeCombo->addItem(tr("32-bit"), 4);
    m_typeCombo->addItem(tr("Float 32"), 5);   // 5 = float sentinel
    m_typeCombo->setCurrentIndex(1);
    UI::setFieldHelp(m_typeCombo, tr("Choose how many bytes form a value, or select Float 32 for decimal numbers stored as floating point."));
    grid->addWidget(label(tr("Data type:"), m_typeCombo), r, 0);
    grid->addWidget(m_typeCombo,             r, 1); ++r;

    m_orderCombo = new QComboBox();
    m_orderCombo->addItem(tr("Big Endian"),    int(ByteOrder::BigEndian));
    m_orderCombo->addItem(tr("Little Endian"), int(ByteOrder::LittleEndian));
    m_orderCombo->setCurrentIndex(defaultOrder == ByteOrder::LittleEndian ? 1 : 0);
    UI::setFieldHelp(m_orderCombo, tr("Big endian reads the high byte first. Little endian reads the low byte first."));
    grid->addWidget(label(tr("Byte order:"), m_orderCombo), r, 0);
    grid->addWidget(m_orderCombo,             r, 1); ++r;

    m_signedChk = new QCheckBox(tr("Signed"));
    UI::setFieldHelp(m_signedChk, tr("For integer data, allow stored values to represent negative numbers."));
    m_alignedChk = new QCheckBox(tr("Aligned only"));
    m_alignedChk->setChecked(true);
    UI::setFieldHelp(m_alignedChk, tr("For a 2-byte value, search addresses 0, 2, 4 and so on. Clear the box to test every address."));
    auto *encodingOptions = new QHBoxLayout();
    encodingOptions->addWidget(m_signedChk);
    encodingOptions->addWidget(m_alignedChk);
    encodingOptions->addStretch(1);
    grid->addLayout(encodingOptions, r++, 0, 1, 2);

    m_tolSpin = new QDoubleSpinBox();
    m_tolSpin->setRange(0.0, 1e9);
    m_tolSpin->setDecimals(3);
    m_tolSpin->setValue(0.0);
    UI::setFieldHelp(m_tolSpin, tr("A tolerance of 2 includes values up to 2 units above or below your target."));
    grid->addWidget(label(tr("Tolerance ±:"), m_tolSpin), r, 0);
    grid->addWidget(m_tolSpin,                 r, 1); ++r;

    grid->addWidget(UI::makeSectionHeader(tr("Scale to physical values")), r++, 0, 1, 2);
    m_factorSpin = new QDoubleSpinBox();
    m_factorSpin->setRange(-1e9, 1e9);
    m_factorSpin->setDecimals(6);
    m_factorSpin->setValue(1.0);
    UI::setFieldHelp(m_factorSpin, tr("Multiply the value read from the ROM by this factor before comparing it."));
    m_offsetSpin = new QDoubleSpinBox();
    m_offsetSpin->setRange(-1e9, 1e9);
    m_offsetSpin->setDecimals(6);
    m_offsetSpin->setValue(0.0);
    UI::setFieldHelp(m_offsetSpin, tr("Add this number after applying the factor. It adjusts the compared value."));
    grid->addWidget(label(tr("Scale factor:"), m_factorSpin), r, 0);
    grid->addWidget(m_factorSpin,               r, 1); ++r;
    grid->addWidget(label(tr("Value offset:"), m_offsetSpin), r, 0);
    grid->addWidget(m_offsetSpin,               r, 1);

    criteriaLayout->addLayout(grid);

    auto *hint = UI::makeHelpLabel(tr(
        "Compared value = decoded value × factor + offset. Keep factor 1 and offset 0 to compare the decoded value as read."));
    criteriaLayout->addWidget(hint);

    auto *btnSearch = UI::makePrimaryButton(tr("Search"));
    connect(btnSearch, &QPushButton::clicked, this, &ValueSearchDlg::runSearch);
    connect(m_valueEdit, &QLineEdit::returnPressed, this, &ValueSearchDlg::runSearch);
    auto *searchRow = new QHBoxLayout();
    searchRow->addStretch();
    searchRow->addWidget(btnSearch);
    criteriaLayout->addLayout(searchRow);
    criteriaLayout->addStretch(1);
    body->addWidget(criteria, 2);

    auto *results = UI::makeCard();
    auto *resultsLayout = new QVBoxLayout(results);
    resultsLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    resultsLayout->setSpacing(Theme::spaceS);
    resultsLayout->addWidget(UI::makeSectionHeader(tr("Matching addresses")));
    m_statusLabel = UI::makeHelpLabel(tr("Enter a target and choose Search. Double-click a result to open its address."));
    m_statusLabel->setObjectName(QStringLiteral("valueSearchStatus"));
    resultsLayout->addWidget(m_statusLabel);

    m_table = new QTableWidget(0, 3);
    m_table->setAccessibleName(tr("Matching addresses"));
    m_table->setHorizontalHeaderLabels({tr("Address"), tr("Raw"), tr("Physical")});
    m_table->horizontalHeaderItem(0)->setToolTip(tr("Hexadecimal position of the matching value in the ROM."));
    m_table->horizontalHeaderItem(1)->setToolTip(tr("Value before applying factor and offset. Floating-point raw values show the stored hexadecimal bits."));
    m_table->horizontalHeaderItem(2)->setToolTip(tr("Value after applying the factor and offset. This is the value compared with your target."));
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->setAlternatingRowColors(true);
    Theme::setLocalStyleSheet(m_table, "QTableWidget { alternate-background-color:${uiPanel}; }");
    m_table->verticalHeader()->setDefaultSectionSize(28);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->verticalHeader()->setVisible(false);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int, int) { goToSelected(); });
    resultsLayout->addWidget(m_table, 1);
    body->addWidget(results, 3);
    root->addLayout(body, 1);

    auto *btnRow = new QHBoxLayout();
    auto *btnClose = new QPushButton(tr("Close"));
    connect(btnClose, &QPushButton::clicked, this, &QDialog::close);
    auto *btnMap = new QPushButton(tr("Create Map Here"));
    btnMap->setObjectName(QStringLiteral("valueSearchCreateMap"));
    UI::setFieldHelp(btnMap, tr("Open the new map dialog at the selected ROM address."));
    connect(btnMap, &QPushButton::clicked, this, &ValueSearchDlg::createMapAtSelected);
    auto *btnGo = new QPushButton(tr("Go To Address"));
    btnGo->setObjectName(QStringLiteral("valueSearchGo"));
    UI::setFieldHelp(btnGo, tr("Move the workspace cursor to the selected ROM address."));
    connect(btnGo, &QPushButton::clicked, this, &ValueSearchDlg::goToSelected);
    const auto updateResultActions = [this, btnMap, btnGo] {
        const bool hasSelection = selectedAddressRow() >= 0;
        btnMap->setEnabled(hasSelection);
        btnGo->setEnabled(hasSelection);
    };
    connect(m_table->selectionModel(), &QItemSelectionModel::selectionChanged, this, updateResultActions);
    updateResultActions();
    btnRow->addWidget(btnClose);
    btnRow->addStretch();
    btnRow->addWidget(btnMap);
    btnRow->addWidget(btnGo);
    root->addLayout(btnRow);
}

void ValueSearchDlg::runSearch()
{
    m_table->setRowCount(0);
    m_rowAddr.clear();

    bool ok = false;
    const double target = m_valueEdit->text().trimmed().toDouble(&ok);
    if (!ok || !std::isfinite(target)) {
        m_statusLabel->setText(tr("Enter a decimal number for the target, such as 6500 or 12.5."));
        m_valueEdit->setFocus();
        m_valueEdit->selectAll();
        return;
    }

    const int typeSel = m_typeCombo->currentData().toInt();
    const bool isFloat = (typeSel == 5);
    const int cellSize = isFloat ? 4 : typeSel;
    const ByteOrder bo = ByteOrder(m_orderCombo->currentData().toInt());
    const bool isSigned = m_signedChk->isChecked();
    const int step = m_alignedChk->isChecked() ? cellSize : 1;
    const double tol = m_tolSpin->value();
    const double factor = m_factorSpin->value();
    const double offset = m_offsetSpin->value();

    const auto *raw = reinterpret_cast<const uint8_t*>(m_rom.constData());
    const int len = m_rom.size();
    const int last = len - cellSize;

    const int kMaxResults = 10000;
    int found = 0, shown = 0;

    for (int off = 0; off <= last; off += step) {
        double phys;
        if (isFloat) {
            uint32_t bits = readRomValue(raw, len, uint32_t(off), 4, bo);
            float fv; std::memcpy(&fv, &bits, 4);
            if (!std::isfinite(fv)) continue;
            phys = double(fv) * factor + offset;
        } else {
            double rv = readRomValueAsDouble(raw, len, uint32_t(off), cellSize, bo, isSigned);
            phys = rv * factor + offset;
        }
        if (std::fabs(phys - target) <= tol) {
            ++found;
            if (shown < kMaxResults) {
                const int row = m_table->rowCount();
                m_table->insertRow(row);
                m_table->setItem(row, 0, new QTableWidgetItem(
                    QStringLiteral("0x%1").arg(uint32_t(off), 0, 16).toUpper()));
                uint32_t rawv = readRomValue(raw, len, uint32_t(off), cellSize, bo);
                m_table->setItem(row, 1, new QTableWidgetItem(
                    isFloat ? QStringLiteral("0x%1").arg(rawv, 0, 16)
                            : QString::number(readRomValueAsDouble(raw, len, uint32_t(off), cellSize, bo, isSigned), 'g', 8)));
                m_table->setItem(row, 2, new QTableWidgetItem(QString::number(phys, 'g', 8)));
                for (int column = 0; column < 3; ++column) {
                    auto *item = m_table->item(row, column);
                    item->setFont(UI::fixedFont());
                    item->setTextAlignment(Qt::AlignVCenter | (column == 0 ? Qt::AlignLeft : Qt::AlignRight));
                }
                m_rowAddr.append(uint32_t(off));
                ++shown;
            }
        }
    }

    m_table->resizeColumnsToContents();
    m_table->horizontalHeader()->setStretchLastSection(true);
    if (found == 0) {
        m_statusLabel->setText(tr("No matches. Check the bit width and byte order, or try a larger tolerance."));
        return;
    }
    QString msg = tr("%n match(es)", nullptr, found);
    if (found > shown) msg += tr(" — showing first %1").arg(shown);
    m_statusLabel->setText(msg);
    if (shown > 0) m_table->selectRow(0);
}

int ValueSearchDlg::selectedAddressRow() const
{
    const auto sel = m_table->selectionModel()->selectedRows();
    if (sel.isEmpty()) return -1;
    const int r = sel.first().row();
    return (r >= 0 && r < m_rowAddr.size()) ? r : -1;
}

void ValueSearchDlg::goToSelected()
{
    const int r = selectedAddressRow();
    if (r < 0) return;
    emit goToAddressRequested(m_rowAddr[r]);
}

void ValueSearchDlg::createMapAtSelected()
{
    const int r = selectedAddressRow();
    if (r < 0) return;
    const int typeSel = m_typeCombo->currentData().toInt();
    const int cellSize = (typeSel == 5) ? 4 : typeSel;
    emit createMapRequested(m_rowAddr[r], cellSize);
}
