/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "projectmanagerdlg.h"
#include "appconstants.h"
#include "projectregistry.h"
#include "project.h"
#include "uiwidgets.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>
#include <QFileInfo>
#include <QFileDialog>
#include <QDesktopServices>
#include <QUrl>
#include <QFile>
#include <QDialogButtonBox>
#include <QMenu>
#include <QAction>
#include "uiicons.h"
#include <QInputDialog>
#include <QSettings>
#include <QCloseEvent>
#include <QStackedWidget>
#include <memory>

// Column indices
enum Col { ColName=0, ColVehicle, ColECU, ColClient, ColModified, ColPath, ColCount };

ProjectManagerDialog::ProjectManagerDialog(QWidget *parent)
    : QDialog(parent, Qt::Window | Qt::WindowTitleHint | Qt::WindowCloseButtonHint
                     | Qt::WindowMaximizeButtonHint)
{
    setWindowTitle(tr("Project Manager"));
    setMinimumSize(780, 520);
    resize(1120, 650);
    const bool lightTheme = AppConfig::instance().colors.uiBg.lightness() >= 128;
    setStyleSheet(QStringLiteral(
        "QWidget#projectSelectionDetails { background:transparent; }"
        "QPushButton#openBtn:enabled { background:%1; color:white; border-color:%1; font-weight:600; }"
        "QPushButton#openBtn:hover:enabled { border-color:%2; }"
        "QPushButton#openBtn:pressed:enabled { background:%3; }"
        "QPushButton#deleteBtn:enabled { color:%4; border-color:%4; }")
        .arg(Theme::primary(), Theme::accent(), Theme::primaryPressed(),
             lightTheme ? QStringLiteral("#a12929") : QStringLiteral("#ff9c97")));

    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);
    outer->addWidget(UI::makeDialogIntro(tr("Project Manager"),
        tr("Open a saved RX14 project or browse a WinOLS catalog."), this));

    m_tabs = new QTabWidget(this);
    outer->addWidget(m_tabs);

    auto *localTab = new QWidget(m_tabs);
    auto *root = new QVBoxLayout(localTab);
    root->setContentsMargins(16, 14, 16, 14);
    root->setSpacing(10);

    // ── Top bar: filter + count ────────────────────────────────────────────────
    auto *searchStrip = UI::makeCard(localTab);
    auto *topRow = new QHBoxLayout(searchStrip);
    topRow->setContentsMargins(9, 7, 9, 7);
    topRow->setSpacing(8);
    m_filterEdit = new QLineEdit();
    m_filterEdit->setObjectName(QStringLiteral("localProjectsFilter"));
    m_filterEdit->setClearButtonEnabled(true);
    m_filterEdit->setPlaceholderText(tr("Search by name, brand, ECU…"));
    m_filterEdit->setAccessibleName(tr("Filter:"));
    m_filterEdit->addAction(UI::icon(UI::Glyph::Search, 15), QLineEdit::LeadingPosition);
    m_countLbl = UI::makeHelpLabel(QString(), localTab);
    m_countLbl->setWordWrap(false);

    auto *refreshBtn = new QPushButton(tr("Refresh"));
    refreshBtn->setIcon(UI::icon(UI::Glyph::Refresh, 16));
    refreshBtn->setToolTip(tr("Reload project list from disk"));
    auto *newBtn = UI::makePrimaryButton(tr("New Project…"), searchStrip);
    newBtn->setToolTip(tr("Create a new project"));

    topRow->addWidget(m_filterEdit, 1);
    topRow->addWidget(m_countLbl);
    topRow->addWidget(refreshBtn);
    topRow->addWidget(newBtn);

    // ── Table ─────────────────────────────────────────────────────────────────
    m_table = new QTableWidget(0, ColCount);
    m_table->setObjectName(QStringLiteral("localProjectsTable"));
    m_table->setAccessibleName(tr("Local Projects"));
    m_table->setHorizontalHeaderLabels(
        {tr("Project"), tr("Vehicle"), tr("ECU Model"), tr("Client"),
         tr("Last modified"), tr("File path")});
    m_table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_table->horizontalHeader()->setStretchLastSection(false);
    m_table->horizontalHeader()->setSectionResizeMode(ColName,     QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(ColVehicle,  QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColECU,      QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColClient,   QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColModified, QHeaderView::Interactive);
    m_table->horizontalHeader()->setSectionResizeMode(ColPath,     QHeaderView::Stretch);
    m_table->setColumnWidth(ColVehicle,  128);
    m_table->setColumnWidth(ColECU,      116);
    m_table->setColumnWidth(ColClient,   94);
    m_table->setColumnWidth(ColModified,
        QFontMetrics(UI::fixedFont(9)).horizontalAdvance(QStringLiteral("2000-00-00 00:00")) + 24);
    m_table->verticalHeader()->setVisible(false);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setAlternatingRowColors(true);
    m_table->setTextElideMode(Qt::ElideMiddle);
    m_table->setShowGrid(false);
    Theme::setLocalStyleSheet(m_table, QStringLiteral(
        "QTableWidget { alternate-background-color:${uiPanel}; selection-background-color:${uiAccent};"
        " selection-color:${uiOnAccent}; font-family:'%1'; font-size:9pt; }"
        "QTableWidget::item { padding:3px 8px; }").arg(font().family()));
    m_table->setContextMenuPolicy(Qt::CustomContextMenu);
    auto *workspace = new QHBoxLayout;
    workspace->setSpacing(12);
    auto *tableColumn = new QVBoxLayout;
    tableColumn->setSpacing(8);
    tableColumn->addWidget(searchStrip);
    m_localResults = new QStackedWidget(localTab);
    m_localResults->addWidget(m_table);
    auto *empty = UI::makeCard(m_localResults);
    auto *emptyLayout = new QVBoxLayout(empty);
    emptyLayout->addStretch();
    m_localEmpty = UI::makeHelpLabel({}, empty);
    m_localEmpty->setObjectName(QStringLiteral("localProjectsEmpty"));
    m_localEmpty->setAlignment(Qt::AlignCenter);
    emptyLayout->addWidget(m_localEmpty);
    emptyLayout->addStretch();
    m_localResults->addWidget(empty);
    tableColumn->addWidget(m_localResults, 1);
    workspace->addLayout(tableColumn, 1);

    auto *selection = UI::makeCard(localTab);
    m_selectionPane = selection;
    selection->setMinimumWidth(206);
    selection->setMaximumWidth(258);
    auto *detail = new QVBoxLayout(selection);
    detail->setContentsMargins(13, 12, 13, 12);
    detail->setSpacing(8);
    detail->addWidget(UI::makeSectionHeader(tr("Selected project"), selection));
    m_selectionName = UI::makeHelpLabel(QString(), selection);
    m_selectionName->setStyleSheet(QStringLiteral("color:%1; font-size:10pt; font-weight:600;")
        .arg(Theme::textPrimary()));
    detail->addWidget(m_selectionName);
    m_selectionDetails = new QWidget(selection);
    m_selectionDetails->setObjectName("projectSelectionDetails");
    auto *selectionForm = new QFormLayout(m_selectionDetails);
    selectionForm->setContentsMargins(0, 2, 0, 2);
    selectionForm->setRowWrapPolicy(QFormLayout::WrapLongRows);
    selectionForm->setVerticalSpacing(6);
    const QString captions[] = {tr("Vehicle"), tr("ECU Model"), tr("Client"), tr("Last modified")};
    for (int i = 0; i < 4; ++i) {
        m_selectionFields[i] = UI::makeHelpLabel(QString(), selection);
        selectionForm->addRow(captions[i], m_selectionFields[i]);
    }
    m_selectionPath = new QLineEdit(selection);
    m_selectionPath->setObjectName(QStringLiteral("selectedProjectPath"));
    m_selectionPath->setReadOnly(true);
    m_selectionPath->setFont(UI::fixedFont(9));
    m_selectionPath->setAccessibleName(tr("File path"));
    selectionForm->addRow(UI::makeSectionHeader(tr("File path"), selection));
    selectionForm->addRow(m_selectionPath);
    m_selectionStatus = UI::makeHelpLabel({}, selection);
    m_selectionStatus->setObjectName(QStringLiteral("selectedProjectStatus"));
    m_selectionStatus->setTextFormat(Qt::PlainText);
    selectionForm->addRow(m_selectionStatus);
    detail->addWidget(m_selectionDetails);

    auto *sectionLine = new QFrame(selection);
    sectionLine->setFixedHeight(1);
    sectionLine->setStyleSheet(QStringLiteral("background:%1;").arg(Theme::border()));
    detail->addWidget(sectionLine);

    auto *btnRow = new QHBoxLayout();

    m_openBtn = new QPushButton(tr("Open"));
    m_openBtn->setObjectName("openBtn");
    m_openBtn->setToolTip(tr("Open selected project"));
    m_openBtn->setEnabled(false);

    m_locateBtn = new QPushButton(tr("Locate Project File…"));
    m_locateBtn->setObjectName(QStringLiteral("locateProjectFile"));
    m_locateBtn->setToolTip(tr("Find the project at its new location and update this list."));
    m_locateBtn->hide();
    m_recoveryBtn = new QPushButton(tr("Recovery Copies…"));
    m_recoveryBtn->setObjectName(QStringLiteral("projectManagerRecovery"));
    m_recoveryBtn->hide();

    m_renameBtn = new QPushButton(tr("Rename in List…"));
    m_renameBtn->setObjectName(QStringLiteral("renameProjectInList"));
    m_renameBtn->setToolTip(tr("Change the display name in this list. The project file keeps its name and contents."));
    m_renameBtn->setEnabled(false);

    m_removeBtn = new QPushButton(tr("Remove from list"));
    m_removeBtn->setToolTip(tr("Remove from project manager (file is kept on disk)"));
    m_removeBtn->setEnabled(false);

    m_deleteBtn = new QPushButton(tr("Delete file…"));
    m_deleteBtn->setObjectName("deleteBtn");
    m_deleteBtn->setToolTip(tr("Permanently delete the project file from disk"));
    m_deleteBtn->setEnabled(false);

    auto *closeBtn = new QPushButton(tr("Close"));

    const int actionWidth = m_renameBtn->sizeHint().width() + m_removeBtn->sizeHint().width()
        + m_deleteBtn->sizeHint().width() + 12;
    const auto actionDirection = actionWidth <= selection->maximumWidth() - 26
        ? QBoxLayout::LeftToRight : QBoxLayout::TopToBottom;
    auto *detailActions = new QBoxLayout(actionDirection);
    detailActions->setSpacing(6);
    detail->addWidget(m_locateBtn);
    detail->addWidget(m_recoveryBtn);
    for (auto *button : {m_renameBtn, m_removeBtn, m_deleteBtn})
        detailActions->addWidget(button, 1);
    detail->addLayout(detailActions);
    detail->addStretch();
    workspace->addWidget(selection);
    root->addLayout(workspace, 1);

    auto *openHint = UI::makeHelpLabel(tr("Double-click a project to open it."), localTab);
    btnRow->addWidget(openHint);
    btnRow->addStretch();
    connect(m_localResults, &QStackedWidget::currentChanged, openHint,
            [openHint](int index) { openHint->setVisible(index == 0); });
    btnRow->addWidget(closeBtn);
    btnRow->addWidget(m_openBtn);
    root->addLayout(btnRow);

    // ── Connections ───────────────────────────────────────────────────────────
    connect(m_filterEdit, &QLineEdit::textChanged, this, &ProjectManagerDialog::onFilterChanged);
    connect(refreshBtn,   &QPushButton::clicked,   this, &ProjectManagerDialog::refresh);
    connect(newBtn,       &QPushButton::clicked,   this, [this](){
        emit newProjectRequested();
        accept();
    });
    connect(m_openBtn,    &QPushButton::clicked,   this, &ProjectManagerDialog::onOpen);
    connect(m_locateBtn,  &QPushButton::clicked,   this, &ProjectManagerDialog::onLocateProject);
    connect(m_recoveryBtn, &QPushButton::clicked,  this, [this] {
        emit recoveryRequested(pathAt(m_table->currentRow()));
    });
    connect(m_renameBtn,  &QPushButton::clicked,   this, &ProjectManagerDialog::onRename);
    connect(m_removeBtn,  &QPushButton::clicked,   this, &ProjectManagerDialog::onRemove);
    connect(m_deleteBtn,  &QPushButton::clicked,   this, &ProjectManagerDialog::onDeleteFile);
    connect(closeBtn,     &QPushButton::clicked,   this, &QDialog::reject);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, &ProjectManagerDialog::onDoubleClick);
    connect(m_table, &QTableWidget::itemSelectionChanged, this, &ProjectManagerDialog::onSelectionChanged);
    connect(m_table, &QTableWidget::customContextMenuRequested, this, [this](const QPoint &pos){
        int row = m_table->rowAt(pos.y());
        if (row < 0) return;
        m_table->selectRow(row);
        QMenu ctx(this);
        ctx.addAction(tr("Open"),             this, &ProjectManagerDialog::onOpen);
        ctx.addAction(tr("Rename in List…"), this, &ProjectManagerDialog::onRename);
        if (m_locateBtn->isVisible())
            ctx.addAction(tr("Locate Project File…"), this, &ProjectManagerDialog::onLocateProject);
        ctx.addAction(tr("Recovery Copies…"), this, [this] {
            emit recoveryRequested(pathAt(m_table->currentRow()));
        });
        ctx.addSeparator();
        ctx.addAction(tr("Show in Explorer"), this, &ProjectManagerDialog::onShowInExplorer);
        ctx.addSeparator();
        ctx.addAction(tr("Remove from list"), this, &ProjectManagerDialog::onRemove);
        ctx.addAction(tr("Delete file…"),     this, &ProjectManagerDialog::onDeleteFile);
        ctx.exec(m_table->viewport()->mapToGlobal(pos));
    });

    buildTable();

    m_tabs->addTab(localTab, tr("Local Projects"));
    m_tabs->addTab(buildCatalogTab(), tr("WOLS Catalog"));

    restoreGeometry(rx14::appSettings()
                    .value("dialogGeometry/ProjectManagerDialog").toByteArray());
    updateLocalColumns();
}

ProjectManagerDialog::~ProjectManagerDialog() = default;

void ProjectManagerDialog::closeEvent(QCloseEvent *event)
{
    rx14::appSettings()
        .setValue("dialogGeometry/ProjectManagerDialog", saveGeometry());
    QDialog::closeEvent(event);
}

// ── Helpers ──────────────────────────────────────────────────────────────────

QString ProjectManagerDialog::pathAt(int row) const
{
    if (row < 0 || row >= m_table->rowCount()) return {};
    auto *item = m_table->item(row, ColPath);
    return item ? item->text() : QString();
}

bool ProjectManagerDialog::selectProject(const QString &path)
{
    if (path.isEmpty()) return false;
    for (int row = 0; row < m_table->rowCount(); ++row) {
        if (pathAt(row) == path) {
            m_table->setCurrentCell(row, ColName);
            m_table->scrollToItem(m_table->item(row, ColName));
            return true;
        }
    }
    return false;
}

void ProjectManagerDialog::showProjectError(const QString &path, const QString &error)
{
    m_openErrors.insert(path, error);
    onSelectionChanged();
}

void ProjectManagerDialog::buildTable(const QString &filter)
{
    const QString previousPath = pathAt(m_table->currentRow());
    m_table->setRowCount(0);

    const auto entries = ProjectRegistry::instance().entries();
    const QColor dimColor(Theme::textMuted());
    int shown = 0;
    for (const auto &e : entries) {
        if (!filter.isEmpty()) {
            bool match = e.name.contains(filter, Qt::CaseInsensitive)
                      || e.brand.contains(filter, Qt::CaseInsensitive)
                      || e.model.contains(filter, Qt::CaseInsensitive)
                      || e.ecuType.contains(filter, Qt::CaseInsensitive)
                      || e.clientName.contains(filter, Qt::CaseInsensitive)
                      || e.path.contains(filter, Qt::CaseInsensitive);
            if (!match) continue;
        }

        int row = m_table->rowCount();
        m_table->insertRow(row);
        m_table->setRowHeight(row, 28);

        bool exists = QFileInfo::exists(e.path);

        auto *nameItem = new QTableWidgetItem(e.name.isEmpty() ? QFileInfo(e.path).baseName() : e.name);
        if (!exists) nameItem->setForeground(dimColor);
        if (e.hasA2L) {
            nameItem->setIcon(UI::icon(UI::Glyph::Document, QColor(Theme::accent()), 16));
            nameItem->setToolTip(QStringLiteral("<qt>%1<br>%2</qt>").arg(nameItem->text().toHtmlEscaped(),
                tr("A2L calibration definitions are attached to this project.").toHtmlEscaped()));
        } else {
            nameItem->setToolTip(nameItem->text().toHtmlEscaped());
        }
        m_table->setItem(row, ColName, nameItem);

        QString vehicle = e.brand;
        if (!e.model.isEmpty()) vehicle += (vehicle.isEmpty() ? "" : " ") + e.model;
        auto *vehicleItem = new QTableWidgetItem(vehicle);
        vehicleItem->setToolTip(vehicle.toHtmlEscaped());
        m_table->setItem(row, ColVehicle, vehicleItem);
        auto *ecuItem = new QTableWidgetItem(e.ecuType);
        ecuItem->setToolTip(e.ecuType.toHtmlEscaped());
        m_table->setItem(row, ColECU, ecuItem);
        auto *clientItem = new QTableWidgetItem(e.clientName);
        clientItem->setToolTip(e.clientName.toHtmlEscaped());
        m_table->setItem(row, ColClient, clientItem);

        QString modStr = e.changedAt.isValid()
            ? e.changedAt.toString("yyyy-MM-dd HH:mm")
            : (e.createdAt.isValid() ? e.createdAt.toString("yyyy-MM-dd HH:mm") : tr("Unknown"));
        auto *modItem = new QTableWidgetItem(modStr);
        modItem->setFont(UI::fixedFont(9));
        modItem->setToolTip(modStr.toHtmlEscaped());
        modItem->setTextAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        m_table->setItem(row, ColModified, modItem);

        auto *pathItem = new QTableWidgetItem(e.path);
        pathItem->setFont(UI::fixedFont(9));
        pathItem->setToolTip(e.path.toHtmlEscaped());
        if (!exists) {
            pathItem->setForeground(dimColor);
            pathItem->setToolTip(tr("File not found on disk"));
        }
        m_table->setItem(row, ColPath, pathItem);

        ++shown;
    }

    m_countLbl->setText(tr("%1 project(s)").arg(shown));
    m_localResults->setCurrentIndex(shown > 0 ? 0 : 1);
    m_selectionPane->setVisible(shown > 0);
    if (shown == 0) {
        m_localEmpty->setText(filter.trimmed().isEmpty()
            ? tr("No local projects yet. Choose New Project to start.")
            : tr("No projects match. Try a shorter name or clear the search."));
    }
    selectProject(previousPath);
    onSelectionChanged();
}

void ProjectManagerDialog::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    updateLocalColumns();
}

void ProjectManagerDialog::updateLocalColumns()
{
    if (!m_table)
        return;
    const bool compact = width() < 1024;
    m_table->setColumnHidden(ColClient, compact);
    m_table->setColumnHidden(ColPath, compact);
}

// ── Slots ─────────────────────────────────────────────────────────────────────

void ProjectManagerDialog::refresh()
{
    buildTable(m_filterEdit->text());
}

void ProjectManagerDialog::onFilterChanged(const QString &text)
{
    buildTable(text);
}

void ProjectManagerDialog::onSelectionChanged()
{
    int row = m_table->currentRow();
    const QString path = pathAt(row);
    const bool has = !path.isEmpty();
    const QFileInfo file(path);
    const bool exists = has && file.exists();
    const bool readable = exists && file.isFile() && file.isReadable();
    m_openBtn->setEnabled(readable);
    m_renameBtn->setEnabled(has);
    m_removeBtn->setEnabled(has);
    m_deleteBtn->setEnabled(has && exists);

    auto textAt = [this, row](Col column) {
        const auto *item = m_table->item(row, column);
        return item ? item->text() : QString();
    };
    QString heading;
    if (has)
        heading = textAt(ColName);
    else if (m_table->rowCount() > 0)
        heading = tr("Choose a project in the table.");
    m_selectionName->setText(heading);
    m_selectionName->setVisible(!heading.isEmpty());
    const Col columns[] = {ColVehicle, ColECU, ColClient, ColModified};
    for (int i = 0; i < 4; ++i) {
        const QString value = has ? textAt(columns[i]) : QString();
        m_selectionFields[i]->setText(value.isEmpty() ? QStringLiteral("\u2014") : value);
    }
    m_selectionPath->setText(path);
    m_selectionPath->setCursorPosition(0);
    m_selectionPath->setToolTip(path.isEmpty() ? QString() : QStringLiteral("<qt>%1</qt>").arg(path.toHtmlEscaped()));
    QString error = m_openErrors.value(path);
    if (has && !exists)
        error = tr("File not found. Locate the project file or check recovery copies.");
    else if (has && !readable)
        error = tr("This project file is not readable. Check access or try recovery copies.");
    m_selectionStatus->setText(error);
    m_selectionStatus->setVisible(!error.isEmpty());
    m_locateBtn->setVisible(has && (!readable || !error.isEmpty()));
    m_recoveryBtn->setVisible(has);
    m_selectionDetails->setVisible(has);
}

void ProjectManagerDialog::onOpen()
{
    int row = m_table->currentRow();
    QString path = pathAt(row);
    if (path.isEmpty() || !QFileInfo::exists(path)) return;
    m_selectedPath = path;
    emit openProjectRequested(path);
}

void ProjectManagerDialog::onLocateProject()
{
    const QString oldPath = pathAt(m_table->currentRow());
    if (oldPath.isEmpty()) return;
    const QString folder = QFileInfo(oldPath).absolutePath();
    const QString newPath = QFileDialog::getOpenFileName(this, tr("Locate Project File…"),
        QFileInfo(folder).isDir() ? folder : ProjectRegistry::defaultProjectDir(),
        tr("RX14 Projects (*.rx14proj);;All Files (*)"));
    if (newPath.isEmpty()) return;

    QString error;
    const std::unique_ptr<Project> project(Project::open(newPath, nullptr, &error, false));
    if (!project || !ProjectRegistry::instance().relocateProject(oldPath, newPath, project.get())) {
        if (error.isEmpty()) error = tr("Could not update the project list. Try again after checking access.");
        QMessageBox message(QMessageBox::Warning, tr("Locate Project File…"), error, QMessageBox::Ok, this);
        message.setTextFormat(Qt::PlainText);
        message.exec();
        return;
    }
    m_openErrors.remove(oldPath);
    m_openErrors.remove(newPath);
    buildTable(m_filterEdit->text());
    if (!selectProject(newPath)) {
        m_filterEdit->clear();
        selectProject(newPath);
    }
}

void ProjectManagerDialog::onRename()
{
    int row = m_table->currentRow();
    QString path = pathAt(row);
    if (path.isEmpty()) return;

    QString current = m_table->item(row, ColName)->text();
    bool ok;
    QString newName = QInputDialog::getText(this, tr("Rename in List…"),
        tr("Display name in the project list"), QLineEdit::Normal, current, &ok);
    if (!ok || newName.trimmed().isEmpty() || newName == current) return;
    newName = newName.trimmed();

    if (!ProjectRegistry::instance().renameProject(path, newName)) {
        QMessageBox::warning(this, tr("Rename in List…"),
            tr("Could not update the project list. Try again after checking access."));
        return;
    }
    buildTable(m_filterEdit->text());
}

void ProjectManagerDialog::onDoubleClick(int row, int /*col*/)
{
    m_table->selectRow(row);
    onOpen();
}

void ProjectManagerDialog::onRemove()
{
    int row = m_table->currentRow();
    QString path = pathAt(row);
    if (path.isEmpty()) return;

    QMessageBox mb(this);
    mb.setWindowTitle(tr("Remove Project"));
    mb.setIcon(QMessageBox::Warning);
    mb.setText(tr("Remove <b>%1</b> from the project list?")
                   .arg(QFileInfo(path).fileName()));
    mb.setInformativeText(tr("The file on disk is NOT deleted."));
    auto *btnRemove = mb.addButton(tr("Remove"), QMessageBox::DestructiveRole);
    mb.addButton(QMessageBox::Cancel);
    mb.setDefaultButton(qobject_cast<QPushButton *>(mb.button(QMessageBox::Cancel)));
    mb.exec();
    if (mb.clickedButton() != btnRemove) return;

    ProjectRegistry::instance().unregisterProject(path);
    m_table->removeRow(row);
    m_countLbl->setText(tr("%1 project(s)").arg(m_table->rowCount()));
    onSelectionChanged();
}

void ProjectManagerDialog::onDeleteFile()
{
    int row = m_table->currentRow();
    QString path = pathAt(row);
    if (path.isEmpty()) return;

    QMessageBox mb(this);
    mb.setWindowTitle(tr("Delete Project File"));
    mb.setIcon(QMessageBox::Critical);
    mb.setText(tr("Permanently delete <b>%1</b>?")
                   .arg(QFileInfo(path).fileName()));
    mb.setInformativeText(tr("This cannot be undone."));
    auto *btnDelete = mb.addButton(tr("Delete"), QMessageBox::DestructiveRole);
    mb.addButton(QMessageBox::Cancel);
    mb.setDefaultButton(qobject_cast<QPushButton *>(mb.button(QMessageBox::Cancel)));
    mb.exec();
    if (mb.clickedButton() != btnDelete) return;

    if (!QFile::remove(path)) {
        QMessageBox::critical(this, tr("Error"),
            tr("Could not delete file:\n%1").arg(path));
        return;
    }
    ProjectRegistry::instance().unregisterProject(path);

    m_table->removeRow(row);
    m_countLbl->setText(tr("%1 project(s)").arg(m_table->rowCount()));
    onSelectionChanged();
}

void ProjectManagerDialog::onShowInExplorer()
{
    int row = m_table->currentRow();
    QString path = pathAt(row);
    if (path.isEmpty()) return;
    QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(path).absolutePath()));
}

// ═══════════════════════════════════════════════════════════════════════════════
// WOLS Catalog tab
// ═══════════════════════════════════════════════════════════════════════════════

#include "io/winols/WinOlsCatalogReader.h"
#include "io/winols/WinOlsConfig.h"
#include "io/winols/WinOlsOpener.h"
#include "io/winols/OlsCfgParser.h"
#include <QTreeWidget>
#include <QTreeWidgetItem>

QWidget *ProjectManagerDialog::buildCatalogTab()
{
    if (!m_winCfg) m_winCfg = new winols::Config();

    // First-run convenience: if scanFallback is empty, auto-import the
    // directory list embedded in WinOLS' ols.cfg.  Universal across
    // installs because WinOLS itself stores the user's path picker
    // there.
    if (m_winCfg->scanFallback().isEmpty()) {
        const QStringList found = winols::OlsCfgParser::extractScanRoots();
        if (!found.isEmpty()) m_winCfg->setScanFallback(found);
    }

    auto *w = new QWidget(m_tabs);
    auto *lay = new QVBoxLayout(w);
    lay->setContentsMargins(16, 14, 16, 14);
    lay->setSpacing(10);

    auto *sourceStrip = UI::makeCard(w);
    auto *topRow = new QHBoxLayout(sourceStrip);
    topRow->setContentsMargins(10, 8, 10, 8);
    auto *srcLbl = UI::makeSectionHeader(tr("Source:"), sourceStrip);
    m_catCombo = new QComboBox();
    m_catCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_catCombo->setMinimumContentsLength(15);
    srcLbl->setBuddy(m_catCombo);
    m_catCfgBtn  = new QPushButton(tr("Settings\xe2\x80\xa6"));
    m_catCfgBtn->setToolTip(tr("Configure WOLS catalog roots and "
                               "per-cache folder mapping"));
    m_catRefresh = new QPushButton(tr("Refresh"));
    m_catRefresh->setToolTip(tr("Re-scan WOLS catalog folders"));
    auto *catBuildIdx = new QPushButton(tr("Build similarity index\xe2\x80\xa6"));
    catBuildIdx->setToolTip(tr(
        "Walk every .ols / .kp / .bin under the configured roots and "
        "compute a fuzzy fingerprint for each.  Required for the "
        "Find Similar Files feature.  May take hours for terabyte "
        "collections; can be paused and resumed."));
    topRow->addWidget(srcLbl);
    topRow->addWidget(m_catCombo, 1);
    topRow->addWidget(catBuildIdx);
    topRow->addWidget(m_catRefresh);
    topRow->addWidget(m_catCfgBtn);
    lay->addWidget(sourceStrip);

    auto *searchRow = new QHBoxLayout();
    auto *searchLbl = new QLabel(tr("Search:"));
    m_catFilter = new QLineEdit();
    m_catFilter->setClearButtonEnabled(true);
    m_catFilter->setPlaceholderText(tr("e.g. BMW 320d EDC17"));
    searchLbl->setBuddy(m_catFilter);
    m_catStatus = UI::makeHelpLabel(QString(), w);
    searchRow->addWidget(searchLbl);
    searchRow->addWidget(m_catFilter, 1);
    lay->addLayout(searchRow);
    lay->addWidget(m_catStatus);

    m_catTree = new QTreeWidget();
    m_catTree->setColumnCount(8);
    m_catTree->setHeaderLabels(
        {tr("Make"), tr("Model"), tr("Engine"),
         tr("Power"), tr("ECU make"), tr("ECU model"),
         tr("File"), tr("Versions")});
    m_catTree->setRootIsDecorated(false);
    m_catTree->setAlternatingRowColors(true);
    m_catTree->setSortingEnabled(true);
    m_catTree->setUniformRowHeights(true);
    m_catTree->setTextElideMode(Qt::ElideMiddle);
    m_catTree->setSelectionMode(QAbstractItemView::SingleSelection);
    m_catTree->header()->setStretchLastSection(false);
    m_catTree->header()->setSectionResizeMode(6, QHeaderView::Stretch);
    m_catTree->setColumnWidth(0, 110);
    m_catTree->setColumnWidth(1, 125);
    m_catTree->setColumnWidth(2, 90);
    m_catTree->setColumnWidth(3, 75);
    m_catTree->setColumnWidth(4, 100);
    m_catTree->setColumnWidth(5, 112);
    m_catTree->setColumnWidth(7, 70);
    auto *emptyLayout = new QVBoxLayout(m_catTree->viewport());
    emptyLayout->setContentsMargins(12, 8, 12, 8);
    m_catEmpty = UI::makeSectionHeader(tr("No WinOLS projects to display."), m_catTree->viewport());
    m_catEmpty->setAlignment(Qt::AlignCenter);
    m_catEmpty->setWordWrap(true);
    m_catEmpty->setAttribute(Qt::WA_TransparentForMouseEvents);
    emptyLayout->addWidget(m_catEmpty, 1, Qt::AlignVCenter);
    lay->addWidget(m_catTree, 1);

    auto *btnRow = new QHBoxLayout();
    m_catOpenBtn = new QPushButton(tr("Open"));
    m_catOpenBtn->setObjectName("openBtn");
    m_catOpenBtn->setEnabled(false);
    auto *catClose = new QPushButton(tr("Close"));
    btnRow->addWidget(UI::makeHelpLabel(
        tr("WOLS Catalog lists files from an existing WinOLS project collection."), w), 1);
    btnRow->addWidget(catClose);
    btnRow->addWidget(m_catOpenBtn);
    lay->addLayout(btnRow);

    connect(m_catCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ProjectManagerDialog::onCatalogChanged);
    connect(m_catFilter, &QLineEdit::textChanged,
            this, &ProjectManagerDialog::onCatalogFilterChanged);
    connect(m_catTree, &QTreeWidget::itemDoubleClicked,
            this, &ProjectManagerDialog::onCatalogActivated);
    connect(m_catTree, &QTreeWidget::itemSelectionChanged, this, [this]() {
        m_catOpenBtn->setEnabled(!m_catTree->selectedItems().isEmpty());
    });
    connect(m_catOpenBtn, &QPushButton::clicked, this, [this]() {
        const auto sel = m_catTree->selectedItems();
        if (!sel.isEmpty()) onCatalogActivated(sel.first(), 0);
    });
    connect(m_catCfgBtn,  &QPushButton::clicked,
            this, &ProjectManagerDialog::onCatalogConfigure);
    connect(m_catRefresh, &QPushButton::clicked,
            this, &ProjectManagerDialog::onCatalogRefresh);
    connect(catBuildIdx, &QPushButton::clicked, this, [this]() {
        emit buildSimilarityIndexRequested();
    });
    connect(catClose,     &QPushButton::clicked, this, &QDialog::reject);

    loadCatalogList();
    return w;
}

void ProjectManagerDialog::loadCatalogList()
{
    m_catCombo->blockSignals(true);
    m_catCombo->clear();
    const auto dbs = m_winCfg->discoverCacheDbs();
    if (dbs.isEmpty()) {
        m_catCombo->addItem(tr("No Cache_*.db found"));
        m_catCombo->setEnabled(false);
        m_catEmpty->setVisible(m_catTree->topLevelItemCount() == 0);
        m_catStatus->setText(tr(
            "Open Settings to import WinOLS folders or choose a folder that contains Cache_*.db."));
    } else {
        m_catCombo->setEnabled(true);
        for (const QString &p : dbs) {
            QFileInfo fi(p);
            m_catCombo->addItem(fi.fileName(), p);
        }
    }
    m_catCombo->blockSignals(false);
    if (m_catCombo->count() > 0 && m_catCombo->isEnabled())
        loadCatalog(m_catCombo->itemData(0).toString());
}

void ProjectManagerDialog::loadCatalog(const QString &dbPath)
{
    m_catTree->clear();
    m_catEmpty->show();
    if (dbPath.isEmpty()) return;
    QString err;
    auto records = winols::WinOlsCatalogReader::dumpAll(dbPath, &err);
    if (!err.isEmpty()) {
        m_catStatus->setText(tr("Error: %1").arg(err));
        return;
    }
    m_catTree->setSortingEnabled(false);
    for (const auto &r : records) {
        QString versions = r.versionsInfo;
        int nl = versions.indexOf('\n');
        if (nl > 0) versions = versions.left(nl) + QStringLiteral(" \xe2\x80\xa6");
        auto *it = new QTreeWidgetItem({
            r.make, r.model, r.engine, r.power,
            r.ecuMake, r.ecuModel, r.filename, versions
        });
        it->setData(0, Qt::UserRole, r.id);
        it->setData(0, Qt::UserRole + 1, r.filename);
        it->setData(0, Qt::UserRole + 2, dbPath);
        it->setToolTip(7, r.versionsInfo);
        it->setToolTip(0,
            QStringLiteral("WOLS #%1\n%2\n%3 \xc2\xb7 %4 \xc2\xb7 %5\n"
                           "Created: %6\nModified: %7")
                .arg(r.winolsNumber)
                .arg(r.filename)
                .arg(r.fileType)
                .arg(r.language)
                .arg(r.swNumber)
                .arg(r.createdAt.toString(Qt::ISODate))
                .arg(r.modifiedAt.toString(Qt::ISODate)));
        m_catTree->addTopLevelItem(it);
    }
    m_catTree->setSortingEnabled(true);
    m_catEmpty->setVisible(records.isEmpty());
    m_catStatus->setText(tr("%1 records").arg(records.size()));
}

void ProjectManagerDialog::applyCatalogFilter(const QString &needle)
{
    const int total = m_catTree->topLevelItemCount();
    if (needle.isEmpty()) {
        for (int i = 0; i < total; ++i)
            m_catTree->topLevelItem(i)->setHidden(false);
        if (total > 0)
            m_catStatus->setText(tr("%1 records").arg(total));
        m_catEmpty->setVisible(total == 0);
        return;
    }
    if (total == 0)
        return;
    int shown = 0;
    for (int i = 0; i < total; ++i) {
        auto *it = m_catTree->topLevelItem(i);
        bool match = false;
        for (int c = 0; c < it->columnCount(); ++c) {
            if (it->text(c).contains(needle, Qt::CaseInsensitive)) {
                match = true; break;
            }
        }
        it->setHidden(!match);
        if (match) ++shown;
    }
    m_catStatus->setText(shown > 0 ? tr("%1 / %2 records").arg(shown).arg(total)
                                 : tr("No matching records. Try a shorter search."));
    m_catEmpty->setVisible(shown == 0);
}

void ProjectManagerDialog::onCatalogChanged(int idx)
{
    Q_UNUSED(idx);
    if (!m_catCombo->isEnabled()) return;
    loadCatalog(m_catCombo->currentData().toString());
}

void ProjectManagerDialog::onCatalogFilterChanged(const QString &text)
{
    applyCatalogFilter(text.trimmed());
}

void ProjectManagerDialog::onCatalogActivated(QTreeWidgetItem *item, int)
{
    if (!item || !m_winCfg) return;
    const QString filename = item->data(0, Qt::UserRole + 1).toString();
    const QString dbPath   = item->data(0, Qt::UserRole + 2).toString();
    const QString dbBase   = QFileInfo(dbPath).fileName();

    QString err;
    QString resolved = winols::Opener::resolve(*m_winCfg, dbBase, filename, &err);
    if (resolved.isEmpty()) {
        QMessageBox::warning(this, tr("WOLS catalog"),
            tr("Could not locate %1.\n\n%2\n\nUse Settings to map %3 "
               "to its source folder, or add a scan-fallback root.")
                .arg(filename, err, dbBase));
        return;
    }
    emit openOlsRequested(resolved);
    accept();
}

void ProjectManagerDialog::onCatalogConfigure()
{
    if (!m_winCfg) m_winCfg = new winols::Config();

    QDialog settings(this);
    settings.setWindowTitle(tr("WOLS Catalog settings"));
    settings.setMinimumWidth(480);
    auto *layout = new QVBoxLayout(&settings);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(UI::makeDialogIntro(tr("Choose an import method"),
        tr("Choose where RX14 should look for your WinOLS projects."), &settings));

    auto *body = new QVBoxLayout;
    body->setContentsMargins(16, 14, 16, 16);
    body->setSpacing(12);
    auto addMethod = [&settings, body](const QString &title, const QString &description) {
        auto *method = UI::makeCard(&settings);
        auto *copy = new QVBoxLayout(method);
        copy->setContentsMargins(14, 10, 14, 10);
        copy->setSpacing(4);
        copy->addWidget(UI::makeSectionHeader(title, method));
        copy->addWidget(UI::makeHelpLabel(description, method));
        body->addWidget(method);
    };
    addMethod(tr("Import from ols.cfg"),
        tr("Read the folder list from WinOLS and keep the scan folders already configured."));
    addMethod(tr("Choose folders manually"),
        tr("Choose the folder containing Cache_*.db. You can also locate the .ols files for the active catalog."));
    layout->addLayout(body);

    auto *footer = new QHBoxLayout;
    footer->setContentsMargins(16, 4, 16, 14);
    footer->setSpacing(8);
    auto *cancel = UI::makeSecondaryButton(tr("Cancel"), &settings);
    auto *manual = UI::makeSecondaryButton(tr("Configure manually"), &settings);
    auto *load = UI::makePrimaryButton(tr("Import from ols.cfg"), &settings);
    load->setDefault(true);
    footer->addWidget(cancel, 1);
    footer->addWidget(manual, 1);
    footer->addWidget(load, 1);
    layout->addLayout(footer);
    connect(cancel, &QPushButton::clicked, &settings, &QDialog::reject);
    connect(manual, &QPushButton::clicked, &settings, [&settings]() { settings.done(QMessageBox::No); });
    connect(load, &QPushButton::clicked, &settings, [&settings]() { settings.done(QMessageBox::Yes); });

    settings.resize(570, settings.sizeHint().height());
    const int reply = settings.exec();
    if (reply != QMessageBox::Yes && reply != QMessageBox::No) return;

    if (reply == QMessageBox::Yes) {
        const QStringList found = winols::OlsCfgParser::extractScanRoots();
        if (found.isEmpty()) {
            QMessageBox::warning(this, tr("WOLS Catalog settings"),
                tr("No paths found in ols.cfg (looked in %1).\n\n"
                   "Falling back to manual configuration.")
                    .arg(winols::OlsCfgParser::defaultPath()));
        } else {
            QStringList existing = m_winCfg->scanFallback();
            int added = 0;
            for (const QString &p : found) {
                if (!existing.contains(p)) { existing << p; ++added; }
            }
            m_winCfg->setScanFallback(existing);
            QMessageBox::information(this, tr("WOLS Catalog settings"),
                tr("Imported %1 new path(s) from ols.cfg "
                   "(%2 already configured).\n\n"
                   "Total scan-fallback roots: %3.")
                    .arg(added).arg(found.size() - added).arg(existing.size()));
            loadCatalogList();
            return;
        }
    }

    // Manual: pick a single dbRoot dir + a fileRoot for the current
    // Cache_*.db.
    QStringList dbRoots = m_winCfg->dbRoots();
    QString dbDir = QFileDialog::getExistingDirectory(this,
        tr("Pick a WinOLS database folder (contains Cache_*.db)"),
        dbRoots.isEmpty() ? QString() : dbRoots.first());
    if (dbDir.isEmpty()) return;
    if (!dbRoots.contains(dbDir)) dbRoots.prepend(dbDir);
    m_winCfg->setDbRoots(dbRoots);

    if (m_catCombo->isEnabled() && m_catCombo->count() > 0) {
        const QString dbBase =
            QFileInfo(m_catCombo->currentData().toString()).fileName();
        QString fileDir = QFileDialog::getExistingDirectory(this,
            tr("Pick the source folder for %1 (contains the .ols files)")
                .arg(dbBase));
        if (!fileDir.isEmpty()) m_winCfg->setFileRoot(dbBase, fileDir);
    }
    loadCatalogList();
}

void ProjectManagerDialog::onCatalogRefresh()
{
    loadCatalogList();
}

QWidget *ProjectManagerDialog::buildLocalTab() { return nullptr; /* unused — built inline in ctor */ }
