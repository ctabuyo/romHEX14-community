/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "trainingdialog.h"

#include "appconstants.h"
#include "trainingcases.h"
#include "traininglab.h"
#include "traininglessons.h"
#include "uiicons.h"
#include "uiwidgets.h"

#include <QCheckBox>
#include <QComboBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QProgressBar>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTimer>
#include <QVBoxLayout>

#include <algorithm>
#include <iterator>

namespace {

constexpr auto kCompletedKey = "training/v1/completed";
constexpr auto kQuizKey = "training/v1/quizzesPassed";
constexpr auto kLessonKey = "training/v1/currentLesson";

constexpr struct CourseGroup {
    const char *label;
    int first;
    int last;
} kCourseGroups[] = {
    {"从认识 ECU 到读数", 0, 5},
    {"标定、分阶和刷写", 6, 13},
    {"参数和日志诊断", 14, 20},
    {"高阶实务与考核", 21, 25},
};

constexpr struct FlashCheck {
    const char *label;
    const char *instruction;
} kFlashChecks[] = {
    {"核对了 ECU 软件编号和文件适配说明",
     "先在读写设备的控制器信息页找软件号和标定 ID，再与文件说明逐项核对。"},
    {"确认了硬件配置和燃油规格",
     "对照方案列出的零件编号、支持的燃油和变速箱条件，并记录还没确认的项目。"},
    {"保存了原厂备份，知道如何恢复",
     "确认备份可以打开，记录文件位置、设备版本和该控制器的恢复步骤。"},
    {"确认了供电、通讯和刷写工具状态",
     "按设备手册核对供电、点火和连接状态，再确认工具识别的是目标控制器。"},
};

void revealSection(QScrollArea *scroll, QWidget *section, QWidget *control = nullptr)
{
    if (control && control->isEnabled())
        control->setFocus(Qt::OtherFocusReason);
    QTimer::singleShot(0, scroll, [scroll, section] {
        const int position = section->mapTo(scroll->widget(), QPoint(0, 0)).y();
        scroll->verticalScrollBar()->setValue(position - Theme::spaceM);
    });
}

QLabel *textLabel(const QString &text, int size, QFont::Weight weight, QWidget *parent)
{
    auto *label = new QLabel(text, parent);
    label->setTextFormat(Qt::PlainText);
    label->setWordWrap(true);
    label->setFont(UI::uiFont(size, weight));
    label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Minimum);
    return label;
}

QSet<int> readProgress(const QSettings &settings, const char *key, int lessonCount)
{
    QSet<int> indices;
    for (const QVariant &item : settings.value(QLatin1String(key)).toList()) {
        bool ok = false;
        const int index = item.toInt(&ok);
        if (ok && index >= 0 && index < lessonCount)
            indices.insert(index);
    }
    return indices;
}

void writeProgress(const char *key, const QSet<int> &indices)
{
    QVariantList entries;
    for (int index : indices)
        entries.append(index);
    rx14::appSettings().setValue(QLatin1String(key), entries);
}

} // namespace

TrainingDialog::TrainingDialog(QWidget *parent)
    : QDialog(parent)
{
    setObjectName(QStringLiteral("trainingDialog"));
    setWindowTitle(QStringLiteral("ECU 标定教学"));
    setMinimumSize(690, 470);
    resize(850, 680);

    const auto &lessons = Training::lessons();
    const int lessonCount = int(lessons.size());
    const auto settings = rx14::appSettings();
    m_completed = readProgress(settings, kCompletedKey, lessonCount);
    m_quizzesPassed = readProgress(settings, kQuizKey, lessonCount);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    root->setSpacing(Theme::spaceM);

    auto *header = new QHBoxLayout;
    auto *headerIcon = new QLabel(this);
    headerIcon->setFixedSize(38, 38);
    headerIcon->setAlignment(Qt::AlignCenter);
    headerIcon->setObjectName(QStringLiteral("trainingHeaderIcon"));
    header->addWidget(headerIcon);
    auto *heading = new QVBoxLayout;
    heading->setSpacing(Theme::spaceXS);
    heading->addWidget(textLabel(QStringLiteral("ECU 标定教学"), Theme::displayPt, QFont::Bold, this));
    heading->addWidget(UI::makeHelpLabel(QStringLiteral("读懂参数、判断改动影响，再练习验证、刷写与恢复。"), this));
    header->addLayout(heading, 1);
    auto *projectGuide = UI::makeSecondaryButton(QStringLiteral("在当前文件中跟练"), this);
    projectGuide->setProperty("trainingControl", "projectGuide");
    projectGuide->setAutoDefault(false);
    UI::setFieldHelp(projectGuide, QStringLiteral("返回当前项目界面，跟着提示查看参数和数据。这个入口只导航。"));
    connect(projectGuide, &QPushButton::clicked, this, &TrainingDialog::projectGuideRequested);
    header->addWidget(projectGuide);
    root->addLayout(header);

    auto *body = new QHBoxLayout;
    body->setSpacing(Theme::spaceM);
    auto *rail = new QFrame(this);
    rail->setObjectName(QStringLiteral("trainingRail"));
    rail->setFixedWidth(208);
    auto *railLayout = new QVBoxLayout(rail);
    railLayout->setContentsMargins(Theme::spaceS, Theme::spaceM, Theme::spaceS, Theme::spaceM);
    railLayout->setSpacing(Theme::spaceS);
    railLayout->addWidget(textLabel(QStringLiteral("课程目录"), Theme::bodyPt, QFont::DemiBold, rail));
    m_progressLabel = UI::makeHelpLabel({}, rail);
    railLayout->addWidget(m_progressLabel);
    m_progress = new QProgressBar(rail);
    m_progress->setRange(0, lessonCount);
    m_progress->setTextVisible(false);
    m_progress->setFixedHeight(5);
    m_progress->setAccessibleName(QStringLiteral("课程完成进度"));
    railLayout->addWidget(m_progress);
    m_groupFilter = new QComboBox(rail);
    m_groupFilter->setObjectName(QStringLiteral("trainingCourseGroup"));
    m_groupFilter->setAccessibleName(QStringLiteral("筛选课程阶段"));
    m_groupFilter->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    m_groupFilter->addItem(QStringLiteral("全部课程"), -1);
    for (int group = 0; group < std::size(kCourseGroups); ++group) {
        if (kCourseGroups[group].first < lessonCount)
            m_groupFilter->addItem(QString::fromUtf8(kCourseGroups[group].label), group);
    }
    railLayout->addWidget(m_groupFilter);
    m_outline = new QListWidget(rail);
    m_outline->setObjectName(QStringLiteral("trainingOutline"));
    m_outline->setAccessibleName(QStringLiteral("选择教学章节"));
    m_outline->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_outline->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    m_outline->setFrameShape(QFrame::NoFrame);
    m_outline->setUniformItemSizes(true);
    railLayout->addWidget(m_outline, 1);
    body->addWidget(rail);

    m_pages = new QStackedWidget(this);
    m_pages->setObjectName(QStringLiteral("trainingPages"));
    for (int index = 0; index < lessonCount; ++index) {
        m_outline->addItem(new QListWidgetItem);
        updateLessonEntry(index);
        m_pages->addWidget(makeLessonPage(lessons.at(index), index));
    }
    body->addWidget(m_pages, 1);
    root->addLayout(body, 1);

    auto *footer = new QHBoxLayout;
    footer->setSpacing(Theme::spaceS);
    auto *close = UI::makeSecondaryButton(QStringLiteral("关闭"), this);
    close->setProperty("trainingControl", "close");
    close->setAutoDefault(false);
    footer->addWidget(close);
    m_continueHint = UI::makeHelpLabel({}, this);
    footer->addWidget(m_continueHint, 1);
    m_back = UI::makeSecondaryButton(QStringLiteral("上一节"), this);
    m_back->setProperty("trainingControl", "back");
    m_back->setAutoDefault(false);
    footer->addWidget(m_back);
    m_caseJump = UI::makeSecondaryButton(QStringLiteral("去案例"), this);
    m_caseJump->setProperty("trainingControl", "caseJump");
    m_caseJump->setAutoDefault(false);
    footer->addWidget(m_caseJump);
    m_quizJump = UI::makeSecondaryButton(QStringLiteral("去自测"), this);
    m_quizJump->setProperty("trainingControl", "quizJump");
    m_quizJump->setAutoDefault(false);
    footer->addWidget(m_quizJump);
    m_next = UI::makePrimaryButton(QStringLiteral("完成本节并继续"), this);
    m_next->setProperty("trainingControl", "next");
    m_next->setAutoDefault(false);
    footer->addWidget(m_next);
    root->addLayout(footer);
    connect(close, &QPushButton::clicked, this, &QDialog::close);
    connect(m_outline, &QListWidget::currentRowChanged, this, &TrainingDialog::selectLesson);
    connect(m_groupFilter, &QComboBox::currentIndexChanged, this, [this] {
        applyCourseGroup();
        const int group = m_groupFilter->currentData().toInt();
        chooseLesson(group >= 0 && m_outline->item(m_current)->isHidden()
                     ? kCourseGroups[group].first : m_current);
    });
    connect(m_back, &QPushButton::clicked, this, [this] { chooseLesson(m_current - 1); });
    connect(m_caseJump, &QPushButton::clicked, this, [this] {
        auto *scroll = qobject_cast<QScrollArea *>(m_pages->currentWidget());
        if (scroll && m_casePanel) {
            auto *choice = m_casePanel->findChild<QComboBox *>(QStringLiteral("trainingCaseSelector"));
            revealSection(scroll, m_casePanel, choice);
        }
    });
    connect(m_next, &QPushButton::clicked, this, &TrainingDialog::advanceLesson);
    connect(m_quizJump, &QPushButton::clicked, this, &TrainingDialog::jumpToQuiz);

    Theme::setLocalStyleSheet(this, QStringLiteral(
        "QDialog#trainingDialog { background:${uiBg}; }"
        "QLabel#trainingHeaderIcon { background:${buttonBg}; border:1px solid ${uiBorder};"
        "  border-radius:8px; }"
        "QFrame#trainingRail { background:${uiPanel}; border:1px solid ${uiBorder};"
        "  border-radius:8px; }"
        "QListWidget#trainingOutline { background:${uiPanel}; border:0; padding:0; }"
        "QListWidget#trainingOutline::item { padding:4px 3px 4px 7px; border-radius:4px; }"
        "QListWidget#trainingOutline::item:selected { background:${buttonBg};"
        "  color:${uiText}; border-left-color:${uiAccentInk}; }"
        "QScrollArea#trainingLesson { background:${uiBg}; border:1px solid ${uiBorder};"
        "  border-radius:8px; }"
        "QWidget#trainingLessonBody { background:${uiBg}; }"
        "QLabel[trainingRole='number'] { color:${uiAccentInk}; }"
        "QLabel[trainingRole='check'] { color:${uiAccentInk}; }"
        "QLabel[trainingRole='stop'] { color:${uiDanger}; }"
        "QPushButton[trainingControl='noteJump'] { padding:4px 9px; }"
        "QPushButton[trainingLessonAction='true'] { color:${uiAccentInk}; }"
    ));
    const auto updateIcons = [this, headerIcon] {
        const auto &colors = AppConfig::instance().colors;
        const QColor accentInk(Theme::resolveStyleSheet(QStringLiteral("${uiAccentInk}")));
        const QColor primaryInk = Theme::contrastingText(colors.uiAccent);
        headerIcon->setPixmap(UI::icon(UI::Glyph::Book, accentInk, 24)
                              .pixmap(QSize(24, 24), devicePixelRatioF()));
        m_back->setIcon(UI::icon(UI::Glyph::ArrowLeft, 14));
        m_next->setIcon(UI::icon(UI::Glyph::Check, primaryInk, 14));
        for (int index = 0; index < m_outline->count(); ++index)
            updateLessonEntry(index);
    };
    updateIcons();
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, updateIcons);

    const int previousLesson = settings.value(QLatin1String(kLessonKey), 0).toInt();
    chooseLesson(qBound(0, previousLesson, lessonCount - 1));
}

QWidget *TrainingDialog::makeLessonPage(const Training::Lesson &lesson, int index)
{
    auto *scroll = new QScrollArea(m_pages);
    scroll->setObjectName(QStringLiteral("trainingLesson"));
    scroll->setAccessibleName(lesson.title);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("trainingLessonBody"));
    auto *column = new QVBoxLayout(content);
    column->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    column->setSpacing(Theme::spaceM);
    scroll->setWidget(content);

    column->addWidget(UI::makeDialogIntro(lesson.title, lesson.subtitle, content));
    column->addWidget(textLabel(QStringLiteral("学完后你会"), Theme::headerPt, QFont::DemiBold, content));
    column->addWidget(textLabel(lesson.objective, Theme::bodyPt, QFont::Normal, content));

    const struct {
        const char *button;
        const char *heading;
        const char *identifier;
        const char *role;
        const QStringList &lines;
    } noteSections[] = {
        {"参数含义", "参数含义", "trainingNoteMeaning", "check", lesson.notes.meanings},
        {"改动影响", "改动后的影响", "trainingNoteEffects", "check", lesson.notes.effects},
        {"验证依据", "怎么验证", "trainingNoteEvidence", "check", lesson.notes.evidence},
        {"停止条件", "什么时候该停下", "trainingNoteStop", "stop", lesson.notes.stopConditions},
    };
    auto *notes = new QWidget(content);
    auto *noteLayout = new QVBoxLayout(notes);
    noteLayout->setContentsMargins(0, 0, 0, 0);
    noteLayout->setSpacing(Theme::spaceS);
    auto *noteJumps = new QHBoxLayout;
    noteJumps->setSpacing(Theme::spaceXS);
    for (const auto &note : noteSections) {
        if (note.lines.isEmpty())
            continue;
        auto *section = UI::makeCard(notes);
        section->setObjectName(QString::fromLatin1(note.identifier));
        auto *sectionLayout = new QVBoxLayout(section);
        sectionLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceM);
        sectionLayout->setSpacing(Theme::spaceS);

        const QString headingText = QString::fromUtf8(note.heading);
        auto *title = textLabel(headingText, Theme::headerPt, QFont::DemiBold, section);
        title->setProperty("trainingRole", note.role);
        title->setFocusPolicy(Qt::ClickFocus);
        sectionLayout->addWidget(title);
        for (const auto &line : note.lines) {
            auto *explanation = textLabel(line, Theme::bodyPt, QFont::Normal, section);
            explanation->setTextInteractionFlags(Qt::TextSelectableByMouse);
            sectionLayout->addWidget(explanation);
        }
        noteLayout->addWidget(section);

        auto *jump = UI::makeSecondaryButton(QString::fromUtf8(note.button), content);
        jump->setProperty("trainingControl", "noteJump");
        jump->setProperty("trainingNoteTarget", section->objectName());
        jump->setAutoDefault(false);
        jump->setAccessibleDescription(QStringLiteral("跳到本节的「%1」").arg(headingText));
        noteJumps->addWidget(jump);
        connect(jump, &QPushButton::clicked, this, [scroll, section, title] {
            revealSection(scroll, section, title);
        });
    }
    if (noteJumps->count()) {
        noteJumps->addStretch(1);
        column->addLayout(noteJumps);
    } else {
        delete noteJumps;
        delete notes;
        notes = nullptr;
    }

    column->addWidget(textLabel(QStringLiteral("跟着做"), Theme::headerPt, QFont::DemiBold, content));
    for (int number = 0; number < lesson.steps.size(); ++number) {
        auto *row = new QHBoxLayout;
        row->setSpacing(Theme::spaceS);
        auto *marker = textLabel(QString::number(number + 1), Theme::bodyPt, QFont::DemiBold, content);
        marker->setProperty("trainingRole", "number");
        marker->setFixedWidth(23);
        marker->setAlignment(Qt::AlignTop | Qt::AlignHCenter);
        row->addWidget(marker, 0, Qt::AlignTop);
        auto *step = new QVBoxLayout;
        step->setSpacing(Theme::spaceXS);
        step->addWidget(textLabel(lesson.steps.at(number), Theme::bodyPt, QFont::Normal, content));
        for (const auto &action : lesson.actions) {
            if (action.step != number + 1)
                continue;
            auto *button = UI::makeSecondaryButton(action.label, content);
            button->setProperty("trainingLessonAction", true);
            button->setProperty("trainingControl", "lessonAction");
            button->setProperty("trainingStepNumber", action.step);
            button->setAutoDefault(false);
            step->addWidget(button, 0, Qt::AlignLeft);
            connect(button, &QPushButton::clicked, this, [this, destination = action.destination] {
                if (const auto *target = std::get_if<Training::Target>(&destination))
                    emit workspaceStepRequested(*target);
                else
                    jumpToPractice(std::get<Training::Practice>(destination));
            });
        }
        row->addLayout(step, 1);
        column->addLayout(row);
    }

    if (lesson.activity == Training::LessonActivity::MapPractice) {
        m_practicePanel = createTrainingLab(content);
        column->addWidget(m_practicePanel);
    } else if (lesson.activity == Training::LessonActivity::FlashChecklist) {
        m_flashPanel = makeFlashExercise(content);
        column->addWidget(m_flashPanel);
    } else if (lesson.activity == Training::LessonActivity::CaseAssessment) {
        m_casePanel = createTrainingCases(content, [this] {
            m_casesPassed = true;
            updateNavigation();
        });
        column->addWidget(m_casePanel);
    }
    if (notes)
        column->addWidget(notes);

    auto *summary = UI::makeCard(content);
    auto *summaryLayout = new QVBoxLayout(summary);
    summaryLayout->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    summaryLayout->setSpacing(Theme::spaceXS);
    auto *verification = textLabel(QStringLiteral("怎么判断自己做对了"), Theme::headerPt, QFont::DemiBold, summary);
    verification->setProperty("trainingRole", "check");
    summaryLayout->addWidget(verification);
    summaryLayout->addWidget(textLabel(lesson.verification, Theme::bodyPt, QFont::Normal, summary));
    summaryLayout->addSpacing(Theme::spaceXS);
    summaryLayout->addWidget(UI::makeHelpLabel(lesson.takeaway, summary));
    column->addWidget(summary);

    if (!lesson.checkQuestion.isEmpty() && !lesson.checkChoices.isEmpty())
        column->addWidget(makeQuiz(lesson, index, content));

    if (lesson.activity == Training::LessonActivity::CaseAssessment) {
        auto *sources = UI::makeCard(content);
        sources->setObjectName(QStringLiteral("trainingSources"));
        auto *sourceLayout = new QVBoxLayout(sources);
        sourceLayout->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
        sourceLayout->setSpacing(Theme::spaceXS);
        sourceLayout->addWidget(textLabel(tr("Further reading · Manufacturer manuals"),
                                          Theme::headerPt, QFont::DemiBold, sources));
        const auto reference = [](const QString &url, const QString &label) {
            return QStringLiteral("<a href='%1'>%2</a>").arg(url.toHtmlEscaped(), label.toHtmlEscaped());
        };
        const QString separator = QStringLiteral("  ·  ");
        const QStringList links = {
            reference(QStringLiteral("https://docs.hptuners.com/VCM_Editor/Reading%20_a_Vehicle/Writing_to_a_Vehicle/"),
                      tr("HP Tuners writing procedure")) + separator +
            reference(QStringLiteral("https://support.hptuners.com/support/solutions/articles/153000064356-how-to-read-license-and-flash-an-ecm"),
                      tr("Interrupted writes and recovery")),
            reference(QStringLiteral("https://www.cobbtuning.com/map-notes-tech-support-for-yourself/"),
                      tr("COBB map compatibility")) + separator +
            reference(QStringLiteral("https://www.garrettmotion.com/tr/knowledge-center-category/racing-and-performance/how-to-select-a-turbo-part-2-understanding-calculations-to-turbo-any-engine/"),
                      tr("Garrett pressure ratio")),
            reference(QStringLiteral("https://support.haltech.com/portal/en/kb/articles/o2-control-fuel"),
                      tr("Haltech oxygen sensors and closed-loop fuel control")) + separator +
            reference(QStringLiteral("https://support.haltech.com/portal/en/kb/articles/knock-control-user-s-guide"),
                      tr("Knock control")) + separator +
            reference(QStringLiteral("https://support.haltech.com/portal/en/kb/articles/engine-protection"),
                      tr("Engine protection")),
        };
        for (const auto &link : links) {
            auto *sourceLine = textLabel({}, Theme::bodyPt, QFont::Normal, sources);
            sourceLine->setObjectName(QStringLiteral("trainingSourceLink"));
            sourceLine->setTextFormat(Qt::RichText);
            sourceLine->setTextInteractionFlags(Qt::TextBrowserInteraction);
            sourceLine->setOpenExternalLinks(true);
            const auto applyLinkColor = [sourceLine, link] {
                const auto color = Theme::resolveStyleSheet(QStringLiteral("${uiAccentInk}"));
                sourceLine->setText(QStringLiteral("<style>a { color:%1; }</style>%2").arg(color, link));
            };
            applyLinkColor();
            connect(&AppConfig::instance(), &AppConfig::colorsChanged, sourceLine, applyLinkColor);
            sourceLayout->addWidget(sourceLine);
        }
        column->addWidget(sources);
    }
    column->addStretch();
    return scroll;
}

QWidget *TrainingDialog::makeQuiz(const Training::Lesson &lesson, int index, QWidget *parent)
{
    auto *panel = UI::makeCard(parent);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    layout->setSpacing(Theme::spaceS);
    layout->addWidget(textLabel(QStringLiteral("一分钟自测"), Theme::headerPt, QFont::DemiBold, panel));
    layout->addWidget(textLabel(lesson.checkQuestion, Theme::bodyPt, QFont::Normal, panel));
    auto *choices = new QComboBox(panel);
    choices->setObjectName(QStringLiteral("trainingQuizChoices"));
    choices->setAccessibleName(QStringLiteral("选择自测答案"));
    choices->setSizeAdjustPolicy(QComboBox::AdjustToMinimumContentsLengthWithIcon);
    choices->setMinimumContentsLength(12);
    choices->setPlaceholderText(QStringLiteral("请选择答案"));
    choices->addItems(lesson.checkChoices);
    choices->setCurrentIndex(m_quizzesPassed.contains(index) ? lesson.correctChoice : -1);
    layout->addWidget(choices);

    auto *checkButton = UI::makeSecondaryButton(QStringLiteral("检查答案"), panel);
    checkButton->setProperty("trainingControl", "quizCheck");
    checkButton->setAutoDefault(false);
    checkButton->setEnabled(choices->currentIndex() >= 0);
    layout->addWidget(checkButton, 0, Qt::AlignLeft);
    auto *feedback = UI::makeHelpLabel(m_quizzesPassed.contains(index)
        ? QStringLiteral("已通过。%1").arg(lesson.checkExplanation) : QString(), panel);
    feedback->setObjectName(QStringLiteral("trainingQuizFeedback"));
    feedback->setVisible(!feedback->text().isEmpty());
    layout->addWidget(feedback);
    connect(choices, &QComboBox::currentIndexChanged, checkButton, [checkButton](int current) {
        checkButton->setEnabled(current >= 0);
    });
    connect(checkButton, &QPushButton::clicked, this, [this, index, choices, feedback] {
        const auto &selectedLesson = Training::lessons().at(index);
        const bool correct = choices->currentIndex() == selectedLesson.correctChoice;
        feedback->setText(correct ? QStringLiteral("答对了。%1").arg(selectedLesson.checkExplanation)
                                  : QStringLiteral("这次没有选对。请看本节的判断标准，再选一次。"));
        feedback->show();
        if (correct) {
            m_quizzesPassed.insert(index);
            writeProgress(kQuizKey, m_quizzesPassed);
            updateNavigation();
        }
    });
    return panel;
}

QWidget *TrainingDialog::makeFlashExercise(QWidget *parent)
{
    auto *panel = UI::makeCard(parent);
    auto *layout = new QVBoxLayout(panel);
    layout->setContentsMargins(Theme::spaceM, Theme::spaceM, Theme::spaceM, Theme::spaceM);
    layout->setSpacing(Theme::spaceS);
    layout->addWidget(textLabel(QStringLiteral("刷写模拟器"), Theme::headerPt, QFont::DemiBold, panel));
    layout->addWidget(UI::makeHelpLabel(QStringLiteral("逐项确认模拟条件，再运行一次正常刷写。也可以预演中断时该怎么处理。"), panel));
    m_flashInstruction = textLabel({}, Theme::bodyPt, QFont::DemiBold, panel);
    m_flashInstruction->setObjectName(QStringLiteral("trainingFlashInstruction"));
    m_flashInstruction->setProperty("trainingRole", "check");
    layout->addWidget(m_flashInstruction);
    for (const auto &item : kFlashChecks) {
        auto *check = new QCheckBox(QString::fromUtf8(item.label), panel);
        check->setObjectName(QStringLiteral("trainingFlashCheck"));
        UI::setFieldHelp(check, QString::fromUtf8(item.instruction));
        m_flashChecks.append(check);
        layout->addWidget(check);
        connect(check, &QCheckBox::toggled, this, &TrainingDialog::updateFlashControls);
    }
    m_flashScenario = new QComboBox(panel);
    m_flashScenario->setObjectName(QStringLiteral("trainingFlashScenario"));
    m_flashScenario->setAccessibleName(QStringLiteral("模拟刷写场景"));
    m_flashScenario->addItem(QStringLiteral("正常完成"));
    m_flashScenario->addItem(QStringLiteral("写入过程中断"));
    layout->addWidget(UI::makeFormField(QStringLiteral("选择场景"), m_flashScenario, {}, panel));

    m_flashStart = UI::makeSecondaryButton(QStringLiteral("开始模拟刷写"), panel);
    m_flashStart->setProperty("trainingControl", "flashStart");
    m_flashStart->setAutoDefault(false);
    m_flashStart->setEnabled(false);
    layout->addWidget(m_flashStart, 0, Qt::AlignLeft);
    m_flashStatus = UI::makeHelpLabel(QStringLiteral("请先确认上面的四项条件。"), panel);
    m_flashStatus->setObjectName(QStringLiteral("trainingFlashStatus"));
    layout->addWidget(m_flashStatus);
    m_flashProgress = new QProgressBar(panel);
    m_flashProgress->setObjectName(QStringLiteral("trainingFlashProgress"));
    m_flashProgress->setRange(0, 4);
    m_flashProgress->setAccessibleName(QStringLiteral("模拟刷写进度"));
    m_flashProgress->setTextVisible(false);
    m_flashProgress->setFixedHeight(6);
    m_flashProgress->setValue(0);
    layout->addWidget(m_flashProgress);

    m_flashTimer = new QTimer(this);
    m_flashTimer->setInterval(650);
    connect(m_flashStart, &QPushButton::clicked, this, &TrainingDialog::startFlashExercise);
    connect(m_flashTimer, &QTimer::timeout, this, &TrainingDialog::tickFlashExercise);
    updateFlashControls();
    return panel;
}

void TrainingDialog::selectLesson(int index)
{
    if (index < 0 || index >= m_pages->count())
        return;
    m_current = index;
    m_pages->setCurrentIndex(index);
    m_outline->scrollToItem(m_outline->item(index));
    rx14::appSettings().setValue(QLatin1String(kLessonKey), index);
    updateNavigation();
}

void TrainingDialog::applyCourseGroup()
{
    const int group = m_groupFilter->currentData().toInt();
    const QSignalBlocker blocker(m_outline);
    for (int row = 0; row < m_outline->count(); ++row) {
        const bool outside = group >= 0
            && (row < kCourseGroups[group].first || row > kCourseGroups[group].last);
        m_outline->item(row)->setHidden(outside);
    }
}

void TrainingDialog::chooseLesson(int index)
{
    auto *entry = m_outline->item(index);
    if (!entry)
        return;
    if (entry->isHidden()) {
        const auto group = std::find_if(std::begin(kCourseGroups), std::end(kCourseGroups),
                                        [index](const CourseGroup &candidate) {
            return index >= candidate.first && index <= candidate.last;
        });
        const int data = group == std::end(kCourseGroups) ? -1 : int(group - std::begin(kCourseGroups));
        const QSignalBlocker blocker(m_groupFilter);
        m_groupFilter->setCurrentIndex(m_groupFilter->findData(data));
        applyCourseGroup();
    }
    m_outline->setCurrentRow(index);
    m_outline->scrollToItem(entry);
}

void TrainingDialog::advanceLesson()
{
    if (!m_next->isEnabled())
        return;
    if (!m_completed.contains(m_current)) {
        m_completed.insert(m_current);
        writeProgress(kCompletedKey, m_completed);
        updateLessonEntry(m_current);
    }

    if (m_current + 1 < m_pages->count())
        chooseLesson(m_current + 1);
    else
        updateNavigation();
}

void TrainingDialog::updateNavigation()
{
    const auto &lesson = Training::lessons().at(m_current);
    const bool completed = m_completed.contains(m_current);
    const bool last = m_current + 1 == m_pages->count();
    const bool needsQuiz = !completed && !lesson.checkQuestion.isEmpty()
                        && !m_quizzesPassed.contains(m_current);
    const bool needsFlash = !completed && lesson.activity == Training::LessonActivity::FlashChecklist
                         && !m_flashPassed;
    const bool caseLesson = lesson.activity == Training::LessonActivity::CaseAssessment;
    const bool needsCases = !completed && caseLesson && !m_casesPassed;
    m_back->setEnabled(m_current > 0);
    m_caseJump->setVisible(caseLesson);
    m_caseJump->setEnabled(caseLesson && m_casePanel);
    m_quizJump->setEnabled(!lesson.checkQuestion.isEmpty() && !lesson.checkChoices.isEmpty());
    m_next->setEnabled(!(needsQuiz || needsFlash || needsCases || (last && completed)));
    m_next->setText(completed ? (last ? QStringLiteral("本节已完成") : QStringLiteral("下一节"))
                              : (last ? QStringLiteral("完成本节") : QStringLiteral("完成本节并继续")));
    m_progress->setValue(int(m_completed.size()));
    m_progressLabel->setText(QStringLiteral("已完成 %1 / %2 节").arg(m_completed.size()).arg(m_pages->count()));
    if (needsCases)
        m_continueHint->setText(needsQuiz ? QStringLiteral("完成全部案例和自测后，即可完成本节。")
                                         : QStringLiteral("自测已通过。请继续完成全部案例。"));
    else if (needsFlash)
        m_continueHint->setText(QStringLiteral("先完成一次正常模拟，再去自测。"));
    else if (needsQuiz)
        m_continueHint->setText(QStringLiteral("点「去自测」，答对即可完成本节。"));
    else if (m_completed.size() == m_pages->count())
        m_continueHint->setText(QStringLiteral("全部课程已完成，可回看任意章节。"));
    else
        m_continueHint->clear();
}

void TrainingDialog::jumpToQuiz()
{
    auto *scroll = qobject_cast<QScrollArea *>(m_pages->currentWidget());
    if (!scroll)
        return;
    if (auto *choices = scroll->findChild<QComboBox *>(QStringLiteral("trainingQuizChoices")))
        revealSection(scroll, choices->parentWidget(), choices);
}

void TrainingDialog::openCalibrationPractice()
{
    jumpToPractice(Training::Practice::Calibration);
}

void TrainingDialog::jumpToPractice(Training::Practice destination)
{
    const bool calibration = destination == Training::Practice::Calibration;
    const auto activity = calibration ? Training::LessonActivity::MapPractice
                                      : Training::LessonActivity::FlashChecklist;
    const auto &lessons = Training::lessons();
    const auto lesson = std::find_if(lessons.cbegin(), lessons.cend(), [activity](const auto &entry) {
        return entry.activity == activity;
    });
    if (lesson == lessons.cend())
        return;
    chooseLesson(int(lesson - lessons.cbegin()));
    auto *scroll = qobject_cast<QScrollArea *>(m_pages->currentWidget());
    if (!scroll)
        return;

    if (calibration) {
        beginTrainingLab(m_practicePanel);
        revealSection(scroll, m_practicePanel);
        return;
    }

    const bool interrupted = destination == Training::Practice::FlashInterrupted;
    if (!m_flashTimer->isActive())
        m_flashScenario->setCurrentIndex(interrupted ? 1 : 0);
    const auto nextCheck = std::find_if(m_flashChecks.cbegin(), m_flashChecks.cend(),
                                       [](const auto *check) { return !check->isChecked(); });
    QWidget *control = m_flashScenario;
    if (nextCheck != m_flashChecks.cend())
        control = *nextCheck;
    revealSection(scroll, m_flashPanel, control);
}

void TrainingDialog::updateLessonEntry(int index)
{
    const auto &lesson = Training::lessons().at(index);
    const bool done = m_completed.contains(index);
    auto *entry = m_outline->item(index);
    entry->setText(QStringLiteral("%1  %2").arg(index + 1, 2, 10, QLatin1Char('0')).arg(lesson.title));
    entry->setIcon(done ? UI::icon(UI::Glyph::CheckCircle, 14) : QIcon());
    entry->setData(Qt::AccessibleDescriptionRole, done ? QStringLiteral("已完成") : QStringLiteral("待完成"));
    entry->setToolTip(lesson.title + QLatin1Char('\n') + lesson.subtitle);
}

void TrainingDialog::startFlashExercise()
{
    m_flashStep = 0;
    m_flashProgress->setValue(0);
    m_flashStatus->setText(QStringLiteral("等待模拟会话确认…"));
    m_flashTimer->start();
    updateFlashControls();
}

void TrainingDialog::tickFlashExercise()
{
    static const QStringList statuses {
        QStringLiteral("已确认模拟会话，正在检查文件适配。"),
        QStringLiteral("示例文件检查通过，正在模拟写入。"),
        QStringLiteral("写入模拟已完成，正在检查读回结果。"),
        QStringLiteral("正常模拟完成。核对识别结果、故障码和基础数据日志，再判断能否继续验证。")
    };
    ++m_flashStep;
    if (m_flashStep == 3 && m_flashScenario->currentIndex() == 1) {
        m_flashTimer->stop();
        m_flashStatus->setText(QStringLiteral("模拟写入中断。记录报错和已执行的步骤，保持供电和连接，按该刷写工具的恢复说明处理。"));
        updateFlashControls();
        return;
    }

    m_flashProgress->setValue(m_flashStep);
    m_flashStatus->setText(statuses.at(m_flashStep - 1));
    if (m_flashStep == statuses.size()) {
        m_flashTimer->stop();
        m_flashPassed = true;
        updateFlashControls();
        updateNavigation();
    }
}

void TrainingDialog::updateFlashControls()
{
    const bool running = m_flashTimer->isActive();
    const auto missing = std::find_if(m_flashChecks.cbegin(), m_flashChecks.cend(),
                                      [](const QCheckBox *check) { return !check->isChecked(); });
    const bool ready = missing == m_flashChecks.cend();
    if (running) {
        m_flashInstruction->setText(QStringLiteral("观察下方进度。模拟完成或中断时，按状态说明判断下一步。"));
    } else if (ready) {
        m_flashInstruction->setText(QStringLiteral("四项已确认。选择要演练的场景，再点「开始模拟刷写」。"));
    } else {
        const int index = int(missing - m_flashChecks.cbegin());
        m_flashInstruction->setText(QStringLiteral("第 %1 项 · %2")
                                    .arg(index + 1).arg(QString::fromUtf8(kFlashChecks[index].instruction)));
    }
    for (auto *check : m_flashChecks)
        check->setEnabled(!running);
    m_flashStart->setEnabled(!running && ready);
    m_flashScenario->setEnabled(!running);
    if (!running && m_flashStep == 0)
        m_flashStatus->setText(ready ? QStringLiteral("条件已确认，可以开始模拟。")
                                    : QStringLiteral("请先确认上面的四项条件。"));
}
