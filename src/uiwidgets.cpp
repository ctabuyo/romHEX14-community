/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"

#include <QApplication>
#include <QFile>
#include <QFrame>
#include <QInputDialog>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFontDatabase>
#include <QStyle>
#include <QCheckBox>
#include <QLineEdit>
#include <QTableView>
#include <QStandardItemModel>
#include <QHeaderView>
#include <cmath>

namespace Theme {

QColor contrastingText(const QColor &color)
{
    const auto linear = [](qreal channel) {
        return channel <= 0.04045 ? channel / 12.92 : std::pow((channel + 0.055) / 1.055, 2.4);
    };
    const qreal luminance = 0.2126 * linear(color.redF()) + 0.7152 * linear(color.greenF())
                          + 0.0722 * linear(color.blueF());
    return luminance >= 0.179 ? Qt::black : Qt::white;
}

QString resolveStyleSheet(QString sheet)
{
    const auto &colors = AppConfig::instance().colors;
    const bool light = colors.uiBg.lightness() > 128;
    const QColor accentInk = light ? colors.uiAccent : colors.uiAccent.lighter(170);
    sheet.replace("${uiBg}", colors.uiBg.name());
    sheet.replace("${uiPanel}", colors.uiPanel.name());
    sheet.replace("${buttonBg}", colors.buttonBg.name());
    sheet.replace("${uiBorder}", colors.uiBorder.name());
    sheet.replace("${uiAccent}", colors.uiAccent.name());
    sheet.replace("${uiOnAccent}", contrastingText(colors.uiAccent).name());
    sheet.replace("${uiAccentHover}", colors.uiAccent.lighter(120).name());
    sheet.replace("${uiAccentLight}", colors.uiAccent.lighter(140).name());
    sheet.replace("${uiAccentInk}", accentInk.name());
    sheet.replace("${uiTextDim}", colors.uiTextDim.name());
    sheet.replace("${uiText}", colors.uiText.name());
    sheet.replace("${uiDanger}", light ? QStringLiteral("#ad2d27") : QStringLiteral("#ff9288"));
    sheet.replace("${uiSuccess}", light ? QStringLiteral("#21683b") : QStringLiteral("#83d5a1"));
    sheet.replace("${uiWarning}", light ? QStringLiteral("#8f5105") : QStringLiteral("#efba74"));
    return sheet;
}

QString applicationStyleSheet()
{
    QFile file(QStringLiteral(":/style.qss"));
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return objectStyles();
    return resolveStyleSheet(QString::fromUtf8(file.readAll())) + objectStyles();
}

void setLocalStyleSheet(QWidget *widget, const QString &sheet)
{
    widget->setProperty("_rx14ThemeTemplate", sheet);
    widget->setStyleSheet(resolveStyleSheet(sheet));
}

void refreshLocalStyleSheets()
{
    for (QWidget *widget : QApplication::allWidgets()) {
        const QVariant style = widget->property("_rx14ThemeTemplate");
        if (style.isValid()) widget->setStyleSheet(resolveStyleSheet(style.toString()));
    }
}

QString primaryButtonQss()
{
    const auto &colors = AppConfig::instance().colors;
    const QColor actionFill = colors.uiBg.lightness() > 128 ? colors.uiAccent : colors.uiAccent.lighter(148);
    const QColor hovered = actionFill.lighter(111);
    const QColor pressed = actionFill.darker(112);
    return QStringLiteral(
        "QPushButton#primary {"
        "  background: %1; color: %2;"
        "  border: 1px solid %1;"
        "  border-radius: %3px;"
        "  padding: 7px 16px;"
        "  font-weight: 600;"
        "}"
        "QPushButton#primary:hover { background: %4; border-color: %4; color: %5; }"
        "QPushButton#primary:pressed { background: %6; border-color: %6; color: %7; }"
        "QPushButton#primary:focus { border-color: %8; }"
        "QPushButton#primary:disabled {"
        "  background: %9; color: %10; border-color: %11;"
        "}")
        .arg(actionFill.name(), contrastingText(actionFill).name(), QString::number(radiusButton),
             hovered.name(), contrastingText(hovered).name(), pressed.name(), contrastingText(pressed).name(),
             contrastingText(actionFill).name(), bgHover(), textDim(), border());
}

QString destructiveButtonQss()
{
    return QStringLiteral(
        "QPushButton#destructive {"
        "  background: transparent; color: %1;"
        "  border: 1px solid %1;"
        "  border-radius: %2px;"
        "  padding: 6px 16px;"
        "  font-weight: bold;"
        "}"
        "QPushButton#destructive:hover  { background: %1; color: %3; }"
        "QPushButton#destructive:pressed{ background: %4; color: %3; border-color: %4; }")
        .arg(danger)
        .arg(radiusButton)
        .arg(textOnPrimary, dangerButton);
}

QString flatButtonQss()
{
    return QStringLiteral(
        "QPushButton#flat {"
        "  background: transparent; color: %1;"
        "  border: 1px solid %2;"
        "  border-radius: %3px;"
        "  padding: 6px 14px;"
        "}"
        "QPushButton#flat:hover  { border-color: %4; color: %4; }"
        "QPushButton#flat:pressed{ background: rgba(31,111,235,0.18); color: %4; }")
        .arg(textPrimary(), border())
        .arg(radiusButton)
        .arg(accent());
}

QString cardFrameQss()
{
    return QStringLiteral(
        "QFrame[role=\"card\"] {"
        "  background: %1; color: %2;"
        "  border: 1px solid %3; border-radius: %4px;"
        "}")
        .arg(bgCard(), textPrimary(), border())
        .arg(radiusCard);
}

QString sunkenInputQss()
{
    // Inputs that live inside cards should be sunken below the card surface.
    return QStringLiteral(
        "QLineEdit[role=\"sunken\"], QPlainTextEdit[role=\"sunken\"], QTextEdit[role=\"sunken\"] {"
        "  background: %1; border: 1px solid %2; border-radius: %3px;"
        "  padding: 6px 8px;"
        "}"
        "QLineEdit[role=\"sunken\"]:focus, QPlainTextEdit[role=\"sunken\"]:focus, "
        "QTextEdit[role=\"sunken\"]:focus {"
        "  border-color: %4; background: %5;"
        "}")
        .arg(bgSunken(), border())
        .arg(radiusInput)
        .arg(primary(), bgCard());
}

QString pillQss(const QString &kind)
{
    QString fg = textMuted();
    QString bg = "rgba(139, 148, 158, 0.12)";
    QString br = border();
    if (kind == QLatin1String("success")) {
        fg = success;
        bg = "rgba(63, 185, 80, 0.14)";
        br = "rgba(63, 185, 80, 0.40)";
    } else if (kind == QLatin1String("warning")) {
        fg = warning;
        bg = "rgba(240, 136, 62, 0.14)";
        br = "rgba(240, 136, 62, 0.40)";
    } else if (kind == QLatin1String("danger")) {
        fg = danger;
        bg = "rgba(248, 81, 73, 0.14)";
        br = "rgba(248, 81, 73, 0.45)";
    } else if (kind == QLatin1String("info")) {
        fg = info;
        bg = "rgba(121, 192, 255, 0.14)";
        br = "rgba(121, 192, 255, 0.45)";
    }
    return QStringLiteral(
        "QLabel[role=\"pill\"][kind=\"%1\"] {"
        "  color: %2;"
        "  background: %3;"
        "  border: 1px solid %4;"
        "  border-radius: 9px;"
        "  padding: 1px 10px;"
        "  font-size: 8pt;"
        "  font-weight: bold;"
        "  letter-spacing: 0.5px;"
        "}")
        .arg(kind, fg, bg, br);
}

QString objectStyles()
{
    QString s;
    s += primaryButtonQss();
    s += destructiveButtonQss();
    s += flatButtonQss();
    s += cardFrameQss();
    s += sunkenInputQss();
    s += pillQss(QStringLiteral("neutral"));
    s += pillQss(QStringLiteral("success"));
    s += pillQss(QStringLiteral("warning"));
    s += pillQss(QStringLiteral("danger"));
    s += pillQss(QStringLiteral("info"));
    return s;
}

} // namespace Theme

// ── UI helpers ──────────────────────────────────────────────────────────────

namespace UI {

QFrame *makeCard(QWidget *parent)
{
    auto *f = new QFrame(parent);
    f->setProperty("role", "card");
    // Allow the global QSS to style it via the [role="card"] selector.
    return f;
}

QFrame *makeHeaderStrip(const QString &iconGlyph,
                        const QString &title,
                        const QString &subtitle,
                        const QString &pillText,
                        QWidget *parent)
{
    auto *strip = new QFrame(parent);
    strip->setObjectName("headerStrip");
    strip->setStyleSheet(QStringLiteral(
        "QFrame#headerStrip { background: %1; border-bottom: 1px solid %2; }")
        .arg(Theme::bgRoot(), Theme::borderSubtle()));
    strip->setMinimumHeight(68);

    auto *lay = new QHBoxLayout(strip);
    lay->setContentsMargins(Theme::spaceXL, Theme::spaceM,
                             Theme::spaceXL, Theme::spaceM);
    lay->setSpacing(Theme::spaceM);

    if (!iconGlyph.isEmpty()) {
        auto *tile = new QLabel(iconGlyph, strip);
        tile->setAlignment(Qt::AlignCenter);
        tile->setFixedSize(40, 40);
        tile->setStyleSheet(QStringLiteral(
            "QLabel {"
            "  background: rgba(88, 166, 255, 0.12);"
            "  border: 1px solid rgba(88, 166, 255, 0.35);"
            "  border-radius: 10px;"
            "  color: %1;"
            "  font-size: 18pt;"
            "  font-weight: bold;"
            "}").arg(Theme::accent()));
        lay->addWidget(tile, 0, Qt::AlignVCenter);
    }

    auto *col = new QVBoxLayout();
    col->setContentsMargins(0, 0, 0, 0);
    col->setSpacing(2);
    auto *titleLbl = new QLabel(title, strip);
    titleLbl->setStyleSheet(QStringLiteral(
        "color: %1; font-size: %2pt; font-weight: 800; letter-spacing: 1px; background: transparent;")
        .arg(Theme::textPrimary()).arg(15));
    auto *subLbl = makeHelpLabel(subtitle, strip);
    col->addWidget(titleLbl);
    col->addWidget(subLbl);
    lay->addLayout(col, 1);

    if (!pillText.isEmpty()) {
        auto *pill = makePill(pillText, QStringLiteral("success"), strip);
        lay->addWidget(pill, 0, Qt::AlignVCenter);
    }

    return strip;
}

QPushButton *makePrimaryButton(const QString &text, QWidget *parent)
{
    auto *b = new QPushButton(text, parent);
    b->setObjectName("primary");
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

QPushButton *makeSecondaryButton(const QString &text, QWidget *parent)
{
    // Inherits the default QPushButton styling from the global QSS.
    auto *b = new QPushButton(text, parent);
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

QPushButton *makeDestructiveButton(const QString &text, QWidget *parent)
{
    auto *b = new QPushButton(text, parent);
    b->setObjectName("destructive");
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

QPushButton *makeFlatButton(const QString &text, QWidget *parent)
{
    auto *b = new QPushButton(text, parent);
    b->setObjectName("flat");
    b->setCursor(Qt::PointingHandCursor);
    return b;
}

QLabel *makeSectionHeader(const QString &text, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setProperty("dialogRole", "heading");
    label->setWordWrap(true);
    return label;
}

QLabel *makeHelpLabel(const QString &text, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setTextFormat(Qt::PlainText);
    label->setProperty("dialogRole", "help");
    label->setWordWrap(true);
    return label;
}

QWidget *makeDialogIntro(const QString &title, const QString &description, QWidget *parent)
{
    auto *intro = new QFrame(parent);
    intro->setObjectName("dialogIntro");
    auto *stack = new QVBoxLayout(intro);
    stack->setContentsMargins(16, 11, 16, 12);
    stack->setSpacing(5);
    auto *heading = new QLabel(title, intro);
    heading->setTextFormat(Qt::PlainText);
    heading->setWordWrap(true);
    heading->setProperty("dialogRole", "title");
    stack->addWidget(heading);
    if (!description.isEmpty())
        stack->addWidget(makeHelpLabel(description, intro));
    return intro;
}

void setFieldHelp(QWidget *field, const QString &text)
{
    field->setToolTip(text);
    field->setAccessibleDescription(text);
}

void styleInputPrompt(QInputDialog &dialog, const QString &help)
{
    dialog.setMinimumWidth(360);
    // QInputDialog builds its standard controls when first asked for a size hint.
    (void)dialog.minimumSizeHint();
    if (auto *layout = qobject_cast<QVBoxLayout *>(dialog.layout())) {
        layout->setContentsMargins(14, 14, 14, 14);
        layout->setSpacing(9);
        layout->insertWidget(0, makeDialogIntro(dialog.windowTitle(), help, &dialog));
    }
}

static QString readPrompt(QInputDialog &dialog, const QString &help, bool *ok)
{
    styleInputPrompt(dialog, help);
    const bool accepted = dialog.exec() == QDialog::Accepted;
    if (ok) *ok = accepted;
    return accepted ? dialog.textValue() : QString();
}

QString promptText(QWidget *parent, const QString &title, const QString &label,
                   const QString &help, const QString &initial, bool *ok)
{
    QInputDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setLabelText(label);
    dialog.setTextValue(initial);
    return readPrompt(dialog, help, ok);
}

QString promptItem(QWidget *parent, const QString &title, const QString &label,
                   const QString &help, const QStringList &choices, bool *ok)
{
    QInputDialog dialog(parent);
    dialog.setWindowTitle(title);
    dialog.setLabelText(label);
    dialog.setComboBoxEditable(false);
    dialog.setComboBoxItems(choices);
    if (!choices.isEmpty()) dialog.setTextValue(choices.first());
    return readPrompt(dialog, help, ok);
}

QLabel *makePill(const QString &text, const QString &kind, QWidget *parent)
{
    auto *l = new QLabel(text, parent);
    l->setProperty("role", "pill");
    l->setProperty("kind", kind);
    l->setAlignment(Qt::AlignCenter);
    return l;
}

QWidget *makeFormField(const QString &label,
                       QWidget *input,
                       const QString &helper,
                       bool required,
                       QWidget *parent)
{
    auto *w = new QWidget(parent);
    w->setStyleSheet(QStringLiteral("background: transparent;"));
    auto *lay = new QVBoxLayout(w);
    lay->setContentsMargins(0, 0, 0, 0);
    lay->setSpacing(4);

    QString labelHtml = QStringLiteral(
        "<span style='color:%1; font-size:%2pt; font-weight:bold;"
        " letter-spacing:0.5px; text-transform:uppercase;'>%3</span>")
        .arg(Theme::textMuted()).arg(Theme::captionPt)
        .arg(label.toHtmlEscaped());
    if (required) {
        labelHtml += QStringLiteral(
            "<span style='color:%1; font-weight:bold;'>&nbsp;*</span>")
            .arg(Theme::danger);
    }
    auto *labelLbl = new QLabel(labelHtml, w);
    labelLbl->setTextFormat(Qt::RichText);
    labelLbl->setBuddy(input);
    labelLbl->setWordWrap(true);
    lay->addWidget(labelLbl);

    if (input) {
        // Mark the input as sunken so global QSS gives it the right look.
        input->setProperty("role", "sunken");
        // Reapply style if already polished.
        input->style()->unpolish(input);
        input->style()->polish(input);
        lay->addWidget(input);
    }

    if (!helper.isEmpty()) {
        lay->addWidget(makeHelpLabel(helper, w));
        if (input) setFieldHelp(input, helper);
    }

    return w;
}

QFont fixedFont(int pt)
{
    QFont f = QFontDatabase::systemFont(QFontDatabase::FixedFont);
    f.setPointSize(pt);
    return f;
}

QFont uiFont(int pt, int weight)
{
    QFont f = QApplication::font();
    if (pt > 0) f.setPointSize(pt);
    if (weight >= 0) f.setWeight(QFont::Weight(weight));
    return f;
}

QFont applicationFont(const QString &language)
{
    QFont font = QFontDatabase::systemFont(QFontDatabase::GeneralFont);
    const bool chinese = language == QLatin1String("zh_CN") || language == QLatin1String("zh");
    const bool thai = language == QLatin1String("th");
    QString localizedFace;
#ifdef Q_OS_WIN
    if (chinese) localizedFace = QStringLiteral("Microsoft YaHei UI");
    if (thai) localizedFace = QStringLiteral("Leelawadee UI");
#elif defined(Q_OS_MACOS)
    if (chinese) localizedFace = QStringLiteral("PingFang SC");
    if (thai) localizedFace = QStringLiteral("Thonburi");
#else
    if (chinese) localizedFace = QStringLiteral("Noto Sans CJK SC");
    if (thai) localizedFace = QStringLiteral("Noto Sans Thai");
#endif
    if (!localizedFace.isEmpty() && QFontDatabase::hasFamily(localizedFace))
        font.setFamily(localizedFace);
    font.setPointSize(Theme::bodyPt);
    font.setStyleStrategy(QFont::PreferAntialias);
    return font;
}

// ── RiskyChangeConfirmDialog ────────────────────────────────────────────────

RiskyChangeConfirmDialog::RiskyChangeConfirmDialog(QWidget *parent)
    : QDialog(parent)
{
    setModal(true);
    setMinimumSize(560, 480);
    resize(640, 540);
    setStyleSheet(QStringLiteral(
        "QDialog { background: %1; color: %2; }"
        "QLabel  { color: %2; background: transparent; }"
        "%3 %4 %5 %6 %7 %8 %9 %10 %11")
        .arg(Theme::bgRoot(), Theme::textPrimary(),
             Theme::primaryButtonQss(),
             Theme::destructiveButtonQss(),
             Theme::flatButtonQss(),
             Theme::cardFrameQss(),
             Theme::sunkenInputQss(),
             Theme::pillQss(QStringLiteral("neutral")),
             Theme::pillQss(QStringLiteral("warning")),
             Theme::pillQss(QStringLiteral("danger")))
        + Theme::pillQss(QStringLiteral("info")));

    m_actionText = tr("Apply");

    m_root = new QVBoxLayout(this);
    m_root->setContentsMargins(Theme::spaceL, Theme::spaceL,
                                Theme::spaceL, Theme::spaceL);
    m_root->setSpacing(Theme::spaceM);

    // ── Header strip ─────────────────────────────────────────────────────
    m_headerStrip = new QFrame(this);
    m_headerStrip->setMinimumHeight(50);
    m_headerStrip->setObjectName("riskHeaderStrip");
    auto *stripLay = new QHBoxLayout(m_headerStrip);
    stripLay->setContentsMargins(0, 0, Theme::spaceM, 0);
    stripLay->setSpacing(Theme::spaceM);

    m_riskEdge = new QFrame(m_headerStrip);
    m_riskEdge->setFixedWidth(3);
    stripLay->addWidget(m_riskEdge);

    m_headlineLabel = new QLabel(m_headerStrip);
    QFont titleFont = uiFont(Theme::titlePt);
    titleFont.setBold(true);
    m_headlineLabel->setFont(titleFont);
    m_headlineLabel->setWordWrap(true);
    m_headlineLabel->setStyleSheet(QStringLiteral("color: %1; background: transparent;")
                                   .arg(Theme::textBright()));
    stripLay->addWidget(m_headlineLabel, 1);

    m_riskPill = makePill(QStringLiteral("CAUTION"), QStringLiteral("warning"),
                          m_headerStrip);
    stripLay->addWidget(m_riskPill, 0, Qt::AlignVCenter);
    m_root->addWidget(m_headerStrip);

    // ── Description card ────────────────────────────────────────────────
    m_descCard = makeCard(this);
    auto *descLay = new QVBoxLayout(m_descCard);
    descLay->setContentsMargins(Theme::spaceM, Theme::spaceM,
                                 Theme::spaceM, Theme::spaceM);
    m_descLabel = new QLabel(m_descCard);
    m_descLabel->setWordWrap(true);
    m_descLabel->setStyleSheet(QStringLiteral(
        "color: %1; background: transparent;").arg(Theme::textPrimary()));
    descLay->addWidget(m_descLabel);
    m_root->addWidget(m_descCard);

    // ── Changes card ────────────────────────────────────────────────────
    m_changesCard = makeCard(this);
    auto *changesLay = new QVBoxLayout(m_changesCard);
    changesLay->setContentsMargins(Theme::spaceS, Theme::spaceS,
                                    Theme::spaceS, Theme::spaceS);

    changesLay->addWidget(makeSectionHeader(tr("Review changes"), m_changesCard));

    m_changesModel = new QStandardItemModel(0, 4, this);
    m_changesModel->setHeaderData(0, Qt::Horizontal, tr("Item"));
    m_changesModel->setHeaderData(1, Qt::Horizontal, tr("Before"));
    m_changesModel->setHeaderData(2, Qt::Horizontal, tr("After"));
    m_changesModel->setHeaderData(3, Qt::Horizontal, tr("Δ"));

    m_changesView = new QTableView(m_changesCard);
    m_changesView->setModel(m_changesModel);
    m_changesView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_changesView->setSelectionMode(QAbstractItemView::NoSelection);
    m_changesView->setAlternatingRowColors(false);
    m_changesView->verticalHeader()->setVisible(false);
    m_changesView->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Stretch);
    m_changesView->horizontalHeader()->setSectionResizeMode(1, QHeaderView::ResizeToContents);
    m_changesView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::ResizeToContents);
    m_changesView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    m_changesView->setStyleSheet(QStringLiteral(
        "QTableView { background: %1; color: %2; border: 1px solid %3;"
        "  gridline-color: %3; font-size: %4pt; }"
        "QTableView::item { padding: 4px 8px; }"
        "QHeaderView::section { background: %5; color: %6; border: none;"
        "  border-bottom: 1px solid %3; padding: 6px 8px; font-weight: bold;"
        "  font-size: %7pt; }")
        .arg(Theme::bgSunken(), Theme::textPrimary(), Theme::border())
        .arg(Theme::bodyPt)
        .arg(Theme::bgCard(), Theme::textMuted())
        .arg(Theme::captionPt));
    changesLay->addWidget(m_changesView);

    m_emptyChangesNote = new QLabel(tr("No per-cell breakdown available"), m_changesCard);
    m_emptyChangesNote->setStyleSheet(QStringLiteral(
        "color: %1; font-size: %2pt; background: transparent;"
        " padding: %3px;")
        .arg(Theme::textMuted()).arg(Theme::captionPt).arg(Theme::spaceS));
    m_emptyChangesNote->setAlignment(Qt::AlignCenter);
    m_emptyChangesNote->hide();
    changesLay->addWidget(m_emptyChangesNote);

    m_root->addWidget(m_changesCard, 1);

    // ── Snapshot option row (hidden by default) ─────────────────────────
    m_snapshotRow = new QFrame(this);
    m_snapshotRow->setStyleSheet("background: transparent;");
    auto *snapLay = new QHBoxLayout(m_snapshotRow);
    snapLay->setContentsMargins(Theme::spaceS, 0, Theme::spaceS, 0);
    snapLay->setSpacing(Theme::spaceS);

    m_snapshotCheck = new QCheckBox(tr("Save a version snapshot before applying"),
                                    m_snapshotRow);
    m_snapshotCheck->setChecked(true);
    m_snapshotCheck->setStyleSheet(QStringLiteral(
        "QCheckBox { color: %1; background: transparent; }"
        "QCheckBox::indicator { width: 14px; height: 14px; }")
        .arg(Theme::textPrimary()));
    snapLay->addWidget(m_snapshotCheck);

    auto *helper = new QLabel(tr("(recommended — lets you undo)"), m_snapshotRow);
    helper->setStyleSheet(QStringLiteral(
        "color: %1; font-size: %2pt; background: transparent;")
        .arg(Theme::textMuted()).arg(Theme::captionPt));
    snapLay->addWidget(helper);
    snapLay->addStretch();

    m_snapshotRow->hide();
    m_root->addWidget(m_snapshotRow);

    // ── Type-to-confirm row (hidden by default) ─────────────────────────
    m_typedRow = new QFrame(this);
    m_typedRow->setStyleSheet("background: transparent;");
    auto *typedLay = new QHBoxLayout(m_typedRow);
    typedLay->setContentsMargins(Theme::spaceS, 0, Theme::spaceS, 0);
    typedLay->setSpacing(Theme::spaceS);
    m_typedEdit = new QLineEdit(m_typedRow);
    m_typedEdit->setProperty("role", "sunken");
    typedLay->addWidget(m_typedEdit, 1);
    m_typedRow->hide();
    m_root->addWidget(m_typedRow);

    connect(m_typedEdit, &QLineEdit::textChanged, this,
            [this]() { updateApplyEnabled(); });

    // ── Footer ──────────────────────────────────────────────────────────
    m_footerRow = new QFrame(this);
    m_footerRow->setStyleSheet("background: transparent;");
    auto *footerLay = new QHBoxLayout(m_footerRow);
    footerLay->setContentsMargins(0, 0, 0, 0);
    footerLay->setSpacing(Theme::spaceS);
    footerLay->addStretch();

    m_cancelBtn = makeFlatButton(tr("Cancel"), m_footerRow);
    connect(m_cancelBtn, &QPushButton::clicked, this, &QDialog::reject);
    footerLay->addWidget(m_cancelBtn);

    m_applyBtn = makePrimaryButton(m_actionText, m_footerRow);
    m_applyBtn->setDefault(true);
    connect(m_applyBtn, &QPushButton::clicked, this, &QDialog::accept);
    footerLay->addWidget(m_applyBtn);

    m_root->addWidget(m_footerRow);

    updateRiskVisuals();
    updateApplyEnabled();
}

void RiskyChangeConfirmDialog::setHeadline(const QString &text)
{
    m_headlineLabel->setText(text);
    setWindowTitle(text);
}

void RiskyChangeConfirmDialog::setDescription(const QString &text)
{
    m_descLabel->setText(text);
}

void RiskyChangeConfirmDialog::setRisk(Risk risk)
{
    m_risk = risk;
    updateRiskVisuals();
    rebuildPrimaryButton();
}

void RiskyChangeConfirmDialog::setChanges(const QVector<ChangeRow> &changes)
{
    m_changesModel->removeRows(0, m_changesModel->rowCount());
    if (changes.isEmpty()) {
        m_changesView->hide();
        m_emptyChangesNote->show();
        return;
    }

    m_changesView->show();
    m_emptyChangesNote->hide();

    const QFont mono = fixedFont(Theme::bodyPt);
    for (const ChangeRow &row : changes) {
        auto *label = new QStandardItem(row.label);
        auto *oldV  = new QStandardItem(row.oldValue);
        auto *newV  = new QStandardItem(row.newValue);
        auto *dlt   = new QStandardItem(row.delta);
        oldV->setFont(mono);
        newV->setFont(mono);
        dlt->setFont(mono);
        m_changesModel->appendRow(QList<QStandardItem*>{ label, oldV, newV, dlt });
    }
}

void RiskyChangeConfirmDialog::setSnapshotOption(bool show, bool defaultChecked)
{
    m_snapshotRow->setVisible(show);
    if (show) m_snapshotCheck->setChecked(defaultChecked);
}

bool RiskyChangeConfirmDialog::snapshotChecked() const
{
    return m_snapshotRow->isVisible() && m_snapshotCheck->isChecked();
}

void RiskyChangeConfirmDialog::setActionText(const QString &text)
{
    m_actionText = text;
    if (m_applyBtn) m_applyBtn->setText(text);
}

void RiskyChangeConfirmDialog::setRequireTypedConfirmation(const QString &phrase)
{
    m_typedPhrase = phrase;
    if (phrase.isEmpty()) {
        m_typedRow->hide();
    } else {
        m_typedEdit->clear();
        m_typedEdit->setPlaceholderText(tr("Type '%1' to confirm").arg(phrase));
        m_typedRow->show();
    }
    updateApplyEnabled();
}

void RiskyChangeConfirmDialog::updateApplyEnabled()
{
    bool ok = true;
    if (!m_typedPhrase.isEmpty())
        ok = (m_typedEdit->text() == m_typedPhrase);
    if (m_applyBtn) m_applyBtn->setEnabled(ok);
}

void RiskyChangeConfirmDialog::updateRiskVisuals()
{
    QString edgeColor, pillKind, pillText;
    switch (m_risk) {
    case Risk::Info:
        edgeColor = Theme::accent();
        pillKind  = QStringLiteral("info");
        pillText  = tr("INFO");
        break;
    case Risk::Caution:
        edgeColor = Theme::warning;
        pillKind  = QStringLiteral("warning");
        pillText  = tr("CAUTION");
        break;
    case Risk::Danger:
        edgeColor = Theme::danger;
        pillKind  = QStringLiteral("danger");
        pillText  = tr("DESTRUCTIVE");
        break;
    }
    m_riskEdge->setStyleSheet(QStringLiteral("background: %1;").arg(edgeColor));
    m_riskPill->setText(pillText);
    m_riskPill->setProperty("kind", pillKind);
    m_riskPill->style()->unpolish(m_riskPill);
    m_riskPill->style()->polish(m_riskPill);

    m_headerStrip->setStyleSheet(QStringLiteral(
        "QFrame#riskHeaderStrip { background: %1; border: 1px solid %2;"
        " border-radius: %3px; }")
        .arg(Theme::bgCard(), Theme::border()).arg(Theme::radiusCard));
}

void RiskyChangeConfirmDialog::rebuildPrimaryButton()
{
    if (!m_applyBtn || !m_footerRow) return;
    auto *layout = qobject_cast<QHBoxLayout*>(m_footerRow->layout());
    if (!layout) return;

    const bool wantDestructive = (m_risk == Risk::Danger);
    const bool isDestructive   = (m_applyBtn->objectName() == QLatin1String("destructive"));
    if (wantDestructive == isDestructive) {
        m_applyBtn->setText(m_actionText);
        return;
    }

    layout->removeWidget(m_applyBtn);
    delete m_applyBtn;
    m_applyBtn = wantDestructive
                   ? makeDestructiveButton(m_actionText, m_footerRow)
                   : makePrimaryButton(m_actionText, m_footerRow);
    m_applyBtn->setDefault(true);
    connect(m_applyBtn, &QPushButton::clicked, this, &QDialog::accept);
    layout->addWidget(m_applyBtn);
    updateApplyEnabled();
}

} // namespace UI
