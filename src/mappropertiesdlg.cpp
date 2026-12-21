/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "mappropertiesdlg.h"
#include "uiwidgets.h"
#include "appconstants.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QFrame>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QFont>
#include <QScrollArea>
#include <QSettings>
#include <QCloseEvent>

// ─────────────────────────────────────────────────────────────────────────────
// Helpers
// ─────────────────────────────────────────────────────────────────────────────

static QComboBox *dataOrgCombo()
{
    auto *c = new QComboBox();
    c->addItem(MapPropertiesDialog::tr("8-bit (1 byte)"), 8);
    c->addItem(MapPropertiesDialog::tr("16-bit, little endian"), 16);
    c->addItem(MapPropertiesDialog::tr("16-bit, big endian"), -16);
    c->addItem(MapPropertiesDialog::tr("32-bit, little endian"), 32);
    c->addItem(MapPropertiesDialog::tr("32-bit, big endian"), -32);
    return c;
}

static void setDataOrg(QComboBox *c, int dataSize, ByteOrder bo)
{
    int bits = dataSize * 8;
    int code = (bo == ByteOrder::LittleEndian) ? bits : -bits;
    if (dataSize == 1) code = 8;
    for (int i = 0; i < c->count(); ++i)
        if (c->itemData(i).toInt() == code) { c->setCurrentIndex(i); return; }
    c->setCurrentIndex(1); // fallback 16-bit LoHi
}

static QPair<int,ByteOrder> fromDataOrg(QComboBox *c)
{
    int code = c->currentData().toInt();
    if (code ==  8)  return {1, ByteOrder::LittleEndian};
    if (code ==  16) return {2, ByteOrder::LittleEndian};
    if (code == -16) return {2, ByteOrder::BigEndian};
    if (code ==  32) return {4, ByteOrder::LittleEndian};
    if (code == -32) return {4, ByteOrder::BigEndian};
    return {2, ByteOrder::LittleEndian};
}

QWidget *MapPropertiesDialog::makeSeparator()
{
    auto *f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setFixedHeight(1);
    f->setStyleSheet(QStringLiteral("background:%1; border:none;").arg(Theme::border()));
    return f;
}

int MapPropertiesDialog::precisionFromFormat(const CompuMethod &cm) const
{
    if (!cm.format.isEmpty()) {
        int dot = cm.format.indexOf('.');
        if (dot < 0) return 2;
        int end = dot + 1;
        while (end < cm.format.size() && cm.format[end].isDigit()) ++end;
        return cm.format.mid(dot + 1, end - dot - 1).toInt();
    }
    if (cm.type == CompuMethod::Type::Linear && cm.linA != 0.0 && cm.linA != 1.0) {
        double a = std::abs(cm.linA);
        int p = int(std::floor(-std::log10(a)));
        return qBound(0, p, 3);
    }
    return 2;
}

QString MapPropertiesDialog::formatFromPrecision(int prec) const
{
    return QString("%1.%2f").arg(1).arg(prec);
}

// ─────────────────────────────────────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────────────────────────────────────

MapPropertiesDialog::MapPropertiesDialog(const MapInfo &map, ByteOrder byteOrder,
                                         QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint)
    , m_result(map)
    , m_byteOrder(byteOrder)
{
    setWindowTitle(tr("Properties of…  %1").arg(map.name));
    setMinimumSize(520, 580);
    resize(640, 700);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceS);
    root->addWidget(UI::makeDialogIntro(tr("Map properties"),
        tr("Choose how RX14 reads and displays this map. Changes are previewed in the editor. Choose OK to apply the properties.")));

    auto *tabs = new QTabWidget();
    auto addFormTab = [tabs](QWidget *form, const QString &title) {
        auto *scroll = new QScrollArea(tabs);
        scroll->setFrameShape(QFrame::NoFrame);
        scroll->setWidgetResizable(true);
        scroll->setWidget(form);
        form->ensurePolished();
        form->setMinimumHeight(form->sizeHint().height());
        tabs->addTab(scroll, title);
    };
    addFormTab(buildMapTab(), tr("Map"));
    addFormTab(buildAxisTab(true), tr("X-Axis"));
    addFormTab(buildAxisTab(false), tr("Y-Axis"));
    tabs->addTab(buildCommentTab(), tr("Comment"));
    tabs->addTab(buildToolsTab(),   tr("Tools"));
    root->addWidget(tabs, 1);

    auto *bb = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    bb->button(QDialogButtonBox::Ok)->setDefault(true);
    bb->button(QDialogButtonBox::Ok)->setObjectName("primary");
    root->addWidget(bb);

    connect(bb, &QDialogButtonBox::accepted, this, &MapPropertiesDialog::apply);
    connect(bb, &QDialogButtonBox::rejected, this, &QDialog::reject);

    populateMap();
    populateAxis(true);
    populateAxis(false);
    populateComment();

    // Live preview: update map display as spinboxes/settings change
    auto notify = [this]() {
        collectMap();
        collectAxis(true);
        collectAxis(false);
        collectComment();
        emit previewChanged(m_result);
        if (m_previewCallback) m_previewCallback(m_result);
    };

    connect(m_nameEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    connect(m_descEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    connect(m_unitEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_folderCombo) connect(m_folderCombo, &QComboBox::currentTextChanged, this, [notify](const QString&) { notify(); });
    connect(m_addrEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    connect(m_typeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    connect(m_colsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    connect(m_rowsSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    connect(m_dataOrgCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    connect(m_skipBytesSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    if (m_lineSkipSpin) connect(m_lineSkipSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    connect(m_signCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_recipCheck) connect(m_recipCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    connect(m_factorSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    connect(m_offsetSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    connect(m_precSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });

    // X-Axis
    if (m_xDescEdit)     connect(m_xDescEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_xUnitEdit)     connect(m_xUnitEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_xDataSrcCombo) connect(m_xDataSrcCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    if (m_xAddrEdit)     connect(m_xAddrEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_xDataOrgCombo) connect(m_xDataOrgCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    if (m_xSkipBytesSpin)connect(m_xSkipBytesSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    if (m_xSigByteEdit)  connect(m_xSigByteEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_xSignCheck)    connect(m_xSignCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_xRecipCheck)   connect(m_xRecipCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_xReverseCheck) connect(m_xReverseCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_xFactorSpin)   connect(m_xFactorSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    if (m_xOffsetSpin)   connect(m_xOffsetSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    if (m_xPrecSpin)     connect(m_xPrecSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });

    // Y-Axis
    if (m_yDescEdit)     connect(m_yDescEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_yUnitEdit)     connect(m_yUnitEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_yDataSrcCombo) connect(m_yDataSrcCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    if (m_yAddrEdit)     connect(m_yAddrEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_yDataOrgCombo) connect(m_yDataOrgCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [notify](int) { notify(); });
    if (m_ySkipBytesSpin)connect(m_ySkipBytesSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });
    if (m_ySigByteEdit)  connect(m_ySigByteEdit, &QLineEdit::textChanged, this, [notify]() { notify(); });
    if (m_ySignCheck)    connect(m_ySignCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_yRecipCheck)   connect(m_yRecipCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_yReverseCheck) connect(m_yReverseCheck, &QCheckBox::toggled, this, [notify](bool) { notify(); });
    if (m_yFactorSpin)   connect(m_yFactorSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    if (m_yOffsetSpin)   connect(m_yOffsetSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, [notify](double) { notify(); });
    if (m_yPrecSpin)     connect(m_yPrecSpin, QOverload<int>::of(&QSpinBox::valueChanged), this, [notify](int) { notify(); });

    if (m_commentEdit) connect(m_commentEdit, &QPlainTextEdit::textChanged, this, [notify]() { notify(); });

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/MapPropertiesDlg").toByteArray());
}

void MapPropertiesDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/MapPropertiesDlg", saveGeometry());
    QDialog::closeEvent(event);
}

// ─────────────────────────────────────────────────────────────────────────────
// Build tabs
// ─────────────────────────────────────────────────────────────────────────────

QWidget *MapPropertiesDialog::buildMapTab()
{
    auto *w  = new QWidget();
    auto *fl = new QFormLayout(w);
    fl->setLabelAlignment(Qt::AlignRight);
    fl->setRowWrapPolicy(QFormLayout::WrapLongRows);
    fl->setHorizontalSpacing(Theme::spaceM);
    fl->setVerticalSpacing(Theme::spaceS);
    fl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);

    fl->addRow(UI::makeSectionHeader(tr("Map identity")));

    m_nameEdit = new QLineEdit();
    fl->addRow(tr("Name:"), m_nameEdit);

    m_descEdit = new QLineEdit();
    fl->addRow(tr("Description:"), m_descEdit);

    // Folder
    m_folderCombo = new QComboBox();
    m_folderCombo->setEditable(true);
    UI::setFieldHelp(m_folderCombo, tr("The folder where this map appears in the project tree."));
    fl->addRow(tr("Folder:"), m_folderCombo);

    m_unitEdit = new QLineEdit(); m_unitEdit->setFixedWidth(80);
    fl->addRow(tr("Unit:"), m_unitEdit);
    m_idField = new QLineEdit();
    m_idField->setObjectName(QStringLiteral("mapPropertiesIdentifier"));
    m_idField->setReadOnly(true);
    m_idField->setFont(UI::fixedFont());
    fl->addRow(tr("Identifier:"), m_idField);

    fl->addRow(UI::makeSectionHeader(tr("Storage and dimensions")));

    m_addrEdit = new QLineEdit();
    m_addrEdit->setFixedWidth(120);
    m_addrEdit->setFont(UI::fixedFont());
    UI::setFieldHelp(m_addrEdit, tr("Hexadecimal file offset where this map stores its first value."));
    fl->addRow(tr("Start address:"), m_addrEdit);

    // Type
    m_typeCombo = new QComboBox();
    m_typeCombo->addItem(tr("Table (MAP)"), QStringLiteral("MAP"));
    m_typeCombo->addItem(tr("Curve (CURVE)"), QStringLiteral("CURVE"));
    m_typeCombo->addItem(tr("Single value (VALUE)"), QStringLiteral("VALUE"));
    m_typeCombo->addItem(tr("Value block (VAL_BLK)"), QStringLiteral("VAL_BLK"));
    m_typeCombo->addItem(tr("2D Inverse"), QStringLiteral("2D Inverse"));
    m_typeCombo->addItem(tr("3D"), QStringLiteral("3D"));
    m_typeCombo->addItem(tr("3D Inverse"), QStringLiteral("3D Inverse"));
    UI::setFieldHelp(m_typeCombo, tr("A table has rows and columns, a curve uses one axis, and a single value stores one number."));
    fl->addRow(tr("Type:"), m_typeCombo);

    // Columns × rows
    auto *dimRow = new QHBoxLayout();
    m_colsSpin = new QSpinBox(); m_colsSpin->setRange(1, 256); m_colsSpin->setFixedWidth(70);
    m_rowsSpin = new QSpinBox(); m_rowsSpin->setRange(1, 256); m_rowsSpin->setFixedWidth(70);
    m_colsSpin->setFont(UI::fixedFont());
    m_rowsSpin->setFont(UI::fixedFont());
    m_colsSpin->setAccessibleName(tr("Number of columns (X axis)"));
    m_rowsSpin->setAccessibleName(tr("Number of rows (Y axis)"));
    auto *xLbl = new QLabel(QStringLiteral("×"));
    dimRow->addWidget(m_colsSpin);
    dimRow->addWidget(xLbl);
    dimRow->addWidget(m_rowsSpin);
    dimRow->addStretch();
    fl->addRow(tr("Columns × rows:"), dimRow);

    // Data organization and padding
    auto *paddingRow = new QHBoxLayout();
    m_dataOrgCombo  = dataOrgCombo(); m_dataOrgCombo->setMinimumWidth(140);
    UI::setFieldHelp(m_dataOrgCombo, tr("Sets the value width and byte order. LoHi puts the low byte first. HiLo puts the high byte first."));
    auto *skipLbl   = new QLabel(tr("Skip bytes:"));
    m_skipBytesSpin = new QSpinBox(); m_skipBytesSpin->setRange(0, 1024); m_skipBytesSpin->setFixedWidth(66);
    auto *lineSkipLbl = new QLabel(tr("Line skip:"));
    m_lineSkipSpin = new QSpinBox(); m_lineSkipSpin->setRange(0, 1024); m_lineSkipSpin->setFixedWidth(66);
    m_skipBytesSpin->setFont(UI::fixedFont());
    m_lineSkipSpin->setFont(UI::fixedFont());
    fl->addRow(tr("Data organization:"), m_dataOrgCombo);
    skipLbl->setBuddy(m_skipBytesSpin);
    UI::setFieldHelp(m_skipBytesSpin, tr("Bytes to skip before the first stored value of this map."));
    lineSkipLbl->setBuddy(m_lineSkipSpin);
    UI::setFieldHelp(m_lineSkipSpin, tr("Number of bytes to skip between rows of map values."));
    paddingRow->addWidget(skipLbl);
    paddingRow->addWidget(m_skipBytesSpin);
    paddingRow->addSpacing(Theme::spaceS);
    paddingRow->addWidget(lineSkipLbl);
    paddingRow->addWidget(m_lineSkipSpin);
    paddingRow->addStretch();
    fl->addRow(QString(), paddingRow);

    fl->addRow(UI::makeSectionHeader(tr("Value display")));
    fl->addRow(UI::makeHelpLabel(tr("Use Display in the map editor to switch between raw, converted, and difference values.")));

    auto *chkRow = new QHBoxLayout();
    m_signCheck  = new QCheckBox(tr("Sign"));
    m_recipCheck = new QCheckBox(tr("Reciprocal (1/x)"));
    UI::setFieldHelp(m_signCheck, tr("Read integer values as signed, so stored values can represent negative numbers."));
    chkRow->addWidget(m_signCheck);
    chkRow->addSpacing(12);
    chkRow->addWidget(m_recipCheck);
    chkRow->addStretch();
    fl->addRow(QString(), chkRow);

    // Factor / offset group
    auto *fctGroup = new QGroupBox(tr("Factor, offset"));
    auto *fgl = new QFormLayout(fctGroup);
    fgl->setSpacing(Theme::spaceXS);
    fgl->addRow(UI::makeHelpLabel(tr("Displayed value = raw value × factor + offset")));

    m_factorSpin = new QDoubleSpinBox();
    m_factorSpin->setRange(-1e9, 1e9); m_factorSpin->setDecimals(12);
    m_factorSpin->setSingleStep(0.001); m_factorSpin->setFixedWidth(140);
    m_factorSpin->setFont(UI::fixedFont());
    UI::setFieldHelp(m_factorSpin, tr("Convert a stored value to its displayed value: raw value × factor + offset."));
    fgl->addRow(tr("Factor:"), m_factorSpin);

    m_offsetSpin = new QDoubleSpinBox();
    m_offsetSpin->setRange(-1e9, 1e9); m_offsetSpin->setDecimals(12);
    m_offsetSpin->setSingleStep(0.001); m_offsetSpin->setFixedWidth(140);
    m_offsetSpin->setFont(UI::fixedFont());
    UI::setFieldHelp(m_offsetSpin, tr("Convert a stored value to its displayed value: raw value × factor + offset."));
    fgl->addRow(tr("Offset:"), m_offsetSpin);
    fl->addRow(fctGroup);

    fl->addRow(makeSeparator());

    // Precision
    auto *precRow = new QHBoxLayout();
    m_precSpin = new QSpinBox(); m_precSpin->setRange(0, 100); m_precSpin->setFixedWidth(60);
    precRow->addWidget(new QLabel(tr("Decimals:")));
    precRow->addWidget(m_precSpin);
    precRow->addStretch();
    fl->addRow(tr("Precision:"), precRow);

    return w;
}

QWidget *MapPropertiesDialog::buildAxisTab(bool isX)
{
    auto *w  = new QWidget();
    auto *fl = new QFormLayout(w);
    fl->setLabelAlignment(Qt::AlignRight);
    fl->setRowWrapPolicy(QFormLayout::WrapLongRows);
    fl->setHorizontalSpacing(Theme::spaceM);
    fl->setVerticalSpacing(Theme::spaceS);
    fl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);

    QLineEdit       *&descEdit     = isX ? m_xDescEdit     : m_yDescEdit;
    QLineEdit       *&unitEdit     = isX ? m_xUnitEdit     : m_yUnitEdit;
    QLineEdit       *&idField      = isX ? m_xIdField      : m_yIdField;
    QComboBox       *&dataSrcCb    = isX ? m_xDataSrcCombo : m_yDataSrcCombo;
    QLineEdit       *&addrEdit     = isX ? m_xAddrEdit     : m_yAddrEdit;
    QComboBox       *&dataOrgCb    = isX ? m_xDataOrgCombo : m_yDataOrgCombo;
    QSpinBox        *&skipBytesSpin= isX ? m_xSkipBytesSpin: m_ySkipBytesSpin;
    QLineEdit       *&sigByteEdit  = isX ? m_xSigByteEdit  : m_ySigByteEdit;
    QCheckBox       *&signCheck    = isX ? m_xSignCheck    : m_ySignCheck;
    QCheckBox       *&recipCheck   = isX ? m_xRecipCheck   : m_yRecipCheck;
    QCheckBox       *&reverseCheck = isX ? m_xReverseCheck : m_yReverseCheck;
    QDoubleSpinBox  *&factorSpin   = isX ? m_xFactorSpin   : m_yFactorSpin;
    QDoubleSpinBox  *&offsetSpin   = isX ? m_xOffsetSpin   : m_yOffsetSpin;
    QSpinBox        *&precSpin     = isX ? m_xPrecSpin     : m_yPrecSpin;

    fl->addRow(UI::makeSectionHeader(tr("Axis identity")));
    fl->addRow(UI::makeHelpLabel(isX
        ? tr("The X axis labels the columns across the top, for example engine speed (RPM).")
        : tr("The Y axis labels the rows down the left side, for example engine load (LOAD).")));

    descEdit = new QLineEdit();
    fl->addRow(tr("Description:"), descEdit);

    unitEdit = new QLineEdit(); unitEdit->setFixedWidth(80);
    fl->addRow(tr("Unit:"), unitEdit);
    idField = new QLineEdit();
    idField->setReadOnly(true);
    idField->setFont(UI::fixedFont());
    fl->addRow(tr("Identifier:"), idField);

    // Data source
    dataSrcCb = new QComboBox();
    dataSrcCb->addItem(tr("ROM address"), QStringLiteral("Data Address"));
    dataSrcCb->addItem(tr("From the header"), QStringLiteral("Header-based"));
    dataSrcCb->addItem(tr("Graphic"), QStringLiteral("Graphic"));
    dataSrcCb->addItem(QStringLiteral("EEPROM"), QStringLiteral("EEPROM"));
    dataSrcCb->addItem(tr("Fixed / index"), QStringLiteral("Fixed / Index"));
    dataSrcCb->setMinimumWidth(140);
    UI::setFieldHelp(dataSrcCb, tr("Select where the axis gets its values. Fixed / Index uses the index positions."));
    fl->addRow(tr("Data source:"), dataSrcCb);

    fl->addRow(UI::makeSectionHeader(tr("Axis storage")));

    // Start address
    addrEdit = new QLineEdit(); addrEdit->setFixedWidth(120);
    addrEdit->setFont(UI::fixedFont());
    UI::setFieldHelp(addrEdit, tr("Hexadecimal file offset for axis values stored in the ROM."));
    fl->addRow(tr("Start address:"), addrEdit);

    // Padding and signature get their own fields at the same alignment.
    skipBytesSpin = new QSpinBox(); skipBytesSpin->setRange(0, 1024); skipBytesSpin->setFixedWidth(66);
    skipBytesSpin->setFont(UI::fixedFont());
    sigByteEdit = new QLineEdit(); sigByteEdit->setFixedWidth(66); sigByteEdit->setFont(UI::fixedFont());
    UI::setFieldHelp(sigByteEdit, tr("An optional identifying byte recorded with this axis. Enter it in hexadecimal, for example 0xA5."));
    fl->addRow(tr("Skip bytes:"), skipBytesSpin);
    fl->addRow(tr("Sig byte (hex):"), sigByteEdit);

    // Data organization
    dataOrgCb = dataOrgCombo();
    UI::setFieldHelp(dataOrgCb, tr("Sets the value width and byte order. LoHi puts the low byte first. HiLo puts the high byte first."));
    fl->addRow(tr("Data organization:"), dataOrgCb);

    // Checkboxes row
    auto *chkRow = new QHBoxLayout();
    signCheck = new QCheckBox(tr("Sign"));
    recipCheck = new QCheckBox(tr("Reciprocal (1/x)"));
    reverseCheck = new QCheckBox(tr("Reverse direction"));
    chkRow->addWidget(signCheck);
    chkRow->addSpacing(12);
    chkRow->addWidget(recipCheck);
    chkRow->addSpacing(12);
    chkRow->addWidget(reverseCheck);
    chkRow->addStretch();
    fl->addRow(QString(), chkRow);

    fl->addRow(UI::makeSectionHeader(tr("Axis display")));

    // Factor / offset
    auto *fctGroup = new QGroupBox(tr("Factor, offset"));
    auto *fgl = new QFormLayout(fctGroup);
    fgl->setSpacing(Theme::spaceXS);
    fgl->addRow(UI::makeHelpLabel(tr("Displayed value = raw value × factor + offset")));

    factorSpin = new QDoubleSpinBox();
    factorSpin->setRange(-1e9, 1e9); factorSpin->setDecimals(12);
    factorSpin->setSingleStep(0.001); factorSpin->setFixedWidth(140);
    factorSpin->setFont(UI::fixedFont());
    UI::setFieldHelp(factorSpin, tr("Convert a stored value to its displayed value: raw value × factor + offset."));
    fgl->addRow(tr("Factor:"), factorSpin);

    offsetSpin = new QDoubleSpinBox();
    offsetSpin->setRange(-1e9, 1e9); offsetSpin->setDecimals(12);
    offsetSpin->setSingleStep(0.001); offsetSpin->setFixedWidth(140);
    offsetSpin->setFont(UI::fixedFont());
    UI::setFieldHelp(offsetSpin, tr("Convert a stored value to its displayed value: raw value × factor + offset."));
    fgl->addRow(tr("Offset:"), offsetSpin);
    fl->addRow(fctGroup);

    // Precision
    auto *precRow = new QHBoxLayout();
    precSpin = new QSpinBox(); precSpin->setRange(0, 100); precSpin->setFixedWidth(60);
    precRow->addWidget(precSpin);
    precRow->addStretch();
    fl->addRow(tr("Precision:"), precRow);

    return w;
}

QWidget *MapPropertiesDialog::buildCommentTab()
{
    auto *w  = new QWidget();
    auto *vl = new QVBoxLayout(w);
    vl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    vl->setSpacing(Theme::spaceS);

    auto *lbl = UI::makeSectionHeader(tr("User notes / comments:"));
    m_commentEdit = new QPlainTextEdit();
    const QString notesHelp = tr("Record what the map does or how its values were verified.");
    UI::setFieldHelp(m_commentEdit, notesHelp);
    m_commentEdit->setAccessibleName(lbl->text());
    lbl->setBuddy(m_commentEdit);
    vl->addWidget(lbl);
    vl->addWidget(UI::makeHelpLabel(notesHelp));
    vl->addWidget(m_commentEdit, 1);
    return w;
}

QWidget *MapPropertiesDialog::buildToolsTab()
{
    auto *w  = new QWidget();
    auto *vl = new QVBoxLayout(w);
    vl->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    vl->setSpacing(Theme::spaceM);

    auto *exportBtn = new QPushButton(tr("Export map data to CSV…"));
    auto *copyBtn   = new QPushButton(tr("Copy raw values to clipboard"));
    auto *findBtn   = new QPushButton(tr("Search axis in ROM…"));

    auto *exportCard = UI::makeCard();
    auto *exportLayout = new QVBoxLayout(exportCard);
    exportLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    exportLayout->setSpacing(Theme::spaceS);
    exportLayout->addWidget(UI::makeSectionHeader(tr("Export map data")));
    exportLayout->addWidget(UI::makeHelpLabel(
        tr("CSV files open in a spreadsheet. Raw values are the numbers stored in the ROM.")));
    auto *exportRow = new QHBoxLayout();
    exportRow->addWidget(exportBtn);
    exportRow->addWidget(copyBtn);
    exportRow->addStretch(1);
    exportLayout->addLayout(exportRow);
    vl->addWidget(exportCard);

    auto *findCard = UI::makeCard();
    auto *findLayout = new QVBoxLayout(findCard);
    findLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    findLayout->setSpacing(Theme::spaceS);
    findLayout->addWidget(UI::makeSectionHeader(tr("Locate axis values")));
    findLayout->addWidget(UI::makeHelpLabel(tr("Axis values are the numbers shown along the column and row headers.")));
    findLayout->addWidget(findBtn, 0, Qt::AlignLeft);
    vl->addWidget(findCard);
    vl->addStretch();
    return w;
}

// ─────────────────────────────────────────────────────────────────────────────
// Populate from m_result
// ─────────────────────────────────────────────────────────────────────────────

void MapPropertiesDialog::populateMap()
{
    const MapInfo &m = m_result;
    m_nameEdit->setText(m.name);
    m_descEdit->setText(m.description);
    m_unitEdit->setText(m.scaling.unit);
    if (m_folderCombo) {
        if (m_folderCombo->findText(m.folderPath) < 0 && !m.folderPath.isEmpty())
            m_folderCombo->addItem(m.folderPath);
        m_folderCombo->setCurrentText(m.folderPath);
    }
    m_idField->setText(m.id.isEmpty() ? m.name : m.id);
    m_idField->setCursorPosition(0);
    UI::setFieldHelp(m_idField, m_idField->text());

    // OLS convention: show file offset of where map DATA starts
    m_addrEdit->setText(QString("%1").arg(m.address + m.mapDataOffset, 0, 16).toUpper());

    // Type combo
    int typeIdx = m_typeCombo->findData(m.type);
    m_typeCombo->setCurrentIndex(typeIdx >= 0 ? typeIdx : 0);

    m_colsSpin->setValue(m.dimensions.x);
    m_rowsSpin->setValue(m.dimensions.y);

    setDataOrg(m_dataOrgCombo, m.dataSize, m_byteOrder);
    m_skipBytesSpin->setValue((int)m.mapDataOffset);
    if (m_lineSkipSpin) m_lineSkipSpin->setValue(m.getSideProp("LineSkipBytes").toInt());

    m_signCheck->setChecked(m.dataSigned);
    if (m_recipCheck) m_recipCheck->setChecked(m.getSideProp("bKehrwert").toBool());

    m_factorSpin->setValue(m.scaling.linA);
    m_offsetSpin->setValue(m.scaling.linB);
    m_precSpin->setValue(precisionFromFormat(m.scaling));
}

void MapPropertiesDialog::populateAxis(bool isX)
{
    const AxisInfo &ax = isX ? m_result.xAxis : m_result.yAxis;

    QLineEdit      *descEdit   = isX ? m_xDescEdit   : m_yDescEdit;
    QLineEdit      *unitEdit   = isX ? m_xUnitEdit   : m_yUnitEdit;
    QLineEdit      *idField    = isX ? m_xIdField    : m_yIdField;
    QComboBox      *dataSrcCb  = isX ? m_xDataSrcCombo : m_yDataSrcCombo;
    QLineEdit      *addrEdit   = isX ? m_xAddrEdit   : m_yAddrEdit;
    QComboBox      *dataOrgCb  = isX ? m_xDataOrgCombo : m_yDataOrgCombo;
    QSpinBox       *skipBytesSpin = isX ? m_xSkipBytesSpin : m_ySkipBytesSpin;
    QLineEdit      *sigByteEdit= isX ? m_xSigByteEdit: m_ySigByteEdit;
    QCheckBox      *signCheck  = isX ? m_xSignCheck  : m_ySignCheck;
    QCheckBox      *recipCheck = isX ? m_xRecipCheck : m_yRecipCheck;
    QCheckBox      *reverseCheck= isX ? m_xReverseCheck: m_yReverseCheck;
    QDoubleSpinBox *factorSpin = isX ? m_xFactorSpin : m_yFactorSpin;
    QDoubleSpinBox *offsetSpin = isX ? m_xOffsetSpin : m_yOffsetSpin;
    QSpinBox       *precSpin   = isX ? m_xPrecSpin   : m_yPrecSpin;

    descEdit->setText(ax.inputName);
    unitEdit->setText(ax.scaling.unit);
    const bool hasIdentifier = !ax.inputName.trimmed().isEmpty();
    idField->setText(hasIdentifier ? ax.inputName : QString());
    idField->setPlaceholderText(tr("No identifier is defined for this axis."));
    idField->setCursorPosition(0);
    UI::setFieldHelp(idField, hasIdentifier ? ax.inputName : idField->placeholderText());
    if (dataSrcCb) {
        QString srcStr = m_result.getSideProp(isX ? "StuetzX.DataSrc" : "StuetzY.DataSrc").toString();
        int idx = dataSrcCb->findData(srcStr);
        dataSrcCb->setCurrentIndex(idx >= 0 ? idx : 0);
    }
    addrEdit->setText(ax.hasPtsAddress
        ? QString("0x%1").arg(ax.ptsAddress, 0, 16).toUpper()
        : QString());
    setDataOrg(dataOrgCb, ax.ptsDataSize, m_byteOrder);
    if (skipBytesSpin) skipBytesSpin->setValue(m_result.getSideProp(isX ? "StuetzX.SkipBytes" : "StuetzY.SkipBytes").toInt());
    if (sigByteEdit) {
        uint32_t sig = m_result.getSideProp(isX ? "StuetzX.SignaturByte" : "StuetzY.SignaturByte").toUInt();
        sigByteEdit->setText(sig > 0 ? QString("0x%1").arg(sig, 2, 16, QChar('0')).toUpper() : QString());
    }
    signCheck->setChecked(ax.ptsSigned);
    if (recipCheck) recipCheck->setChecked(m_result.getSideProp(isX ? "StuetzX.bKehrwert" : "StuetzY.bKehrwert").toBool());
    if (reverseCheck) reverseCheck->setChecked(m_result.getSideProp(isX ? "StuetzX.bRueckwaerts" : "StuetzY.bRueckwaerts").toBool());

    factorSpin->setValue(ax.scaling.linA);
    offsetSpin->setValue(ax.scaling.linB);
    precSpin->setValue(precisionFromFormat(ax.scaling));
}

void MapPropertiesDialog::populateComment()
{
    m_commentEdit->setPlainText(m_result.userNotes);
}

// ─────────────────────────────────────────────────────────────────────────────
// Collect → apply → accept
// ─────────────────────────────────────────────────────────────────────────────

void MapPropertiesDialog::collectMap()
{
    m_result.name        = m_nameEdit->text().trimmed();
    m_result.description = m_descEdit->text().trimmed();
    m_result.scaling.unit = m_unitEdit->text().trimmed();
    if (m_folderCombo) m_result.folderPath = m_folderCombo->currentText().trimmed();

    // Address: user sees address+mapDataOffset (OLS convention), reverse to get address
    bool ok;
    uint32_t displayAddr = m_addrEdit->text().trimmed().toUInt(&ok, 16);
    if (ok) {
        uint32_t oldOffset = m_result.mapDataOffset; // read before overwrite below
        uint32_t newAddress = (displayAddr >= oldOffset) ? displayAddr - oldOffset : displayAddr;
        int32_t delta = (int32_t)newAddress - (int32_t)m_result.address;
        m_result.rawAddress = (uint32_t)((int32_t)m_result.rawAddress + delta);
        m_result.address    = newAddress;
    }

    // Type
    const QString t = m_typeCombo->currentData().toString();
    if (t == "MAP" || t == "CURVE" || t == "VALUE" || t == "VAL_BLK")
        m_result.type = t;

    m_result.dimensions.x = m_colsSpin->value();
    m_result.dimensions.y = m_rowsSpin->value();
    m_result.xAxis.ptsCount = m_result.dimensions.x;
    m_result.yAxis.ptsCount = m_result.dimensions.y;

    auto [ds, bo] = fromDataOrg(m_dataOrgCombo);
    m_result.dataSize  = ds;
    m_byteOrder        = bo;
    m_result.mapDataOffset = (uint32_t)m_skipBytesSpin->value();
    if (m_lineSkipSpin) m_result.setSideProp("LineSkipBytes", m_lineSkipSpin->value());

    m_result.dataSigned = m_signCheck->isChecked();
    m_result.scaling.linA  = m_factorSpin->value();
    m_result.scaling.linB  = m_offsetSpin->value();
    m_result.scaling.format = formatFromPrecision(m_precSpin->value());
    if (m_recipCheck) m_result.setSideProp("bKehrwert", m_recipCheck->isChecked() ? 1 : 0);
    if (m_result.scaling.linA != 1.0 || m_result.scaling.linB != 0.0) {
        m_result.scaling.type = CompuMethod::Type::Linear;
    } else {
        m_result.scaling.type = CompuMethod::Type::Identical;
    }
    m_result.hasScaling = (m_result.scaling.type != CompuMethod::Type::Identical);
}

void MapPropertiesDialog::collectAxis(bool isX)
{
    AxisInfo &ax = isX ? m_result.xAxis : m_result.yAxis;

    QLineEdit      *descEdit   = isX ? m_xDescEdit   : m_yDescEdit;
    QLineEdit      *unitEdit   = isX ? m_xUnitEdit   : m_yUnitEdit;
    QComboBox      *dataSrcCb  = isX ? m_xDataSrcCombo : m_yDataSrcCombo;
    QLineEdit      *addrEdit   = isX ? m_xAddrEdit   : m_yAddrEdit;
    QComboBox      *dataOrgCb  = isX ? m_xDataOrgCombo : m_yDataOrgCombo;
    QSpinBox       *skipBytesSpin = isX ? m_xSkipBytesSpin : m_ySkipBytesSpin;
    QLineEdit      *sigByteEdit= isX ? m_xSigByteEdit: m_ySigByteEdit;
    QCheckBox      *signCheck  = isX ? m_xSignCheck  : m_ySignCheck;
    QCheckBox      *recipCheck = isX ? m_xRecipCheck : m_yRecipCheck;
    QCheckBox      *reverseCheck= isX ? m_xReverseCheck: m_yReverseCheck;
    QDoubleSpinBox *factorSpin = isX ? m_xFactorSpin : m_yFactorSpin;
    QDoubleSpinBox *offsetSpin = isX ? m_xOffsetSpin : m_yOffsetSpin;
    QSpinBox       *precSpin   = isX ? m_xPrecSpin   : m_yPrecSpin;

    ax.inputName     = descEdit->text().trimmed();
    ax.scaling.unit  = unitEdit->text().trimmed();
    if (dataSrcCb) m_result.setSideProp(isX ? "StuetzX.DataSrc" : "StuetzY.DataSrc", dataSrcCb->currentData());

    bool ok;
    uint32_t addr = addrEdit->text().trimmed().toUInt(&ok, 16);
    if (ok) { ax.ptsAddress = addr; ax.hasPtsAddress = true; }

    auto [ds, bo] = fromDataOrg(dataOrgCb);
    ax.ptsDataSize = ds;

    if (skipBytesSpin) m_result.setSideProp(isX ? "StuetzX.SkipBytes" : "StuetzY.SkipBytes", skipBytesSpin->value());
    if (sigByteEdit) {
        bool okHex;
        uint32_t sig = sigByteEdit->text().trimmed().toUInt(&okHex, 16);
        if (okHex) m_result.setSideProp(isX ? "StuetzX.SignaturByte" : "StuetzY.SignaturByte", sig);
    }
    ax.ptsSigned = signCheck->isChecked();
    if (recipCheck) m_result.setSideProp(isX ? "StuetzX.bKehrwert" : "StuetzY.bKehrwert", recipCheck->isChecked() ? 1 : 0);
    if (reverseCheck) m_result.setSideProp(isX ? "StuetzX.bRueckwaerts" : "StuetzY.bRueckwaerts", reverseCheck->isChecked() ? 1 : 0);

    ax.scaling.linA   = factorSpin->value();
    ax.scaling.linB   = offsetSpin->value();
    ax.scaling.format = formatFromPrecision(precSpin->value());
    if (ax.scaling.linA != 1.0 || ax.scaling.linB != 0.0) {
        ax.scaling.type = CompuMethod::Type::Linear;
    } else {
        ax.scaling.type = CompuMethod::Type::Identical;
    }
    ax.hasScaling = (ax.scaling.type != CompuMethod::Type::Identical);
}

void MapPropertiesDialog::collectComment()
{
    m_result.userNotes = m_commentEdit->toPlainText();
}

void MapPropertiesDialog::apply()
{
    collectMap();
    collectAxis(true);
    collectAxis(false);
    collectComment();
    accept();
}
