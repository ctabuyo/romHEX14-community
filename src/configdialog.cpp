/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "appconfig.h"
#include "uiicons.h"
#include "uiwidgets.h"
#include "configdialog.h"
#include "appconstants.h"
#include "uiscale.h"
#include <QDesktopServices>
#include <QTimer>
#include <QToolButton>
#include <QUrl>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QColorDialog>
#include <QFrame>
#include <QFormLayout>
#include <QSettings>
#include <QCloseEvent>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QGuiApplication>
#include <QInputDialog>
#include <QMessageBox>
#include <QRadioButton>
#include <QScreen>
#include <QSlider>
#include <QTabWidget>
#include <QStandardPaths>
#include <cmath>
#include <utility>

static void applySwatchStyle(QPushButton *btn, const QColor &col)
{
    auto linear = [](qreal component) {
        return component <= 0.04045 ? component / 12.92
            : std::pow((component + 0.055) / 1.055, 2.4);
    };
    const qreal luminance = 0.2126 * linear(col.redF())
        + 0.7152 * linear(col.greenF()) + 0.0722 * linear(col.blueF());
    const QString face = luminance > 0.179 ? QStringLiteral("#000000") : QStringLiteral("#ffffff");
    const QString hex = col.name(QColor::HexRgb).toUpper();
    btn->setText(hex);
    btn->setStyleSheet(QStringLiteral(
        "QPushButton { background:%1; color:%2; border:1px solid %3; border-radius:4px;"
        " padding:2px 5px; }"
        "QPushButton:hover, QPushButton:focus { border-color:%4; }")
        .arg(hex, face, Theme::border(), Theme::accent()));
}

static QPushButton *makeSwatchBtn(const QColor &col)
{
    auto *btn = new QPushButton;
    btn->setFixedWidth(88);
    btn->setMinimumHeight(25);
    btn->setFont(UI::fixedFont(9));
    btn->setCursor(Qt::PointingHandCursor);
    applySwatchStyle(btn, col);
    return btn;
}

static QFrame *makeSettingsDivider(QWidget *parent = nullptr)
{
    auto *divider = new QFrame(parent);
    divider->setFixedHeight(1);
    auto updateColor = [divider]() {
        const QString style = QStringLiteral("background:%1;").arg(Theme::border());
        if (divider->styleSheet() != style)
            divider->setStyleSheet(style);
    };
    updateColor();
    QObject::connect(&AppConfig::instance(), &AppConfig::colorsChanged, divider, updateColor);
    return divider;
}

// ── ConfigDialog ────────────────────────────────────────────────────────────

ConfigDialog::ConfigDialog(QWidget *parent)
    : QDialog(parent)
    , m_working(AppConfig::instance().colors)
    , m_original(AppConfig::instance().colors)
    , m_origStyle(AppConfig::instance().waveStyle)
    , m_origLongNames(AppConfig::instance().showLongMapNames)
{
    setWindowTitle(tr("Configuration"));
    // Never demand more than the screen can show — at high UI scales a fixed
    // 660x560 minimum can push the button row off-screen and lock the user
    // out of Apply entirely.
    {
        QScreen *scr = parent ? parent->screen()
                              : QGuiApplication::primaryScreen();
        const QSize avail = scr ? scr->availableGeometry().size()
                                : QSize(660, 560);
        const QSize fit(qMin(680, avail.width() - 20),
                        qMin(520, avail.height() - 40));
        setMinimumSize(fit);
        resize(qMin(800, avail.width() - 20), qMin(650, avail.height() - 40));
    }
    setModal(true);

    Theme::setLocalStyleSheet(this,
        "QScrollArea { border:none; }"
        "QWidget#settingsContentRow { background:transparent; }"
        "QWidget[settingsColorRow='true'] { border-bottom:1px solid ${uiBorder}; }"
        "QLabel#settingsScaleValue { border:1px solid ${uiBorder}; border-radius:4px;"
        " background:${uiBg}; color:${uiText}; padding:3px 5px; font-weight:600; }");

    m_nav = new QListWidget(this);
    m_nav->setFixedWidth(156);
    m_nav->setAccessibleName(tr("Settings sections"));
    Theme::setLocalStyleSheet(m_nav,
        "QListWidget { border-top:none; border-left:none; border-bottom:none; }"
        "QListWidget::item { padding:9px 12px; border-left:3px solid transparent; }"
        "QListWidget::item:selected { color:${uiOnAccent}; border-left-color:${uiOnAccent}; font-weight:600; }");

    m_nav->setIconSize(QSize(16, 16));
    new QListWidgetItem(tr("Appearance & Colors"), m_nav);
    new QListWidgetItem(tr("Display"), m_nav);
    new QListWidgetItem(tr("AI"), m_nav);
    m_nav->setCurrentRow(0);
    const auto refreshNavigationIcons = [this] {
        const UI::Glyph glyphs[] = {UI::Glyph::Settings, UI::Glyph::Eye, UI::Glyph::Assistant};
        const QColor selected(Theme::resolveStyleSheet(QStringLiteral("${uiOnAccent}")));
        for (int row = 0; row < m_nav->count(); ++row) {
            m_nav->item(row)->setIcon(row == m_nav->currentRow()
                ? UI::icon(glyphs[row], selected, 16) : UI::icon(glyphs[row], 16));
        }
    };
    refreshNavigationIcons();
    connect(m_nav, &QListWidget::currentRowChanged, this, refreshNavigationIcons);
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, refreshNavigationIcons);

    m_stack = new QStackedWidget(this);
    buildColorsPage();
    buildDisplayPage();
    buildAIPage();

    auto *btnReset  = new QPushButton(tr("Reset Defaults"));
    m_btnCancel      = new QPushButton(tr("Close"));
    m_btnApply       = new QPushButton(tr("Apply"));
    m_btnApply->setEnabled(false);
    m_btnApply->setObjectName("primary");

    m_applyStatusLbl = UI::makeHelpLabel(QString(), this);
    m_applyStatusGlyph = new QLabel(this);
    m_applyStatusGlyph->setFixedSize(15, 15);
    m_applyStatusGlyph->hide();

    connect(btnReset, &QPushButton::clicked, this, [this]() {
        AppConfig::applyDefaults(m_working);
        const WaveStyle defStyle;
        if (m_waveShapeCombo) {
            QSignalBlocker b1(m_waveShapeCombo), b2(m_waveWidthSpin),
                           b3(m_waveDotSpin),    b4(m_waveFillCheck);
            m_waveShapeCombo->setCurrentIndex(static_cast<int>(defStyle.shape));
            m_waveWidthSpin->setValue(defStyle.lineWidth);
            m_waveDotSpin->setValue(defStyle.dotSize);
            m_waveFillCheck->setChecked(defStyle.fillUnderCurve);
        }
        refreshSwatches();
        previewNow();
        markDirty();
    });
    connect(m_btnCancel, &QPushButton::clicked, this, &ConfigDialog::reject);
    connect(m_btnApply,  &QPushButton::clicked, this, [this]() {
        previewNow();                       // AppConfig now holds the working state
        AppConfig::instance().save();
        saveAISettings();
        saveScaleSettings();
        // The applied state becomes the new revert baseline for Cancel
        m_original      = m_working;
        m_origStyle     = AppConfig::instance().waveStyle;
        m_origLongNames = AppConfig::instance().showLongMapNames;

        emit settingsApplied();
        setDirty(false);

        showApplyStatus(tr("Settings applied."));
    });

    auto *btnRow = new QHBoxLayout;
    btnRow->setContentsMargins(18, 10, 18, 14);
    btnRow->addWidget(btnReset);
    btnRow->addStretch();
    btnRow->addWidget(m_applyStatusGlyph);
    btnRow->addWidget(m_applyStatusLbl);
    btnRow->addSpacing(8);
    btnRow->addWidget(m_btnCancel);
    btnRow->addSpacing(8);
    btnRow->addWidget(m_btnApply);

    auto *split = new QHBoxLayout;
    split->setContentsMargins(0,0,0,0);
    split->setSpacing(0);
    split->addWidget(m_nav);
    split->addWidget(m_stack, 1);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0,0,0,0);
    root->setSpacing(0);
    root->addWidget(UI::makeDialogIntro(tr("Configuration"),
        tr("Set up your workspace, display, and AI connection."), this));
    root->addLayout(split, 1);
    root->addWidget(makeSettingsDivider(this));
    root->addLayout(btnRow);

    connect(m_nav, &QListWidget::currentRowChanged, m_stack, &QStackedWidget::setCurrentIndex);

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/ConfigDialog").toByteArray());

    // A geometry saved under a different UI scale can be bigger than this
    // screen — clamp so the button row stays reachable.
    if (QScreen *scr = parent ? parent->screen()
                              : QGuiApplication::primaryScreen()) {
        const QRect a = scr->availableGeometry();
        if (width() > a.width() || height() > a.height())
            resize(qMin(width(), a.width()), qMin(height(), a.height()));
        if (!a.contains(frameGeometry()))
            move(qBound(a.left(), x(), qMax(a.left(), a.right() - width())),
                 qBound(a.top(),  y(), qMax(a.top(), a.bottom() - height())));
    }
}

void ConfigDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/ConfigDialog", saveGeometry());
    QDialog::closeEvent(event);
}

// ── Live preview ────────────────────────────────────────────────────────────

void ConfigDialog::previewNow()
{
    auto &cfg = AppConfig::instance();
    cfg.colors = m_working;
    if (m_waveShapeCombo) {
        cfg.waveStyle.shape =
            static_cast<WaveStyle::Shape>(m_waveShapeCombo->currentIndex());
        cfg.waveStyle.lineWidth      = m_waveWidthSpin->value();
        cfg.waveStyle.dotSize        = m_waveDotSpin->value();
        cfg.waveStyle.fillUnderCurve = m_waveFillCheck->isChecked();
    }
    if (m_showLongNamesCheck)
        cfg.showLongMapNames = m_showLongNamesCheck->isChecked();
    emit cfg.colorsChanged();
    emit cfg.displaySettingsChanged();
}

void ConfigDialog::revertPreview()
{
    auto &cfg = AppConfig::instance();
    cfg.colors           = m_original;
    cfg.waveStyle        = m_origStyle;
    cfg.showLongMapNames = m_origLongNames;
    emit cfg.colorsChanged();
    emit cfg.displaySettingsChanged();
}

void ConfigDialog::refreshSwatches()
{
    for (const auto &sw : m_swatches)
        applySwatchStyle(sw.first, *sw.second);
}

void ConfigDialog::reject()
{
    revertPreview();
    QDialog::reject();
}

QWidget *ConfigDialog::makeColorRow(const QString &label, QColor &colorRef)
{
    auto *row = new QWidget;
    row->setObjectName("settingsContentRow");
    row->setProperty("settingsColorRow", true);
    auto *lay = new QHBoxLayout(row);
    lay->setContentsMargins(4, 2, 4, 2);
    lay->setSpacing(10);

    auto *lbl = new QLabel(label);
    lbl->setMinimumWidth(92);
    lbl->setWordWrap(true);

    auto *btn = makeSwatchBtn(colorRef);
    btn->setAccessibleName(label);
    lbl->setBuddy(btn);
    m_swatches.append({btn, &colorRef});
    connect(btn, &QPushButton::clicked, this, [this, btn, &colorRef]() {
        const QColor before = colorRef;
        QColorDialog dlg(before, this);
        dlg.setWindowTitle(tr("Choose Color"));
        dlg.setOption(QColorDialog::ShowAlphaChannel);
        // Preview every color the user hovers/drags in the picker
        connect(&dlg, &QColorDialog::currentColorChanged, this,
                [this, btn, &colorRef](const QColor &c) {
            if (!c.isValid()) return;
            colorRef = c;
            applySwatchStyle(btn, c);
            previewNow();
        });
        const bool accepted = dlg.exec() == QDialog::Accepted
                              && dlg.selectedColor().isValid();
        colorRef = accepted ? dlg.selectedColor() : before;
        applySwatchStyle(btn, colorRef);
        previewNow();
    });

    lay->addWidget(lbl, 1);
    lay->addWidget(btn);
    return row;
}

// ── AI support-tier helpers ───────────────────────────────────────────────────
// tier 0 = green/best  1 = amber/good  2 = red/limited
static const QColor kTierColors[] = {
    QColor(0x3f, 0xb9, 0x50),   // green
    QColor(0xd2, 0x99, 0x22),   // amber
    QColor(0xf8, 0x51, 0x49),   // red
};

static QIcon tierIcon(int tier)
{
    const UI::Glyph glyphs[] = {UI::Glyph::CheckCircle, UI::Glyph::Info, UI::Glyph::AlertCircle};
    const int index = qBound(0, tier, 2);
    const bool light = QColor(Theme::bgRoot()).lightness() > 128;
    const QColor ink = light ? kTierColors[index].darker(160) : kTierColors[index];
    return UI::icon(glyphs[index], ink, 15);
}

static QWidget *makeLegendRow(int tier, const QString &text)
{
    auto *row  = new QWidget;
    row->setObjectName("settingsContentRow");
    auto *hbox = new QHBoxLayout(row);
    hbox->setContentsMargins(0, 2, 0, 2);
    hbox->setSpacing(8);

    auto *dot = new QLabel;
    dot->setPixmap(tierIcon(tier).pixmap(QSize(15, 15), row->devicePixelRatioF()));
    dot->setFixedSize(15, 15);
    dot->setAlignment(Qt::AlignCenter);

    auto *lbl = UI::makeHelpLabel(text, row);

    hbox->addWidget(dot, 0, Qt::AlignTop);
    hbox->addWidget(lbl, 1);
    return row;
}

void ConfigDialog::buildColorsPage()
{
    auto *content = new QWidget;
    auto *vbox = new QVBoxLayout(content);
    vbox->setContentsMargins(14, 14, 14, 14);
    vbox->setSpacing(10);

    // ── Theme Presets ─────────────────────────────────────────────────────────
    {
        auto *presets = UI::makeCard(content);
        auto *presetLayout = new QVBoxLayout(presets);
        presetLayout->setContentsMargins(12, 10, 12, 10);
        presetLayout->setSpacing(8);

        auto *themeRow = new QHBoxLayout();
        themeRow->setSpacing(10);
        auto *themeLabel = new QLabel(tr("Theme Preset:"));
        themeLabel->setProperty("dialogRole", "heading");
        m_themeCombo = new QComboBox();
        m_themeCombo->setMinimumWidth(160);
        themeLabel->setBuddy(m_themeCombo);
        auto *presetCopy = new QVBoxLayout;
        presetCopy->setSpacing(3);
        presetCopy->addWidget(themeLabel);
        presetCopy->addWidget(UI::makeHelpLabel(
            tr("Theme changes preview immediately. Click Apply to keep them."), presets));
        reloadThemeCombo();

        connect(m_themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
                this, [this](int) {
            const QString data = m_themeCombo->currentData().toString();
            if (data.isEmpty() || data == QLatin1String("custom")) {
                updateThemeButtons();
                return;
            }
            if (data.startsWith(QLatin1String("user:"))) {
                AppColors c;
                WaveStyle ws;
                if (AppConfig::importTheme(data.mid(5), c, ws))
                    setWorkingTheme(c, &ws);
            } else {
                for (const auto &t : ColorThemes::all()) {
                    if (data == QLatin1String(t.id)) {
                        setWorkingTheme(t.colors, nullptr);
                        break;
                    }
                }
            }
            updateThemeButtons();
        });

        themeRow->addLayout(presetCopy, 1);
        themeRow->addWidget(m_themeCombo, 0, Qt::AlignVCenter);

        // ── Theme library management + skin file exchange ───────────────
        auto *mgmtRow = new QHBoxLayout();
        mgmtRow->setSpacing(8);
        auto *btnSaveAs = new QPushButton(tr("Save As…"));
        btnSaveAs->setToolTip(tr("Save the current colors as a new theme"));
        m_btnThemeRename = new QPushButton(tr("Rename…"));
        m_btnThemeRename->setToolTip(
            tr("Rename the selected theme (your themes only)"));
        m_btnThemeDelete = new QPushButton(tr("Delete"));
        m_btnThemeDelete->setToolTip(
            tr("Delete the selected theme (built-in themes cannot be "
               "deleted)"));
        auto *btnExport = new QPushButton(tr("Export…"));
        btnExport->setToolTip(tr("Save the current colors and 2D style as a "
                                 "theme file (.rx14theme)"));
        auto *btnImport = new QPushButton(tr("Import…"));
        btnImport->setToolTip(tr("Load a theme file (.rx14theme) — it is "
                                 "added to your themes and previewed live"));
        mgmtRow->addWidget(btnSaveAs);
        mgmtRow->addWidget(m_btnThemeRename);
        mgmtRow->addWidget(m_btnThemeDelete);
        mgmtRow->addStretch();
        mgmtRow->addWidget(btnExport);
        mgmtRow->addWidget(btnImport);

        connect(btnSaveAs, &QPushButton::clicked,
                this, &ConfigDialog::themeSaveAs);
        connect(m_btnThemeRename, &QPushButton::clicked,
                this, &ConfigDialog::themeRename);
        connect(m_btnThemeDelete, &QPushButton::clicked,
                this, &ConfigDialog::themeDelete);
        connect(btnExport, &QPushButton::clicked,
                this, &ConfigDialog::themeExport);
        connect(btnImport, &QPushButton::clicked,
                this, &ConfigDialog::themeImport);

        presetLayout->addLayout(themeRow);
        presetLayout->addWidget(makeSettingsDivider(presets));
        presetLayout->addLayout(mgmtRow);
        vbox->addWidget(presets);
        updateThemeButtons();
    }

    auto *categories = new QTabWidget(content);
    auto addCategory = [categories](const QString &name) {
        auto *page = new QWidget;
        auto *layout = new QVBoxLayout(page);
        layout->setContentsMargins(10, 8, 10, 10);
        layout->setSpacing(10);
        auto *scroll = new QScrollArea(categories);
        scroll->setWidgetResizable(true);
        scroll->setWidget(page);
        categories->addTab(scroll, name);
        return layout;
    };
    auto *workspaceColors = addCategory(tr("Workspace"));
    auto *editorColors = addCategory(tr("Data editors"));
    auto *graphColors = addCategory(tr("Visualizations"));
    vbox->addWidget(categories, 1);

    auto makeColorPanel = [](const QString &title) {
        auto *panel = UI::makeCard();
        auto *rows = new QVBoxLayout(panel);
        rows->setContentsMargins(10, 9, 10, 10);
        rows->setSpacing(3);
        rows->addWidget(UI::makeSectionHeader(title, panel));
        rows->addWidget(makeSettingsDivider(panel));
        return std::pair{panel, rows};
    };

    // ── Map Highlight Bands ──────────────────────────────────────────────────
    auto [grpBands, bandsLay] = makeColorPanel(tr("Map Highlight Bands"));
    bandsLay->addWidget(UI::makeHelpLabel(
        tr("Applied to map regions in the hex editor (cell tint + bar fill), "
           "2D waveform bands, and map overlay table.")));
    bandsLay->addSpacing(4);

    bandsLay->addWidget(makeColorRow(tr("Band 1 — Reds (maps 1, 6, 11...)"),    m_working.mapBand[0]));
    bandsLay->addWidget(makeColorRow(tr("Band 2 — Blues (maps 2, 7, 12...)"),   m_working.mapBand[1]));
    bandsLay->addWidget(makeColorRow(tr("Band 3 — Greens (maps 3, 8, 13...)"),  m_working.mapBand[2]));
    bandsLay->addWidget(makeColorRow(tr("Band 4 — Ambers (maps 4, 9, 14...)"),  m_working.mapBand[3]));
    bandsLay->addWidget(makeColorRow(tr("Band 5 — Purples (maps 5, 10, 15...)"),m_working.mapBand[4]));

    // ── Waveform Curve Colors ────────────────────────────────────────────────
    auto [grpWave, waveLay] = makeColorPanel(tr("2D View — Curve Colors"));

    waveLay->addWidget(makeColorRow(tr("Curve 1 — Row 0 (front)"), m_working.waveRow[0]));
    waveLay->addWidget(makeColorRow(tr("Curve 2 — Row 1"),        m_working.waveRow[1]));
    waveLay->addWidget(makeColorRow(tr("Curve 3 — Row 2"),        m_working.waveRow[2]));
    waveLay->addWidget(makeColorRow(tr("Curve 4 — Row 3"),        m_working.waveRow[3]));
    waveLay->addWidget(makeColorRow(tr("Curve 5 — Row 4"),        m_working.waveRow[4]));
    waveLay->addWidget(makeColorRow(tr("Curve 6 — Row 5"),        m_working.waveRow[5]));
    waveLay->addWidget(makeColorRow(tr("Curve 7 — Row 6"),        m_working.waveRow[6]));
    waveLay->addWidget(makeColorRow(tr("Curve 8 — Row 7 (back)"), m_working.waveRow[7]));

    // ── Hex Editor ──────────────────────────────────────────────────────────
    auto [grpHex, hexLay] = makeColorPanel(tr("Hex Editor"));
    hexLay->addWidget(makeColorRow(tr("Cell area background"),      m_working.hexBg));
    hexLay->addWidget(makeColorRow(tr("Normal byte text"),          m_working.hexText));
    hexLay->addWidget(makeColorRow(tr("Modified byte text / bar"),  m_working.hexModified));
    hexLay->addWidget(makeColorRow(tr("Selected cell fill"),        m_working.hexSelected));
    hexLay->addWidget(makeColorRow(tr("Offset column + sidebar"),   m_working.hexOffset));
    hexLay->addWidget(makeColorRow(tr("Column header background"),  m_working.hexHeaderBg));
    hexLay->addWidget(makeColorRow(tr("Column header text"),        m_working.hexHeaderText));
    hexLay->addWidget(makeColorRow(tr("Bar view — default bar"),    m_working.hexBarDefault));

    // ── Map Overlay ────────────────────────────────────────────────────────
    auto [grpMap, mapLay] = makeColorPanel(tr("Map Overlay"));
    mapLay->addWidget(makeColorRow(tr("Cell background (heat off)"),     m_working.mapCellBg));
    mapLay->addWidget(makeColorRow(tr("Cell text (heat off)"),           m_working.mapCellText));
    mapLay->addWidget(makeColorRow(tr("Modified cell text (heat off)"),  m_working.mapCellModified));
    mapLay->addWidget(makeColorRow(tr("Grid lines (heat off)"),          m_working.mapGridLine));
    mapLay->addWidget(makeColorRow(tr("X axis header background"),       m_working.mapAxisXBg));
    mapLay->addWidget(makeColorRow(tr("X axis header text"),             m_working.mapAxisXText));
    mapLay->addWidget(makeColorRow(tr("Y axis header background"),       m_working.mapAxisYBg));
    mapLay->addWidget(makeColorRow(tr("Y axis header text"),             m_working.mapAxisYText));

    // ── 2D Waveform View ────────────────────────────────────────────────────
    auto [grpWv, wvLay] = makeColorPanel(tr("2D Waveform View"));
    wvLay->addWidget(makeColorRow(tr("Plot background"),           m_working.waveBg));
    wvLay->addWidget(makeColorRow(tr("Major grid lines"),          m_working.waveGridMajor));
    wvLay->addWidget(makeColorRow(tr("Minor grid lines"),          m_working.waveGridMinor));
    wvLay->addWidget(makeColorRow(tr("ROM waveform line"),         m_working.waveLine));
    wvLay->addWidget(makeColorRow(tr("Overview / minimap strip"),  m_working.waveOverviewBg));

    // ── Draw style (shape / thickness / points / fill) ───────────────────
    const AppConfig &cfg = AppConfig::instance();
    auto makeCtlRow = [](const QString &label, QWidget *ctl) -> QWidget * {
        auto *row = new QWidget;
        row->setObjectName("settingsContentRow");
        auto *lay = new QHBoxLayout(row);
        lay->setContentsMargins(4, 2, 4, 2);
        lay->setSpacing(10);
        auto *lbl = new QLabel(label);
        lbl->setWordWrap(true);
        lbl->setBuddy(ctl);
        ctl->setMinimumWidth(108);
        lay->addWidget(lbl, 1);
        lay->addWidget(ctl);
        return row;
    };

    wvLay->addSpacing(4);
    wvLay->addWidget(makeSettingsDivider(grpWv));
    wvLay->addWidget(UI::makeHelpLabel(
        tr("Curve draw style — applies to the ROM waveform and map curves.")));
    wvLay->addSpacing(2);

    m_waveShapeCombo = new QComboBox;
    m_waveShapeCombo->addItem(tr("Line"));
    m_waveShapeCombo->addItem(tr("Line + points"));
    m_waveShapeCombo->addItem(tr("Points only"));
    m_waveShapeCombo->addItem(tr("Bars"));
    m_waveShapeCombo->addItem(tr("Filled area"));
    m_waveShapeCombo->setCurrentIndex(static_cast<int>(cfg.waveStyle.shape));
    wvLay->addWidget(makeCtlRow(tr("Curve shape"), m_waveShapeCombo));

    m_waveWidthSpin = new QDoubleSpinBox;
    m_waveWidthSpin->setRange(0.5, 6.0);
    m_waveWidthSpin->setSingleStep(0.5);
    m_waveWidthSpin->setDecimals(1);
    m_waveWidthSpin->setSuffix(tr(" px"));
    m_waveWidthSpin->setValue(cfg.waveStyle.lineWidth);
    wvLay->addWidget(makeCtlRow(tr("Line thickness"), m_waveWidthSpin));

    m_waveDotSpin = new QSpinBox;
    m_waveDotSpin->setRange(0, 8);
    m_waveDotSpin->setSuffix(tr(" px"));
    m_waveDotSpin->setSpecialValueText(tr("Auto"));
    m_waveDotSpin->setValue(cfg.waveStyle.dotSize);
    wvLay->addWidget(makeCtlRow(tr("Point size"), m_waveDotSpin));

    m_waveFillCheck = new QCheckBox(tr("Fill area under the curve"));
    m_waveFillCheck->setChecked(cfg.waveStyle.fillUnderCurve);
    wvLay->addWidget(m_waveFillCheck);

    // Live preview on every style change
    connect(m_waveShapeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) { previewNow(); });
    connect(m_waveWidthSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, [this](double) { previewNow(); });
    connect(m_waveDotSpin, QOverload<int>::of(&QSpinBox::valueChanged),
            this, [this](int) { previewNow(); });
    connect(m_waveFillCheck, &QCheckBox::toggled,
            this, [this](bool) { previewNow(); });


    // ── General UI ──────────────────────────────────────────────────────────
    auto [grpUi, uiLay] = makeColorPanel(tr("General UI"));
    uiLay->addWidget(UI::makeHelpLabel(
        tr("Main window backgrounds, panels, borders, and text.")));
    uiLay->addSpacing(4);
    uiLay->addWidget(makeColorRow(tr("Window / MDI background"),    m_working.uiBg));
    uiLay->addWidget(makeColorRow(tr("Panel / toolbar background"), m_working.uiPanel));
    uiLay->addWidget(makeColorRow(tr("Borders and dividers"),       m_working.uiBorder));
    uiLay->addWidget(makeColorRow(tr("Primary text"),               m_working.uiText));
    uiLay->addWidget(makeColorRow(tr("Secondary / dimmed text"),    m_working.uiTextDim));
    uiLay->addWidget(makeColorRow(tr("Accent (links, selection)"),  m_working.uiAccent));


    // ── Structural UI ────────────────────────────────────────────────────────
    auto [grpStruct, structLay] = makeColorPanel(tr("Bars & Layout"));
    structLay->addWidget(makeColorRow(tr("Top bar background"),       m_working.topBarBg));
    structLay->addWidget(makeColorRow(tr("Toolbar background"),       m_working.toolbarBg));
    structLay->addWidget(makeColorRow(tr("Status bar background"),    m_working.statusBarBg));
    structLay->addWidget(makeColorRow(tr("Project tree background"),  m_working.treeBg));
    structLay->addWidget(makeColorRow(tr("Tree selection highlight"), m_working.treeSelected));
    structLay->addWidget(makeColorRow(tr("Button background"),        m_working.buttonBg));
    structLay->addWidget(makeColorRow(tr("Button text"),              m_working.buttonText));
    structLay->addWidget(makeColorRow(tr("Input field background"),   m_working.inputBg));
    structLay->addWidget(makeColorRow(tr("Input field border"),       m_working.inputBorder));
    auto *workspaceColumns = new QHBoxLayout;
    workspaceColumns->setSpacing(12);
    workspaceColumns->addWidget(grpUi, 1, Qt::AlignTop);
    workspaceColumns->addWidget(grpStruct, 1, Qt::AlignTop);
    workspaceColors->addLayout(workspaceColumns);
    workspaceColors->addStretch();

    auto *editorColumns = new QHBoxLayout;
    editorColumns->setSpacing(12);
    editorColumns->addWidget(grpHex, 1, Qt::AlignTop);
    editorColumns->addWidget(grpMap, 1, Qt::AlignTop);
    editorColors->addLayout(editorColumns);
    editorColors->addStretch();

    auto *graphColumns = new QHBoxLayout;
    graphColumns->setSpacing(12);
    auto *graphPalette = new QVBoxLayout;
    graphPalette->addWidget(grpBands);
    graphPalette->addWidget(grpWave);
    graphPalette->addStretch();
    graphColumns->addLayout(graphPalette, 1);
    graphColumns->addWidget(grpWv, 1, Qt::AlignTop);
    graphColors->addLayout(graphColumns);
    graphColors->addStretch();

    m_stack->addWidget(content);
}

void ConfigDialog::buildDisplayPage()
{
    auto *page = new QWidget;
    auto *lay = new QVBoxLayout(page);
    lay->setContentsMargins(16, 16, 16, 16);
    lay->setSpacing(12);

    auto *title = UI::makeSectionHeader(tr("Display"), page);
    title->setProperty("dialogRole", "title");
    lay->addWidget(title);

    auto *mapGroup = UI::makeCard(page);
    auto *mapLay = new QVBoxLayout(mapGroup);
    mapLay->setContentsMargins(14, 12, 14, 12);
    mapLay->setSpacing(7);
    mapLay->addWidget(UI::makeSectionHeader(tr("Calibration Map List"), mapGroup));

    m_showLongNamesCheck = new QCheckBox(tr("Show full calibration map descriptions"));
    m_showLongNamesCheck->setChecked(AppConfig::instance().showLongMapNames);
    connect(m_showLongNamesCheck, &QCheckBox::toggled,
            this, [this](bool) { previewNow(); });
    mapLay->addWidget(m_showLongNamesCheck);

    mapLay->addWidget(UI::makeHelpLabel(tr(
        "Show the full description after the short identifier, such as KFMIOP. "
        "This is enabled by default in Chinese."), mapGroup));

    lay->addWidget(mapGroup);

    // ── Interface scale ─────────────────────────────────────────────────
    auto *scaleGroup = UI::makeCard(page);
    auto *scaleLay = new QVBoxLayout(scaleGroup);
    scaleLay->setContentsMargins(14, 12, 14, 12);
    scaleLay->setSpacing(7);
    scaleLay->addWidget(UI::makeSectionHeader(tr("Interface Scale"), scaleGroup));

    const double rec = UiScale::recommendedForScreen(screen());

    m_scaleAutoRadio = new QRadioButton(
        tr("Automatic — match this display (recommended: %1%)")
            .arg(qRound(rec * 100)));
    scaleLay->addWidget(m_scaleAutoRadio);

    auto *manualRow = new QHBoxLayout;
    m_scaleManualRadio = new QRadioButton(tr("Custom:"));

    m_scaleSlider = new QSlider(Qt::Horizontal);
    m_scaleSlider->setAccessibleName(tr("Interface Scale"));
    // Cap the selectable range at what still fits this display, so a value
    // that would push dialog buttons off-screen can't be picked at all.
    const int maxPct = qMax(100,
        int(std::floor(UiScale::fitCapForScreen(screen()) * 20.0)) * 5);
    m_scaleSlider->setRange(100, maxPct);
    m_scaleSlider->setSingleStep(5);
    m_scaleSlider->setPageStep(25);
    m_scaleSlider->setTickPosition(QSlider::TicksBelow);
    m_scaleSlider->setTickInterval(25);
    m_scaleSlider->setValue(qRound(UiScale::manualScale() * 100));

    m_scaleValueLbl = new QLabel(QStringLiteral("%1%").arg(m_scaleSlider->value()));
    m_scaleValueLbl->setObjectName("settingsScaleValue");
    m_scaleValueLbl->setFont(UI::fixedFont(10));
    m_scaleValueLbl->setMinimumWidth(54);
    m_scaleValueLbl->setAlignment(Qt::AlignCenter);

    manualRow->addWidget(m_scaleManualRadio);
    manualRow->addWidget(m_scaleSlider, 1);
    manualRow->addWidget(m_scaleValueLbl);
    scaleLay->addLayout(manualRow);

    auto *scaleHint = new QLabel(
        tr("Scaling is applied at startup — Apply offers a quick restart. "
           "Currently running at %1%. The range is capped at %2% so windows "
           "always fit this display.")
            .arg(qRound(UiScale::appliedScale() * 100))
            .arg(maxPct));
    scaleHint->setProperty("dialogRole", "help");
    scaleHint->setWordWrap(true);
    scaleLay->addWidget(scaleHint);

    const bool autoMode = (UiScale::mode() == QLatin1String("auto"));
    m_scaleAutoRadio->setChecked(autoMode);
    m_scaleManualRadio->setChecked(!autoMode);
    m_scaleSlider->setEnabled(!autoMode);

    connect(m_scaleAutoRadio, &QRadioButton::toggled, this, [this](bool on) {
        m_scaleSlider->setEnabled(!on);
        markDirty();
    });
    connect(m_scaleSlider, &QSlider::valueChanged, this, [this](int v) {
        // Snap to 5% steps so the label matches what gets saved.
        const int snapped = qRound(v / 5.0) * 5;
        if (snapped != v) { m_scaleSlider->setValue(snapped); return; }
        m_scaleValueLbl->setText(QStringLiteral("%1%").arg(snapped));
        markDirty();
    });

    lay->addWidget(scaleGroup);
    lay->addStretch();
    auto *scroll = new QScrollArea(m_stack);
    scroll->setWidgetResizable(true);
    scroll->setWidget(page);
    m_stack->addWidget(scroll);
}

void ConfigDialog::saveScaleSettings()
{
    if (!m_scaleAutoRadio)
        return;
    const bool autoMode = m_scaleAutoRadio->isChecked();
    const double manual = m_scaleSlider->value() / 100.0;

    QSettings s = rx14::appSettings();
    s.setValue(QString::fromUtf8(UiScale::kModeKey),
               autoMode ? QStringLiteral("auto") : QStringLiteral("manual"));
    s.setValue(QString::fromUtf8(UiScale::kManualKey), manual);
    // Record the dialog's screen so an immediate restart computes the auto
    // scale for the display the user is actually looking at.
    if (QScreen *scr = screen())
        s.setValue(QString::fromUtf8(UiScale::kLastScreenKey), scr->geometry());
    s.sync();

    const double target =
        autoMode ? UiScale::recommendedForScreen(screen()) : manual;
    if (std::abs(target - UiScale::appliedScale()) <= 0.01)
        return;                                  // nothing to rescale

    const auto ret = QMessageBox::question(this, tr("Restart to Rescale"),
        tr("The interface scale becomes %1% after a restart. "
           "Restart romHEX14 now?").arg(qRound(target * 100)),
        QMessageBox::Yes | QMessageBox::No, QMessageBox::Yes);
    if (ret == QMessageBox::Yes) {
        accept();                                // close settings first
        QTimer::singleShot(0, [] { UiScale::requestRestart(); });
    }
}

// ── Theme preset / user-theme library ────────────────────────────────────────

// Built-in names (raw + translated) and ids are reserved.
static bool builtinThemeNameTaken(const QString &name)
{
    if (name.compare(QObject::tr("Custom"), Qt::CaseInsensitive) == 0)
        return true;
    for (const auto &t : ColorThemes::all()) {
        if (name.compare(QLatin1String(t.nameKey), Qt::CaseInsensitive) == 0
            || name.compare(QObject::tr(t.nameKey), Qt::CaseInsensitive) == 0
            || name.compare(QLatin1String(t.id), Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}

void ConfigDialog::reloadThemeCombo(const QString &selectData)
{
    if (!m_themeCombo)
        return;
    QSignalBlocker block(m_themeCombo);
    const QString want = !selectData.isEmpty()
                             ? selectData
                             : m_themeCombo->currentData().toString();
    m_themeCombo->clear();
    m_themeCombo->addItem(tr("Custom"), QStringLiteral("custom"));
    for (const auto &t : ColorThemes::all())
        m_themeCombo->addItem(tr(t.nameKey), QString::fromUtf8(t.id));
    const auto users = AppConfig::userThemes();
    if (!users.isEmpty())
        m_themeCombo->insertSeparator(m_themeCombo->count());
    for (const auto &u : users)
        m_themeCombo->addItem(u.name, QStringLiteral("user:") + u.filePath);
    const int idx = m_themeCombo->findData(want);
    m_themeCombo->setCurrentIndex(idx >= 0 ? idx : 0);
    updateThemeButtons();
}

void ConfigDialog::updateThemeButtons()
{
    const bool isUser =
        m_themeCombo && m_themeCombo->currentData().toString()
                            .startsWith(QLatin1String("user:"));
    if (m_btnThemeRename) m_btnThemeRename->setEnabled(isUser);
    if (m_btnThemeDelete) m_btnThemeDelete->setEnabled(isUser);
}

WaveStyle ConfigDialog::workingWaveStyle() const
{
    WaveStyle ws = AppConfig::instance().waveStyle;
    if (m_waveShapeCombo) {
        ws.shape = static_cast<WaveStyle::Shape>(
            m_waveShapeCombo->currentIndex());
        ws.lineWidth      = m_waveWidthSpin->value();
        ws.dotSize        = m_waveDotSpin->value();
        ws.fillUnderCurve = m_waveFillCheck->isChecked();
    }
    return ws;
}

void ConfigDialog::setWorkingTheme(const AppColors &c, const WaveStyle *ws)
{
    m_working = c;
    if (ws && m_waveShapeCombo) {
        QSignalBlocker b1(m_waveShapeCombo), b2(m_waveWidthSpin),
                       b3(m_waveDotSpin),    b4(m_waveFillCheck);
        m_waveShapeCombo->setCurrentIndex(static_cast<int>(ws->shape));
        m_waveWidthSpin->setValue(ws->lineWidth);
        m_waveDotSpin->setValue(ws->dotSize);
        m_waveFillCheck->setChecked(ws->fillUnderCurve);
    }
    refreshSwatches();
    previewNow();       // live preview — Apply persists, Cancel reverts
    markDirty();
}

void ConfigDialog::themeSaveAs()
{
    bool ok = false;
    const QString name = QInputDialog::getText(this, tr("Save Theme As"),
        tr("Theme name:"), QLineEdit::Normal, tr("My Theme"), &ok).trimmed();
    if (!ok || name.isEmpty())
        return;
    if (builtinThemeNameTaken(name)) {
        QMessageBox::warning(this, tr("Save Theme As"),
            tr("“%1” is a built-in theme name — pick another.").arg(name));
        return;
    }
    for (const auto &u : AppConfig::userThemes()) {
        if (name.compare(u.name, Qt::CaseInsensitive) == 0) {
            if (QMessageBox::question(this, tr("Save Theme As"),
                    tr("A theme named “%1” already exists. Replace it?")
                        .arg(u.name)) != QMessageBox::Yes)
                return;
            break;
        }
    }
    QString path, err;
    if (!AppConfig::saveUserTheme(name, m_working, workingWaveStyle(),
                                  &path, &err)) {
        QMessageBox::warning(this, tr("Save Theme As"),
            tr("Could not save the theme:\n%1").arg(err));
        return;
    }
    reloadThemeCombo(QStringLiteral("user:") + path);
    showApplyStatus(tr("<span style='color:#3fb950;'>✓ Theme “%1” saved</span>")
                    .arg(name.toHtmlEscaped()));
}

void ConfigDialog::themeRename()
{
    const QString data =
        m_themeCombo ? m_themeCombo->currentData().toString() : QString();
    if (!data.startsWith(QLatin1String("user:")))
        return;                                  // built-ins are read-only
    const QString path    = data.mid(5);
    const QString oldName = m_themeCombo->currentText();
    bool ok = false;
    const QString newName = QInputDialog::getText(this, tr("Rename Theme"),
        tr("New name:"), QLineEdit::Normal, oldName, &ok).trimmed();
    if (!ok || newName.isEmpty() || newName == oldName)
        return;
    if (builtinThemeNameTaken(newName)) {
        QMessageBox::warning(this, tr("Rename Theme"),
            tr("“%1” is a built-in theme name — pick another.").arg(newName));
        return;
    }
    for (const auto &u : AppConfig::userThemes()) {
        if (u.filePath != path
            && newName.compare(u.name, Qt::CaseInsensitive) == 0) {
            QMessageBox::warning(this, tr("Rename Theme"),
                tr("A theme named “%1” already exists.").arg(newName));
            return;
        }
    }
    QString newPath, err;
    if (!AppConfig::renameUserTheme(path, newName, &newPath, &err)) {
        QMessageBox::warning(this, tr("Rename Theme"),
            tr("Could not rename the theme:\n%1").arg(err));
        return;
    }
    reloadThemeCombo(QStringLiteral("user:") + newPath);
}

void ConfigDialog::themeDelete()
{
    const QString data =
        m_themeCombo ? m_themeCombo->currentData().toString() : QString();
    if (!data.startsWith(QLatin1String("user:")))
        return;                                  // built-ins can't be deleted
    const QString path = data.mid(5);
    const QString name = m_themeCombo->currentText();
    if (QMessageBox::question(this, tr("Delete Theme"),
            tr("Delete theme “%1”? Its file will be removed.").arg(name))
        != QMessageBox::Yes)
        return;
    QString err;
    if (!AppConfig::deleteUserTheme(path, &err)) {
        QMessageBox::warning(this, tr("Delete Theme"),
            tr("Could not delete the theme:\n%1").arg(err));
        return;
    }
    // Colors stay as they are — the selection just becomes "Custom".
    reloadThemeCombo(QStringLiteral("custom"));
    showApplyStatus(tr("<span style='color:#3fb950;'>✓ Theme “%1” deleted</span>")
                    .arg(name.toHtmlEscaped()));
}

void ConfigDialog::themeExport()
{
    const QString base =
        (m_themeCombo && m_themeCombo->currentIndex() > 0)
            ? m_themeCombo->currentText()
            : tr("Custom Theme");
    const QString suggested =
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation)
        + "/" + base.simplified().replace(QLatin1Char(' '), QLatin1Char('_'))
        + QStringLiteral(".rx14theme");
    const QString path = QFileDialog::getSaveFileName(this,
        tr("Export Theme"), suggested,
        tr("romHEX14 Themes (*.rx14theme);;All Files (*)"));
    if (path.isEmpty())
        return;
    QString err;
    if (!AppConfig::exportTheme(path, m_working, workingWaveStyle(), base,
                                &err)) {
        QMessageBox::warning(this, tr("Export Theme"),
            tr("Could not write the theme file:\n%1").arg(err));
        return;
    }
    showApplyStatus(tr("<span style='color:#3fb950;'>✓ Theme exported</span>"));
}

void ConfigDialog::themeImport()
{
    const QString path = QFileDialog::getOpenFileName(this,
        tr("Import Theme"),
        QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation),
        tr("romHEX14 Themes (*.rx14theme);;All Files (*)"));
    if (path.isEmpty())
        return;
    AppColors imported;
    WaveStyle ws;
    QString name, err;
    if (!AppConfig::importTheme(path, imported, ws, &name, &err)) {
        QMessageBox::warning(this, tr("Import Theme"),
            tr("Could not load the theme file:\n%1").arg(err));
        return;
    }
    if (name.trimmed().isEmpty())
        name = QFileInfo(path).completeBaseName();

    // Add to the user library under a non-clashing name.
    auto taken = [](const QString &n) {
        if (builtinThemeNameTaken(n))
            return true;
        for (const auto &u : AppConfig::userThemes())
            if (n.compare(u.name, Qt::CaseInsensitive) == 0)
                return true;
        return false;
    };
    QString unique = name;
    for (int n = 2; taken(unique); ++n)
        unique = name + QStringLiteral(" (%1)").arg(n);

    QString savedPath;
    if (!AppConfig::saveUserTheme(unique, imported, ws, &savedPath, &err)) {
        QMessageBox::warning(this, tr("Import Theme"),
            tr("Could not add the theme to your library:\n%1").arg(err));
        return;
    }
    setWorkingTheme(imported, &ws);
    reloadThemeCombo(QStringLiteral("user:") + savedPath);
    showApplyStatus(tr("<span style='color:#3fb950;'>✓ Imported “%1”</span>")
                    .arg(unique.toHtmlEscaped()), 4000);
}

// ── XOR obfuscation (mirrors aiassistant.cpp) ─────────────────────────────────
static const quint8 OBF_KEY[] = {0xA3,0x7F,0x1C,0xD2,0x56,0x8B,0x4E,0x93,
                                  0xC1,0x2A,0xF7,0x65,0x3D,0xB8,0x0E,0x49};
static constexpr int OBF_LEN = sizeof(OBF_KEY);

static QByteArray obfuscate(const QByteArray &data)
{
    QByteArray out = data;
    for (int i = 0; i < out.size(); ++i)
        out[i] = out[i] ^ OBF_KEY[i % OBF_LEN];
    return out.toBase64();
}

static QByteArray deobfuscate(const QByteArray &data)
{
    QByteArray raw = QByteArray::fromBase64(data);
    for (int i = 0; i < raw.size(); ++i)
        raw[i] = raw[i] ^ OBF_KEY[i % OBF_LEN];
    return raw;
}

// ── AI Settings page ──────────────────────────────────────────────────────────

void ConfigDialog::buildAIPage()
{
    // Provider registry — same order and defaults as AIAssistant
    m_aiProviders = {
        //  name        label                         baseUrl                                                     defaultModel                presetModels                                                                                              docsUrl                                                     isClaude  tier
        {"claude",   tr("Claude (Anthropic)"),   "",                                                          "claude-sonnet-4-6",       {"claude-sonnet-5", "claude-opus-5", "claude-fable-5", "claude-haiku-4.5", "claude-sonnet-4-6"}, "https://docs.anthropic.com/en/docs/models-overview", true,  0},
        {"openai",   tr("OpenAI"),               "https://api.openai.com/v1",                                 "gpt-4o",                  {"gpt-5.6-sol", "gpt-5.6-terra", "gpt-5.6-luna", "gpt-4o", "gpt-4o-mini", "o3-mini", "o1"}, "https://platform.openai.com/docs/models", false, 1},
        {"qwen",     tr("Qwen (Alibaba)"),       "https://dashscope.aliyuncs.com/compatible-mode/v1",         "qwen-plus",               {"qwen2.5-coder-32b-instruct", "qwen-max", "qwen-plus", "qwen-turbo"}, "https://help.aliyun.com/zh/dashscope", false, 2},
        {"deepseek", tr("DeepSeek"),             "https://api.deepseek.com/v1",                               "deepseek-v4-flash",       {"deepseek-v4-flash", "deepseek-v4-pro", "deepseek-chat", "deepseek-reasoner"}, "https://api-docs.deepseek.com/", false, 1},
        {"gemini",   tr("Gemini (Google)"),      "https://generativelanguage.googleapis.com/v1beta/openai/",  "gemini-2.0-flash",        {"gemini-3.6-flash", "gemini-3.5-flash", "gemini-3.1-pro", "gemini-2.0-flash"}, "https://ai.google.dev/gemini-api/docs/models/gemini", false, 2},
        {"groq",     tr("Groq"),                 "https://api.groq.com/openai/v1",                            "llama-3.3-70b-versatile", {"llama-3.3-70b-versatile", "deepseek-r1-distill-llama-70b", "llama-3.1-8b-instant"}, "https://console.groq.com/docs/models", false, 2},
        {"ollama",   tr("Ollama (local)"),       "http://localhost:11434/v1",                                "llama3.2",                {"llama3.3", "llama3.2", "deepseek-r1", "qwen2.5-coder"}, "https://docs.ollama.com/api/openai-compatibility", false, 2},
        {"lmstudio", tr("LM Studio (local)"),   "http://localhost:1234/v1",                                  "local-model",             {"local-model"}, "https://lmstudio.ai/docs", false, 2},
        {"custom",   tr("Custom OpenAI-compat"), "",                                                          "",                        {}, "", false, 2},
    };

    auto *page = new QWidget;

    auto *vbox = new QVBoxLayout(page);
    vbox->setContentsMargins(16, 16, 16, 16);
    vbox->setSpacing(14);

    auto *hdr = new QLabel(tr("AI Provider Configuration"));
    hdr->setProperty("dialogRole", "title");
    vbox->addWidget(hdr);

    auto *desc = new QLabel(tr("Configure the AI provider used by the AI Assistant panel. "
                               "Settings are shared with the assistant."));
    desc->setProperty("dialogRole", "help");
    desc->setWordWrap(true);
    vbox->addWidget(desc);

    auto *grp = UI::makeCard(page);
    auto *form = new QFormLayout(grp);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setRowWrapPolicy(QFormLayout::WrapLongRows);
    form->setSpacing(10);
    form->setContentsMargins(14, 14, 14, 14);
    form->addRow(UI::makeSectionHeader(tr("Connection details"), grp));
    form->addRow(makeSettingsDivider(grp));

    // Provider combo
    m_aiProviderCombo = new QComboBox;
    m_aiProviderCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_aiProviderCombo->setMinimumContentsLength(18);
    for (int i = 0; i < m_aiProviders.size(); ++i)
        m_aiProviderCombo->addItem(tierIcon(m_aiProviders[i].tier), m_aiProviders[i].label);
    form->addRow(tr("AI provider:"), m_aiProviderCombo);

    // Live support badge — updates when provider changes
    m_supportLabel = new QLabel;
    m_supportLabel->setTextFormat(Qt::RichText);
    m_supportLabel->setProperty("dialogRole", "help");
    m_supportLabel->setWordWrap(true);
    form->addRow("", m_supportLabel);

    // API Key
    m_aiKeyEdit = new QLineEdit;
    m_aiKeyEdit->setEchoMode(QLineEdit::Password);
    m_aiKeyEdit->setPlaceholderText(tr("Provider API key"));
    UI::setFieldHelp(m_aiKeyEdit, tr("An API key gives the assistant access to your provider account."));
    form->addRow(tr("API Key:"), m_aiKeyEdit);

    // Model (Editable ComboBox + API Docs Link Button)
    auto *modelRow = new QHBoxLayout;
    modelRow->setContentsMargins(0, 0, 0, 0);
    modelRow->setSpacing(6);

    m_aiModelCombo = new QComboBox;
    m_aiModelCombo->setEditable(true);
    m_aiModelCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_aiModelCombo->setMinimumContentsLength(12);
    m_aiModelCombo->setAccessibleName(tr("Model name"));
    UI::setFieldHelp(m_aiModelCombo,
        tr("Choose a listed model or enter its exact name from the selected provider."));
    modelRow->addWidget(m_aiModelCombo, 1);

    m_aiDocsBtn = new QToolButton;
    m_aiDocsBtn->setText(tr("API Docs"));
    m_aiDocsBtn->setToolTip(tr("Open official model documentation in web browser"));
    connect(m_aiDocsBtn, &QToolButton::clicked, this, [this]() {
        int idx = m_aiProviderCombo->currentIndex();
        if (idx >= 0 && idx < m_aiProviders.size()) {
            const QString &docsUrl = m_aiProviders[idx].docsUrl;
            if (!docsUrl.isEmpty()) {
                QDesktopServices::openUrl(QUrl(docsUrl));
            }
        }
    });
    modelRow->addWidget(m_aiDocsBtn);

    form->addRow(tr("AI model:"), modelRow);

    // Base URL
    m_aiUrlEdit = new QLineEdit;
    m_aiUrlEdit->setObjectName(QStringLiteral("aiServiceUrl"));
    form->addRow(tr("Service URL:"), m_aiUrlEdit);

    auto *legendGrp = UI::makeCard(page);
    legendGrp->setMaximumWidth(300);
    auto *legendLay = new QVBoxLayout(legendGrp);
    legendLay->setContentsMargins(13, 12, 13, 12);
    legendLay->setSpacing(8);
    legendLay->addWidget(UI::makeSectionHeader(tr("Support Level Legend"), legendGrp));
    legendLay->addWidget(makeLegendRow(0, tr("Best — native API, full tool-calling and streaming")));
    legendLay->addWidget(makeLegendRow(1, tr("Good — OpenAI-compatible, tool-calling available")));
    legendLay->addWidget(makeLegendRow(2, tr("Limited — compatibility varies, some features may not work")));
    auto *connection = new QHBoxLayout;
    connection->setSpacing(10);
    connection->addWidget(grp, 3);
    connection->addWidget(legendGrp, 2, Qt::AlignTop);
    vbox->addLayout(connection);

    auto *hint = new QLabel(tr("RX14 stores the key on this computer. Click Apply to save the settings."));
    hint->setProperty("dialogRole", "help");
    hint->setWordWrap(true);
    vbox->addWidget(hint);

    vbox->addStretch();

    auto *scroll = new QScrollArea(m_stack);
    scroll->setWidgetResizable(true);
    scroll->setWidget(page);
    m_stack->addWidget(scroll);

    // Load saved provider index
    QSettings s("CT14", "romHEX14");
    s.beginGroup("AIAssistant");
    int savedIdx = s.value("provider", 0).toInt();
    s.endGroup();
    savedIdx = qBound(0, savedIdx, m_aiProviders.size() - 1);
    m_aiProviderCombo->setCurrentIndex(savedIdx);
    loadAIProviderFields(savedIdx);

    // When provider changes, reload fields from saved settings and mark dirty
    connect(m_aiProviderCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int idx) {
                loadAIProviderFields(idx);
                markDirty();
            });
    connect(m_aiKeyEdit, &QLineEdit::textChanged, this, &ConfigDialog::markDirty);
    connect(m_aiModelCombo, &QComboBox::currentTextChanged, this, &ConfigDialog::markDirty);
    connect(m_aiUrlEdit, &QLineEdit::textChanged, this, &ConfigDialog::markDirty);
}

void ConfigDialog::loadAIProviderFields(int index)
{
    if (index < 0 || index >= m_aiProviders.size()) return;
    const AIProviderEntry &p = m_aiProviders[index];

    QSettings s("CT14", "romHEX14");
    s.beginGroup("AIAssistant");
    QString key     = QString::fromUtf8(deobfuscate(s.value(p.name + "/apiKey").toByteArray()));
    QString model   = s.value(p.name + "/model", p.defaultModel).toString();
    QString baseUrl = s.value(p.name + "/baseUrl", p.baseUrl).toString();
    s.endGroup();

    m_aiKeyEdit->setText(key);

    // Populate model combo with presets + current active model
    m_aiModelCombo->blockSignals(true);
    m_aiModelCombo->clear();
    for (const QString &m : p.presetModels) {
        m_aiModelCombo->addItem(m);
    }
    QString activeModel = model.isEmpty() ? p.defaultModel : model;
    if (!activeModel.isEmpty() && m_aiModelCombo->findText(activeModel) < 0) {
        m_aiModelCombo->addItem(activeModel);
    }
    m_aiModelCombo->setCurrentText(activeModel);
    m_aiModelCombo->blockSignals(false);

    if (m_aiDocsBtn) {
        m_aiDocsBtn->setVisible(!p.docsUrl.isEmpty());
    }

    const QString defaultUrl = p.isClaude ? QStringLiteral("https://api.anthropic.com") : p.baseUrl;
    m_aiUrlEdit->setText(baseUrl.isEmpty() ? defaultUrl : baseUrl);
    m_aiUrlEdit->setPlaceholderText(defaultUrl);
    m_aiUrlEdit->setReadOnly(p.isClaude);
    UI::setFieldHelp(m_aiUrlEdit, p.isClaude
        ? tr("This provider uses a fixed service address. You can select and copy it.")
        : tr("Base URL is the server address used to reach this provider."));

    // Update live support badge
    if (m_supportLabel) {
        static const char* const kHex[] = { "#3fb950", "#d29922", "#f85149" };
        const QString tierText =
            (p.tier == 0) ? tr("Best — native API, full tool-calling and streaming")
          : (p.tier == 1) ? tr("Good — OpenAI-compatible, tool-calling available")
                          : tr("Limited — compatibility varies, some features may not work");
        m_supportLabel->setText(
            QString("<span style='color:%1;'>&#9679;</span>&nbsp;%2")
                .arg(QLatin1String(kHex[p.tier])).arg(tierText));
    }
}

void ConfigDialog::saveAISettings()
{
    int idx = m_aiProviderCombo->currentIndex();
    if (idx < 0 || idx >= m_aiProviders.size()) return;
    const AIProviderEntry &p = m_aiProviders[idx];

    QSettings s("CT14", "romHEX14");
    s.beginGroup("AIAssistant");
    s.setValue("provider", idx);
    s.setValue(p.name + "/apiKey",  QString::fromLatin1(obfuscate(m_aiKeyEdit->text().trimmed().toUtf8())));
    s.setValue(p.name + "/model",   m_aiModelCombo->currentText().trimmed());
    const QString baseUrl = p.isClaude ? s.value(p.name + "/baseUrl", p.baseUrl).toString() : m_aiUrlEdit->text();
    s.setValue(p.name + "/baseUrl", baseUrl.trimmed());
    s.endGroup();
}

void ConfigDialog::markDirty()
{
    setDirty(true);
}

void ConfigDialog::setDirty(bool dirty)
{
    m_isDirty = dirty;
    if (m_btnApply) {
        m_btnApply->setEnabled(dirty);
    }
    if (m_btnCancel) {
        m_btnCancel->setText(dirty ? tr("Cancel") : tr("Close"));
    }
    if (dirty && m_applyStatusLbl) {
        m_applyStatusLbl->setText(tr("Changes have not been applied."));
        m_applyStatusGlyph->hide();
    }
}

void ConfigDialog::showApplyStatus(const QString &text, int durationMs)
{
    const bool light = QColor(Theme::bgRoot()).lightness() > 128;
    const QColor ink(light ? "#21683b" : "#83d5a0");
    QString status = text;
    status.remove(QStringLiteral("✓ ")).replace(QStringLiteral("#3fb950"), ink.name());
    m_applyStatusLbl->setText(status);
    m_applyStatusGlyph->setPixmap(UI::icon(UI::Glyph::CheckCircle, ink, 15)
                                      .pixmap(QSize(15, 15), devicePixelRatioF()));
    m_applyStatusGlyph->show();
    QTimer::singleShot(durationMs, this, [this, status] {
        if (m_applyStatusLbl->text() != status)
            return;
        m_applyStatusLbl->clear();
        m_applyStatusGlyph->hide();
    });
}
