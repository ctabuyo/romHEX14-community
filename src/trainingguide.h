/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <QString>
#include <QWidget>

class QLabel;
class QPushButton;

class TrainingGuide : public QWidget
{
    Q_OBJECT

public:
    enum Step { Locate, Table, Simulate, Original, Difference, Adjust };
    Q_ENUM(Step)

    explicit TrainingGuide(QWidget *parent = nullptr);
    Step currentStep() const { return m_step; }
    void goToStep(Step step);
    void setTaskFeedback(const QString &text, bool completed = false);
    void setContext(const QString &projectName, const QString &mapName,
                    bool hasMaps, bool canSimulate, bool hasOriginal);

signals:
    void actionRequested(TrainingGuide::Step step);
    void stepChanged(TrainingGuide::Step step);
    void courseRequested();
    void practiceRequested();
    void locatorRequested();
    void closeRequested();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void showStep();
    void updateContextLabel();
    void updateFeedbackIcon();

    Step m_step = Locate;
    QString m_projectName;
    QString m_mapName;
    bool m_hasMaps = false;
    bool m_canSimulate = false;
    bool m_hasOriginal = false;
    QString m_feedbackText;
    bool m_taskCompleted = false;

    QLabel *m_stepLabel = nullptr;
    QLabel *m_contextLabel = nullptr;
    QLabel *m_instructions = nullptr;
    QWidget *m_feedback = nullptr;
    QLabel *m_feedbackIcon = nullptr;
    QLabel *m_feedbackLabel = nullptr;
    QPushButton *m_action = nullptr;
    QPushButton *m_previous = nullptr;
    QPushButton *m_next = nullptr;
};
