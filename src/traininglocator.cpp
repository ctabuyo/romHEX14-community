/*
 * This file is part of romHEX14.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "traininglocator.h"

#include "uiwidgets.h"

#include <QComboBox>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QStringList>
#include <QTableWidget>
#include <QVBoxLayout>
#include <algorithm>

namespace {

using namespace Qt::StringLiterals;

struct Role {
    QString label;
    QStringList terms;
};

struct Goal {
    QString label;
    QString steps;
    QVector<Role> roles;
};

const QVector<Goal> &goals()
{
    static const QVector<Goal> entries {
        {u"想看增压调哪里"_s,
         u"1. 先打开增压目标，核对横纵轴、压力单位和绝对压或表压的定义。\n"
         u"2. 再看增压限制以及废气旁通阀。前者约束允许范围，后者属于执行控制。\n"
         u"3. 在同一工况的日志里对照目标增压和实测增压，并检查进气温度与保护状态。"_s,
         {{u"增压目标"_s, {u"boost request"_s, u"boost target"_s, u"boost pressure target"_s,
                           u"target boost pressure"_s, u"增压目标"_s, u"目标增压"_s, u"增压压力目标"_s}},
          {u"增压限制"_s, {u"boost limiter"_s, u"boost limit"_s, u"maximum boost pressure"_s,
                           u"增压压力上限"_s, u"增压限制"_s}},
          {u"废气旁通阀"_s, {u"wastegate request"_s, u"wastegate turbo control"_s, u"wastegate duty cycle"_s,
                             u"废气旁通阀"_s, u"废气旁通控制"_s}}}},
        {u"想看踏板响应和扭矩"_s,
         u"1. 先打开踏板请求，沿踏板位置和转速查一个工况，记下表内数值的单位。\n"
         u"2. 再看扭矩目标和限制，核对它们属于发动机还是变速箱，以及什么时候生效。\n"
         u"3. 在同一工况的日志里对照踏板位置、请求扭矩、实际扭矩和扭矩干预状态。"_s,
         {{u"踏板请求"_s, {u"driver wish pedal"_s, u"driver wish pedal position"_s,
                           u"driver torque request"_s, u"pedal torque request"_s, u"踏板请求"_s, u"踏板扭矩请求"_s}},
          {u"扭矩目标"_s, {u"torque target"_s, u"requested torque"_s, u"torque request"_s, u"扭矩目标"_s, u"请求扭矩"_s}},
          {u"扭矩限制"_s, {u"torque max"_s, u"torque limiter"_s, u"maximum torque"_s, u"扭矩上限"_s, u"扭矩限制"_s}}}},
        {u"想看空燃比和供油"_s,
         u"1. 先打开空燃比目标，认清显示的是 λ 还是 AFR，再确认燃油类型及工况轴。\n"
         u"2. 核对供油相关的油轨压力目标与喷油量或持续时间。打开原版查看同一工况。\n"
         u"3. 在日志里对照目标与实测 λ、供油压力和温度，确认相同单位后再比较。"_s,
         {{u"空燃比目标"_s, {u"lambda target"_s, u"target lambda"_s, u"lambda air fuel target"_s,
                             u"air fuel ratio target"_s, u"afr target"_s, u"空燃比目标"_s, u"目标空燃比"_s, u"目标λ"_s}},
          {u"油轨压力目标"_s, {u"rail pressure request"_s, u"rail pressure target"_s, u"fuel pressure target"_s,
                               u"目标油轨压力"_s, u"油轨压力目标"_s}},
          {u"喷油量或时间"_s, {u"injection quantity"_s, u"injection duration"_s, u"injection duration example"_s,
                               u"喷油量"_s, u"喷油持续时间"_s}}}},
        {u"想看点火提前和修正"_s,
         u"1. 先找基础点火角，选定转速和负荷，核对角度单位、基准和正负方向。\n"
         u"2. 再识别温度修正和爆震修正，把它们与基础点火角分开记录。\n"
         u"3. 在同一工况的日志里检查实际点火角、修正量、温度与爆震相关通道。"_s,
         {{u"基础点火角"_s, {u"ignition advance"_s, u"ignition spark angle example"_s, u"base ignition timing"_s,
                             u"base spark advance"_s, u"基础点火"_s, u"点火提前角"_s}},
          {u"点火或爆震修正"_s, {u"knock correction"_s, u"ignition temperature correction"_s,
                                 u"spark temperature correction"_s, u"爆震修正"_s, u"点火温度修正"_s}}}},
        {u"想看怠速目标"_s,
         u"1. 找到怠速目标转速，核对温度、挡位和空调负载对应的行列。\n"
         u"2. 查看原版同一工况，区分冷启动、热机与负载补偿。\n"
         u"3. 在日志里同时记录目标怠速、实际转速、温度与负载，查看偏差发生在哪个阶段。"_s,
         {{u"怠速目标转速"_s, {u"idle speed request"_s, u"idle speed target"_s, u"target idle speed"_s,
                               u"怠速目标"_s, u"目标怠速"_s}},
          {u"怠速负载补偿"_s, {u"idle load compensation"_s, u"idle speed load correction"_s,
                               u"怠速负载补偿"_s, u"怠速负荷修正"_s}}}},
        {u"想看温度修正与保护"_s,
         u"1. 先区分温度读数、随温度变化的修正，以及达到条件后的保护。\n"
         u"2. 查看原版定义确认温度轴、单位和触发条件。\n"
         u"3. 在日志中对照温度与请求、实际值和已采集的保护状态。"_s,
         {{u"温度保护"_s, {u"thermal protection"_s, u"temperature protection"_s,
                           u"温度保护"_s, u"热保护"_s}},
          {u"温度修正"_s, {u"temperature correction"_s, u"temperature compensation"_s,
                           u"温度补偿"_s, u"温度修正"_s}}}},
    };
    return entries;
}

QString normalize(QString value)
{
    static const QRegularExpression boundaries(u"[^\\p{L}\\p{N}]+"_s);
    return value.toCaseFolded().replace(boundaries, u" "_s).simplified();
}

int matchMetadata(const QString &name, const QString &id, const QString &description,
                  const Role &role)
{
    int strength = 0;
    for (const QString &term : role.terms) {
        if (name == term || id == term)
            return 2;
        // Chinese descriptions commonly omit word separators. For ASCII
        // terms, require whole words so an incidental substring cannot match.
        const bool wideTerm = term.front().unicode() > 127;
        if (wideTerm ? description.contains(term)
                     : (u" "_s + description + u" "_s).contains(u" "_s + term + u" "_s)) {
            strength = 1;
        }
    }
    return strength;
}

QString displayName(const MapInfo &map)
{
    if (!map.name.trimmed().isEmpty())
        return map.name;
    if (!map.id.trimmed().isEmpty())
        return map.id;
    return u"无名称"_s;
}

QString fileAddress(quint64 offset)
{
    return u"0x"_s + QString::number(offset, 16).toUpper();
}

} // namespace

QStringList TrainingLocator::searchAliases(const MapInfo &map)
{
    const QString name = normalize(map.name);
    const QString id = normalize(map.id);
    const QString description = normalize(map.description);
    QStringList aliases;
    for (const auto &goal : goals()) {
        for (const auto &role : goal.roles) {
            if (matchMetadata(name, id, description, role)) {
                aliases.append(role.label);
                aliases.append(role.terms);
            }
        }
    }
    aliases.removeDuplicates();
    return aliases;
}

TrainingLocator::TrainingLocator(const QVector<MapInfo> &maps, QWidget *parent)
    : QDialog(parent), m_maps(maps)
{
    setWindowTitle(u"调哪里 · 标定图定位"_s);
    setObjectName(u"trainingLocator"_s);
    setMinimumSize(660, 480);
    resize(770, 560);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(Theme::spaceL, Theme::spaceL, Theme::spaceL, Theme::spaceL);
    layout->setSpacing(Theme::spaceM);
    layout->addWidget(UI::makeDialogIntro(u"调哪里"_s,
        u"选择你想了解的系统，按顺序查看当前文件里可能相关的标定图。"_s, this));

    auto *goal = new QComboBox(this);
    goal->setObjectName(u"trainingLocatorGoal"_s);
    goal->setAccessibleName(u"选择标定目标"_s);
    for (const Goal &entry : goals())
        goal->addItem(entry.label);
    layout->addWidget(UI::makeFormField(u"我想了解"_s, goal, {}, false, this));

    auto *route = UI::makeCard(this);
    auto *routeLayout = new QVBoxLayout(route);
    routeLayout->setContentsMargins(Theme::spaceM, Theme::spaceS, Theme::spaceM, Theme::spaceS);
    routeLayout->setSpacing(Theme::spaceXS);
    routeLayout->addWidget(UI::makeSectionHeader(u"先看什么，再核对什么"_s, route));
    m_steps = UI::makeHelpLabel({}, route);
    m_steps->setObjectName(u"trainingLocatorSteps"_s);
    routeLayout->addWidget(m_steps);
    layout->addWidget(route);

    m_candidates = UI::makeSectionHeader({}, this);
    m_candidates->setObjectName(u"trainingLocatorStatus"_s);
    layout->addWidget(m_candidates);
    m_unmatched = UI::makeHelpLabel({}, this);
    m_unmatched->setObjectName(u"trainingLocatorUnmatched"_s);
    layout->addWidget(m_unmatched);

    m_table = new QTableWidget(0, 3, this);
    m_table->setObjectName(u"trainingLocatorResults"_s);
    m_table->setAccessibleName(u"当前项目匹配的标定图"_s);
    m_table->setHorizontalHeaderLabels({u"检查顺序与作用"_s, u"项目标定图"_s, u"数值起始偏移"_s});
    m_table->horizontalHeaderItem(2)->setToolTip(u"第一个标定值在 ROM 文件里的位置。内联轴数据占用的字节不计入数值范围。"_s);
    m_table->setSelectionMode(QAbstractItemView::SingleSelection);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setShowGrid(false);
    m_table->verticalHeader()->hide();
    auto *header = m_table->horizontalHeader();
    header->setSectionResizeMode(0, QHeaderView::Fixed);
    header->setSectionResizeMode(1, QHeaderView::Stretch);
    header->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 146);
    m_table->setColumnWidth(2, 112);
    m_table->setMinimumHeight(94);
    layout->addWidget(m_table, 1);

    m_details = UI::makeHelpLabel({}, this);
    m_details->setObjectName(u"trainingLocatorDetails"_s);
    m_details->setTextFormat(Qt::PlainText);
    m_details->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(m_details);

    auto *footer = new QHBoxLayout;
    footer->addStretch();
    auto *cancel = UI::makeSecondaryButton(u"关闭"_s, this);
    cancel->setAutoDefault(false);
    footer->addWidget(cancel);
    m_open = UI::makePrimaryButton(u"打开选中图并跟练"_s, this);
    m_open->setProperty("trainingLocatorAction", true);
    m_open->setAutoDefault(false);
    footer->addWidget(m_open);
    layout->addLayout(footer);

    connect(goal, &QComboBox::currentIndexChanged, this, &TrainingLocator::showGoal);
    connect(m_table, &QTableWidget::currentCellChanged, this, &TrainingLocator::updateSelection);
    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    const auto openSelected = [this] {
        if (selectedMap())
            accept();
    };
    connect(m_open, &QPushButton::clicked, this, openSelected);
    connect(m_table, &QTableWidget::cellDoubleClicked, this, openSelected);
    showGoal(goal->currentIndex());
}

std::optional<MapInfo> TrainingLocator::selectedMap() const
{
    if (const auto *item = m_table->item(m_table->currentRow(), 0)) {
        bool valid = false;
        const int index = item->data(Qt::UserRole).toInt(&valid);
        if (valid && index >= 0 && index < m_maps.size())
            return m_maps.at(index);
    }
    return std::nullopt;
}

void TrainingLocator::selectGoal(int index)
{
    if (auto *goal = findChild<QComboBox *>(QStringLiteral("trainingLocatorGoal")))
        goal->setCurrentIndex(index);
}

void TrainingLocator::showGoal(int index)
{
    if (index < 0 || index >= goals().size())
        return;
    const Goal &goal = goals().at(index);
    m_steps->setText(goal.steps);

    struct Candidate {
        int index;
        int role;
        int evidence;
    };
    QVector<Candidate> candidates;
    for (int i = 0; i < m_maps.size(); ++i) {
        const auto &map = m_maps.at(i);
        const QString name = normalize(map.name);
        const QString id = normalize(map.id);
        const QString description = normalize(map.description);
        Candidate best {i, 0, 0};
        for (int role = 0; role < goal.roles.size(); ++role) {
            const int evidence = matchMetadata(name, id, description, goal.roles.at(role));
            if (evidence > best.evidence)
                best = {i, role, evidence};
        }
        if (best.evidence)
            candidates.append(best);
    }
    std::stable_sort(candidates.begin(), candidates.end(), [](const Candidate &a, const Candidate &b) {
        return a.role == b.role ? a.evidence > b.evidence : a.role < b.role;
    });

    m_candidates->setText(candidates.isEmpty() ? u"没有足够明确的匹配"_s
        : u"%1 张候选图"_s.arg(candidates.size()));
    QStringList unmatched;
    for (int role = 0; role < goal.roles.size(); ++role) {
        if (std::none_of(candidates.cbegin(), candidates.cend(), [role](const Candidate &item) { return item.role == role; }))
            unmatched.append(goal.roles.at(role).label);
    }
    m_unmatched->setText(unmatched.isEmpty() ? u"打开前先核对定义和单位。"_s
        : u"暂未匹配到：%1。请核对定义是否齐全。"_s.arg(unmatched.join(u"、"_s)));
    m_table->setRowCount(0);
    m_table->setRowCount(candidates.size());
    for (int row = 0; row < candidates.size(); ++row) {
        const Candidate &candidate = candidates.at(row);
        const MapInfo &map = m_maps.at(candidate.index);
        const QString role = u"%1  %2"_s.arg(candidate.role + 1).arg(goal.roles.at(candidate.role).label);
        auto *roleItem = new QTableWidgetItem(role);
        roleItem->setData(Qt::UserRole, candidate.index);
        roleItem->setData(Qt::UserRole + 1, candidate.evidence);
        m_table->setItem(row, 0, roleItem);
        auto *nameItem = new QTableWidgetItem(displayName(map));
        nameItem->setToolTip(u"<span>%1<br/>%2</span>"_s.arg(
            nameItem->text().toHtmlEscaped(), map.description.toHtmlEscaped()));
        m_table->setItem(row, 1, nameItem);
        const auto start = fileAddress(quint64(map.address) + map.mapDataOffset);
        auto *addressItem = new QTableWidgetItem(start);
        if (map.mapDataOffset > 0)
            addressItem->setToolTip(u"定义记录起点 %1，标定值从 %2 开始。"_s.arg(fileAddress(map.address), start));
        m_table->setItem(row, 2, addressItem);
    }
    if (!candidates.isEmpty())
        m_table->setCurrentCell(0, 1);
    updateSelection();
}

void TrainingLocator::updateSelection()
{
    const auto map = selectedMap();
    m_open->setEnabled(map.has_value());
    if (!map) {
        m_details->setText(u"匹配依据是图名、技术标识和导入说明。这个文件可能缺少对应定义，单凭字节或偏移无法判断该调哪里。"_s);
        return;
    }

    const auto describeAxis = [](const AxisInfo &axis) {
        QString name = axis.inputName.trimmed();
        const QString unit = axis.scaling.unit.trimmed();
        if (name == u"NO_INPUT_QUANTITY"_s) name.clear();
        else if (name.compare(u"RPM"_s, Qt::CaseInsensitive) == 0) name = u"RPM（发动机转速）"_s;
        else if (name.compare(u"LOAD"_s, Qt::CaseInsensitive) == 0) name = u"LOAD（发动机负荷）"_s;
        if (name.isEmpty())
            return unit.isEmpty() ? u"未标注"_s : unit;
        return unit.isEmpty() ? name : u"%1 [%2]"_s.arg(name, unit);
    };
    const QString unit = map->scaling.unit.trimmed();
    QString description = map->description.simplified();
    if (description.size() > 160)
        description = description.left(160) + u"…"_s;
    const QString notes = description.isEmpty() ? u"项目未提供描述。"_s : description;
    const auto *role = m_table->item(m_table->currentRow(), 0);
    const QString evidence = role && role->data(Qt::UserRole + 1).toInt() == 2
        ? u"匹配了图名或技术标识"_s : u"导入说明包含关键词"_s;
    m_details->setText(u"%1 · %2\nX 轴 %3　Y 轴 %4　数值单位 %5"_s.arg(
        evidence, notes, describeAxis(map->xAxis), describeAxis(map->yAxis),
        unit.isEmpty() ? u"未标注"_s : unit));
}
