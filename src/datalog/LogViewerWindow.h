#pragma once
#include <QMainWindow>
#include <QPair>
#include <QPointer>

#include "LogTable.h"
#include "EcuFamily.h"
#include "PullDetector.h"
#include "SidecarLoader.h"
#include "CanonicalSignal.h"

class QTableWidget;
class QDockWidget;
class QLabel;
class QSpinBox;

namespace datalog {

class TimeSeriesPlotWidget;
class ChannelTreeWidget;

class LogViewerWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit LogViewerWindow(QWidget *parent = nullptr);

    bool openFile(const QString &path, QString *err = nullptr);
    QString sourcePath() const { return m_table.sourcePath; }
    void enableTrainingGuide(const QVector<Signal> &requiredSignals = {});
    void setTrainingExampleName(const QString &name);

signals:
    void trainingLogRequested();
    void trainingMapRequested();
    void trainingExampleRequested();
    void trainingCourseRequested();

private slots:
    void onChannelSelectionChanged(const QVector<int> &cols);
    void onPullClicked(int rowInList);
    void onCrosshairValues(double timeMs, const QVector<QPair<int,double>> &values);
    void onResetView();

private:
    void buildUi();
    void populatePullList();
    void populateSidecars();
    void preselectDefaultChannels();
    void highlightTrainingControl(QWidget *target);
    void updateTrainingChannels();
    QWidget *makeTrainingReadout(QWidget *parent);
    void updateTrainingReadout(double timeMs, const QVector<QPair<int,double>> &values);

    enum class TrainingStep { SelectChannel, ReadChart, Complete };

    LogTable                 m_table;
    EcuFamily                m_family = EcuFamily::Unknown;
    QVector<Pull>            m_pulls;
    QVector<PullStats>       m_pullStats;
    QVector<DtcEntry>        m_dtc;
    EcuId                    m_id;

    TimeSeriesPlotWidget    *m_plot = nullptr;
    ChannelTreeWidget       *m_tree = nullptr;
    QTableWidget            *m_pullList = nullptr;
    QTableWidget            *m_pullStatsTable = nullptr;
    QTableWidget            *m_dtcTable = nullptr;
    QTableWidget            *m_idTable = nullptr;
    QDockWidget             *m_dtcDock = nullptr;
    QDockWidget             *m_idDock = nullptr;
    QLabel                  *m_pullHelp = nullptr;
    QLabel                  *m_pullStatsEmpty = nullptr;
    QLabel                  *m_dtcEmpty = nullptr;
    QLabel                  *m_idEmpty = nullptr;
    QLabel                  *m_sourceLabel = nullptr;
    QLabel                  *m_statusLabel = nullptr;
    bool                     m_hasRestoredLayout = false;
    QStringList              m_channelNames;
    QLabel                  *m_trainingFeedback = nullptr;
    QTableWidget            *m_sampleReadout = nullptr;
    QLabel                  *m_sampleTime = nullptr;
    QSpinBox                *m_samplePicker = nullptr;
    int                      m_firstTrainingSample = -1;
    QPointer<QWidget>        m_trainingCue;
    QVector<Signal>          m_trainingSignals;
    QVector<int>             m_trainingColumns;
    QStringList              m_missingTrainingChannels;
    TrainingStep             m_trainingStep = TrainingStep::SelectChannel;
};

} // namespace datalog
