/*
 * This file is part of romHEX14.
 * Copyright (C) 2026 Cristian Tabuyo <contact@romhex14.com>
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "folderpropertiesdlg.h"
#include "uiwidgets.h"
#include <QVBoxLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QGroupBox>
#include <QPushButton>

FolderPropertiesDialog::FolderPropertiesDialog(const FolderInfo &info,
                                               const QStringList &availableParentPaths,
                                               QWidget *parent)
    : QDialog(parent)
    , m_initialInfo(info)
{
    setWindowTitle(tr("Folder Properties - %1").arg(info.name.isEmpty() ? info.fullPath : info.name));
    resize(560, 470);

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    mainLayout->setSpacing(Theme::spaceM);
    mainLayout->addWidget(UI::makeDialogIntro(tr("Folder properties"),
        tr("Rename the folder, move it in the project tree, or add notes for the maps it contains.")));

    auto *group = new QGroupBox(tr("Folder Information"), this);
    auto *form = new QFormLayout(group);
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    form->setVerticalSpacing(Theme::spaceS);
    form->setHorizontalSpacing(Theme::spaceM);

    m_nameEdit = new QLineEdit(info.name, this);
    UI::setFieldHelp(m_nameEdit, tr("This name appears in the project tree."));
    form->addRow(tr("Folder Name:"), m_nameEdit);

    m_parentCombo = new QComboBox(this);
    m_parentCombo->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_parentCombo->setMinimumContentsLength(12);
    m_parentCombo->addItem(tr("(Root)"), QString());
    UI::setFieldHelp(m_parentCombo, tr("Choose where this folder appears in the project tree. Root means the top level."));
    for (const QString &path : availableParentPaths) {
        if (path.isEmpty() || path == info.fullPath || path.startsWith(info.fullPath + "/"))
            continue; // Prevent cyclic hierarchy
        m_parentCombo->addItem(path, path);
    }
    int idx = m_parentCombo->findData(info.parentPath);
    if (idx >= 0) m_parentCombo->setCurrentIndex(idx);
    form->addRow(tr("Parent Folder:"), m_parentCombo);

    m_fullPathLabel = new QLabel(info.fullPath, this);
    m_fullPathLabel->setFont(UI::fixedFont());
    m_fullPathLabel->setWordWrap(true);
    m_fullPathLabel->setTextFormat(Qt::PlainText);
    m_fullPathLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    m_mapCountLabel = new QLabel(QString::number(info.mapCount), this);
    m_mapCountLabel->setFont(UI::fixedFont(10));
    UI::setFieldHelp(m_mapCountLabel, tr("Number of maps directly in this folder."));
    auto *locationReadout = UI::makeCard();
    auto *readoutLayout = new QHBoxLayout(locationReadout);
    readoutLayout->setSpacing(Theme::spaceM);
    readoutLayout->setContentsMargins(Theme::spaceS, Theme::spaceS, Theme::spaceS, Theme::spaceS);
    auto *pathColumn = new QVBoxLayout();
    pathColumn->setSpacing(Theme::spaceXS);
    pathColumn->addWidget(UI::makeHelpLabel(tr("Full Path:")));
    pathColumn->addWidget(m_fullPathLabel);
    auto *countColumn = new QVBoxLayout();
    countColumn->setSpacing(Theme::spaceXS);
    countColumn->addWidget(UI::makeHelpLabel(tr("Direct Maps:")));
    m_mapCountLabel->setAlignment(Qt::AlignRight);
    countColumn->addWidget(m_mapCountLabel);
    readoutLayout->addLayout(pathColumn, 1);
    readoutLayout->addLayout(countColumn);
    mainLayout->addWidget(group);
    mainLayout->addWidget(locationReadout);

    QGroupBox *descGroup = new QGroupBox(tr("Folder Comment / Description"), this);
    QVBoxLayout *descLayout = new QVBoxLayout(descGroup);
    m_descEdit = new QPlainTextEdit(info.description, this);
    m_descEdit->setPlaceholderText(tr("Enter documentation notes for this map folder..."));
    descLayout->addWidget(m_descEdit);
    mainLayout->addWidget(descGroup, 1);

    QDialogButtonBox *btnBox = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btnBox->button(QDialogButtonBox::Ok)->setObjectName("primary");
    connect(btnBox, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(btnBox, &QDialogButtonBox::rejected, this, &QDialog::reject);
    mainLayout->addWidget(btnBox);

    connect(m_nameEdit, &QLineEdit::textChanged, this, &FolderPropertiesDialog::updateFullPathPreview);
    connect(m_parentCombo, &QComboBox::currentIndexChanged, this, &FolderPropertiesDialog::updateFullPathPreview);

    updateFullPathPreview();
}

void FolderPropertiesDialog::updateFullPathPreview()
{
    QString parent = m_parentCombo->currentData().toString().trimmed();
    QString name = m_nameEdit->text().trimmed();

    QString full;
    if (parent.isEmpty()) {
        full = name;
    } else if (name.isEmpty()) {
        full = parent;
    } else {
        full = parent + "/" + name;
    }
    m_fullPathLabel->setText(full);
}

FolderPropertiesDialog::FolderInfo FolderPropertiesDialog::result() const
{
    FolderInfo res = m_initialInfo;
    res.name = m_nameEdit->text().trimmed();
    res.parentPath = m_parentCombo->currentData().toString().trimmed();
    res.fullPath = m_fullPathLabel->text().trimmed();
    res.description = m_descEdit->toPlainText().trimmed();
    return res;
}
