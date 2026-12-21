/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "trainingguide.h"

#include "uiicons.h"
#include "uiwidgets.h"

#include <QFontMetrics>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QEvent>
#include <QVBoxLayout>
#include <array>

namespace {

using namespace Qt::StringLiterals;

struct GuideStep {
    QString title;
    QString instructions;
    QString action;
    UI::Glyph icon;
};

const std::array<GuideStep, 6> guideSteps = {{
    {u"找到标定图"_s,
     u"在左侧单击一张标定图。鼠标停在名称或地址上，可以看这项参数的含义、单位和原始说明。"_s,
     u"定位到列表"_s, UI::Glyph::Target},
    {u"读懂标定表"_s,
     u"先看顶部的列标题和左边的行标题。单击它们交叉处的一个数值格，再看下方选中格的信息。"_s,
     u"打开标定表"_s, UI::Glyph::Table},
    {u"用三维看数值"_s,
     u"先拖动左边的 X 滑杆，再拖右边的 Y 滑杆。看底部的文件地址、原始值和换算值跟着变化。"_s,
     u"打开 3D 模拟"_s, UI::Glyph::Simulation},
    {u"核对原版数值"_s,
     u"单击「原版 ROM」。看到按钮亮起后，读同一格的项目参考值。原版是否来自原厂，需要核实文件来源。"_s,
     u"定位原版按钮"_s, UI::Glyph::Original},
    {u"看懂差值"_s,
     u"打开「显示」下拉框，选择「与原版差值」。差值等于当前值减去原版值，0 表示两边相同。"_s,
     u"定位显示下拉框"_s, UI::Glyph::Table},
    {u"找到改值控件"_s,
     u"先选一个数值格，再看自动保存状态。Δ 是变化量，「+」预览加值，「%+」预览按百分比增减。可以在离线练习里试加值和撤销。"_s,
     u"标出改值区"_s, UI::Glyph::Edit},
}};

void setCompactLabel(QLabel *label, const QString &text, Qt::TextElideMode elide = Qt::ElideRight)
{
    label->setText(label->fontMetrics().elidedText(text, elide,
                                                  label->contentsRect().width()));
    label->setAccessibleName(text);
    label->setToolTip(text.isEmpty() ? QString()
                                    : QStringLiteral("<p>%1</p>").arg(text.toHtmlEscaped()));
}

} // namespace

TrainingGuide::TrainingGuide(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("trainingGuide"));
    setAccessibleName(QStringLiteral("文件教学"));
    setAttribute(Qt::WA_StyledBackground);
    setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    Theme::setLocalStyleSheet(this, QStringLiteral(
        "#trainingGuide { background:${uiPanel}; border-left:3px solid ${uiAccent};"
        " border-bottom:1px solid ${uiBorder}; }"
        "#trainingGuide QLabel { background:transparent; }"
        "#trainingGuideName { color:${uiAccentInk}; font-weight:700; }"
        "#trainingGuideStep { color:${uiText}; font-weight:bold; }"
        "#trainingGuideContext { color:${uiTextDim}; }"
        "#trainingGuideFeedbackText { color:${uiText}; font-weight:600; }"
        "#trainingGuide QPushButton { padding:3px 8px; }"
        "#trainingGuideAction:enabled { background:${uiAccent}; color:${uiOnAccent};"
        " border:1px solid ${uiAccent}; font-weight:bold; }"
        "#trainingGuideAction:hover:enabled { border-color:${uiText}; }"
        "#trainingGuideAction:focus:enabled { border-color:${uiOnAccent}; }"));

    auto *root = new QVBoxLayout(this);
    root->setSpacing(Theme::spaceXS);
    root->setContentsMargins(Theme::spaceM, Theme::spaceXS, Theme::spaceS, Theme::spaceS);

    auto *header = new QHBoxLayout;
    header->setSpacing(Theme::spaceS);
    auto *guideTitle = new QLabel(QStringLiteral("文件教学"), this);
    guideTitle->setObjectName(QStringLiteral("trainingGuideName"));
    header->addWidget(guideTitle);

    m_stepLabel = new QLabel(this);
    m_stepLabel->setObjectName(QStringLiteral("trainingGuideStep"));
    header->addWidget(m_stepLabel);
    m_contextLabel = new QLabel(this);
    m_contextLabel->setObjectName(QStringLiteral("trainingGuideContext"));
    m_contextLabel->setTextFormat(Qt::PlainText);
    m_contextLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    m_contextLabel->installEventFilter(this);
    header->addWidget(m_contextLabel, 1);

    auto *locator = UI::makeSecondaryButton(QStringLiteral("按目标找图"), this);
    locator->setObjectName(QStringLiteral("trainingGuideLocator"));
    UI::setFieldHelp(locator, QStringLiteral("选择增压、扭矩、供油或点火等目标，找出当前文件中可能相关的标定图。"));
    header->addWidget(locator);
    connect(locator, &QPushButton::clicked, this, &TrainingGuide::locatorRequested);

    auto *course = UI::makeSecondaryButton(QStringLiteral("完整课程"), this);
    course->setObjectName(QStringLiteral("trainingGuideCourse"));
    UI::setFieldHelp(course, QStringLiteral("打开从零开始的 ECU 标定和模拟刷写课程。"));
    header->addWidget(course);
    auto *close = UI::makeSecondaryButton(QStringLiteral("收起"), this);
    close->setObjectName(QStringLiteral("trainingGuideClose"));
    UI::setFieldHelp(close, QStringLiteral("收起这条文件教学提示。可以从菜单再次打开。"));
    header->addWidget(close);
    root->addLayout(header);

    auto *body = new QHBoxLayout;
    body->setSpacing(Theme::spaceS);
    auto *stepContent = new QVBoxLayout;
    stepContent->setSpacing(Theme::spaceXS);
    m_instructions = new QLabel(this);
    m_instructions->setObjectName(QStringLiteral("trainingGuideInstructions"));
    m_instructions->setWordWrap(true);
    m_instructions->setTextFormat(Qt::PlainText);
    stepContent->addWidget(m_instructions);

    m_feedback = new QWidget(this);
    m_feedback->setObjectName(QStringLiteral("trainingGuideFeedback"));
    auto *feedbackRow = new QHBoxLayout(m_feedback);
    feedbackRow->setContentsMargins(0, 0, 0, 0);
    feedbackRow->setSpacing(Theme::spaceXS);
    m_feedbackIcon = new QLabel(m_feedback);
    m_feedbackIcon->setObjectName(QStringLiteral("trainingGuideFeedbackIcon"));
    m_feedbackIcon->setFixedSize(14, 14);
    feedbackRow->addWidget(m_feedbackIcon, 0, Qt::AlignTop);
    m_feedbackLabel = new QLabel(m_feedback);
    m_feedbackLabel->setObjectName(QStringLiteral("trainingGuideFeedbackText"));
    m_feedbackLabel->setTextFormat(Qt::PlainText);
    m_feedbackLabel->setWordWrap(true);
    m_feedbackLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Minimum);
    feedbackRow->addWidget(m_feedbackLabel, 1);
    m_feedback->hide();
    stepContent->addWidget(m_feedback);
    body->addLayout(stepContent, 1);

    m_action = UI::makeSecondaryButton(QString(), this);
    m_action->setObjectName(QStringLiteral("trainingGuideAction"));
    m_action->setIconSize(QSize(14, 14));
    body->addWidget(m_action);

    m_previous = UI::makeSecondaryButton(QStringLiteral("上一步"), this);
    m_previous->setObjectName(QStringLiteral("trainingGuidePrevious"));
    UI::setFieldHelp(m_previous, QStringLiteral("返回前一个文件教学步骤。"));
    body->addWidget(m_previous);
    m_next = UI::makeSecondaryButton(QStringLiteral("下一步"), this);
    m_next->setObjectName(QStringLiteral("trainingGuideNext"));
    body->addWidget(m_next);
    root->addLayout(body);

    connect(course, &QPushButton::clicked, this, &TrainingGuide::courseRequested);
    connect(close, &QPushButton::clicked, this, &TrainingGuide::closeRequested);
    connect(m_action, &QPushButton::clicked, this, [this] { emit actionRequested(m_step); });
    connect(m_previous, &QPushButton::clicked, this, [this] {
        if (m_step > Locate)
            goToStep(Step(m_step - 1));
    });
    connect(m_next, &QPushButton::clicked, this, [this] {
        if (m_step < Adjust)
            goToStep(Step(m_step + 1));
        else if (m_taskCompleted)
            emit practiceRequested();
    });
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, [this] {
        showStep();
        updateFeedbackIcon();
    });
    showStep();
    updateContextLabel();
}

void TrainingGuide::goToStep(Step step)
{
    if (step < Locate || step > Adjust || step == m_step)
        return;
    m_step = step;
    setTaskFeedback({});
    showStep();
    emit stepChanged(m_step);
}

void TrainingGuide::setTaskFeedback(const QString &text, bool completed)
{
    m_feedbackText = text.simplified();
    m_taskCompleted = completed;
    if (completed && !m_feedbackText.isEmpty() && !m_feedbackText.startsWith(QStringLiteral("已完成")))
        m_feedbackText.prepend(QStringLiteral("已完成 · "));
    m_feedback->setVisible(!m_feedbackText.isEmpty());
    m_feedbackLabel->setText(m_feedbackText);
    m_feedbackLabel->setAccessibleName(m_feedbackText);
    updateFeedbackIcon();
    if (m_step == Adjust)
        m_next->setEnabled(m_taskCompleted);
}

void TrainingGuide::setContext(const QString &projectName, const QString &mapName,
                               bool hasMaps, bool canSimulate, bool hasOriginal)
{
    m_projectName = projectName;
    m_mapName = mapName;
    m_hasMaps = hasMaps;
    m_canSimulate = canSimulate;
    m_hasOriginal = hasOriginal;
    updateContextLabel();
    showStep();
}

bool TrainingGuide::eventFilter(QObject *watched, QEvent *event)
{
    if (event->type() == QEvent::Resize) {
        if (watched == m_contextLabel)
            updateContextLabel();
    }
    return QWidget::eventFilter(watched, event);
}

void TrainingGuide::updateContextLabel()
{
    QString context;
    if (m_projectName.isEmpty()) {
        context = QStringLiteral("尚未打开文件");
    } else if (m_mapName.isEmpty()) {
        context = QStringLiteral("项目 %1 · 尚未打开标定图").arg(m_projectName);
    } else {
        context = QStringLiteral("项目 %1 · %2").arg(m_projectName, m_mapName);
    }

    setCompactLabel(m_contextLabel, context, Qt::ElideMiddle);
}

void TrainingGuide::updateFeedbackIcon()
{
    if (m_feedbackText.isEmpty())
        return;
    const auto glyph = m_taskCompleted ? UI::Glyph::CheckCircle : UI::Glyph::Info;
    const auto ink = Theme::resolveStyleSheet(m_taskCompleted ? QStringLiteral("${uiSuccess}")
                                                               : QStringLiteral("${uiAccentInk}"));
    m_feedbackIcon->setPixmap(UI::icon(glyph, QColor(ink), 14)
                              .pixmap(QSize(14, 14), m_feedbackIcon->devicePixelRatioF()));
}

void TrainingGuide::showStep()
{
    const GuideStep &step = guideSteps[m_step];
    m_stepLabel->setText(QStringLiteral("%1 / %2  %3")
        .arg(int(m_step) + 1).arg(guideSteps.size()).arg(step.title));
    m_previous->setEnabled(m_step > Locate);
    const bool finalStep = m_step == Adjust;
    m_next->setText(finalStep ? QStringLiteral("完成并练习") : QStringLiteral("下一步"));
    m_next->setEnabled(!finalStep || m_taskCompleted);
    UI::setFieldHelp(m_next, finalStep ? QStringLiteral("完成当前文件的跟练，前往离线标定练习。")
                                      : QStringLiteral("查看下一个文件教学步骤。"));
    m_action->setText(step.action);
    m_action->setIcon(UI::icon(step.icon, Theme::contrastingText(AppConfig::instance().colors.uiAccent), 14));

    QString unavailableReason;
    if (m_projectName.isEmpty()) {
        unavailableReason = QStringLiteral("先用「打开项目」载入要查看的文件。");
    } else if (!m_hasMaps) {
        unavailableReason = QStringLiteral("当前文件没有可查看的标定图。可在完整课程里用示例练习。");
    } else if (m_step != Locate && m_mapName.isEmpty()) {
        unavailableReason = QStringLiteral("先在左侧单击一张标定图。选定后会打开这个步骤。");
    } else if (m_step == Simulate && !m_canSimulate) {
        unavailableReason = QStringLiteral("当前图是单值或曲线。请打开一张有 X/Y 两个轴的表格。");
    } else if ((m_step == Original || m_step == Difference) && !m_hasOriginal) {
        unavailableReason = QStringLiteral("当前项目缺少可对照的项目原始 ROM。");
    }

    m_action->setEnabled(unavailableReason.isEmpty());
    m_instructions->setText(unavailableReason.isEmpty() ? step.instructions : unavailableReason);
    UI::setFieldHelp(m_action, m_instructions->text());
}
