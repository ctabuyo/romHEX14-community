/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "romdata.h"

#include <QDialog>
#include <QStringList>
#include <QVector>
#include <optional>

class QLabel;
class QPushButton;
class QTableWidget;

class TrainingLocator final : public QDialog
{
public:
    explicit TrainingLocator(const QVector<MapInfo> &maps, QWidget *parent = nullptr);
    static QStringList searchAliases(const MapInfo &map);
    std::optional<MapInfo> selectedMap() const;
    void selectGoal(int index);

private:
    void showGoal(int index);
    void updateSelection();

    QVector<MapInfo> m_maps;
    QLabel *m_steps = nullptr;
    QLabel *m_candidates = nullptr;
    QLabel *m_unmatched = nullptr;
    QTableWidget *m_table = nullptr;
    QLabel *m_details = nullptr;
    QPushButton *m_open = nullptr;
};
