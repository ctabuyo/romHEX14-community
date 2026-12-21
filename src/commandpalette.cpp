/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "commandpalette.h"
#include "uiicons.h"
#include "uiwidgets.h"

#include <QAbstractItemView>
#include <QAction>
#include <QApplication>
#include <QFrame>
#include <QGraphicsDropShadowEffect>
#include <QKeyEvent>
#include <QLabel>
#include <QLineEdit>
#include <QListView>
#include <QShowEvent>
#include <QSortFilterProxyModel>
#include <QStandardItem>
#include <QStandardItemModel>
#include <QStyledItemDelegate>
#include <QStringList>
#include <QPainter>
#include <QVBoxLayout>
#include <QWidget>

namespace {

// Custom roles on the QStandardItem for the delegate. We don't need the
// full PaletteEntry (it's stored separately in m_entries) — just the
// pieces the delegate paints.
constexpr int RoleKindLabel  = Qt::UserRole + 1;  // "[Map]" etc.
constexpr int RoleSubtitle   = Qt::UserRole + 2;
constexpr int RoleShortcut   = Qt::UserRole + 3;
constexpr int RoleEntryIndex = Qt::UserRole + 4;  // index into m_entries
constexpr int RoleSearchText = Qt::UserRole + 5;

class PaletteDelegate : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    QSize sizeHint(const QStyleOptionViewItem &opt,
                   const QModelIndex &) const override {
        return QSize(opt.rect.width(), qMax(46, 2 * opt.fontMetrics.height() + 10));
    }

    void paint(QPainter *p, const QStyleOptionViewItem &opt,
               const QModelIndex &idx) const override
    {
        const auto &colors = AppConfig::instance().colors;
        const bool selected = opt.state & QStyle::State_Selected;
        p->save();
        const QRect cell = opt.rect.adjusted(1, 1, -1, -1);
        if (selected || (opt.state & QStyle::State_MouseOver)) {
            p->setRenderHint(QPainter::Antialiasing);
            p->setPen(Qt::NoPen);
            p->setBrush(selected ? colors.uiAccent : colors.buttonBg);
            p->drawRoundedRect(cell, 5, 5);
        } else {
            p->setPen(colors.uiBorder);
            p->drawLine(cell.left() + 9, cell.bottom(), cell.right() - 9, cell.bottom());
        }

        const QString kind     = idx.data(RoleKindLabel).toString();
        const QString name     = idx.data(Qt::DisplayRole).toString();
        const QString subtitle = idx.data(RoleSubtitle).toString();
        const QString shortcut = idx.data(RoleShortcut).toString();
        const QRect row = cell.adjusted(10, 4, -10, -4);

        QFont titleFont = opt.font;
        titleFont.setWeight(QFont::DemiBold);
        QFont metaFont = opt.font;
        if (metaFont.pointSize() > 8)
            metaFont.setPointSize(metaFont.pointSize() - 1);
        const QFontMetrics titleMetrics(titleFont);
        const QFontMetrics metaMetrics(metaFont);

        const auto textWidth = [&metaMetrics](const QString &text) {
            return qMax(metaMetrics.horizontalAdvance(text), metaMetrics.boundingRect(text).width()) + 4;
        };
        const int rightWidth = qBound(0,
            qMax(textWidth(kind), textWidth(shortcut)),
            qMax(0, row.width() / 3));
        const int leftWidth = qMax(0, row.width() - rightWidth - 12);
        const int rowHeight = row.height() / 2;
        const int rightX = row.right() - rightWidth + 1;
        const QColor secondary = selected
            ? QColor(Theme::resolveStyleSheet(QStringLiteral("${uiOnAccent}"))) : colors.uiTextDim;

        p->setFont(titleFont);
        p->setPen(selected ? secondary : colors.uiText);
        const QRect title(row.x(), row.y(), leftWidth,
                          subtitle.isEmpty() ? row.height() : rowHeight);
        p->drawText(title, Qt::AlignVCenter | Qt::AlignLeft,
                    titleMetrics.elidedText(name, Qt::ElideRight, leftWidth));

        p->setFont(metaFont);
        p->setPen(secondary);
        const QRect kindRect(rightX, row.y(), rightWidth,
                             shortcut.isEmpty() ? row.height() : rowHeight);
        p->drawText(kindRect, Qt::AlignVCenter | Qt::AlignRight,
                    metaMetrics.elidedText(kind, Qt::ElideRight, rightWidth));
        if (!shortcut.isEmpty()) {
            const QRect shortcutRect(rightX, row.y() + rowHeight, rightWidth, rowHeight);
            p->drawText(shortcutRect, Qt::AlignVCenter | Qt::AlignRight,
                        metaMetrics.elidedText(shortcut, Qt::ElideRight, rightWidth));
        }
        if (!subtitle.isEmpty()) {
            const QRect subtitleRect(row.x(), row.y() + rowHeight, leftWidth, rowHeight);
            p->drawText(subtitleRect, Qt::AlignVCenter | Qt::AlignLeft,
                        metaMetrics.elidedText(subtitle, Qt::ElideRight, leftWidth));
        }
        p->restore();
    }
};

} // namespace

CommandPalette::CommandPalette(QWidget *parent)
    : QDialog(parent)
{
    // Frameless centered popup, drop-shadow.
    setWindowFlags(Qt::Popup | Qt::FramelessWindowHint);
    setAttribute(Qt::WA_TranslucentBackground);
    setModal(true);
    resize(660, 488);

    auto *root = new QWidget(this);
    root->setObjectName("PaletteRoot");
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(8, 8, 8, 8);
    outer->addWidget(root);

    auto *shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(28);
    shadow->setOffset(0, 6);
    shadow->setColor(QColor(0, 0, 0, 180));
    root->setGraphicsEffect(shadow);

    auto *vbox = new QVBoxLayout(root);
    vbox->setContentsMargins(14, 12, 14, 12);
    vbox->setSpacing(9);
    auto *heading = UI::makeSectionHeader(tr("Command Palette"), root);
    heading->setProperty("dialogRole", "title");
    vbox->addWidget(heading);

    m_search = new QLineEdit(root);
    m_search->setPlaceholderText(
        tr("Search projects, calibration maps, settings, and actions…"));
    m_search->setAccessibleName(tr("Search commands and projects"));
    m_searchIcon = m_search->addAction(QIcon(), QLineEdit::LeadingPosition);
    m_search->installEventFilter(this);
    vbox->addWidget(m_search);

    m_list = new QListView(root);
    m_list->setUniformItemSizes(true);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_list->setMouseTracking(true);
    m_list->setItemDelegate(new PaletteDelegate(m_list));
    vbox->addWidget(m_list, 1);
    m_emptyLabel = UI::makeHelpLabel(tr("No matches. Try a parameter name, a Chinese or English term, or a file offset."), root);
    m_emptyLabel->setAlignment(Qt::AlignCenter);
    m_emptyLabel->hide();
    vbox->addWidget(m_emptyLabel, 1);
    auto *divider = new QFrame(root);
    divider->setObjectName("PaletteFooterRule");
    divider->setFixedHeight(1);
    vbox->addWidget(divider);
    auto *keys = UI::makeHelpLabel(tr("↑ ↓ Navigate  ·  Enter Open  ·  Esc Close"), root);
    keys->setAlignment(Qt::AlignCenter);
    vbox->addWidget(keys);

    m_model = new QStandardItemModel(this);
    m_proxy = new QSortFilterProxyModel(this);
    m_proxy->setSourceModel(m_model);
    m_proxy->setFilterCaseSensitivity(Qt::CaseInsensitive);
    m_proxy->setFilterRole(RoleSearchText);
    m_list->setModel(m_proxy);

    connect(m_search, &QLineEdit::textChanged,
            this, &CommandPalette::onTextChanged);
    connect(m_search, &QLineEdit::returnPressed,
            this, &CommandPalette::activateCurrent);
    connect(m_list, &QAbstractItemView::activated,
            this, [this](const QModelIndex &) { activateCurrent(); });
}

void CommandPalette::setEntries(const QVector<PaletteEntry> &entries)
{
    m_entries = entries;
    m_model->clear();

    auto kindLabel = [this](PaletteEntry::Kind k) -> QString {
        switch (k) {
            case PaletteEntry::Kind::Project: return tr("[Project]");
            case PaletteEntry::Kind::Map:     return tr("[Map]");
            case PaletteEntry::Kind::Action:  return tr("[Action]");
            case PaletteEntry::Kind::Setting: return tr("[Setting]");
        }
        return {};
    };

    for (int i = 0; i < m_entries.size(); ++i) {
        const auto &e = m_entries[i];
        auto *it = new QStandardItem(e.name);
        it->setData(kindLabel(e.kind), RoleKindLabel);
        it->setData(e.subtitle,        RoleSubtitle);
        it->setData(e.shortcut,        RoleShortcut);
        it->setData(i,                 RoleEntryIndex);
        it->setData(QStringList{e.name, e.subtitle, e.searchAliases, e.shortcut}
                        .join(QLatin1Char('\n')), RoleSearchText);
        it->setAccessibleDescription(e.subtitle);
        QString tip = e.name.toHtmlEscaped();
        if (!e.subtitle.isEmpty())
            tip += QStringLiteral("<br>") + e.subtitle.toHtmlEscaped();
        it->setToolTip(QStringLiteral("<qt>%1</qt>").arg(tip));
        it->setEditable(false);
        m_model->appendRow(it);
    }

    m_search->clear();   // also triggers filter reset
    selectFirstRow();
}

void CommandPalette::onTextChanged(const QString &text)
{
    m_proxy->setFilterFixedString(text.trimmed());
    selectFirstRow();
}

void CommandPalette::selectFirstRow()
{
    const bool hasResults = m_proxy->rowCount() > 0;
    m_list->setVisible(hasResults);
    m_emptyLabel->setVisible(!hasResults);
    if (!hasResults) {
        m_list->setCurrentIndex({});
        return;
    }
    const QModelIndex first = m_proxy->index(0, 0);
    m_list->setCurrentIndex(first);
}

void CommandPalette::activateCurrent()
{
    const QModelIndex idx = m_list->currentIndex();
    if (!idx.isValid()) {
        m_search->setFocus();
        return;
    }
    const QModelIndex src = m_proxy->mapToSource(idx);
    const int entryIdx = src.data(RoleEntryIndex).toInt();
    if (entryIdx < 0 || entryIdx >= m_entries.size()) {
        reject();
        return;
    }
    const PaletteEntry chosen = m_entries[entryIdx];
    accept();
    emit activated(chosen);
}

void CommandPalette::showEvent(QShowEvent *ev)
{
    m_searchIcon->setIcon(UI::icon(UI::Glyph::Search, QColor(Theme::textDim()), 16));
    setStyleSheet(QStringLiteral(
        "QWidget#PaletteRoot { background:%1; border:1px solid %2; border-radius:8px; }"
        "QListView { background:%1; color:%3; border:none; }"
        "QListView::item { border:none; }"
        "QFrame#PaletteFooterRule { background:%2; border:none; }"
        "QLineEdit { padding:7px 10px; font-size:11pt; }")
        .arg(Theme::bgCard(), Theme::border(), Theme::textPrimary()));
    QDialog::showEvent(ev);
    // Center on parent (or screen if no parent).
    if (auto *p = parentWidget()) {
        const QRect pg = p->geometry();
        move(pg.center() - rect().center());
    }
    m_search->setFocus();
    m_search->selectAll();
    selectFirstRow();
}

bool CommandPalette::eventFilter(QObject *obj, QEvent *ev)
{
    if (obj == m_search && ev->type() == QEvent::KeyPress) {
        auto *ke = static_cast<QKeyEvent *>(ev);
        switch (ke->key()) {
            case Qt::Key_Return:
            case Qt::Key_Enter:
                if (m_proxy->rowCount() == 0) return true;
                break;
            case Qt::Key_Down: {
                const int rows = m_proxy->rowCount();
                if (rows == 0) return true;
                int row = m_list->currentIndex().row();
                row = qMin(rows - 1, row + 1);
                m_list->setCurrentIndex(m_proxy->index(row, 0));
                return true;
            }
            case Qt::Key_Up: {
                const int rows = m_proxy->rowCount();
                if (rows == 0) return true;
                int row = m_list->currentIndex().row();
                row = qMax(0, row - 1);
                m_list->setCurrentIndex(m_proxy->index(row, 0));
                return true;
            }
            case Qt::Key_Escape:
                reject();
                return true;
            case Qt::Key_PageDown: {
                const int rows = m_proxy->rowCount();
                if (rows == 0) return true;
                int row = qMin(rows - 1, m_list->currentIndex().row() + 8);
                m_list->setCurrentIndex(m_proxy->index(row, 0));
                return true;
            }
            case Qt::Key_PageUp: {
                int row = qMax(0, m_list->currentIndex().row() - 8);
                m_list->setCurrentIndex(m_proxy->index(row, 0));
                return true;
            }
            default:
                break;
        }
    }
    return QDialog::eventFilter(obj, ev);
}
