#pragma once
#include <QDialog>
#include <QPointer>

#include "LogTable.h"
#include "EcuFamily.h"
#include "PullDetector.h"

#include <array>

class Project;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QPushButton;
class QSpinBox;
class QTableWidget;

namespace datalog {

class ComparisonPlot;

class CompareLogsDialog : public QDialog {
    Q_OBJECT
public:
    explicit CompareLogsDialog(QWidget *parent = nullptr);
    bool loadPair(const QString &pathA, const QString &pathB, QString *err = nullptr);
    void setProject(Project *project);

private:
    struct Source {
        LogTable table;
        EcuFamily family = EcuFamily::Unknown;
        QVector<Pull> pulls;
        QPushButton *pick = nullptr;
        QComboBox *segment = nullptr;
        QDoubleSpinBox *start = nullptr;
        QDoubleSpinBox *end = nullptr;
    };

    void buildUi();
    void pick(Source &source);
    void setSource(Source &source, LogTable table, const QString &name);
    void applySegment(Source &source);
    LogTable filtered(const Source &source, qsizetype &sampleCount) const;
    void recompute();
    void updateEvidenceActions();
    void attachEvidence();
    void openEvidence();

    std::array<Source, 2> m_sources;
    std::array<LogTable, 2> m_selected;
    QPointer<Project> m_project;
    QComboBox *m_axis = nullptr;
    QComboBox *m_channel = nullptr;
    QComboBox *m_pressureBasis = nullptr;
    QSpinBox *m_gear = nullptr;
    QSpinBox *m_rpmMin = nullptr;
    QSpinBox *m_rpmMax = nullptr;
    QDoubleSpinBox *m_loadMin = nullptr;
    QDoubleSpinBox *m_loadMax = nullptr;
    ComparisonPlot *m_plot = nullptr;
    QTableWidget *m_diffTable = nullptr;
    QLabel *m_summaryLabel = nullptr;
    QLabel *m_comparisonNote = nullptr;
    QPushButton *m_attach = nullptr;
    QPushButton *m_evidence = nullptr;
};

} // namespace datalog
