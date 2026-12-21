/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "traininglab.h"
#include "uiicons.h"
#include "uiwidgets.h"

#include <QFrame>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QScrollArea>
#include <QSizePolicy>
#include <QSpinBox>
#include <QStyle>
#include <QStyledItemDelegate>
#include <QTableWidget>
#include <QVBoxLayout>
#include <array>

namespace {

constexpr int kTableSide = 4;
constexpr int kBytesPerCell = 2;
constexpr int kFirstOffset = 0x0100;
constexpr int kMaxRaw = 0xffff;
constexpr int kTargetRow = 1;
constexpr int kTargetColumn = 1;
constexpr int kTarget = kTargetRow * kTableSide + kTargetColumn;
constexpr int kExerciseDelta = 2;
constexpr int kCueRole = Qt::UserRole + 1;
constexpr std::array<int, kTableSide> kSpeeds = {1000, 1500, 2000, 2500};
constexpr std::array<int, kTableSide> kLoads = {20, 40, 60, 80};
constexpr std::array<int, kTableSide * kTableSide> kOriginal = {
    52, 55, 59, 61,
    64, 70, 74, 78,
    79, 83, 88, 92,
    91, 96, 101, 106
};

QString signedValue(int n)
{
    return n > 0 ? QStringLiteral("+%1").arg(n) : QString::number(n);
}

class TrainingCellDelegate final : public QStyledItemDelegate {
public:
    using QStyledItemDelegate::QStyledItemDelegate;

    void paint(QPainter *painter, const QStyleOptionViewItem &option,
               const QModelIndex &index) const override
    {
        QStyledItemDelegate::paint(painter, option, index);
        if (!index.data(kCueRole).toBool())
            return;
        painter->save();
        const QColor outline(Theme::resolveStyleSheet(QStringLiteral("${uiAccentInk}")));
        painter->setPen(QPen(outline, 2));
        painter->setBrush(Qt::NoBrush);
        painter->drawRect(option.rect.adjusted(1, 1, -1, -1));
        painter->restore();
    }
};

class TrainingLab final : public QWidget {
public:
    explicit TrainingLab(QWidget *parent);
    void begin();

private:
    enum class Step { SelectCell, EnterDelta, Apply, Check, Undo, Complete };

    struct Change {
        int index;
        int previous;
        bool exercise;
    };

    void updateTaskFromInputs(bool deltaChanged = false);
    void showTask();
    bool atTarget() const;
    void setCue(QWidget *widget, bool active);
    void reveal(QWidget *widget);


    void applyDelta();
    void undo();
    void reset();
    void updateCell(int index);
    void updateReadout();
    void applyTheme();

    QTableWidget *m_table = nullptr;
    QSpinBox *m_delta = nullptr;
    QPushButton *m_apply = nullptr;
    QPushButton *m_undo = nullptr;
    QPushButton *m_reset = nullptr;
    QLabel *m_before = nullptr;
    QLabel *m_after = nullptr;
    QLabel *m_difference = nullptr;
    QLabel *m_location = nullptr;
    QLabel *m_preview = nullptr;
    QLabel *m_feedback = nullptr;
    QLabel *m_taskTitle = nullptr;
    QLabel *m_taskText = nullptr;
    QPushButton *m_taskToggle = nullptr;
    QPushButton *m_check = nullptr;
    Step m_step = Step::SelectCell;
    bool m_guided = false;
    std::array<int, kOriginal.size()> m_current = kOriginal;
    QVector<Change> m_changes;
};

TrainingLab::TrainingLab(QWidget *parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("trainingLab"));
    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(Theme::spaceS);

    auto *title = new QLabel(QStringLiteral("找格子，改数值，再撤销"), this);
    title->setFont(UI::uiFont(Theme::headerPt, QFont::DemiBold));
    layout->addWidget(title);
    layout->addWidget(UI::makeHelpLabel(QStringLiteral(
        "横轴 X 是转速（转/分），纵轴 Y 是负荷（%）。表中使用虚构的练习数据。"), this));

    auto *task = UI::makeCard(this);
    task->setObjectName(QStringLiteral("trainingLabTask"));
    auto *taskLayout = new QVBoxLayout(task);
    taskLayout->setContentsMargins(8, 6, 8, 6);
    taskLayout->setSpacing(Theme::spaceXS);
    auto *heading = new QHBoxLayout;
    m_taskTitle = new QLabel(task);
    m_taskTitle->setObjectName(QStringLiteral("trainingLabStep"));
    m_taskTitle->setFont(UI::uiFont(Theme::bodyPt, QFont::DemiBold));
    heading->addWidget(m_taskTitle, 1);
    m_taskToggle = UI::makeSecondaryButton(QString(), task);
    m_taskToggle->setObjectName(QStringLiteral("trainingLabToggle"));
    m_taskToggle->setAutoDefault(false);
    heading->addWidget(m_taskToggle);
    taskLayout->addLayout(heading);
    m_taskText = UI::makeHelpLabel(QString(), task);
    m_taskText->setObjectName(QStringLiteral("trainingLabInstructions"));
    taskLayout->addWidget(m_taskText);
    layout->addWidget(task);

    m_table = new QTableWidget(kTableSide, kTableSide, this);
    m_table->setObjectName(QStringLiteral("trainingMapTable"));
    m_table->setAccessibleName(QStringLiteral("练习标定表，横轴是转速，纵轴是示例负荷"));
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setItemDelegate(new TrainingCellDelegate(m_table));
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setSelectionBehavior(QAbstractItemView::SelectItems);
    m_table->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_table->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    m_table->verticalHeader()->setDefaultSectionSize(28);
    m_table->verticalHeader()->setMinimumWidth(48);
    m_table->horizontalHeader()->setFixedHeight(28);
    m_table->setFixedHeight(28 * (kTableSide + 1) + 2 * m_table->frameWidth());
    for (int index = 0; index < kTableSide; ++index) {
        m_table->setHorizontalHeaderItem(index, new QTableWidgetItem(QString::number(kSpeeds[index])));
        m_table->setVerticalHeaderItem(index, new QTableWidgetItem(QStringLiteral("%1%").arg(kLoads[index])));
    }
    for (int index = 0; index < int(kOriginal.size()); ++index) {
        auto *cell = new QTableWidgetItem;
        cell->setTextAlignment(Qt::AlignCenter);
        cell->setFont(UI::fixedFont(Theme::bodyPt));
        m_table->setItem(index / kTableSide, index % kTableSide, cell);
        updateCell(index);
    }
    layout->addWidget(m_table);

    auto *metrics = new QHBoxLayout;
    metrics->setSpacing(Theme::spaceS);
    const auto addMetric = [&](const QString &name, const QString &objectName) {
        auto *card = UI::makeCard(this);
        auto *body = new QVBoxLayout(card);
        body->setContentsMargins(8, 5, 8, 5);
        body->setSpacing(2);
        body->addWidget(UI::makeHelpLabel(name, card));
        auto *value = new QLabel(card);
        value->setObjectName(objectName);
        value->setAccessibleName(name);
        value->setFont(UI::fixedFont(Theme::titlePt));
        value->setTextFormat(Qt::PlainText);
        body->addWidget(value);
        metrics->addWidget(card, 1);
        return value;
    };
    m_before = addMetric(QStringLiteral("原版"), QStringLiteral("trainingValueBefore"));
    m_after = addMetric(QStringLiteral("当前"), QStringLiteral("trainingValueAfter"));
    m_difference = addMetric(QStringLiteral("差值"), QStringLiteral("trainingValueDifference"));
    layout->addLayout(metrics);

    m_check = UI::makeSecondaryButton(QStringLiteral("已核对 70 → 72，差值 +2"), this);
    m_check->setObjectName(QStringLiteral("trainingLabCheck"));
    m_check->setAutoDefault(false);
    layout->addWidget(m_check, 0, Qt::AlignLeft);

    m_location = UI::makeHelpLabel(QString(), this);
    m_location->setObjectName(QStringLiteral("trainingCellLocation"));
    layout->addWidget(m_location);

    auto *controls = new QHBoxLayout;
    controls->setSpacing(Theme::spaceS);
    m_delta = new QSpinBox(this);
    m_delta->setObjectName(QStringLiteral("trainingDelta"));
    m_delta->setRange(-99, 99);
    m_delta->setValue(0);
    m_delta->setFixedWidth(64);
    auto *deltaLabel = new QLabel(QStringLiteral("Δ 改变量"), this);
    deltaLabel->setBuddy(m_delta);
    m_delta->setAccessibleName(QStringLiteral("Δ 改变量"));
    UI::setFieldHelp(m_delta, QStringLiteral("Δ 表示加多少。填 2 是加 2，填 −2 是减 2，填 0 保持原值。"));
    controls->addWidget(deltaLabel);
    controls->addWidget(m_delta);

    m_apply = UI::makePrimaryButton(QStringLiteral("加到选中格"), this);
    m_apply->setProperty("trainingControl", "labApply");
    m_apply->setAccessibleDescription(QStringLiteral("把 Δ 加到当前格，只改练习表里的这一个数值。"));
    m_undo = UI::makeSecondaryButton(QStringLiteral("撤销"), this);
    m_undo->setObjectName(QStringLiteral("trainingUndo"));
    m_undo->setAccessibleDescription(QStringLiteral("回到上一次练习操作前的数值。"));
    m_reset = UI::makeSecondaryButton(QStringLiteral("恢复原样"), this);
    m_reset->setObjectName(QStringLiteral("trainingReset"));
    m_reset->setAccessibleDescription(QStringLiteral("把这张练习表里的所有格子恢复成原版。"));
    for (auto *button : {m_apply, m_undo, m_reset}) {
        button->setAutoDefault(false);
        controls->addWidget(button);
    }
    controls->addStretch();
    layout->addLayout(controls);

    m_preview = UI::makeHelpLabel(QString(), this);
    m_preview->setObjectName(QStringLiteral("trainingDeltaPreview"));
    layout->addWidget(m_preview);
    m_feedback = UI::makeHelpLabel(QStringLiteral("选中任意格子查看原版、当前值和差值。已改的格子会变色。"), this);
    m_feedback->setObjectName(QStringLiteral("trainingLabFeedback"));
    m_feedback->setMinimumHeight(Theme::spaceXL);
    layout->addWidget(m_feedback);

    connect(m_table, &QTableWidget::currentCellChanged, this, [this] {
        updateReadout();
        updateTaskFromInputs();
    });
    connect(m_delta, &QSpinBox::valueChanged, this, [this] {
        updateReadout();
        updateTaskFromInputs(true);
    });
    connect(m_taskToggle, &QPushButton::clicked, this, [this] {
        if (!m_guided || m_step == Step::Complete) {
            begin();
        } else {
            m_guided = false;
            showTask();
        }
    });
    connect(m_check, &QPushButton::clicked, this, [this] {
        if (m_guided && m_step == Step::Check && atTarget()) {
            m_step = Step::Undo;
            showTask();
            reveal(m_undo);
        }
    });
    connect(m_apply, &QPushButton::clicked, this, &TrainingLab::applyDelta);
    connect(m_undo, &QPushButton::clicked, this, &TrainingLab::undo);
    connect(m_reset, &QPushButton::clicked, this, &TrainingLab::reset);
    connect(&AppConfig::instance(), &AppConfig::colorsChanged, this, &TrainingLab::applyTheme);

    Theme::setLocalStyleSheet(this, QStringLiteral(
        "QLabel#trainingLabStep { color:${uiAccentInk}; }"
        "QSpinBox[trainingLabCue='true'], QPushButton[trainingLabCue='true'],"
        "QFrame[trainingLabCue='true'] { border:2px solid ${uiAccentInk}; }"));
    m_table->setCurrentCell(0, 0);
    applyTheme();
    updateReadout();
    showTask();
}

void TrainingLab::begin()
{
    if (m_step == Step::Complete) {
        m_step = Step::SelectCell;
        m_delta->setValue(0);
        m_table->setCurrentCell(0, 0);
    }
    m_guided = true;
    updateTaskFromInputs(true);
    QWidget *target = m_table;
    if (m_step == Step::EnterDelta)
        target = m_delta;
    else if (m_step == Step::Apply)
        target = m_apply;
    else if (m_step == Step::Check && atTarget())
        target = m_check;
    else if (m_step == Step::Undo)
        target = m_undo;
    target->setFocus(Qt::OtherFocusReason);
    reveal(target);
}

bool TrainingLab::atTarget() const
{
    return m_table->currentRow() == kTargetRow && m_table->currentColumn() == kTargetColumn;
}

void TrainingLab::setCue(QWidget *widget, bool active)
{
    if (widget->property("trainingLabCue").toBool() == active)
        return;
    widget->setProperty("trainingLabCue", active);
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

void TrainingLab::reveal(QWidget *widget)
{
    for (auto *parent = parentWidget(); parent; parent = parent->parentWidget()) {
        if (auto *scroll = qobject_cast<QScrollArea *>(parent)) {
            scroll->ensureWidgetVisible(widget, 8, 8);
            break;
        }
    }
}

void TrainingLab::updateTaskFromInputs(bool deltaChanged)
{
    const Step previous = m_step;
    if (m_guided && m_step <= Step::Apply) {
        if (!atTarget() || m_current[kTarget] != kOriginal[kTarget]) {
            m_step = Step::SelectCell;
        } else if (m_step == Step::SelectCell) {
            m_step = Step::EnterDelta;
            m_delta->setValue(0);
        } else if (deltaChanged) {
            m_step = (m_delta->value() == kExerciseDelta) ? Step::Apply : Step::EnterDelta;
        }
    }
    showTask();
    if (previous != m_step && m_step == Step::EnterDelta)
        reveal(m_delta);
    else if (previous != m_step && m_step == Step::Apply)
        reveal(m_apply);
}

void TrainingLab::showTask()
{
    static const std::array<QString, 5> titles = {
        QStringLiteral("找到目标格"), QStringLiteral("输入改变量"),
        QStringLiteral("加到选中格"), QStringLiteral("核对变化"), QStringLiteral("撤销这次改动")
    };
    static const std::array<QString, 5> prompts = {
        QStringLiteral("点击标出的格子。它在 1500 转/分这一列和 40% 负荷这一行的交叉处。原值是 70。"),
        QStringLiteral("在标出的 Δ 输入框填 2。输入框只记录要加多少，此时格子仍是 70。"),
        QStringLiteral("确认预览显示 70 + 2 = 72，再点标出的「加到选中格」。"),
        QStringLiteral("看标出的三个读数。原版 70、当前 72、差值 +2 都对上后，再点「已核对」。"),
        QStringLiteral("点标出的「撤销」。验收时当前值应回到 70，差值回到 0。")
    };

    const bool done = m_guided && m_step == Step::Complete;
    const bool active = m_guided && !done;
    m_taskToggle->setText(active ? QStringLiteral("暂停跟练")
                                : (done ? QStringLiteral("再练一次") : QStringLiteral("开始跟练")));
    if (active) {
        const int index = int(m_step);
        m_taskTitle->setText(QStringLiteral("%1 / 5  %2").arg(index + 1).arg(titles[index]));
        if (m_step == Step::SelectCell && m_current[kTarget] != kOriginal[kTarget]) {
            m_taskText->setText(QStringLiteral("目标格当前不是 70。先点「恢复原样」，再选 1500 转/分、40% 负荷的格子。"));
        } else if (m_step == Step::Check && !atTarget()) {
            m_taskText->setText(QStringLiteral("请先回到标出的格子，再核对原版、当前值和差值。"));
        } else if (m_step == Step::Undo && !m_changes.isEmpty() && !m_changes.back().exercise) {
            m_taskText->setText(QStringLiteral("这之后还有其他练习改动。按顺序撤销，直到目标格回到 70。"));
        } else {
            m_taskText->setText(prompts[index]);
        }
    } else {
        m_taskTitle->setText(done ? QStringLiteral("跟练完成") : QStringLiteral("逐步跟练"));
        m_taskText->setText(done ? QStringLiteral("已确认 70 → 72 → 70，当前值回到 70，差值是 0。")
                                : QStringLiteral("点「开始跟练」，按提示找到格子、加 2、核对差值，再撤销。也可以自由练习。"));
    }
    const bool confirm = active && m_step == Step::Check;
    m_check->setVisible(confirm);
    m_check->setEnabled(atTarget() && m_current[kTarget] == kOriginal[kTarget] + kExerciseDelta);
    setCue(m_delta, active && m_step == Step::EnterDelta);
    setCue(m_apply, active && m_step == Step::Apply);
    setCue(m_undo, active && m_step == Step::Undo);
    setCue(m_reset, active && m_step == Step::SelectCell && m_current[kTarget] != kOriginal[kTarget]);
    setCue(m_check, confirm && atTarget());
    for (auto *value : {m_before, m_after, m_difference})
        setCue(value->parentWidget(), confirm && atTarget());
    updateCell(kTarget);
}

void TrainingLab::updateCell(int index)
{
    const int row = index / kTableSide;
    const int column = index % kTableSide;
    auto *cell = m_table->item(row, column);
    const int original = kOriginal[index];
    const int current = m_current[index];
    cell->setText(QString::number(current));
    cell->setToolTip(QStringLiteral("%1 转/分 · %2% 负荷\n原版 %3 · 当前 %4 · 差值 %5")
                         .arg(kSpeeds[column]).arg(kLoads[row]).arg(original).arg(current)
                         .arg(signedValue(current - original)));
    const bool target = m_guided && index == kTarget
        && (m_step == Step::SelectCell || (m_step == Step::Check && !atTarget()));
    QColor tint = AppConfig::instance().colors.uiAccent;
    tint.setAlpha(target ? 118 : 52);
    cell->setBackground(!target && current == original ? QBrush{} : QBrush(tint));
    cell->setData(kCueRole, target);
    cell->setData(Qt::AccessibleDescriptionRole,
                  target ? QStringLiteral("跟练目标格，1500 转/分和 40% 负荷") : QString());
}

void TrainingLab::updateReadout()
{
    const int row = m_table->currentRow();
    const int column = m_table->currentColumn();
    if (row < 0 || column < 0)
        return;

    const int index = row * kTableSide + column;
    const int original = kOriginal[index];
    const int current = m_current[index];
    const int difference = current - original;
    m_before->setText(QString::number(original));
    m_after->setText(QString::number(current));
    m_difference->setText(signedValue(difference));

    const QString offset = QStringLiteral("0x%1")
        .arg(QString::number(kFirstOffset + index * kBytesPerCell, 16)
                 .toUpper().rightJustified(4, QLatin1Char('0')));
    m_location->setText(QStringLiteral(
        "%1 转/分 · %2% 负荷 · 示例文件偏移 %3\n"
        "原始值（raw）%4 × 1 + 0 = 换算值 %4（练习单位）。\n"
        "每格占 2 字节，从示例地址 0x0100 按行向右数。")
        .arg(kSpeeds[column]).arg(kLoads[row]).arg(offset).arg(current));

    const int delta = m_delta->value();
    const int next = current + delta;
    const bool valid = next >= 0 && next <= kMaxRaw;
    if (delta == 0) {
        m_preview->setText(QStringLiteral("本次改变量为 0。输入 2，试着给选中格加 2。"));
    } else if (valid) {
        m_preview->setText(QStringLiteral("下次应用预览  %1 %2 %3 = %4")
                               .arg(current)
                               .arg(delta > 0 ? QStringLiteral("+") : QStringLiteral("−"))
                               .arg(qAbs(delta)).arg(next));
    } else {
        m_preview->setText(QStringLiteral("结果超出本练习格可存的范围（0 至 65535）。请换一个改变量。"));
    }
    m_apply->setEnabled(delta != 0 && valid);
    m_undo->setEnabled(!m_changes.isEmpty());
    m_reset->setEnabled(!m_changes.isEmpty());
}

void TrainingLab::applyDelta()
{
    if (!m_apply->isEnabled())
        return;

    const int index = m_table->currentRow() * kTableSide + m_table->currentColumn();
    const int original = m_current[index];
    const bool exercise = m_guided && m_step == Step::Apply && index == kTarget
        && original == kOriginal[kTarget] && m_delta->value() == kExerciseDelta;
    m_changes.append({index, original, exercise});
    m_current[index] += m_delta->value();
    if (exercise)
        m_step = Step::Check;
    else if (index == kTarget && m_step != Step::Complete)
        m_step = Step::SelectCell;
    updateCell(index);
    updateReadout();
    showTask();
    m_feedback->setText(QStringLiteral("这个格子已从 %1 改为 %2。点「撤销」可退回到 %1。")
                            .arg(original).arg(m_current[index]));
    if (exercise)
        reveal(m_check);
}

void TrainingLab::undo()
{
    if (m_changes.isEmpty())
        return;

    const Change change = m_changes.takeLast();
    m_current[change.index] = change.previous;
    if (change.exercise)
        m_step = m_guided && m_step == Step::Undo ? Step::Complete : Step::SelectCell;
    updateCell(change.index);
    m_table->setCurrentCell(change.index / kTableSide, change.index % kTableSide);
    updateReadout();
    updateTaskFromInputs();
    m_feedback->setText(QStringLiteral("已撤销上一步。选中格回到 %1。").arg(change.previous));
    if (m_step == Step::Complete)
        reveal(m_taskTitle);
}

void TrainingLab::reset()
{
    m_current = kOriginal;
    m_changes.clear();
    m_step = Step::SelectCell;
    for (int index = 0; index < int(kOriginal.size()); ++index)
        updateCell(index);
    m_delta->setValue(0);
    updateReadout();
    updateTaskFromInputs();
    m_feedback->setText(QStringLiteral("所有格子已恢复到原版。可以重新练习。"));
}

void TrainingLab::applyTheme()
{
    const auto &colors = AppConfig::instance().colors;
    const QColor fill = colors.uiBg.lightness() > 128 ? colors.uiAccent : colors.uiAccent.lighter(148);
    m_apply->setIcon(UI::icon(UI::Glyph::Plus, Theme::contrastingText(fill), 15));
    m_undo->setIcon(UI::icon(UI::Glyph::Undo, 15));
    m_reset->setIcon(UI::icon(UI::Glyph::Refresh, 15));
    for (int index = 0; index < int(kOriginal.size()); ++index)
        updateCell(index);
}

} // namespace

QWidget *createTrainingLab(QWidget *parent)
{
    return new TrainingLab(parent);
}

void beginTrainingLab(QWidget *lab)
{
    if (auto *exercise = dynamic_cast<TrainingLab *>(lab))
        exercise->begin();
}
