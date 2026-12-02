/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "newprojectdialog.h"
#include "appconstants.h"
#include "uiwidgets.h"
#include "vehicledb.h"
#include <QVBoxLayout>
#include <QRegularExpression>
#include <QDate>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QScrollArea>
#include <QGroupBox>
#include <QLabel>
#include <QFile>
#include <QFileDialog>
#include <QDialogButtonBox>
#include <QFileInfo>
#include <QCompleter>
#include <QSettings>
#include <QCloseEvent>

NewProjectDialog::NewProjectDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("New Project"));
    setMinimumSize(580, 480);
    resize(740, 620);
    setStyleSheet("QScrollArea { border:none; }");

    auto &vdb = VehicleDatabase::instance();

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    root->addWidget(UI::makeDialogIntro(
        tr("New Project"), tr("Start with a ROM file, then add any vehicle details you know."), this));

    auto *content = new QWidget;
    auto *body = new QVBoxLayout(content);
    body->setContentsMargins(20, 12, 20, 16);
    body->setSpacing(14);

    auto *fileBox = UI::makeCard(content);
    auto *fileLayout = new QVBoxLayout(fileBox);
    fileLayout->setContentsMargins(14, 12, 14, 12);
    fileLayout->setSpacing(8);
    fileLayout->addWidget(UI::makeSectionHeader(tr("ROM File"), fileBox));

    auto *fileLay = new QHBoxLayout();
    m_romPath = new QLineEdit();
    m_romPath->setObjectName(QStringLiteral("newProjectRomPath"));
    m_romPath->setAccessibleName(tr("ROM File"));
    m_romPath->setPlaceholderText(tr("Select ROM binary file…"));
    m_romPath->setReadOnly(true);
    UI::setFieldHelp(m_romPath, tr("Select the file read from the ECU (vehicle electronic control unit) to start a project."));
    auto *btnBrowse = UI::makeSecondaryButton(tr("Browse…"), fileBox);
    fileLay->addWidget(m_romPath, 1);
    fileLay->addWidget(btnBrowse);
    fileLayout->addLayout(fileLay);
    fileLayout->addWidget(UI::makeHelpLabel(
        tr("RX14 can fill in ECU details it recognizes in the file."), fileBox));
    body->addWidget(fileBox);

    auto *vehicleBox = new QGroupBox(tr("Vehicle"), content);
    auto *ecuBox = new QGroupBox(tr("ECU and engine"), content);
    const auto makeDetailsForm = [](QWidget *group) {
        auto *form = new QFormLayout(group);
        form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        form->setRowWrapPolicy(QFormLayout::WrapLongRows);
        form->setSpacing(9);
        return form;
    };
    auto *vehicleForm = makeDetailsForm(vehicleBox);
    auto *ecuForm = makeDetailsForm(ecuBox);

    // Brand — populated from VehicleDatabase
    m_brand = new QComboBox();
    m_brand->setEditable(true);
    m_brand->addItem(QString());               // empty first item
    m_brand->addItems(vdb.brands());
    m_brand->lineEdit()->setPlaceholderText(tr("Select or type brand…"));
    setupCompleter(m_brand);

    // Model — cascaded from brand selection
    m_model = new QComboBox();
    m_model->setEditable(true);
    m_model->lineEdit()->setPlaceholderText(tr("e.g.  911 Turbo S,  Golf R,  M3 Competition"));
    setupCompleter(m_model);

    // Engine — cascaded from brand + model
    m_engine = new QComboBox();
    m_engine->setEditable(true);
    m_engine->lineEdit()->setPlaceholderText(tr("e.g.  2.0 TDI,  3.0 V6 TFSI"));
    setupCompleter(m_engine);

    // ECU Type — flat list of all known ECUs
    m_ecuType = new QComboBox();
    m_ecuType->setEditable(true);
    m_ecuType->addItem(QString());
    m_ecuType->addItems(vdb.ecuNamesFlat());
    m_ecuType->lineEdit()->setPlaceholderText(tr("e.g. Bosch MED17"));
    setupCompleter(m_ecuType);
    UI::setFieldHelp(m_ecuType, tr("ECU model or family, such as Bosch MED17."));

    // ECU Software Number
    m_swNumber = new QLineEdit();
    m_swNumber->setPlaceholderText(tr("e.g. 06E906023A, 0261S04567"));
    UI::setFieldHelp(m_swNumber, tr("SW Number identifies the software read from the ECU."));

    // Transmission — cascaded from brand
    m_transmission = new QComboBox();
    m_transmission->setEditable(true);
    m_transmission->lineEdit()->setPlaceholderText(tr("e.g.  6-speed manual,  DSG 7,  ZF 8HP"));
    setupCompleter(m_transmission);

    m_displacement = new QLineEdit();
    m_displacement->setPlaceholderText(tr("e.g.  3.8L,  2000cc,  1984cc"));

    m_year = new QSpinBox();
    m_year->setRange(0, 2035);
    m_year->setValue(QDate::currentDate().year());
    m_year->setSpecialValueText("—");
    m_year->setMinimum(0);

    m_notes = new QPlainTextEdit();
    m_notes->setPlaceholderText(tr("Optional notes (tune purpose, owner, mods…)"));
    m_notes->setMaximumHeight(64);
    vehicleForm->addRow(tr("Brand:"), m_brand);
    vehicleForm->addRow(tr("Model:"), m_model);
    vehicleForm->addRow(tr("Transmission:"), m_transmission);
    vehicleForm->addRow(tr("Year:"), m_year);
    ecuForm->addRow(tr("ECU Type:"), m_ecuType);
    ecuForm->addRow(tr("SW Number:"), m_swNumber);
    ecuForm->addRow(tr("Engine:"), m_engine);
    ecuForm->addRow(tr("Displacement:"), m_displacement);

    auto *details = new QHBoxLayout;
    details->setSpacing(12);
    details->addWidget(vehicleBox, 1);
    details->addWidget(ecuBox, 1);
    body->addLayout(details);
    body->addWidget(UI::makeFormField(tr("Notes:"), m_notes));
    body->addStretch();

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setWidget(content);
    root->addWidget(scroll, 1);

    // ── Buttons ───────────────────────────────────────────────────────
    auto *btns = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    m_btnOk = btns->button(QDialogButtonBox::Ok);
    m_btnOk->setText(tr("Create Project"));
    m_btnOk->setEnabled(false);
    auto *footer = new QHBoxLayout;
    footer->setContentsMargins(20, 10, 20, 14);
    auto *requirement = UI::makeHelpLabel(tr("Choose a ROM file to enable Create Project."), this);
    requirement->setObjectName(QStringLiteral("newProjectRequiredHint"));
    footer->addWidget(requirement, 1);
    footer->addWidget(btns);
    root->addLayout(footer);

    // ── Connections ───────────────────────────────────────────────────
    connect(btnBrowse, &QPushButton::clicked, this, &NewProjectDialog::browseROM);
    connect(m_romPath, &QLineEdit::textChanged, this, [this, requirement](const QString &path) {
        requirement->setVisible(path.isEmpty());
        m_romPath->setCursorPosition(0);
        m_romPath->setToolTip(path.isEmpty() ? m_romPath->accessibleDescription()
            : QStringLiteral("<qt>%1</qt>").arg(path.toHtmlEscaped()));
    });
    connect(btns, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);

    connect(m_brand, &QComboBox::currentTextChanged,
            this, &NewProjectDialog::onBrandChanged);
    connect(m_model, &QComboBox::currentTextChanged,
            this, &NewProjectDialog::onModelChanged);

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/NewProjectDialog").toByteArray());
}

void NewProjectDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/NewProjectDialog", saveGeometry());
    QDialog::closeEvent(event);
}

// ── Cascade: brand changed → refresh model, engine, transmission ─────
void NewProjectDialog::onBrandChanged(const QString &brand)
{
    auto &vdb = VehicleDatabase::instance();
    const QString trimmed = brand.trimmed();

    // Refresh model combo
    const QString prevModel = m_model->currentText();
    m_model->blockSignals(true);
    m_model->clear();
    m_model->addItem(QString());
    m_model->addItems(vdb.models(trimmed));
    m_model->setCurrentText(prevModel);
    m_model->blockSignals(false);
    setupCompleter(m_model);

    // Refresh transmission combo
    const QString prevTrans = m_transmission->currentText();
    m_transmission->blockSignals(true);
    m_transmission->clear();
    m_transmission->addItem(QString());
    m_transmission->addItems(vdb.gearboxes(trimmed));
    m_transmission->setCurrentText(prevTrans);
    m_transmission->blockSignals(false);
    setupCompleter(m_transmission);

    // Also refresh engine for current model
    onModelChanged(m_model->currentText());
}

// ── Cascade: model changed → refresh engine ──────────────────────────
void NewProjectDialog::onModelChanged(const QString &model)
{
    auto &vdb = VehicleDatabase::instance();
    const QString brand = m_brand->currentText().trimmed();
    const QString trimmed = model.trimmed();

    const QString prevEngine = m_engine->currentText();
    m_engine->blockSignals(true);
    m_engine->clear();
    m_engine->addItem(QString());
    m_engine->addItems(vdb.engines(brand, trimmed));
    m_engine->setCurrentText(prevEngine);
    m_engine->blockSignals(false);
    setupCompleter(m_engine);
}

// ── Helper: attach a case-insensitive contains-mode completer ────────
void NewProjectDialog::setupCompleter(QComboBox *combo)
{
    auto *completer = new QCompleter(combo->model(), combo);
    completer->setCaseSensitivity(Qt::CaseInsensitive);
    completer->setFilterMode(Qt::MatchContains);
    completer->setCompletionMode(QCompleter::PopupCompletion);
    combo->setCompleter(completer);
}

// ── Browse ROM ───────────────────────────────────────────────────────
void NewProjectDialog::browseROM()
{
    QString path = QFileDialog::getOpenFileName(this, tr("Select ROM File"), {},
        tr("ROM Files (*.bin *.rom *.hex *.dat *.ori *.mod *.full *.mpc);;All Files (*)"));
    if (path.isEmpty()) return;
    m_romPath->setText(path);
    m_btnOk->setEnabled(true);

    if (m_model->currentText().isEmpty()) {
        QString base = QFileInfo(path).baseName();
        base.remove(QRegularExpression(R"(_?(ori|stock|mod|original|backup|bak)$)",
                                       QRegularExpression::CaseInsensitiveOption));
        m_model->setCurrentText(base);
    }

    // ── Auto-detect ECU type and SW number from ROM data ─────────────
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly))
        return;
    const QByteArray romData = f.readAll();
    f.close();

    // Auto-detect ECU type
    if (m_ecuType->currentText().isEmpty()) {
        const QString ecu = VehicleDatabase::instance().detectEcuFromRom(romData);
        if (!ecu.isEmpty())
            m_ecuType->setCurrentText(ecu);
    }

    // Auto-detect SW number — scan first 64 KB for common patterns
    if (m_swNumber->text().isEmpty()) {
        const int scanLen = qMin(romData.size(), 65536);
        const QString header = QString::fromLatin1(romData.constData(), scanLen);

        // Look near known markers: "SW:", "HW:", "Cal:", "EPK"
        static const QRegularExpression markerRe(
            R"((?:SW|HW|Cal|EPK)[:\s]*(\d{3}[A-Z]\d{5,6}|\d{10}|\w{3}-\w{3}-\w{3}-\w{2}))",
            QRegularExpression::CaseInsensitiveOption);
        QRegularExpressionMatch m = markerRe.match(header);
        if (m.hasMatch()) {
            m_swNumber->setText(m.captured(1));
        } else {
            // Fallback: Bosch-style part numbers (e.g. 06E906023A, 0261S04567)
            static const QRegularExpression boschRe(
                R"(\b(\d{3}[A-Z]\d{5,6})\b)");
            QRegularExpressionMatch bm = boschRe.match(header);
            if (bm.hasMatch())
                m_swNumber->setText(bm.captured(1));
        }
    }
}

QString NewProjectDialog::romPath() const { return m_romPath->text(); }

void NewProjectDialog::applyTo(Project *project) const
{
    project->brand        = m_brand->currentText().trimmed();
    project->model        = m_model->currentText().trimmed();
    project->ecuType      = m_ecuType->currentText().trimmed();
    project->ecuSwNumber  = m_swNumber->text().trimmed();
    project->displacement = m_displacement->text().trimmed();
    project->year         = m_year->value();
    project->notes        = m_notes->toPlainText().trimmed();
    project->transmission = m_transmission->currentText().trimmed();

    // Store engine info if the user typed/selected one
    const QString eng = m_engine->currentText().trimmed();
    if (!eng.isEmpty())
        project->engineType = eng;

    QString n = project->brand;
    if (!project->model.isEmpty())
        n += (n.isEmpty() ? "" : " ") + project->model;
    project->name = n.isEmpty() ? QFileInfo(m_romPath->text()).baseName() : n;
}
