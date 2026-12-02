/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "aboutdialog.h"
#include "appconstants.h"
#include "uiicons.h"
#include "uiwidgets.h"
#include <QCoreApplication>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QPixmap>
#include <QPainter>
#include <QPainterPath>
#include <QIcon>
#include <QScrollArea>
#include <QFont>
#include <QWidget>
#include <QSettings>
#include <QCloseEvent>

// ── Helpers ──────────────────────────────────────────────────────────────────
namespace {

QLabel *makeChip(const QString &text)
{
    auto *chip = new QLabel(text);
    chip->setAlignment(Qt::AlignCenter);
    chip->setStyleSheet(QStringLiteral(
        "QLabel { color:%1; background:%2; border:1px solid %3;"
        " border-radius:5px; padding:2px 8px; font-weight:600; }")
        .arg(Theme::textMuted(), Theme::bgRoot(), Theme::border()));
    return chip;
}

QPixmap makeAvatar(int D)
{
    QPixmap src(":/author-1.jpg");
    QPixmap out(D, D);
    out.fill(Qt::transparent);
    QPainter p(&out);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);

    QPainterPath clip;
    clip.addEllipse(2, 2, D - 4, D - 4);

    if (!src.isNull()) {
        p.setClipPath(clip);
        QPixmap scaled = src.scaled(D - 4, D - 4,
                                    Qt::KeepAspectRatioByExpanding,
                                    Qt::SmoothTransformation);
        int xo = (scaled.width()  - (D - 4)) / 2;
        int yo = (scaled.height() - (D - 4)) / 2;
        p.drawPixmap(2 - xo, 2 - yo, scaled);
        p.setClipping(false);
    } else {
        p.setPen(Qt::NoPen);
        p.setBrush(QColor(Theme::primary()));
        p.drawEllipse(2, 2, D - 4, D - 4);
        p.setPen(Qt::white);
        QFont f = p.font();
        f.setPixelSize(D / 4);
        f.setBold(true);
        p.setFont(f);
        p.drawText(QRect(0, 0, D, D), Qt::AlignCenter, "CT");
    }

    p.setPen(QPen(QColor(Theme::border()), 2.0));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(1, 1, D - 2, D - 2);

    return out;
}

} // namespace

// ── Dialog ───────────────────────────────────────────────────────────────────
AboutDialog::AboutDialog(QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint)
{
    setWindowTitle(tr("About romHEX14"));
    setMinimumSize(620, 450);
    resize(760, 680);
    setStyleSheet("QScrollArea { border:none; }");

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    auto *header = new QWidget();
    header->setObjectName("aboutHeader");
    header->setStyleSheet(QStringLiteral(
        "QWidget#aboutHeader { background:%1; border-bottom:1px solid %2; }")
        .arg(Theme::bgCard(), Theme::border()));
    auto *hLay = new QHBoxLayout(header);
    hLay->setContentsMargins(22, 16, 20, 16);
    hLay->setSpacing(14);

    auto *brandColumn = new QVBoxLayout;
    brandColumn->setSpacing(7);
    auto *wordmarkRow = new QHBoxLayout;
    wordmarkRow->setSpacing(9);

    auto *tile = new QLabel();
    tile->setPixmap(QIcon(":/icon.png").pixmap(QSize(44, 44), devicePixelRatioF()));
    tile->setAlignment(Qt::AlignCenter);
    wordmarkRow->addWidget(tile);

    auto *wordmark = new QLabel("romHEX14");
    wordmark->setStyleSheet("font-size:21pt; font-weight:700;");
    wordmarkRow->addWidget(wordmark);

    auto *verPill = makeChip("v " + QCoreApplication::applicationVersion());
    wordmarkRow->addWidget(verPill);
    wordmarkRow->addStretch();
    brandColumn->addLayout(wordmarkRow);

    brandColumn->addWidget(UI::makeHelpLabel(
        tr("AI Assisted Hex Editor  \u00B7  Powered by CT14 Garage"), header));

    auto *description = new QLabel(tr("Inspect and compare ECU calibration projects. Supports A2L."), header);
    description->setWordWrap(true);
    UI::setFieldHelp(description, tr("A2L describes the location and interpretation of ECU calibration data."));
    brandColumn->addWidget(description);
    hLay->addLayout(brandColumn, 1);

    QPixmap workstationPhoto(":/workbench-ecu.jpg");
    if (!workstationPhoto.isNull()) {
        const qreal dpr = devicePixelRatioF();
        const QSize photoSize = QSize(272, 126) * dpr;
        const QPixmap cover = workstationPhoto.scaled(
            photoSize, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        const QPoint offset((cover.width() - photoSize.width()) / 2,
                            (cover.height() - photoSize.height()) / 2);
        QPixmap cropped(photoSize);
        cropped.fill(Qt::transparent);
        {
            QPainter paint(&cropped);
            paint.setRenderHint(QPainter::Antialiasing);
            const QRectF bounds = QRectF(cropped.rect()).adjusted(1, 1, -1, -1);
            QPainterPath clip;
            clip.addRoundedRect(bounds, 7 * dpr, 7 * dpr);
            paint.setClipPath(clip);
            paint.drawPixmap(-offset, cover);
            paint.setClipping(false);
            paint.setPen(QPen(QColor(Theme::border()), dpr));
            paint.drawPath(clip);
        }
        cropped.setDevicePixelRatio(dpr);
        auto *photo = new QLabel(header);
        photo->setPixmap(cropped);
        hLay->addWidget(photo, 0, Qt::AlignVCenter);
    }

    root->addWidget(header);

    auto *content = new QWidget;
    auto *cl = new QVBoxLayout(content);
    cl->setContentsMargins(20, 16, 20, 16);
    cl->setSpacing(12);

    // ── Features card ─────────────────────────────────────────────────────────
    auto *featCard = UI::makeCard();
    auto *featLay = new QVBoxLayout(featCard);
    featLay->setContentsMargins(20, 14, 20, 14);
    featLay->setSpacing(10);

    auto *featHdr = UI::makeSectionHeader(tr("Feature overview"), featCard);
    featLay->addWidget(featHdr);

    struct Feature { UI::Glyph glyph; QString text; };
    const Feature features[] = {
        { UI::Glyph::Library, tr("Open several projects and compare their ROM data") },
        { UI::Glyph::Import, tr("A2L calibration definition import and automatic grouping") },
        { UI::Glyph::Snapshot, tr("Version snapshots — save and restore ROM states") },
        { UI::Glyph::Curve, tr("2D waveforms and interactive 3D calibration maps") },
        { UI::Glyph::Heatmap, tr("Heat-map cell display with custom scaling factors") },
        { UI::Glyph::Code, tr("Hex editor with highlighted calibration regions") },
    };

    auto *grid = new QGridLayout();
    grid->setHorizontalSpacing(18);
    grid->setVerticalSpacing(8);
    grid->setContentsMargins(0, 0, 0, 0);

    for (int i = 0; i < 6; ++i) {
        auto *row = new QWidget();
        row->setStyleSheet("background: transparent;");
        auto *rl = new QHBoxLayout(row);
        rl->setContentsMargins(0, 0, 0, 0);
        rl->setSpacing(8);

        auto *glyph = new QLabel(row);
        glyph->setAlignment(Qt::AlignCenter);
        glyph->setFixedSize(23, 19);
        glyph->setPixmap(UI::icon(features[i].glyph, QColor(Theme::accent()), 16)
                             .pixmap(QSize(16, 16), devicePixelRatioF()));
        auto *txt = new QLabel(features[i].text);
        txt->setWordWrap(true);

        rl->addWidget(glyph, 0, Qt::AlignTop);
        rl->addWidget(txt, 1);

        grid->addWidget(row, i % 3, (i / 3) * 2);
    }
    auto *columnDivider = new QFrame(featCard);
    columnDivider->setFixedWidth(1);
    columnDivider->setStyleSheet(QStringLiteral("background:%1;").arg(Theme::border()));
    grid->addWidget(columnDivider, 0, 1, 3, 1);
    grid->setColumnStretch(0, 1);
    grid->setColumnStretch(2, 1);
    featLay->addLayout(grid);

    cl->addWidget(featCard);

    // ── Author card ───────────────────────────────────────────────────────────
    auto *authCard = UI::makeCard();
    auto *aLay = new QHBoxLayout(authCard);
    aLay->setContentsMargins(20, 18, 20, 18);
    aLay->setSpacing(18);

    // Avatar
    const int D = 76;
    auto *avatar = new QLabel();
    avatar->setFixedSize(D, D);
    avatar->setStyleSheet("background: transparent; border: none;");
    avatar->setPixmap(makeAvatar(D));
    aLay->addWidget(avatar, 0, Qt::AlignTop);

    // Right column
    auto *aRight = new QVBoxLayout();
    aRight->setSpacing(3);
    aRight->setContentsMargins(0, 0, 0, 0);

    auto *nameRow = new QHBoxLayout();
    nameRow->setSpacing(10);

    auto *enName = new QLabel("CTABUYO");
    enName->setStyleSheet("font-size:15pt; font-weight:700;");
    nameRow->addWidget(enName, 0, Qt::AlignBottom);

    auto *cnName = new QLabel(QString::fromUtf8("\xE5\x88\x98\xE5\xBD\xA6\xE9\xB9\x8F")); // 刘彦鹏
    cnName->setStyleSheet("font-size:13pt; font-weight:600;");
    nameRow->addWidget(cnName, 0, Qt::AlignBottom);
    nameRow->addStretch();
    aRight->addLayout(nameRow);

    auto *role = UI::makeHelpLabel(tr("Creator  \u00B7  Lead Developer"), authCard);
    aRight->addWidget(role);

    aRight->addSpacing(6);

    auto *bio = new QLabel(tr(
        "Automotive software engineer and founder of CT14 Garage. "
        "Passionate about ECU tuning, reverse engineering, and building "
        "tools that bridge AI with deep automotive expertise."));
    bio->setWordWrap(true);
    aRight->addWidget(bio);

    aRight->addSpacing(8);

    const QString extra = tr("%ABOUT_EXTRA%");
    if (extra != QStringLiteral("%ABOUT_EXTRA%") && !extra.isEmpty())
        aRight->addWidget(UI::makeHelpLabel(extra, authCard));

    // Chips row
    auto *chipsRow = new QHBoxLayout();
    chipsRow->setSpacing(6);
    chipsRow->setContentsMargins(0, 0, 0, 0);
    chipsRow->addWidget(makeChip(tr("CT14 GARAGE")));
    chipsRow->addWidget(makeChip(tr("BANGKOK")));
    chipsRow->addStretch();
    aRight->addLayout(chipsRow);

    aLay->addLayout(aRight, 1);

    cl->addWidget(authCard);

    // ── Contributors ─────────────────────────────────────────────────────────
    {
        auto *contribCard = UI::makeCard();
        auto *contribLay = new QVBoxLayout(contribCard);
        contribLay->setContentsMargins(16, 12, 16, 12);
        contribLay->setSpacing(8);

        auto *contribTitle = new QLabel(tr("Contributors"));
        contribTitle->setProperty("dialogRole", "heading");
        contribLay->addWidget(contribTitle);

        struct Contributor { QString name; QString desc; };
        QVector<Contributor> contributors = {
            { QStringLiteral("ogorek"),
              tr("Edit ops, annotations, savepoints, diff panel, map fingerprint, bulk edit") },
            { QStringLiteral("Mordaur"),
              tr("ADS docking workspace, centralized patch engine, multi-view sync, versioned KP codec, Dutch translation") },
        };

        for (const auto &c : contributors) {
            auto *row = new QHBoxLayout();
            row->setSpacing(8);
            auto *nameLabel = new QLabel(QStringLiteral("\u2022 <b>%1</b>").arg(c.name));
            nameLabel->setTextFormat(Qt::RichText);
            auto *descLabel = new QLabel(QStringLiteral("\u2014 %1").arg(c.desc));
            descLabel->setProperty("dialogRole", "help");
            descLabel->setWordWrap(true);
            row->addWidget(nameLabel);
            row->addWidget(descLabel, 1);
            contribLay->addLayout(row);
        }

        cl->addWidget(contribCard);
    }

    cl->addStretch();

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setWidget(content);
    root->addWidget(scroll, 1);

    // ── Footer ────────────────────────────────────────────────────────────────
    auto *footer = new QHBoxLayout();
    footer->setContentsMargins(20, 6, 20, 14);
    auto *copy = UI::makeHelpLabel(
        tr("\u00A9 2025 CT14 GARAGE CO., LTD — Bangkok, Thailand. All rights reserved."), this);
    footer->addWidget(copy, 1);

    auto *closeBtn = new QPushButton(tr("Close"));
    closeBtn->setMinimumWidth(90);
    closeBtn->setObjectName("primary");
    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);
    footer->addWidget(closeBtn);
    root->addLayout(footer);

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/AboutDialog").toByteArray());
}

void AboutDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/AboutDialog", saveGeometry());
    QDialog::closeEvent(event);
}
