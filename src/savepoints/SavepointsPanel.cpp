/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "uiwidgets.h"
#include "uiicons.h"
#include "savepoints/SavepointsPanel.h"

#include "project.h"
#include "savepoints/SavepointManager.h"

#include <QHBoxLayout>
#include <QInputDialog>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QVBoxLayout>

SavepointsPanel::SavepointsPanel(QWidget *parent) : QWidget(parent)
{
    buildUi();
    refresh();
}

void SavepointsPanel::setManager(SavepointManager *mgr)
{
    if (m_mgr == mgr) return;
    if (m_mgr) m_mgr->disconnect(this);
    m_mgr = mgr;
    if (m_mgr) {
        connect(m_mgr, &SavepointManager::savepointsChanged,
                this, &SavepointsPanel::refresh);
        connect(m_mgr, &SavepointManager::currentChanged,
                this, [this](const QString &) { refresh(); });
    }
    refresh();
}

void SavepointsPanel::buildUi()
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    auto *intro = UI::makeDialogIntro(tr("Saved branches"),
        tr("Save a named copy of the working ROM so you can restore it later."));

    // ── Create row ───────────────────────────────────────────────────
    auto *createRow = new QWidget(intro);
    auto *row1 = new QHBoxLayout(createRow);
    row1->setContentsMargins(0, 3, 0, 0);
    row1->setSpacing(8);
    m_inputLabel = new QLineEdit();
    m_inputLabel->setPlaceholderText(tr("Branch name"));
    m_inputLabel->setAccessibleName(tr("Branch name"));
    UI::setFieldHelp(m_inputLabel, tr("Name the branch so you can recognize it later. Example: Baseline before test."));
    m_inputLabel->setClearButtonEnabled(true);
    connect(m_inputLabel, &QLineEdit::returnPressed,
            this, &SavepointsPanel::onCreateClicked);
    row1->addWidget(m_inputLabel, 1);

    m_btnCreate = UI::makePrimaryButton(tr("Save branch"));
    m_btnCreate->setToolTip(
        tr("Keep a copy of the working ROM in the branch file next to the project."));
    connect(m_btnCreate, &QPushButton::clicked,
            this, &SavepointsPanel::onCreateClicked);
    row1->addWidget(m_btnCreate);
    intro->layout()->addWidget(createRow);
    root->addWidget(intro);

    auto *branches = UI::makeCard();
    auto *branchLayout = new QVBoxLayout(branches);
    branchLayout->setContentsMargins(9, 8, 9, 9);
    branchLayout->setSpacing(6);

    m_summary = new QLabel();
    m_summary->setProperty("dialogRole", "help");
    m_summary->setWordWrap(true);
    m_summary->setTextFormat(Qt::PlainText);
    branchLayout->addWidget(m_summary);

    // ── List ─────────────────────────────────────────────────────────
    m_list = new QListWidget();
    m_list->setObjectName("savedBranchList");
    m_list->setAccessibleName(tr("Saved branches"));
    Theme::setLocalStyleSheet(m_list,
        "QListWidget#savedBranchList { background:${uiBg}; alternate-background-color:${uiPanel}; }"
        "QListWidget#savedBranchList::item { min-height:40px; padding:4px 8px; }");
    m_list->setAlternatingRowColors(true);
    m_list->setIconSize(QSize(16, 16));
    m_list->setTextElideMode(Qt::ElideRight);
    m_list->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(m_list, &QListWidget::itemDoubleClicked,
            this, &SavepointsPanel::onItemDoubleClicked);
    connect(m_list, &QListWidget::itemSelectionChanged,
            this, &SavepointsPanel::onSelectionChanged);
    branchLayout->addWidget(m_list, 1);
    root->addWidget(branches, 1);

    // ── Action row ───────────────────────────────────────────────────
    auto *row2 = new QHBoxLayout();
    m_btnSwitch = new QPushButton(tr("Restore"));
    m_btnSwitch->setEnabled(false);
    m_btnSwitch->setToolTip(
        tr("Replace the working ROM with this branch. If the bytes differ, RX14 first saves a version snapshot."));
    connect(m_btnSwitch, &QPushButton::clicked,
            this, &SavepointsPanel::onSwitchClicked);
    row2->addWidget(m_btnSwitch, 1);

    m_btnRename = new QPushButton(tr("Rename"));
    m_btnRename->setEnabled(false);
    connect(m_btnRename, &QPushButton::clicked,
            this, &SavepointsPanel::onRenameClicked);
    row2->addWidget(m_btnRename, 1);

    m_btnDelete = UI::makeDestructiveButton(tr("Delete"));
    m_btnDelete->setEnabled(false);
    Theme::setLocalStyleSheet(m_btnDelete,
        "QPushButton#destructive:disabled { color:${uiTextDim}; border-color:${buttonBg}; background:${uiPanel}; }");
    UI::setFieldHelp(m_btnDelete, tr("Remove the saved branch. The current ROM data stays as it is."));
    connect(m_btnDelete, &QPushButton::clicked,
            this, &SavepointsPanel::onDeleteClicked);
    row2->addWidget(m_btnDelete, 1);
    root->addLayout(row2);
}

// ─── Slots ──────────────────────────────────────────────────────────────────

void SavepointsPanel::onCreateClicked()
{
    if (!m_mgr || !m_mgr->project()) {
        QMessageBox::information(this, tr("Tuning Branches"),
            tr("Open a project first."));
        return;
    }
    const QString label = m_inputLabel->text().trimmed();
    if (m_mgr->create(label).isEmpty()) {
        QMessageBox::warning(this, tr("Tuning Branches"),
            tr("Could not save the branch. Save the project first and check that its original ROM is available."));
        return;
    }
    m_inputLabel->clear();
}

void SavepointsPanel::onSwitchClicked()
{
    if (!m_mgr) return;
    auto *itm = m_list->currentItem();
    if (!itm) return;
    const QString id = itm->data(Qt::UserRole).toString();
    const Savepoint branch = m_mgr->find(id);
    if (QMessageBox::question(this, tr("Switch tuning branch"),
            tr("Restore the ROM from “%1”? If its bytes differ, RX14 saves the current ROM as a version snapshot. Undo can return to it immediately.")
                .arg(branch.label),
            QMessageBox::Yes | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Yes)
        return;
    if (!m_mgr->switchTo(id)) {
        QMessageBox::warning(this, tr("Tuning Branches"),
            tr("Could not restore the branch. Check that it belongs to this original ROM and that the project folder is writable."));
    }
}

void SavepointsPanel::onRenameClicked()
{
    if (!m_mgr) return;
    auto *itm = m_list->currentItem();
    if (!itm) return;
    const QString id = itm->data(Qt::UserRole).toString();
    Savepoint sp = m_mgr->find(id);
    bool ok = false;
    QString newLabel = QInputDialog::getText(this, tr("Rename branch"),
        tr("New name:"), QLineEdit::Normal, sp.label, &ok);
    if (!ok || newLabel.trimmed().isEmpty()) return;
    if (!m_mgr->rename(id, newLabel))
        QMessageBox::warning(this, tr("Tuning Branches"), tr("Could not save the branch changes."));
}

void SavepointsPanel::onDeleteClicked()
{
    if (!m_mgr) return;
    auto *itm = m_list->currentItem();
    if (!itm) return;
    const QString id = itm->data(Qt::UserRole).toString();
    Savepoint sp = m_mgr->find(id);
    auto reply = QMessageBox::question(this, tr("Delete branch"),
        tr("Delete savepoint \"%1\"?\n\nThis cannot be undone.").arg(sp.label));
    if (reply != QMessageBox::Yes) return;
    if (!m_mgr->deleteSavepoint(id))
        QMessageBox::warning(this, tr("Tuning Branches"), tr("Could not save the branch changes."));
}

void SavepointsPanel::onItemDoubleClicked(QListWidgetItem * /*item*/)
{
    onSwitchClicked();
}

void SavepointsPanel::onSelectionChanged()
{
    const bool canManage = m_mgr && m_mgr->project() && m_list->currentItem();
    m_btnSwitch->setEnabled(canManage);
    m_btnRename->setEnabled(canManage);
    m_btnDelete->setEnabled(canManage);
}

void SavepointsPanel::refresh()
{
    Project *project = m_mgr ? m_mgr->project() : nullptr;
    const auto *selection = m_displayedProject == project ? m_list->currentItem() : nullptr;
    const QString selectedId = selection ? selection->data(Qt::UserRole).toString() : QString();
    m_displayedProject = project;
    const QSignalBlocker blockSelection(m_list);
    m_list->clear();
    m_inputLabel->setEnabled(project != nullptr);
    m_btnCreate->setEnabled(project != nullptr);
    if (!project) {
        m_summary->setText(tr("Open a project to view or save its branches."));
        onSelectionChanged();
        return;
    }

    const auto &all = m_mgr->all();
    const QString currentId = m_mgr->currentId();
    m_summary->setText(all.isEmpty()
        ? tr("%1\nSave the project first, then name and save its first branch.").arg(project->displayName())
        : tr("%1 · %2 saved branches").arg(project->displayName()).arg(all.size()));

    QListWidgetItem *currentBranch = nullptr;
    for (const Savepoint &sp : all) {
        const QString detail = tr("%1 bytes differ from the original").arg(sp.byteCount());
        auto *item = new QListWidgetItem();
        item->setData(Qt::UserRole, sp.id);
        QStringList tooltip{sp.label, detail,
            tr("Saved %1").arg(sp.createdAt.toLocalTime().toString("yyyy-MM-dd hh:mm"))};
        if (!sp.note.isEmpty()) tooltip.append(sp.note);
        if (sp.id == currentId) {
            currentBranch = item;
            item->setIcon(UI::icon(UI::Glyph::CheckCircle, 16));
            tooltip.insert(1, tr("Active branch. Later edits can change the working ROM while this copy stays saved."));
        }
        item->setText(sp.label + QLatin1Char('\n') +
                      (sp.id == currentId ? tr("Active branch · %1").arg(detail) : detail));
        item->setToolTip(tooltip.join(QLatin1Char('\n')));
        item->setData(Qt::AccessibleDescriptionRole, item->toolTip());
        m_list->addItem(item);
        if (sp.id == selectedId)
            m_list->setCurrentItem(item);
    }
    if (currentBranch && !m_list->currentItem())
        m_list->scrollToItem(currentBranch);
    onSelectionChanged();
}
