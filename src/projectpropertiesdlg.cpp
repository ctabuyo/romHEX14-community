/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "projectpropertiesdlg.h"
#include "appconstants.h"
#include "uiwidgets.h"
#include "vehicledb.h"
#include "io/ols/EcuAutoDetect.h"
#include <QCompleter>
#include <QMessageBox>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QLabel>
#include <QTabWidget>
#include <QPushButton>
#include <QDateTime>
#include <QFileInfo>
#include <QSettings>
#include <QCloseEvent>

QLineEdit *ProjectPropertiesDialog::field(const QString &placeholder)
{
    auto *e = new QLineEdit();
    if (!placeholder.isEmpty()) e->setPlaceholderText(placeholder);
    return e;
}

QWidget *ProjectPropertiesDialog::buildSection(const QString &label, QWidget *content)
{
    auto *section = UI::makeCard();
    auto *layout = new QVBoxLayout(section);
    layout->setContentsMargins(14, 12, 14, 14);
    layout->setSpacing(10);
    auto *header = new QHBoxLayout;
    header->setSpacing(8);
    auto *accent = new QFrame(section);
    accent->setObjectName("projectSectionAccent");
    accent->setFixedSize(3, 15);
    Theme::setLocalStyleSheet(accent, "#projectSectionAccent { background:${uiAccentInk}; border-radius:1px; }");
    header->addWidget(accent, 0, Qt::AlignVCenter);
    header->addWidget(UI::makeSectionHeader(label, section), 1);
    layout->addLayout(header);
    auto *divider = new QFrame(section);
    divider->setObjectName("projectSectionDivider");
    divider->setFixedHeight(1);
    Theme::setLocalStyleSheet(divider, "#projectSectionDivider { background:${uiBorder}; }");
    layout->addWidget(divider);
    content->setObjectName("projectSectionFields");
    layout->addWidget(content, 1);
    return section;
}

static QFormLayout *makeForm()
{
    auto *fl = new QFormLayout();
    fl->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    fl->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    fl->setRowWrapPolicy(QFormLayout::WrapLongRows);
    fl->setHorizontalSpacing(10);
    fl->setVerticalSpacing(5);
    fl->setContentsMargins(0, 0, 0, 0);
    return fl;
}

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────

ProjectPropertiesDialog::ProjectPropertiesDialog(Project *project, QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint
                     | Qt::WindowMaximizeButtonHint)
    , m_project(project)
{
    setWindowTitle(tr("Project Properties  —  %1").arg(project->fullTitle()));
    setMinimumSize(620, 500);
    resize(1040, 690);
    setStyleSheet(QStringLiteral(
        "QScrollArea { border:none; }"
        "QWidget#projectSectionFields { background:transparent; }"
        "QLineEdit, QComboBox, QSpinBox { min-height:24px; }"
        "QPushButton#finishProject:enabled { background:%1; color:white; border-color:%1; font-weight:600; }"
        "QPushButton#finishProject:hover:enabled { border-color:%2; }"
        "QPushButton#finishProject:pressed:enabled { background:%3; }")
        .arg(Theme::primary(), Theme::accent(), Theme::primaryPressed()));

    // ── Build all field widgets first ─────────────────────────────────────────

    // Client
    m_clientName = field(tr("e.g. John Q. Public"));
    m_clientNr   = field(tr("e.g. 12345"));
    m_clientLic  = field(tr("e.g. WES-H4900"));
    m_vin        = field(tr("e.g. WAUZZZ8E35A2354"));
    for (auto *identifier : {m_clientNr, m_clientLic, m_vin})
        identifier->setFont(UI::fixedFont());
    UI::setFieldHelp(m_vin, tr("VIN is the vehicle identification number, also called the chassis number."));

    // Vehicle
    m_vehicleType = new QComboBox();
    m_vehicleType->addItems({tr("Passenger car"), tr("Truck"), tr("Motorcycle"),
                              tr("Bus"), tr("Agricultural"), tr("Other")});
    m_brand = new QComboBox();
    m_brand->setEditable(true);
    m_brand->addItems(VehicleDatabase::instance().brands());
    m_brand->setCurrentIndex(-1);
    m_brand->lineEdit()->setPlaceholderText(tr("e.g. Porsche"));
    setupCompleter(m_brand);
    m_model = new QComboBox();
    m_model->setEditable(true);
    m_model->lineEdit()->setPlaceholderText(tr("e.g. Panamera S Hybrid"));
    setupCompleter(m_model);
    m_vehicleBuild = field(tr("e.g. 6"));
    m_vehicleModel = field(tr("e.g. 4S"));
    m_vehicleChar  = field(tr("e.g. R20"));
    m_year         = new QSpinBox();
    m_year->setRange(1980, 2040); m_year->setSpecialValueText(" "); m_year->setValue(2000);

    // ECU
    m_ecuUse = new QComboBox();
    m_ecuUse->addItems({tr("Engine"), tr("Gearbox"), tr("ABS"), tr("Airbag"),
                         tr("Instrument"), tr("Body"), tr("Other")});
    m_ecuProducer = new QComboBox();
    m_ecuProducer->setEditable(true);
    m_ecuProducer->setInsertPolicy(QComboBox::NoInsert);
    m_ecuProducer->lineEdit()->setPlaceholderText(tr("e.g. Bosch"));
    m_ecuProducer->addItem(QString());                // empty-default
    m_ecuProducer->addItems(ols::EcuAutoDetect::knownProducers());
    m_ecuProducer->setCurrentIndex(0);
    {
        auto *prodCompleter = new QCompleter(ols::EcuAutoDetect::knownProducers(), m_ecuProducer);
        prodCompleter->setCaseSensitivity(Qt::CaseInsensitive);
        prodCompleter->setFilterMode(Qt::MatchContains);
        m_ecuProducer->setCompleter(prodCompleter);
    }

    m_ecuType = new QComboBox();
    m_ecuType->setEditable(true);
    m_ecuType->setInsertPolicy(QComboBox::NoInsert);
    m_ecuType->lineEdit()->setPlaceholderText(tr("e.g. MED17.1"));
    m_ecuType->addItem(QString());
    {
        // Merge the auto-detect ECU list with the historical VehicleDatabase
        // names so users keep the existing dataset coverage while gaining
        // every signature we can recognise.
        QStringList ecus = ols::EcuAutoDetect::knownEcus();
        const QStringList vdb = VehicleDatabase::instance().ecuNamesFlat();
        for (const QString &v : vdb) if (!ecus.contains(v)) ecus.append(v);
        ecus.sort();
        m_ecuType->addItems(ecus);
        auto *ecuCompleter = new QCompleter(ecus, m_ecuType);
        ecuCompleter->setCaseSensitivity(Qt::CaseInsensitive);
        ecuCompleter->setFilterMode(Qt::MatchContains);
        m_ecuType->setCompleter(ecuCompleter);
    }
    m_ecuType->setCurrentIndex(0);
    m_ecuNrProd   = field(tr("e.g. 03G906016GN"));
    m_ecuNrEcu    = field(tr("e.g. 0281012113"));
    m_ecuSwNum    = field(tr("e.g. 518901"));
    m_ecuSwVer    = field(tr("e.g. 0003"));
    for (auto *identifier : {m_ecuNrProd, m_ecuNrEcu, m_ecuSwNum, m_ecuSwVer})
        identifier->setFont(UI::fixedFont());
    m_ecuProc     = new QLabel(); m_ecuProc->setProperty("role", "val");
    m_ecuChecksum = new QLabel(); m_ecuChecksum->setProperty("role", "val");
    UI::setFieldHelp(m_ecuNrProd, tr("Part number assigned by the vehicle manufacturer."));
    UI::setFieldHelp(m_ecuNrEcu, tr("Part number assigned by the ECU manufacturer."));
    UI::setFieldHelp(m_ecuSwNum, tr("Software identifier recorded for this ECU."));
    UI::setFieldHelp(m_ecuChecksum, tr("Read-only sum of the ROM bytes."));

    // Engine
    m_engProducer  = field(tr("e.g. Deutz"));
    m_engCode      = field(tr("e.g. Z19DTH"));
    m_engType      = field(tr("e.g. Turbo-Diesel"));
    m_displacement = field(tr("e.g. 2.0"));
    m_outputPS = new QSpinBox(); m_outputPS->setRange(0,2000); m_outputPS->setSuffix(" PS");
    m_outputKW = new QSpinBox(); m_outputKW->setRange(0,1500); m_outputKW->setSuffix(" kW");
    m_maxTorque= new QSpinBox(); m_maxTorque->setRange(0,3000);m_maxTorque->setSuffix(" Nm");
    m_emission = new QComboBox(); m_emission->setEditable(true);
    m_emission->addItems({"Euro 1","Euro 2","Euro 3","Euro 4","Euro 5","Euro 6","Euro 6d"});
    m_transmission = new QComboBox(); m_transmission->setEditable(true);
    m_transmission->addItems({tr("Manual"),tr("Automatic"),tr("DSG/PDK"),tr("CVT"),tr("Switch gear")});

    // Project
    m_projectType = new QComboBox();
    m_projectType->addItems({tr("in development"),tr("released"),tr("archived"),tr("for sale"),tr("prototype")});
    m_mapLanguage = new QComboBox();
    m_mapLanguage->addItems({"English","Deutsch","Español","Français","Italiano","Português","中文","日本語"});

    // User defined
    for (int i = 0; i < 6; ++i) m_user[i] = new QLineEdit();

    // Notes
    m_notes = new QPlainTextEdit();
    m_notes->setPlaceholderText(tr("Record noteworthy versions, changes, or test observations…"));
    m_notes->setMinimumHeight(205);

    // ── Vehicle and client ───────────────────────────────────────────────────
    auto *vehiclePage = new QHBoxLayout;
    vehiclePage->setSpacing(12);
    auto *clientColumn = new QVBoxLayout;
    clientColumn->setSpacing(12);
    {
        auto *w = new QWidget(); auto *fl = makeForm(); w->setLayout(fl);
        fl->addRow(tr("Name:"),         m_clientName);
        fl->addRow(tr("Customer nr.:"), m_clientNr);
        fl->addRow(tr("License plate:"),      m_clientLic);
        fl->addRow(tr("VIN:"),          m_vin);
        clientColumn->addWidget(buildSection(tr("Client"), w));
    }
    {
        auto *w = new QWidget(); auto *fl = makeForm(); w->setLayout(fl);
        fl->addRow(tr("Type:"),           m_vehicleType);
        fl->addRow(tr("Producer:"),       m_brand);
        fl->addRow(tr("Series:"),         m_model);
        fl->addRow(tr("Build:"),          m_vehicleBuild);
        fl->addRow(tr("Model:"),          m_vehicleModel);
        fl->addRow(tr("Characteristic:"), m_vehicleChar);
        fl->addRow(tr("Model year:"),     m_year);
        vehiclePage->addWidget(buildSection(tr("Vehicle"), w), 1, Qt::AlignTop);
    }
    {
        auto *w = new QWidget();
        auto *columns = new QHBoxLayout(w);
        columns->setContentsMargins(0, 0, 0, 0);
        columns->setSpacing(Theme::spaceL);
        for (int column = 0; column < 2; ++column) {
            auto *form = makeForm();
            for (int row = 0; row < 3; ++row) {
                const int index = column * 3 + row;
                form->addRow(tr("User %1:").arg(index + 1), m_user[index]);
            }
            columns->addLayout(form, 1);
        }
        clientColumn->addWidget(buildSection(tr("User defined"), w));
    }
    clientColumn->addStretch();
    vehiclePage->addLayout(clientColumn, 1);

    // ── ECU and engine ──────────────────────────────────────────────────────
    auto *ecuPage = new QHBoxLayout;
    ecuPage->setSpacing(12);
    {
        auto *w = new QWidget(); auto *fl = makeForm(); w->setLayout(fl);
        // ECU metadata is auto-populated every time the dialog opens by
        // loadFromProject() running the 73-detector chain + legacy
        // byte-heuristic fallback. No manual buttons — the user asked for
        // fully automatic behaviour.
        fl->addRow(tr("Use:"),           m_ecuUse);
        fl->addRow(tr("Producer:"),      m_ecuProducer);
        fl->addRow(tr("ECU model:"),     m_ecuType);
        fl->addRow(tr("Vehicle maker part no.:"), m_ecuNrProd);
        fl->addRow(tr("ECU maker part no.:"),  m_ecuNrEcu);
        fl->addRow(tr("Software number:"),      m_ecuSwNum);
        fl->addRow(tr("Software version:"),    m_ecuSwVer);
        fl->addRow(tr("Processor:"),     m_ecuProc);
        fl->addRow(tr("ROM byte sum:"),     m_ecuChecksum);
        fl->addRow(UI::makeHelpLabel(
            tr("RX14 reads these details from the current ROM when it can."), w));
        ecuPage->addWidget(buildSection(tr("ECU"), w), 1, Qt::AlignTop);
    }
    {
        auto *w = new QWidget(); auto *fl = makeForm(); w->setLayout(fl);
        auto *pwrRow = new QHBoxLayout();
        pwrRow->addWidget(m_outputPS); pwrRow->addWidget(m_outputKW); pwrRow->addStretch();
        fl->addRow(tr("Producer:"),     m_engProducer);
        fl->addRow(tr("Motorcode:"),    m_engCode);
        fl->addRow(tr("Type:"),         m_engType);
        fl->addRow(tr("Displacement:"), m_displacement);
        fl->addRow(tr("Output:"),       pwrRow);
        fl->addRow(tr("Max. Torque:"),  m_maxTorque);
        fl->addRow(tr("Emission:"),     m_emission);
        fl->addRow(tr("Transmission:"), m_transmission);
        ecuPage->addWidget(buildSection(tr("Engine"), w), 1, Qt::AlignTop);
    }
    // ── Project details and notes ────────────────────────────────────────────
    auto *projectPage = new QHBoxLayout;
    projectPage->setSpacing(12);
    {
        auto *w = new QWidget(); auto *fl = makeForm(); w->setLayout(fl);

        const auto pathField = [](const QString &text, const QString &fullPath,
                                  const QString &label, const QString &placeholder) {
            auto *field = new QLineEdit(text);
            field->setReadOnly(true);
            field->setFont(UI::fixedFont());
            field->setCursorPosition(0);
            field->setPlaceholderText(placeholder);
            field->setAccessibleName(label);
            if (!fullPath.isEmpty())
                field->setToolTip(QStringLiteral("<qt>%1</qt>").arg(fullPath.toHtmlEscaped()));
            return field;
        };
        auto *romFileField = pathField(QFileInfo(project->romPath).fileName(), project->romPath,
                                      tr("ROM file:"), tr("—"));
        auto *projectFileField = pathField(QFileInfo(project->filePath).fileName(), project->filePath,
                                          tr("File:"), tr("(not saved yet)"));
        const QString folder = project->filePath.isEmpty() ? QString() : QFileInfo(project->filePath).absolutePath();
        auto *folderField = pathField(folder, folder, tr("Project folder"), tr("(not saved yet)"));
        folderField->setObjectName(QStringLiteral("projectFolderPath"));

        const QString dtFmt = QStringLiteral("yyyy-MM-dd HH:mm:ss");
        auto *createdLbl = new QLabel(project->createdAt.isValid()
            ? project->createdAt.toString(dtFmt) : tr("—"));
        createdLbl->setProperty("role", "val");
        auto *createdByLbl = new QLabel(project->createdBy.isEmpty() ? tr("—") : project->createdBy);
        createdByLbl->setProperty("role", "val");
        auto *changedLbl = new QLabel(project->changedAt.isValid()
            ? project->changedAt.toString(dtFmt) : tr("—"));
        changedLbl->setProperty("role", "val");
        auto *changedByLbl = new QLabel(project->changedBy.isEmpty() ? tr("—") : project->changedBy);
        changedByLbl->setProperty("role", "val");

        // ROM size
        QString sizeStr = project->currentData.isEmpty() ? tr("—")
            : tr("%1 bytes (%2 KiB)").arg(project->currentData.size())
                .arg(project->currentData.size() / 1024.0, 0, 'f', 1);
        auto *sizeLbl = new QLabel(sizeStr);
        sizeLbl->setProperty("role", "val");
        for (auto *value : {createdLbl, changedLbl, sizeLbl})
            value->setFont(UI::fixedFont());

        fl->addRow(tr("ROM file:"),      romFileField);
        fl->addRow(tr("File:"),          projectFileField);
        fl->addRow(tr("Folder:"),        folderField);
        fl->addRow(tr("Created:"),       createdLbl);
        fl->addRow(tr("Created by:"),    createdByLbl);
        fl->addRow(tr("Changed:"),       changedLbl);
        fl->addRow(tr("Modified by:"),   changedByLbl);
        fl->addRow(tr("Software size:"), sizeLbl);
        fl->addRow(tr("Project type:"),  m_projectType);
        fl->addRow(tr("Calibration map language:"),     m_mapLanguage);
        projectPage->addWidget(buildSection(tr("Project Details"), w), 2);
    }
    {
        // Notes in its own mini-section
        auto *w = new QWidget(); auto *vl2 = new QVBoxLayout(w); vl2->setContentsMargins(0,0,0,0);
        vl2->addWidget(m_notes);
        projectPage->addWidget(buildSection(tr("Notes"), w), 2);
    }

    auto *tabs = new QTabWidget(this);
    auto makePage = [tabs](QLayout *sections) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(18, 12, 18, 14);
        layout->addLayout(sections);
        auto *scroll = new QScrollArea(tabs);
        scroll->setWidgetResizable(true);
        scroll->setWidget(page);
        return scroll;
    };
    tabs->addTab(makePage(ecuPage), tr("ECU and engine"));
    tabs->addTab(makePage(vehiclePage), tr("Vehicle and client"));
    tabs->addTab(makePage(projectPage), tr("Project and notes"));

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);
    const QString description = project->fullTitle() + QLatin1Char('\n')
        + tr("These fields are saved as project details.");
    root->addWidget(UI::makeDialogIntro(tr("Project Properties"), description, this));
    root->addWidget(tabs, 1);

    auto *btnRow = new QHBoxLayout();
    btnRow->setContentsMargins(18, 10, 18, 14);
    btnRow->setSpacing(8);
    m_okBtn = new QPushButton(tr("Finish"));
    m_okBtn->setDefault(true);
    m_okBtn->setObjectName("finishProject");
    auto *cancelBtn = new QPushButton(tr("Cancel"));
    m_okBtn->setMinimumWidth(74);
    cancelBtn->setMinimumWidth(74);
    m_requiredHelp = UI::makeHelpLabel(QString(), this);
    btnRow->addWidget(m_requiredHelp, 1);
    btnRow->addWidget(cancelBtn);
    btnRow->addWidget(m_okBtn);
    root->addLayout(btnRow);

    connect(m_okBtn,   &QPushButton::clicked, this, &ProjectPropertiesDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_brand, &QComboBox::currentTextChanged,
            this, &ProjectPropertiesDialog::onBrandChanged);

    // ── Required-fields validation: Producer + Build must be filled ──────
    // Highlight in red while empty and gate the Finish button on them.
    connect(m_ecuProducer, &QComboBox::currentTextChanged,
            this, [this](const QString &){ validateRequiredFields(); });
    connect(m_ecuProducer->lineEdit(), &QLineEdit::textChanged,
            this, [this](const QString &){ validateRequiredFields(); });
    connect(m_ecuType, &QComboBox::currentTextChanged,
            this, [this](const QString &){ validateRequiredFields(); });
    connect(m_ecuType->lineEdit(), &QLineEdit::textChanged,
            this, [this](const QString &){ validateRequiredFields(); });

    // ── Cascade Build dropdown when Producer changes ─────────────────────
    // Picking "Bosch" filters the Build list to Bosch-only ECUs (EDC17,
    // MED17, MD1, MG1, EDC15, …) so the user doesn't see Continental SIDs
    // or Marelli MJDs in the same dropdown.  Empty Producer = full list.
    connect(m_ecuProducer, &QComboBox::currentTextChanged,
            this, [this](const QString &producer) {
                const QString prevBuild = m_ecuType->currentText();
                QStringList ecus = ols::EcuAutoDetect::knownEcusForProducer(producer.trimmed());
                if (producer.trimmed().isEmpty()) {
                    const QStringList vdb = VehicleDatabase::instance().ecuNamesFlat();
                    for (const QString &v : vdb) if (!ecus.contains(v)) ecus.append(v);
                    ecus.sort();
                }
                QSignalBlocker block(m_ecuType);
                m_ecuType->clear();
                m_ecuType->addItem(QString());
                m_ecuType->addItems(ecus);
                m_ecuType->setCurrentText(prevBuild);
                auto *cmp = new QCompleter(ecus, m_ecuType);
                cmp->setCaseSensitivity(Qt::CaseInsensitive);
                cmp->setFilterMode(Qt::MatchContains);
                m_ecuType->setCompleter(cmp);
                validateRequiredFields();
            });

    populate();
    validateRequiredFields();

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/ProjectPropertiesDlg").toByteArray());
}

void ProjectPropertiesDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/ProjectPropertiesDlg", saveGeometry());
    QDialog::closeEvent(event);
}

// ─────────────────────────────────────────────────────────────────────────────
// Required-fields validation: Producer + Build (ECU type) must be filled
// before the dialog can be accepted.  Both combos are highlighted red while
// empty, and the Finish button stays disabled.
// ─────────────────────────────────────────────────────────────────────────────
void ProjectPropertiesDialog::validateRequiredFields()
{
    const bool prodEmpty  = m_ecuProducer && m_ecuProducer->currentText().trimmed().isEmpty();
    const bool buildEmpty = m_ecuType     && m_ecuType->currentText().trimmed().isEmpty();

    const bool lightTheme = AppConfig::instance().colors.uiBg.lightness() >= 128;
    const QString invalidStyle = QStringLiteral(
        "QComboBox { border:1px solid %1; border-radius:5px; }"
        "QComboBox QAbstractItemView { background:%2; color:%3; border:1px solid %4;"
        " selection-background-color:%5; selection-color:white; }")
        .arg(lightTheme ? QStringLiteral("#a12929") : QStringLiteral("#ff9c97"),
             Theme::bgCard(), Theme::textPrimary(), Theme::border(), Theme::primary());
    auto paint = [this, &invalidStyle](QComboBox *cb, bool missing) {
        if (!cb) return;
        cb->setStyleSheet(missing ? invalidStyle : QString());
        cb->setToolTip(missing ? tr("Required — choose or enter a value.") : QString());
    };
    paint(m_ecuProducer, prodEmpty);
    paint(m_ecuType,     buildEmpty);

    if (m_okBtn) {
        const bool blocked = prodEmpty || buildEmpty;
        m_okBtn->setEnabled(!blocked);
        const QString instruction = blocked ? tr("ECU producer and model are required.") : QString();
        m_okBtn->setToolTip(instruction);
        m_requiredHelp->setText(instruction);
    }
}

// ─────────────────────────────────────────────────────────────────────────────
// VehicleDatabase cascading helpers
// ─────────────────────────────────────────────────────────────────────────────

void ProjectPropertiesDialog::setupCompleter(QComboBox *combo)
{
    auto *c = new QCompleter(combo->model(), combo);
    c->setCaseSensitivity(Qt::CaseInsensitive);
    c->setFilterMode(Qt::MatchContains);
    c->setCompletionMode(QCompleter::PopupCompletion);
    combo->setCompleter(c);
}

void ProjectPropertiesDialog::onBrandChanged(const QString &brand)
{
    if (brand.isEmpty())
        return;

    const auto &vdb = VehicleDatabase::instance();

    // Cascade: populate model combo with models for this brand
    const QString currentModel = m_model->currentText();
    m_model->clear();
    m_model->addItems(vdb.models(brand));
    if (!currentModel.isEmpty())
        m_model->setCurrentText(currentModel);
    setupCompleter(m_model);

    // Cascade: populate transmission combo with gearboxes for this brand
    const QString currentTrans = m_transmission->currentText();
    m_transmission->clear();
    m_transmission->addItems(vdb.gearboxes(brand));
    if (m_transmission->count() == 0)
        m_transmission->addItems({tr("Manual"), tr("Automatic"), tr("DSG/PDK"),
                                  tr("CVT"), tr("Switch gear")});
    if (!currentTrans.isEmpty())
        m_transmission->setCurrentText(currentTrans);
}

// ─────────────────────────────────────────────────────────────────────────────
// Auto-fill from ROM
// ─────────────────────────────────────────────────────────────────────────────

QString ProjectPropertiesDialog::detectProducer(const QString &fam) const
{
    if (fam.startsWith("MED") || fam.startsWith("ME") ||
        fam.startsWith("EDC") || fam.startsWith("DDE"))
        return "Bosch";
    if (fam.startsWith("SIM") || fam.startsWith("SDI"))
        return "Siemens / Continental";
    if (fam.startsWith("MM") || fam.startsWith("IAW"))
        return "Magneti Marelli";
    if (fam.startsWith("Delphi") || fam.startsWith("DCM"))
        return "Delphi";
    return {};
}

QString ProjectPropertiesDialog::detectProcessor(const QString &fam) const
{
    if (fam.startsWith("MED17") || fam.startsWith("ME17") ||
        fam.startsWith("EDC17") || fam.startsWith("MED9"))
        return "Infineon Tricore";
    if (fam.startsWith("ME7") || fam.startsWith("MED7") ||
        fam.startsWith("EDC16") || fam.startsWith("EDC15"))
        return "STMicroelectronics ST10";
    if (fam.startsWith("SIM"))
        return "ST10 / TriCore";
    return {};
}

QString ProjectPropertiesDialog::scanSwNumber() const
{
    const QByteArray &rom = m_project->currentData;
    if (rom.isEmpty()) return {};

    // Look for a run of 6-8 printable ASCII digits (typical Bosch SW number pattern)
    // Near the ECU identifier string
    for (int i = 0; i < rom.size() - 8; ++i) {
        bool allDigits = true;
        int len = 0;
        for (int j = i; j < qMin(i + 10, (int)rom.size()); ++j) {
            char c = rom[j];
            if (c >= '0' && c <= '9') ++len;
            else { allDigits = (len >= 6 && len <= 8); break; }
        }
        if (allDigits && len >= 6 && len <= 8) {
            // Validate: must be surrounded by non-digit or be at boundary
            bool leftOk  = (i == 0 || !(rom[i-1] >= '0' && rom[i-1] <= '9'));
            bool rightOk = (i + len >= rom.size() || !(rom[i+len] >= '0' && rom[i+len] <= '9'));
            if (leftOk && rightOk)
                return QString::fromLatin1(rom.mid(i, len));
        }
    }
    return {};
}

QString ProjectPropertiesDialog::computeChecksum() const
{
    const QByteArray &rom = m_project->currentData;
    if (rom.isEmpty()) return {};
    uint32_t sum = 0;
    for (unsigned char b : rom) sum += b;
    return QString("%1").arg(sum & 0xFFFF);
}

void ProjectPropertiesDialog::autoFill()
{
    if (m_project->currentData.isEmpty()) return;

    // Primary: use the same 150-signature table the DTC engine uses, so
    // the user-selected (Producer, Build) pair stays in sync with what the
    // wizard later treats as authoritative.  Fall back to the legacy
    // ecudetector.h heuristics only if EcuAutoDetect didn't fire.
    const ols::EcuDetectionResult ecu =
        ols::EcuAutoDetect::detect(m_project->currentData);

    QString fam, ecuName, producer, hwNumber, swNumber, swVersion, prodNo;
    if (ecu.ok) {
        fam       = ecu.family;
        ecuName   = ecu.ecuName;          // family + variant joined
        // Producer comes from the same family→producer map EcuAutoDetect uses
        // when applyToFields() runs — request it through the field-applier
        // by routing into a temporary string so we get the canonical name.
        ols::EcuMetadataFields tmp;
        QString tmpProd; tmp.producer = &tmpProd;
        ols::EcuAutoDetect::applyToFields(ecu, tmp, /*overwrite=*/true);
        producer  = tmpProd;
        hwNumber  = ecu.hwNumber;
        swNumber  = ecu.swNumber;
        swVersion = ecu.swVersion;
        prodNo    = ecu.productionNo;
    } else {
        // Legacy heuristic fallback (the old `ecudetector.h` path).
        const ECUDetection det = detectECU(m_project->currentData);
        fam     = det.family;
        ecuName = det.identifier;
        if (!fam.isEmpty()) producer = detectProducer(fam);
    }

    if (!ecuName.isEmpty() && m_ecuType->currentText().isEmpty())
        m_ecuType->setCurrentText(ecuName);
    if (!producer.isEmpty() && m_ecuProducer->currentText().isEmpty())
        m_ecuProducer->setCurrentText(producer);
    if (!fam.isEmpty()) {
        const QString proc = detectProcessor(fam);
        if (!proc.isEmpty()) m_ecuProc->setText(proc);
    }
    if (!hwNumber.isEmpty() && m_ecuNrEcu->text().isEmpty())
        m_ecuNrEcu->setText(hwNumber);
    if (!swNumber.isEmpty() && m_ecuSwNum->text().isEmpty())
        m_ecuSwNum->setText(swNumber);
    if (!swVersion.isEmpty() && m_ecuSwVer->text().isEmpty())
        m_ecuSwVer->setText(swVersion);
    if (!prodNo.isEmpty() && m_ecuNrProd->text().isEmpty())
        m_ecuNrProd->setText(prodNo);

    m_ecuUse->setCurrentText("Engine");

    if (m_ecuSwNum->text().isEmpty()) {
        const QString sw = scanSwNumber();
        if (!sw.isEmpty()) m_ecuSwNum->setText(sw);
    }

    m_ecuChecksum->setText(computeChecksum());
}

// ─────────────────────────────────────────────────────────────────────────────
// Auto-detect ECU (ols::EcuAutoDetect — 73-detector chain)
// ─────────────────────────────────────────────────────────────────────────────
// Runs the same detector chain as the Misc → Auto-detect ECU menu item but
// scoped to this project's ROM, and pushes the result into the dialog's
// editable fields. Existing non-empty user input is preserved (overwrite=
// false in EcuAutoDetect::applyToFields).
void ProjectPropertiesDialog::autoDetectEcu()
{
    if (m_project->currentData.isEmpty()) {
        QMessageBox::information(this, tr("Auto-detect ECU"),
                                 tr("This project has no ROM data loaded."));
        return;
    }

    // currentData is already decoded — don't double-decode via the filename
    // hint (see populate() for the full bug explanation).
    ols::EcuDetectionResult res =
        ols::EcuAutoDetect::detect(m_project->currentData);
    if (!res.ok) {
        QMessageBox::information(this, tr("Auto-detect ECU"),
            tr("No detector matched. The ROM does not contain any of the "
               "73 known ECU family anchors."));
        return;
    }

    // Stage results in scratch QStrings (mirroring the live UI values),
    // run applyToFields, then copy back to the widgets. This keeps the
    // overwrite policy in one place.
    QString producer    = m_ecuProducer->currentText().trimmed();
    QString ecuName     = m_ecuType->currentText().trimmed();
    QString hwNumber    = m_ecuNrEcu->text().trimmed();
    QString swNumber    = m_ecuSwNum->text().trimmed();
    QString swVersion   = m_ecuSwVer->text().trimmed();
    QString productionNo = m_ecuNrProd->text().trimmed();

    // 'slots' is reserved as a Qt keyword (Q_OBJECT) — use 'fields'
    ols::EcuMetadataFields fields;
    fields.producer     = &producer;
    fields.ecuName      = &ecuName;
    fields.hwNumber     = &hwNumber;
    fields.swNumber     = &swNumber;
    fields.swVersion    = &swVersion;
    fields.productionNo = &productionNo;
    // engineCode lives on the engine page (not edited here).
    const int filled =
        ols::EcuAutoDetect::applyToFields(res, fields, /*overwrite=*/false);

    if (!producer.isEmpty())     m_ecuProducer->setCurrentText(producer);
    if (!ecuName.isEmpty())      m_ecuType->setCurrentText(ecuName);
    if (!hwNumber.isEmpty())     m_ecuNrEcu->setText(hwNumber);
    if (!swNumber.isEmpty())     m_ecuSwNum->setText(swNumber);
    if (!swVersion.isEmpty())    m_ecuSwVer->setText(swVersion);
    if (!productionNo.isEmpty()) m_ecuNrProd->setText(productionNo);

    // Refresh the read-only processor/checksum labels too.
    const QString proc = detectProcessor(res.family);
    if (!proc.isEmpty()) m_ecuProc->setText(proc);
    m_ecuChecksum->setText(computeChecksum());

    QMessageBox::information(this, tr("Auto-detect ECU"),
        tr("ECU detected: %1\n%2 field(s) updated.").arg(res.family).arg(filled));
}

// ─────────────────────────────────────────────────────────────────────────────
// Populate / collect
// ─────────────────────────────────────────────────────────────────────────────

void ProjectPropertiesDialog::populate()
{
    Project *p = m_project;
    m_clientName->setText(p->clientName);
    m_clientNr->setText(p->clientNr);
    m_clientLic->setText(p->clientLicence);
    m_vin->setText(p->vin);

    m_vehicleType->setCurrentText(p->vehicleType.isEmpty() ? tr("Passenger car") : p->vehicleType);
    m_brand->setCurrentText(p->brand);
    m_model->setCurrentText(p->model);
    m_vehicleBuild->setText(p->vehicleBuild);
    m_vehicleModel->setText(p->vehicleModel);
    m_vehicleChar->setText(p->vehicleCharacteristic);
    if (p->year > 0) m_year->setValue(p->year);

    m_ecuUse->setCurrentText(p->ecuUse.isEmpty() ? "Engine" : p->ecuUse);
    m_ecuProducer->setCurrentText(p->ecuProducer);
    m_ecuType->setCurrentText(p->ecuType);
    m_ecuNrProd->setText(p->ecuNrProd);
    m_ecuNrEcu->setText(p->ecuNrEcu);
    m_ecuSwNum->setText(p->ecuSwNumber);
    m_ecuSwVer->setText(p->ecuSwVersion);
    m_ecuProc->setText(p->ecuProcessor);
    m_ecuChecksum->setText(p->ecuChecksum.isEmpty() ? computeChecksum() : p->ecuChecksum);

    m_engProducer->setText(p->engineProducer);
    m_engCode->setText(p->engineCode);
    m_engType->setText(p->engineType);
    m_displacement->setText(p->displacement);
    m_outputPS->setValue(p->outputPS);
    m_outputKW->setValue(p->outputKW);
    m_maxTorque->setValue(p->maxTorque);
    if (!p->emission.isEmpty())    m_emission->setCurrentText(p->emission);
    if (!p->transmission.isEmpty()) m_transmission->setCurrentText(p->transmission);

    m_projectType->setCurrentText(p->projectType.isEmpty() ? tr("in development") : p->projectType);
    m_mapLanguage->setCurrentText(p->mapLanguage.isEmpty() ? "English" : p->mapLanguage);

    for (int i = 0; i < 6; ++i) {
        const QString *fields[] = {&p->user1, &p->user2, &p->user3,
                                    &p->user4, &p->user5, &p->user6};
        m_user[i]->setText(*fields[i]);
    }

    m_notes->setPlainText(p->notes);

    // Always pre-populate ECU metadata from the ROM when the dialog opens.
    // The 73-detector ols::EcuAutoDetect chain extracts family, HW#, SW#,
    // SW version, production-no and engine-code from the Bosch P010 ID
    // block (mirrors the Python reference in
    // ecu_autodetect.py). We run
    // it UNCONDITIONALLY — `overwrite=false` guarantees user-typed values
    // aren't clobbered. This covers both the new-project flow (ROM freshly
    // loaded) AND the case where loadROMIntoProject ran but only partially
    // populated the project (e.g. older detector path).
    if (!p->currentData.isEmpty()) {
        // CRITICAL: do NOT call decodeRom() here. p->currentData is ALREADY
        // the decoded flat binary (parseROMFile() in loadROMIntoProject
        // strips any Intel-HEX/SREC envelope). decodeRom inspects the
        // filename extension; if .hex it tries to decode again, which
        // mangles the binary and P010 ends up at bogus offsets. Pass the
        // binary straight to detect().
        ols::EcuDetectionResult res =
            ols::EcuAutoDetect::detect(p->currentData);
        // Surface exactly what the 73-detector chain produced so users can
        // tell at a glance whether a blank field is a bug (detector returned
        // a value we failed to display) or a data limitation (detector
        // didn't recognise the ROM's ID block). Also logs the full result
        // to Console/stderr for when the user attaches a repro file.
        qInfo().noquote() << QStringLiteral(
            "[ECU auto-detect] ok=%1 family='%2' detector='%3'\n"
            "    hw='%4' sw='%5' ver='%6' prod='%7' eng='%8' P010@=%9")
            .arg(res.ok ? "true" : "false")
            .arg(res.family, res.detector,
                 res.hwNumber, res.swNumber, res.swVersion,
                 res.productionNo, res.engineCode)
            .arg(p->currentData.indexOf("P010"));
        if (res.ok) {
            // Even when overwrite=false would skip a filled slot, we want
            // to FORCE the detector's extraction to win for freshly-loaded
            // ROMs where the widget was only prefilled from populate()'s
            // p->ecuNrEcu (which may already be stale from a previous
            // detection pass). Pass empty scratch strings so applyToFields
            // unconditionally writes what it has, then copy to widgets.
            QString producer, ecuName, hwNumber, swNumber, swVersion,
                    productionNo, engineCode;
            ols::EcuMetadataFields fields;
            fields.producer     = &producer;
            fields.ecuName      = &ecuName;
            fields.hwNumber     = &hwNumber;
            fields.swNumber     = &swNumber;
            fields.swVersion    = &swVersion;
            fields.productionNo = &productionNo;
            fields.engineCode   = &engineCode;
            ols::EcuAutoDetect::applyToFields(res, fields, /*overwrite=*/true);
            if (!producer.isEmpty())     m_ecuProducer->setCurrentText(producer);
            if (!ecuName.isEmpty())      m_ecuType->setCurrentText(ecuName);
            if (!hwNumber.isEmpty())     m_ecuNrEcu->setText(hwNumber);
            if (!swNumber.isEmpty())     m_ecuSwNum->setText(swNumber);
            if (!swVersion.isEmpty())    m_ecuSwVer->setText(swVersion);
            if (!productionNo.isEmpty()) m_ecuNrProd->setText(productionNo);
            if (!engineCode.isEmpty())   m_engCode->setText(engineCode);
            const QString proc = detectProcessor(res.family);
            if (!proc.isEmpty()) m_ecuProc->setText(proc);
            m_ecuChecksum->setText(computeChecksum());
            // Diagnostic tooltip on the family field so the user can hover
            // to see the raw ID block the detector extracted (invaluable
            // for "why isn't this filling?" troubleshooting).
            const QString tip = tr(
                "Detector: %1\nFamily: %2\nHW: %3\nSW: %4\n"
                "Version: %5\nProduction: %6\nEngine code: %7\n"
                "ID block offset: %8\nRaw ID: %9")
                .arg(res.detector, res.family, res.hwNumber, res.swNumber,
                     res.swVersion, res.productionNo, res.engineCode)
                .arg(res.idBlockOffset, 0, 16)
                .arg(QString::fromLatin1(res.rawIdBlock.left(200)));
            m_ecuType->setToolTip(tip);
            m_ecuProducer->setToolTip(tip);
            m_ecuNrEcu->setToolTip(tip);
            m_ecuSwNum->setToolTip(tip);
            m_ecuSwVer->setToolTip(tip);
            m_ecuNrProd->setToolTip(tip);
            m_engCode->setToolTip(tip);
        } else {
            qWarning() << "[ECU auto-detect] 73-detector chain did NOT match"
                       << "on" << p->romPath
                       << "size=" << p->currentData.size();
        }
    }
    // (User requested: no legacy byte-heuristic fallback. Only the
    //  73-detector chain populates ECU fields.  If the chain misses a
    //  field it stays empty — better to be honest than to guess.)
    // Persist anything we just auto-filled back onto the Project so the
    // .rx14proj saved at the end of new-project carries the ECU metadata
    // and subsequent opens don't need to re-run detection.
    if (m_project) {
        if (!m_ecuProducer->currentText().trimmed().isEmpty())
            m_project->ecuProducer = m_ecuProducer->currentText().trimmed();
        if (!m_ecuType->currentText().trimmed().isEmpty())
            m_project->ecuType = m_ecuType->currentText().trimmed();
        if (!m_ecuNrEcu->text().trimmed().isEmpty())
            m_project->ecuNrEcu = m_ecuNrEcu->text().trimmed();
        if (!m_ecuSwNum->text().trimmed().isEmpty())
            m_project->ecuSwNumber = m_ecuSwNum->text().trimmed();
        if (!m_ecuSwVer->text().trimmed().isEmpty())
            m_project->ecuSwVersion = m_ecuSwVer->text().trimmed();
        if (!m_ecuNrProd->text().trimmed().isEmpty())
            m_project->ecuNrProd = m_ecuNrProd->text().trimmed();
        if (!m_engCode->text().trimmed().isEmpty())
            m_project->engineCode = m_engCode->text().trimmed();
        if (!m_ecuProc->text().trimmed().isEmpty())
            m_project->ecuProcessor = m_ecuProc->text().trimmed();
    }
}

void ProjectPropertiesDialog::collect()
{
    Project *p = m_project;
    p->clientName   = m_clientName->text().trimmed();
    p->clientNr     = m_clientNr->text().trimmed();
    p->clientLicence = m_clientLic->text().trimmed();
    p->vin          = m_vin->text().trimmed();

    p->vehicleType          = m_vehicleType->currentText();
    p->brand                = m_brand->currentText().trimmed();
    p->model                = m_model->currentText().trimmed();
    p->vehicleBuild         = m_vehicleBuild->text().trimmed();
    p->vehicleModel         = m_vehicleModel->text().trimmed();
    p->vehicleCharacteristic = m_vehicleChar->text().trimmed();
    p->year = (m_year->value() > 2000) ? m_year->value() : 0;

    p->ecuUse       = m_ecuUse->currentText();
    p->ecuProducer  = m_ecuProducer->currentText().trimmed();
    p->ecuType      = m_ecuType->currentText().trimmed();
    p->ecuNrProd    = m_ecuNrProd->text().trimmed();
    p->ecuNrEcu     = m_ecuNrEcu->text().trimmed();
    p->ecuSwNumber  = m_ecuSwNum->text().trimmed();
    p->ecuSwVersion = m_ecuSwVer->text().trimmed();
    p->ecuProcessor = m_ecuProc->text();
    p->ecuChecksum  = m_ecuChecksum->text();

    p->engineProducer = m_engProducer->text().trimmed();
    p->engineCode     = m_engCode->text().trimmed();
    p->engineType     = m_engType->text().trimmed();
    p->displacement   = m_displacement->text().trimmed();
    p->outputPS       = m_outputPS->value();
    p->outputKW       = m_outputKW->value();
    p->maxTorque      = m_maxTorque->value();
    p->emission       = m_emission->currentText();
    p->transmission   = m_transmission->currentText();

    p->projectType  = m_projectType->currentText();
    p->mapLanguage  = m_mapLanguage->currentText();

    p->user1 = m_user[0]->text(); p->user2 = m_user[1]->text();
    p->user3 = m_user[2]->text(); p->user4 = m_user[3]->text();
    p->user5 = m_user[4]->text(); p->user6 = m_user[5]->text();

    p->notes = m_notes->toPlainText();

    // Update changed timestamp
    p->changedAt = QDateTime::currentDateTime();
    if (p->createdAt.isNull()) p->createdAt = p->changedAt;

    p->modified = true;
    emit p->dataChanged();
}

void ProjectPropertiesDialog::accept()
{
    collect();
    QDialog::accept();
}
