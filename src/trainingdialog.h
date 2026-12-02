/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include "trainingtargets.h"

#include <QDialog>
#include <QSet>
#include <QVector>

class QCheckBox;
class QComboBox;
class QLabel;
class QListWidget;
class QProgressBar;
class QPushButton;
class QStackedWidget;
class QTimer;

namespace Training {
struct Lesson;
enum class Practice;
}

class TrainingDialog final : public QDialog
{
    Q_OBJECT

public:
    explicit TrainingDialog(QWidget *parent = nullptr);
    void openCalibrationPractice();

signals:
    void projectGuideRequested();
    void workspaceStepRequested(Training::Target target);

private:
    QWidget *makeLessonPage(const Training::Lesson &lesson, int index);
    QWidget *makeQuiz(const Training::Lesson &lesson, int index, QWidget *parent);
    QWidget *makeFlashExercise(QWidget *parent);
    void applyCourseGroup();
    void chooseLesson(int index);
    void selectLesson(int index);
    void advanceLesson();
    void updateNavigation();
    void jumpToQuiz();
    void jumpToPractice(Training::Practice destination);
    void updateLessonEntry(int index);
    void startFlashExercise();
    void tickFlashExercise();
    void updateFlashControls();

    QListWidget *m_outline = nullptr;
    QComboBox *m_groupFilter = nullptr;
    QStackedWidget *m_pages = nullptr;
    QProgressBar *m_progress = nullptr;
    QLabel *m_progressLabel = nullptr;
    QLabel *m_continueHint = nullptr;
    QPushButton *m_back = nullptr;
    QPushButton *m_next = nullptr;
    QPushButton *m_quizJump = nullptr;
    QPushButton *m_caseJump = nullptr;
    QWidget *m_practicePanel = nullptr;
    QWidget *m_flashPanel = nullptr;
    QWidget *m_casePanel = nullptr;
    QSet<int> m_completed;
    QSet<int> m_quizzesPassed;
    int m_current = 0;

    QVector<QCheckBox *> m_flashChecks;
    QComboBox *m_flashScenario = nullptr;
    QPushButton *m_flashStart = nullptr;
    QProgressBar *m_flashProgress = nullptr;
    QLabel *m_flashStatus = nullptr;
    QLabel *m_flashInstruction = nullptr;
    QTimer *m_flashTimer = nullptr;
    int m_flashStep = 0;
    bool m_flashPassed = false;
    bool m_casesPassed = false;
};
