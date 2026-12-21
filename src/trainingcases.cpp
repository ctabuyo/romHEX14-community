/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "trainingcases.h"

#include "appconstants.h"
#include "uiwidgets.h"

#include <QComboBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSignalBlocker>
#include <QTableWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <utility>

namespace {

using namespace Qt::StringLiterals;

struct Choice {
    QString text;
    QString feedback;
};

struct Finding {
    QString item;
    QString evidence;
};

struct Case {
    QString title;
    QString situation;
    std::array<Finding, 3> findings;
    QString question;
    std::array<Choice, 3> choices;
    int correct;
};

constexpr int caseCount = 6;

QString caseSettingKey(int index)
{
    return u"training/v1/cases/%1"_s.arg(index);
}

const std::array<Case, caseCount> &trainingCases()
{
    static const std::array<Case, caseCount> cases {{
        {
            u"看起来像目标图"_s,
            u"你要核对一张按转速和负荷查值的标定表。导入定义后，侧栏出现了一张名称相似的图。"_s,
            {{{u"文件位置"_s, u"当前表偏移 0x01A0，已核实的定义偏移 0x0180"_s},
              {u"横轴与纵轴"_s, u"当前图标注转速／温度，目标图定义为转速／负荷"_s},
              {u"原始值与显示值"_s, u"原始值 120，当前倍率 0.1，单位未标注"_s}}},
            u"接下来怎么做？"_s,
            {{{u"先核对定义版本、偏移、轴和换算规则"_s,
               u"地址和轴已经给出两处冲突。核对地址基准、定义版本、轴及单位后，再在副本验证同一格。120 按当前倍率显示为 12.0，仍无法据此认定物理含义。"_s},
              {u"名称差不多，直接把显示值当成目标值"_s,
               u"名称可以重名或被误译。轴与偏移冲突时，写入可能落到别的参数，得到的响应无法验证你的原始假设。"_s},
              {u"把倍率改成能得到预期读数的数字"_s,
               u"更改显示倍率能让数字看起来合理，无法证明它属于目标参数。应先从匹配的定义确认倍率与单位。"_s}}},
            0
        },
        {
            u"增压目标和实际分开看"_s,
            u"你已把两份日志的压力单位、压力基准及工况对齐。验证工作版本时，实际压力出现反复波动。"_s,
            {{{u"请求增压"_s, u"目标曲线稳定"_s},
              {u"实际增压"_s, u"反复越过目标，随后又跌回目标下方"_s},
              {u"执行与保护"_s, u"旁通阀命令波动，保护状态在同一段发生变化"_s}}},
            u"该怎样判断下一步？"_s,
            {{{u"记录峰值，继续做更高负荷测试"_s,
               u"峰值盖住了波动和保护动作。更高负荷会改变工况，无法判断原来的目标、执行和实际之间为何不一致。"_s},
              {u"结束本段验证，对齐时间检查反馈与保护"_s,
               u"先保留日志和当前文件。对齐同一时刻的目标、实际、阀命令及保护标志，结合泄漏、传感器与执行机构检查，再决定是否恢复已验证版本。"_s},
              {u"只看峰值相近，就认为已达成目标"_s,
               u"是否跟得住要看整段趋势、滞后、越界和保护状态。两个峰值相近也可能来自不同时间点。"_s}}},
            1
        },
        {
            u"空燃比偏差叠加供油异常"_s,
            u"本例选用了以 λ 表示的目标和传感器读数。测试人员在同一负荷段发现偏差，并额外记录了油轨压力。"_s,
            {{{u"目标与实测 λ"_s, u"目标稳定，实测 λ 持续高于目标"_s},
              {u"油轨压力"_s, u"目标稳定，实测在同一时间段下降"_s},
              {u"燃油与传感器资料"_s, u"燃油规格与传感器状态尚待核验"_s}}},
            u"哪条处理顺序最可靠？"_s,
            {{{u"只记录节气门，再重复同一次测试"_s,
               u"节气门只能提供部分工况信息。重复测试前应该理解供油下降和实测偏差，否则会再次进入尚未解释的状态。"_s},
              {u"按实测 λ 反推一个全表改值"_s,
               u"实测偏差可能来自供油能力、测量或混合条件。全表修改会扩大范围，也会掩盖症状来自哪个环节。"_s},
              {u"暂停加载，按通道追查供油与传感器证据"_s,
               u"先退出这段验证，保留同时刻的 λ、轨压、转速和负荷。核实燃油、测量和供油状态，再通过已验证基线区分机械、测量及标定原因。"_s}}},
            2
        },
        {
            u"校验通过，控制器版本不同"_s,
            u"读写工具已识别到目标模块。一份同车型文件通过了完整性检查，名字看起来也与当前车型一致。"_s,
            {{{u"当前控制器"_s, u"模拟硬件 HW-A，软件 SW-A，标定 CAL-A"_s},
              {u"准备写入的文件"_s, u"模拟硬件 HW-A，软件 SW-B，标定 CAL-B"_s},
              {u"工具与备份"_s, u"校验通过，已备份原始文件，暂无适配文件说明"_s}}},
            u"刷写前该怎么处理？"_s,
            {{{u"暂停写入，核实工具与目标软件版本适配说明"_s,
               u"校验结果说明完整性规则通过。再逐项确认目标硬件、软件、标定 ID、所用设备及允许的写入范围。匹配依据未确认前，保留原始备份。"_s},
              {u"同车型又校验通过，先写入试试"_s,
               u"同车型也可能采用不同的软件和布局。即使写入被设备接受，后续控制或恢复也可能失败。"_s},
              {u"把文件名换成当前控制器版本再写"_s,
               u"重命名只改变标签。文件内的软件、标定标识及适配条件保持原样。"_s}}},
            0
        },
        {
            u"写入途中断开通讯"_s,
            u"开始模拟写入后，设备报告通讯超时。软件还停在故障界面，电源与接口仍连接。"_s,
            {{{u"进度与阶段"_s, u"工具报告写入阶段中断，未给出完成提示"_s},
              {u"现场状态"_s, u"车辆供电与设备连接仍保持"_s},
              {u"可用资料"_s, u"工具型号、目标 ECU、备份和报错可以记录"_s}}},
            u"第一步应该做什么？"_s,
            {{{u"关闭工具、断电，等一会重新开始"_s,
               u"当前控制器可能仍处于编程或恢复状态。自行断电会丢失状态，并可能让后续恢复变得困难。"_s},
              {u"记录报错与进度，保持现场并查工具恢复流程"_s,
               u"先保留日志、错误码、进度和控制器身份，依设备对当前阶段的要求保持供电与通讯。查对应工具的恢复说明或技术支持，再决定下一步。"_s},
              {u"马上换另一份文件和另一台设备重试"_s,
               u"换文件和工具同时改变了恢复条件。尚未核实控制器状态、文件及恢复兼容性，可能失去可用的恢复路径。"_s}}},
            1
        },
        {
            u"设备写完，车辆验证仍未通过"_s,
            u"设备显示刷写完成，读回身份符合计划。你按流程做完基础检查，再在受控条件下与原车基线比较。"_s,
            {{{u"完成与识别"_s, u"设备报告完成，读回的软件和标定 ID 匹配"_s},
              {u"新现象"_s, u"持续出现原车记录没有的失火与扭矩干预"_s},
              {u"回退材料"_s, u"原厂备份和最近一次已验证工作版均有记录"_s}}},
            u"怎样结束这次验证？"_s,
            {{{u"设备显示完成，标记交付通过"_s,
               u"写入成功只能确认这一步执行了。还需要检查读取身份、故障码和实际运行，特别是新出现的故障与保护动作。"_s},
              {u"清掉故障码再跑一遍，能启动就交付"_s,
               u"清码可能抹掉故障条件和冻结帧。仅能启动无法确认不同工况的安全与可靠性。"_s},
              {u"立即停止加载，保留证据并按计划排查或回退"_s,
               u"记录条件、故障码、冻结帧与对照日志。先查故障并核实回退文件适配当前硬件和软件。经支持设备恢复后，重做身份、诊断及分级验证。"_s}}},
            2
        },
    }};
    return cases;
}

class TrainingCases final : public QWidget
{
public:
    TrainingCases(QWidget *parent, std::function<void()> onPassed);

private:
    void showCase();
    void submit();
    void updateControls();
    void updateEvidenceHeight();
    int solvedCount() const;

    std::function<void()> m_onPassed;
    std::array<int, caseCount> m_submitted;
    QComboBox *m_case = nullptr;
    QLabel *m_progress = nullptr;
    QLabel *m_situation = nullptr;
    QTableWidget *m_evidence = nullptr;
    QLabel *m_question = nullptr;
    QComboBox *m_choice = nullptr;
    QPushButton *m_check = nullptr;
    QLabel *m_feedback = nullptr;
    QPushButton *m_previous = nullptr;
    QPushButton *m_next = nullptr;
};

TrainingCases::TrainingCases(QWidget *parent, std::function<void()> onPassed)
    : QWidget(parent), m_onPassed(std::move(onPassed))
{
    const auto settings = rx14::appSettings();
    for (int i = 0; i < caseCount; ++i)
        m_submitted[i] = settings.value(caseSettingKey(i)).toBool() ? trainingCases()[i].correct : -1;

    setObjectName(u"trainingCases"_s);
    setAccessibleName(u"综合案例实战"_s);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(Theme::spaceS);

    auto *header = new QHBoxLayout;
    header->addWidget(UI::makeSectionHeader(u"综合案例实战"_s, this), 1);
    m_progress = UI::makeHelpLabel({}, this);
    m_progress->setObjectName(u"trainingCaseProgress"_s);
    header->addWidget(m_progress);
    layout->addLayout(header);
    layout->addWidget(UI::makeHelpLabel(u"读完情境和证据，选择你的下一步。每个案例都要答对，选错可以重试。数据仅用于模拟。"_s, this));

    m_case = new QComboBox(this);
    m_case->setObjectName(u"trainingCaseSelector"_s);
    m_case->setAccessibleName(u"选择综合案例"_s);
    for (const Case &item : trainingCases())
        m_case->addItem(item.title);
    const auto nextUnsolved = std::find(m_submitted.cbegin(), m_submitted.cend(), -1);
    if (nextUnsolved != m_submitted.cend())
        m_case->setCurrentIndex(int(nextUnsolved - m_submitted.cbegin()));
    layout->addWidget(m_case);

    m_situation = UI::makeHelpLabel({}, this);
    m_situation->setObjectName(u"trainingCaseSituation"_s);
    m_situation->setTextFormat(Qt::PlainText);
    layout->addWidget(m_situation);

    m_evidence = new QTableWidget(3, 2, this);
    m_evidence->setObjectName(u"trainingCaseEvidence"_s);
    m_evidence->setAccessibleName(u"案例证据"_s);
    m_evidence->setHorizontalHeaderLabels({u"核对项"_s, u"观察结果"_s});
    m_evidence->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_evidence->setSelectionMode(QAbstractItemView::NoSelection);
    m_evidence->setFocusPolicy(Qt::NoFocus);
    m_evidence->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_evidence->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_evidence->verticalHeader()->hide();
    m_evidence->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    m_evidence->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_evidence->verticalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    layout->addWidget(m_evidence);
    connect(m_evidence->horizontalHeader(), &QHeaderView::sectionResized,
            this, &TrainingCases::updateEvidenceHeight, Qt::QueuedConnection);

    m_question = UI::makeSectionHeader({}, this);
    m_question->setObjectName(u"trainingCaseQuestion"_s);
    m_question->setWordWrap(true);
    layout->addWidget(m_question);

    m_choice = new QComboBox(this);
    m_choice->setObjectName(u"trainingCaseChoice"_s);
    m_choice->setAccessibleName(u"选择下一步做法"_s);
    m_choice->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_choice->setMinimumContentsLength(10);
    m_choice->setPlaceholderText(u"请选择下一步做法"_s);
    auto *answerRow = new QHBoxLayout;
    answerRow->addWidget(m_choice, 1);
    m_check = UI::makePrimaryButton(u"核对做法"_s, this);
    m_check->setObjectName(u"trainingCaseCheck"_s);
    m_check->setAutoDefault(false);
    Theme::setLocalStyleSheet(m_check, u"QPushButton:enabled { background:${uiAccent}; color:${uiOnAccent}; border-color:${uiAccent}; font-weight:600; }"
                                         u"QPushButton:enabled:hover, QPushButton:enabled:focus { border-color:${uiOnAccent}; }"_s);
    answerRow->addWidget(m_check);
    layout->addLayout(answerRow);

    auto *footer = new QHBoxLayout;
    footer->addStretch();
    m_previous = UI::makeSecondaryButton(u"上一案例"_s, this);
    m_previous->setObjectName(u"trainingCasePrev"_s);
    m_previous->setAutoDefault(false);
    footer->addWidget(m_previous);
    m_next = UI::makeSecondaryButton(u"下一案例"_s, this);
    m_next->setObjectName(u"trainingCaseNext"_s);
    m_next->setAutoDefault(false);
    footer->addWidget(m_next);
    layout->addLayout(footer);

    m_feedback = UI::makeHelpLabel({}, this);
    m_feedback->setObjectName(u"trainingCaseFeedback"_s);
    m_feedback->setTextFormat(Qt::PlainText);
    m_feedback->setContentsMargins(8, 6, 8, 6);
    Theme::setLocalStyleSheet(m_feedback, u"QLabel#trainingCaseFeedback { background:${uiPanel}; color:${uiText}; border-left:2px solid ${uiAccentInk}; }"_s);
    layout->addWidget(m_feedback);

    connect(m_case, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] { showCase(); });
    connect(m_choice, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] { updateControls(); });
    connect(m_check, &QPushButton::clicked, this, &TrainingCases::submit);
    connect(m_previous, &QPushButton::clicked, this, [this] { m_case->setCurrentIndex(m_case->currentIndex() - 1); });
    connect(m_next, &QPushButton::clicked, this, [this] { m_case->setCurrentIndex(m_case->currentIndex() + 1); });
    showCase();
    if (nextUnsolved == m_submitted.cend() && m_onPassed)
        QTimer::singleShot(0, this, [this] { m_onPassed(); });
}

int TrainingCases::solvedCount() const
{
    int count = 0;
    for (int i = 0; i < caseCount; ++i)
        if (m_submitted[i] == trainingCases()[i].correct)
            ++count;
    return count;
}

void TrainingCases::showCase()
{
    const int index = m_case->currentIndex();
    if (index < 0)
        return;
    const Case &item = trainingCases()[index];
    m_situation->setText(item.situation);
    m_question->setText(item.question);
    for (int row = 0; row < m_evidence->rowCount(); ++row) {
        const Finding &finding = item.findings[row];
        m_evidence->setItem(row, 0, new QTableWidgetItem(finding.item));
        auto *observation = new QTableWidgetItem(finding.evidence);
        observation->setToolTip(finding.evidence);
        m_evidence->setItem(row, 1, observation);
    }
    updateEvidenceHeight();

    const QSignalBlocker block(m_choice);
    m_choice->clear();
    for (const Choice &choice : item.choices) {
        m_choice->addItem(choice.text);
        m_choice->setItemData(m_choice->count() - 1, choice.text, Qt::ToolTipRole);
    }
    const int submitted = m_submitted[index];
    m_choice->setCurrentIndex(submitted);
    if (submitted >= 0)
        m_feedback->setText((submitted == item.correct ? u"判断正确。"_s : u"可以再试。"_s) + item.choices[submitted].feedback);
    else
        m_feedback->clear();
    m_feedback->setVisible(submitted >= 0);
    updateControls();
}

void TrainingCases::updateEvidenceHeight()
{
    m_evidence->resizeRowsToContents();
    m_evidence->setFixedHeight(m_evidence->horizontalHeader()->sizeHint().height()
                               + m_evidence->verticalHeader()->length() + 2 * m_evidence->frameWidth());
}

void TrainingCases::updateControls()
{
    const int index = m_case->currentIndex();
    if (index < 0)
        return;
    const bool solved = m_submitted[index] == trainingCases()[index].correct;
    m_choice->setToolTip(m_choice->currentText());
    m_choice->setEnabled(!solved);
    m_check->setText(solved ? u"已通过"_s : u"核对做法"_s);
    m_check->setEnabled(!solved && m_choice->currentIndex() >= 0);
    m_previous->setEnabled(index > 0);
    m_next->setEnabled(index + 1 < m_case->count());
    m_progress->setText(u"已通过 %1 / %2"_s.arg(solvedCount()).arg(m_case->count()));
}

void TrainingCases::submit()
{
    const int index = m_case->currentIndex();
    const int choice = m_choice->currentIndex();
    if (index < 0 || choice < 0)
        return;
    const Case &item = trainingCases()[index];
    if (m_submitted[index] == item.correct)
        return;

    m_submitted[index] = choice;
    const bool passed = choice == item.correct;
    if (passed)
        rx14::appSettings().setValue(caseSettingKey(index), true);
    const bool allPassed = passed && solvedCount() == m_case->count();
    m_feedback->setText((passed ? u"判断正确。"_s : u"可以再试。"_s) + item.choices[choice].feedback
                        + (allPassed ? u" 六个案例全部通过。"_s : QString()));
    m_feedback->show();
    updateControls();
    if (allPassed && m_onPassed)
        m_onPassed();
}

} // namespace

QWidget *createTrainingCases(QWidget *parent, std::function<void()> onPassed)
{
    return new TrainingCases(parent, std::move(onPassed));
}
