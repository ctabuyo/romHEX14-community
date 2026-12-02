<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN" sourcelanguage="en">
<context>
    <name>A2LImportDialog</name>
    <message>
        <source>%1 of %2 map addresses are within the ROM. Compare these example offsets before continuing.
%3</source>
        <translation>%2 项定义中，%1 项的地址落在 ROM 内。请先对照下面的文件偏移。
%3</translation>
    </message>
    <message>
        <source>%1 · inferred from A2L</source>
        <translation>%1 · 从 A2L 推测</translation>
    </message>
    <message>
        <source>%1: ECU %2 → %3</source>
        <translation>%1：ECU 地址 %2 → 文件偏移 %3</translation>
    </message>
    <message>
        <source>0x%1 · current project (unverified)</source>
        <translation>0x%1 · 当前项目记录，尚未验证</translation>
    </message>
    <message>
        <source>A2L base address</source>
        <translation>A2L 基址</translation>
    </message>
    <message>
        <source>Base in hexadecimal, e.g. 0x80040000</source>
        <translation>输入十六进制基址，例如 0x80040000</translation>
    </message>
    <message>
        <source>Confirm A2L address mapping</source>
        <translation>确认 A2L 的地址换算方式</translation>
    </message>
    <message>
        <source>Enter a base manually…</source>
        <translation>手动输入基址…</translation>
    </message>
    <message>
        <source>Enter a valid 32-bit hexadecimal base address.</source>
        <translation>请输入有效的 32 位十六进制基址。</translation>
    </message>
    <message>
        <source>I checked the file offsets against the matching definition or reader information.</source>
        <translation>我已根据匹配的定义或读写工具资料核对文件偏移。</translation>
    </message>
    <message>
        <source>The base comes from the original Intel HEX or S-record file and matches this project's baseline. Select the definitions to preview.</source>
        <translation>基址来自原始 Intel HEX 或 S-record 文件，已根据项目的原始快照核对。请选择要预览的定义。</translation>
    </message>
    <message>
        <source>The file's address base could not be verified from an unchanged Intel HEX or S-record source. Two bases can place maps inside the file but point to different data.</source>
        <translation>目前无法从已验证的原始 Intel HEX 或 S-record 文件确认基址。不同基址可能指向文件内不同的数据，请先核对。</translation>
    </message>
    <message>
        <source>Use this base</source>
        <translation>使用这个基址</translation>
    </message>
    <message>
        <source>outside the ROM</source>
        <translation>超出 ROM 范围</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="30"/>
        <source>Import A2L – Select Maps</source>
        <translation>导入 A2L · 选择标定图</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="39"/>
        <source>&lt;b&gt;%1&lt;/b&gt; characteristics found.  Base address: &lt;b&gt;0x%2&lt;/b&gt;.  Check the groups or individual maps you want to import.</source>
        <translation>找到 &lt;b&gt;%1&lt;/b&gt; 个特性。基础地址：&lt;b&gt;0x%2&lt;/b&gt;。勾选您要导入的组或单个地图。</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="49"/>
        <source>Filter:</source>
        <translation>筛选：</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="51"/>
        <source>Type to filter by name or description…</source>
        <translation>输入名称或描述进行筛选…</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="58"/>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="58"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="58"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="58"/>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="58"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="80"/>
        <source>Select All</source>
        <translation>全选</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="81"/>
        <source>Select None</source>
        <translation>全不选</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="82"/>
        <source>Invert</source>
        <translation>反选</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="97"/>
        <source>Import Selected</source>
        <translation>导入所选</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="181"/>
        <source>All Maps  (%1)</source>
        <translation>全部标定图（%1）</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="182"/>
        <source>(Ungrouped)  (%1)</source>
        <translation>未分组（%1）</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="437"/>
        <source>%1 of %2 selected</source>
        <translation>已选 %1 / %2</translation>
    </message>
    <message>
        <location filename="../src/a2limportdialog.cpp" line="439"/>
        <source>Import Selected (%1)</source>
        <translation>导入所选 (%1)</translation>
    </message>
    <message>
        <source>A2L describes calibration maps. The base address helps RX14 match description-file addresses to the ROM.</source>
        <translation>A2L 描述标定图。RX14 用基地址将描述文件中的地址对应到 ROM。</translation>
    </message>
    <message>
        <source>Select every map that is unchecked and clear every map that is checked.</source>
        <translation>勾选原先未勾选的标定图，同时取消原先已勾选的标定图。</translation>
    </message>
    <message>
        <source>%1 maps found · base address 0x%2</source>
        <translation>找到 %1 张标定图 · 基地址 0x%2</translation>
    </message>
    <message>
        <source>Check the groups or individual calibration maps you want to import.</source>
        <translation>勾选要导入的分组或单张标定图。</translation>
    </message>
    <message>
        <source>Table</source>
        <translation>表格</translation>
    </message>
    <message>
        <source>Curve</source>
        <translation>曲线</translation>
    </message>
    <message>
        <source>Single value</source>
        <translation>单值</translation>
    </message>
    <message>
        <source>Value block</source>
        <translation>数值块</translation>
    </message>
</context>
<context>
    <name>AIAssistant</name>
    <message>
        <location filename="../src/aiassistant.cpp" line="1476"/>
        <source>Error: </source>
        <translation>错误：</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1530"/>
        <source>Ask</source>
        <translation>询问</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1531"/>
        <source>Permission: Ask before each change
Click to cycle → Auto</source>
        <translation>权限:每次修改前询问
点击切换 → 自动</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1536"/>
        <source>Auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1537"/>
        <source>Permission: Auto-accept edits
Click to cycle → Plan</source>
        <translation>权限:自动接受修改
点击切换 → 仅计划</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1542"/>
        <source>Plan</source>
        <translation>计划</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1543"/>
        <source>Permission: Plan only — no changes will be applied
Click to cycle → Ask</source>
        <translation>权限:仅计划 — 不会应用任何更改
点击切换 → 询问</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3574"/>
        <source>AI Provider Settings</source>
        <translation>AI 服务提供商设置</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3618"/>
        <source>Provider:</source>
        <translation>提供商：</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3624"/>
        <source>API Key:</source>
        <translation>API 密钥：</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3629"/>
        <source>Model:</source>
        <translation>模型:</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3635"/>
        <source>Base URL:</source>
        <translation>基础 URL：</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1183"/>
        <location filename="../src/aiassistant.cpp" line="1892"/>
        <source>More actions</source>
        <translation>更多操作</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1199"/>
        <location filename="../src/aiassistant.cpp" line="1893"/>
        <source>API key &amp; provider…</source>
        <translation>API 密钥与服务商…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1200"/>
        <location filename="../src/aiassistant.cpp" line="1894"/>
        <source>Tuning logbook &amp; dyno history…</source>
        <translation>调校日志与测功机记录…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1201"/>
        <location filename="../src/aiassistant.cpp" line="1895"/>
        <source>Verbose mode</source>
        <translation>详细模式</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1153"/>
        <source>AI Assistant</source>
        <translation type="unfinished">AI 助手</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1204"/>
        <location filename="../src/aiassistant.cpp" line="1896"/>
        <source>Clear conversation</source>
        <translation>清除对话</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1222"/>
        <source>No API key configured. Set one to start using the AI assistant.</source>
        <translation>尚未配置 API 密钥。设置密钥后即可使用 AI 助手。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1226"/>
        <source>Set API key</source>
        <translation>设置密钥</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1314"/>
        <location filename="../src/aiassistant.cpp" line="1891"/>
        <source>Ask about this ECU…  (Ctrl+Enter to send)</source>
        <translation>询问此 ECU…（Ctrl+Enter 发送）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1334"/>
        <source>Send  (Ctrl+Enter)</source>
        <translation>发送（Ctrl+Enter）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1339"/>
        <source>Stop</source>
        <translation>停止</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1624"/>
        <source>Tuning Logbook</source>
        <translation>调校日志</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1657"/>
        <source>No tuning log entries yet.
The AI logs notes here automatically when you ask it to use append_tuning_note.</source>
        <translation>暂无调校日志条目。
当你让 AI 使用 append_tuning_note 时,它会自动在此记录备注。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1664"/>
        <source>Time</source>
        <translation>时间</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1664"/>
        <source>Category</source>
        <translation>类别</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1664"/>
        <source>Map</source>
        <translation>图表</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1664"/>
        <source>Message</source>
        <translation>信息</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1693"/>
        <source>📝 Tuning Log (%1)</source>
        <translation>📝 调校日志 (%1)</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1703"/>
        <source>No dyno runs logged yet.
Ask the AI to log a dyno result after a power run.</source>
        <translation>暂无测功机记录。
动力测试后可让 AI 记录结果。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>Run</source>
        <translation>运行</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>Date</source>
        <translation>日期</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>Power</source>
        <translation>功率</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>Torque</source>
        <translation>扭矩</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>RPM</source>
        <translation>转速</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1730"/>
        <source>Notes</source>
        <translation>备注</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1753"/>
        <source>Best run</source>
        <translation>最佳记录</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1762"/>
        <source>🏁 Dyno Log (%1)</source>
        <translation>🏁 测功机记录 (%1)</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1773"/>
        <source>Keyword</source>
        <translation>关键字</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1773"/>
        <source>Action</source>
        <translation>动作</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1773"/>
        <source>Patterns</source>
        <translation>模式</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1782"/>
        <source>User Recipes (from recipes.json)</source>
        <translation>用户配方 (来自 recipes.json)</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1793"/>
        <source>Built-in Recipes</source>
        <translation>内置配方</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1807"/>
        <source>💡 Add custom recipes at &lt;code&gt;~/.romHEX14/recipes.json&lt;/code&gt; — they take priority over built-ins.</source>
        <translation>💡 可在 &lt;code&gt;~/.romHEX14/recipes.json&lt;/code&gt; 添加自定义配方 — 优先级高于内置配方。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1813"/>
        <source>⚡ Recipes (%1 user + %2 built-in)</source>
        <translation>⚡ 配方 (%1 用户 + %2 内置)</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1822"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1866"/>
        <source> (Current)</source>
        <translation> （当前）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1868"/>
        <source>Version: %1</source>
        <translation>版本：%1</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1870"/>
        <source>No project loaded</source>
        <translation>未加载项目</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1938"/>
        <location filename="../src/aiassistant.cpp" line="1941"/>
        <source>%1 for RX14</source>
        <translation>RX14 · %1</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="1945"/>
        <source>✦ Switched AI Provider to %1</source>
        <translation>已切换 AI 服务商为 %1</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2212"/>
        <source>Operation cancelled.</source>
        <translation>操作已取消。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2456"/>
        <source>No project loaded. Open a ROM file first.</source>
        <translation>未加载项目。请先打开 ROM 文件。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2469"/>
        <source>No API key configured. Click ⚙ to set up.</source>
        <translation>未配置 API 密钥。点击 ⚙ 进行设置。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2483"/>
        <source>No API key set. Click ⚙ to configure.</source>
        <translation>未设置 API 密钥。点击 ⚙ 进行配置。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2500"/>
        <source>Catalyst monitoring off (decat)</source>
        <translation>催化器监控关闭（去猫）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2501"/>
        <location filename="../src/aiassistant.cpp" line="2502"/>
        <source>Catalyst monitoring off</source>
        <translation>催化器监控关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2504"/>
        <location filename="../src/aiassistant.cpp" line="2505"/>
        <location filename="../src/aiassistant.cpp" line="2506"/>
        <source>DPF monitoring off</source>
        <translation>DPF 监控关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2508"/>
        <location filename="../src/aiassistant.cpp" line="2509"/>
        <location filename="../src/aiassistant.cpp" line="2510"/>
        <source>EGR valve off</source>
        <translation>EGR 阀关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2512"/>
        <location filename="../src/aiassistant.cpp" line="2513"/>
        <location filename="../src/aiassistant.cpp" line="2514"/>
        <source>Lambda/O2 monitoring off</source>
        <translation>Lambda/O2 监控关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2516"/>
        <source>AdBlue/SCR off</source>
        <translation>AdBlue/SCR 关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2517"/>
        <source>Swirl flap delete</source>
        <translation>涡流翻板删除</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2518"/>
        <source>Start-stop disable</source>
        <translation>启停功能禁用</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2520"/>
        <location filename="../src/aiassistant.cpp" line="2521"/>
        <source>Speed limiter off</source>
        <translation>限速关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2522"/>
        <source>Rev limiter off</source>
        <translation>转速限制关闭</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2524"/>
        <location filename="../src/aiassistant.cpp" line="2525"/>
        <location filename="../src/aiassistant.cpp" line="2526"/>
        <location filename="../src/aiassistant.cpp" line="2527"/>
        <source>Pops &amp; bangs (overrun)</source>
        <translation>放炮回火（超转）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2555"/>
        <source>Searching for %1 maps...</source>
        <translation>正在搜索 %1 相关 MAP…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2557"/>
        <source>Searching...</source>
        <translation>正在搜索…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2587"/>
        <source>AI is filtering %1 candidates...</source>
        <translation>AI 正在筛选 %1 个候选项…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2654"/>
        <source>No relevant maps found for %1. This ECU may use different naming conventions.</source>
        <translation>未找到与 %1 相关的 MAP。此 ECU 可能使用不同的命名规范。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2678"/>
        <source>Which ROM do you want to modify?</source>
        <translation>您要修改哪个 ROM？</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2688"/>
        <source>Main Project ROM</source>
        <translation>主项目 ROM</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2706"/>
        <source>Linked: %1</source>
        <translation>已链接：%1</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2761"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;⚡ Auto-accepted: change applied&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;⚡ 已自动接受:修改已应用&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2764"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ Change applied&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ 修改已应用&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2789"/>
        <source>&lt;span style=&apos;color:#d29922;&apos;&gt;📋 Plan mode — no changes applied&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#d29922;&apos;&gt;📋 计划模式 — 未应用任何修改&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2811"/>
        <source>Write &lt;b&gt;%1&lt;/b&gt; new value(s) to map &lt;b&gt;%2&lt;/b&gt;.</source>
        <translation>向图表 &lt;b&gt;%2&lt;/b&gt; 写入 &lt;b&gt;%1&lt;/b&gt; 个新值。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2815"/>
        <source>Set every cell to &lt;b&gt;0&lt;/b&gt; in map &lt;b&gt;%1&lt;/b&gt;.</source>
        <translation>将图表 &lt;b&gt;%1&lt;/b&gt; 中所有单元格置为 &lt;b&gt;0&lt;/b&gt;。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2818"/>
        <source>Scale all values in map &lt;b&gt;%1&lt;/b&gt; by &lt;b&gt;%2×&lt;/b&gt;.</source>
        <translation>将图表 &lt;b&gt;%1&lt;/b&gt; 中所有值缩放 &lt;b&gt;%2×&lt;/b&gt;。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2822"/>
        <source>Fill all cells in map &lt;b&gt;%1&lt;/b&gt; with constant &lt;b&gt;%2&lt;/b&gt;.</source>
        <translation>用常数 &lt;b&gt;%2&lt;/b&gt; 填充图表 &lt;b&gt;%1&lt;/b&gt; 的所有单元格。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2828"/>
        <source>%1 all values in map &lt;b&gt;%2&lt;/b&gt; by &lt;b&gt;%3&lt;/b&gt;.</source>
        <translation>%1图表 &lt;b&gt;%2&lt;/b&gt; 中所有值 &lt;b&gt;%3&lt;/b&gt;。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2829"/>
        <source>Increase</source>
        <translation>增大</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2829"/>
        <source>Decrease</source>
        <translation>减小</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2835"/>
        <source>Batch-modify &lt;b&gt;%1&lt;/b&gt; map(s).&lt;br&gt;&lt;span style=&apos;color:#8b949e;font-size:8pt;&apos;&gt;%2&lt;/span&gt;</source>
        <translation>批量修改 &lt;b&gt;%1&lt;/b&gt; 个图表。&lt;br&gt;&lt;span style=&apos;color:#8b949e;font-size:8pt;&apos;&gt;%2&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2840"/>
        <source>Apply expression &lt;code style=&apos;background:#21262d;padding:1px 4px;border-radius:3px;&apos;&gt;%1&lt;/code&gt; to map &lt;b&gt;%2&lt;/b&gt;.</source>
        <translation>将表达式 &lt;code style=&apos;background:#21262d;padding:1px 4px;border-radius:3px;&apos;&gt;%1&lt;/code&gt; 应用到图表 &lt;b&gt;%2&lt;/b&gt;。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2847"/>
        <source>Copy &lt;b&gt;%1&lt;/b&gt; map(s) from linked ROM &lt;b&gt;%2&lt;/b&gt;.</source>
        <translation>从关联 ROM &lt;b&gt;%2&lt;/b&gt; 复制 &lt;b&gt;%1&lt;/b&gt; 个图表。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2851"/>
        <source>Undo changes — &lt;i&gt;%1&lt;/i&gt;</source>
        <translation>撤销修改 — &lt;i&gt;%1&lt;/i&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2854"/>
        <source>Execute: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>执行:&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2871"/>
        <source>AI proposes a change</source>
        <translation>AI 建议执行修改</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2889"/>
        <source>⚠ This will overwrite existing values. Consider saving a snapshot first.</source>
        <translation>⚠ 此操作将覆盖现有值。建议先保存一份快照。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2899"/>
        <source>✗ Reject</source>
        <translation>✗ 拒绝</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2906"/>
        <source>✓ Accept &amp; Apply</source>
        <translation>✓ 接受并应用</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2946"/>
        <source>&lt;span style=&apos;color:#f85149;&apos;&gt;✗ Change rejected by user&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#f85149;&apos;&gt;✗ 用户已拒绝修改&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2969"/>
        <source>%1 — %2 maps found</source>
        <translation>%1 — 找到 %2 个 MAP</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="2997"/>
        <source>Action: %1 all %2 maps</source>
        <translation>操作：%1 全部 %2 个 MAP</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3005"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3012"/>
        <source>✓ Apply %1 Changes</source>
        <translation>✓ 应用 %1 项更改</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3038"/>
        <source>Cancelled.</source>
        <translation>已取消。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3046"/>
        <source>Error: no project loaded.</source>
        <translation>错误：未加载项目。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3053"/>
        <source>Main ROM</source>
        <translation>主 ROM</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3072"/>
        <source>Warning: linked ROM project not open. Modifying data directly.</source>
        <translation>警告：已链接的 ROM 项目未打开。将直接修改数据。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3144"/>
        <source>**Done!** %1 of %2 maps zeroed on **%3**.

Version **%4** created — you can undo anytime from the version list.</source>
        <translation>**完成！** 已在 **%3** 上将 %1 / %2 个 MAP 归零。

已创建版本 **%4** — 您可以随时从版本列表中撤销。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3157"/>
        <source>Reached maximum tool rounds (%1). Stopping.</source>
        <translation>已达到最大工具轮次（%1）。正在停止。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3182"/>
        <source>Thinking…</source>
        <translation>思考中…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3182"/>
        <source>Working… (round %1/%2)</source>
        <translation>处理中…（第 %1/%2 轮）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3190"/>
        <source>Request timed out (60s).</source>
        <translation>请求超时（60秒）。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3196"/>
        <source>Provider unavailable.</source>
        <translation>提供商不可用。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3299"/>
        <source>Rate limited — retrying in %1s… (%2/%3)</source>
        <translation>速率受限 — %1 秒后重试…（%2/%3）</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3312"/>
        <source>Context too large — trimming…</source>
        <translation>上下文过大 — 正在裁剪…</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3593"/>
        <source>Configure AI provider</source>
        <translation>配置 AI 提供商</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3607"/>
        <source>Green — best compatibility: native API, full tool-calling and streaming.</source>
        <translation>绿色 — 最佳兼容性:原生 API,完整支持工具调用与流式传输。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3608"/>
        <source>Orange — good compatibility: OpenAI-compatible, most tools work.</source>
        <translation>橙色 — 良好兼容性:兼容 OpenAI,大部分工具可用。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3609"/>
        <source>Red — limited compatibility: some features may not work.</source>
        <translation>红色 — 有限兼容性:部分功能可能不可用。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3651"/>
        <source>What the coloured dot next to each provider means:</source>
        <translation>每个服务商旁边彩色圆点的含义:</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3683"/>
        <source>Green — best</source>
        <translation>绿色 — 最佳</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3684"/>
        <source>Native API. Full tool-calling, streaming, and every assistant feature works. Recommended.</source>
        <translation>原生 API。完整支持工具调用、流式传输和全部助手功能。推荐使用。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3686"/>
        <source>Orange — good</source>
        <translation>橙色 — 良好</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3687"/>
        <source>OpenAI-compatible. Most tools work, but some advanced behaviours may differ.</source>
        <translation>兼容 OpenAI。大多数工具可用,但部分高级行为可能有差异。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3689"/>
        <source>Red — limited</source>
        <translation>红色 — 有限</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3690"/>
        <source>Community or local back-end. Tool-calling and streaming may behave unexpectedly.</source>
        <translation>社区或本地后端。工具调用和流式传输可能表现异常。</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="3694"/>
        <source>API keys are stored in application settings only.</source>
        <translation>API 密钥仅存储在应用程序设置中。</translation>
    </message>
    <message>
        <source>Ask about the active project. The permission badge shows what the assistant can do in the workspace.</source>
        <translation>可以询问当前项目。顶部的权限标记说明助手在工作区能执行哪些操作。</translation>
    </message>
    <message>
        <source>An API key is the credential issued by the selected provider. It is hidden while you type.</source>
        <translation>API 密钥由所选服务商签发，输入内容会隐藏。</translation>
    </message>
    <message>
        <source>The model name identifies which model handles requests. Check the selected provider’s model list.</source>
        <translation>模型名称决定由哪个模型处理请求。可在所选服务商的模型列表中确认。</translation>
    </message>
    <message>
        <source>The base URL is the address of the provider’s API. Keep the supplied default unless your provider specifies a different address.</source>
        <translation>接口地址（Base URL）是服务商 API 的入口。服务商有指定地址时再更改默认值。</translation>
    </message>
    <message>
        <source>Send</source>
        <translation>发送</translation>
    </message>
    <message>
        <source>Review project notes, dynamometer runs, and reusable recipes.</source>
        <translation>查看项目备注、测功机记录和可重复使用的配方。</translation>
    </message>
    <message>
        <source>Project tuning history</source>
        <translation>项目调校历史</translation>
    </message>
    <message>
        <source>Notes record the time, category, related map, and remarks.</source>
        <translation>每条记录包含时间、类别、相关标定图和备注。</translation>
    </message>
    <message>
        <source>Dynamometer results</source>
        <translation>测功机记录</translation>
    </message>
    <message>
        <source>A dynamometer measures power and torque. The table lists the recorded runs.</source>
        <translation>测功机用于测量功率和扭矩。下方列出已记录的测试。</translation>
    </message>
    <message>
        <source>Recipe library</source>
        <translation>配方库</translation>
    </message>
    <message>
        <source>A recipe connects a keyword with an action and matching map names.</source>
        <translation>配方把关键词与操作及匹配的标定图名称关联起来。</translation>
    </message>
    <message>
        <source>Tuning Log (%1)</source>
        <translation>调校日志（%1）</translation>
    </message>
    <message>
        <source>Dyno Log (%1)</source>
        <translation>测功机记录（%1）</translation>
    </message>
    <message>
        <source>Recipes (%1 user + %2 built-in)</source>
        <translation>配方（%1 自定义 + %2 内置）</translation>
    </message>
    <message>
        <source>Add custom recipes at &lt;code&gt;~/.romHEX14/recipes.json&lt;/code&gt; — they take priority over built-ins.</source>
        <translation>在 &lt;code&gt;~/.romHEX14/recipes.json&lt;/code&gt; 添加自定义配方。自定义配方优先于内置配方。</translation>
    </message>
    <message>
        <source>Latest: %1 %2   ·   Best: %3 %2   ·   %4 run(s)</source>
        <translation>最近 %1 %2 · 最高 %3 %2 · 共 %4 次</translation>
    </message>
    <message>
        <source>Select a provider, then verify the model, credential, and service address.</source>
        <translation>选择服务商，再核对模型、密钥和服务地址。</translation>
    </message>
    <message>
        <source>Enter the API key from your selected provider to use the AI assistant.</source>
        <translation>先填写所选服务商提供的 API 密钥，才能使用 AI 助手。</translation>
    </message>
    <message>
        <source>Message to the AI assistant</source>
        <translation>发给 AI 助手的消息</translation>
    </message>
    <message>
        <source>Modification</source>
        <translation>标定修改</translation>
    </message>
    <message>
        <source>Recipe</source>
        <translation>配方</translation>
    </message>
    <message>
        <source>Anomaly</source>
        <translation>异常</translation>
    </message>
    <message>
        <source>Observation</source>
        <translation>观察记录</translation>
    </message>
    <message>
        <source>No tuning log entries yet. Ask the AI to record a note and it will appear here.</source>
        <translation>这里还没有调校记录。请 AI 记下一条备注，记录就会显示在这里。</translation>
    </message>
    <message>
        <source>Peak power reached during the run.</source>
        <translation>这次测试测到的最高功率。</translation>
    </message>
    <message>
        <source>Peak turning force measured during the run.</source>
        <translation>这次测试测到的最大扭矩，也就是转动的力有多大。</translation>
    </message>
    <message>
        <source>Engine revolutions per minute at peak power.</source>
        <translation>达到最高功率时，发动机每分钟转动的圈数。</translation>
    </message>
    <message>
        <source>Show tool details</source>
        <translation>展开工具详情</translation>
    </message>
    <message>
        <source>Hide tool details</source>
        <translation>收起工具详情</translation>
    </message>
    <message>
        <source>No API key configured. Open the AI menu and choose API key &amp; provider.</source>
        <translation>尚未配置 API 密钥。请打开 AI 菜单，选择「API 密钥与服务商」。</translation>
    </message>
    <message>
        <source>Provider compatibility symbols</source>
        <translation>服务商兼容性图标说明</translation>
    </message>
</context>
<context>
    <name>AIFunctionConfirmDlg</name>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="445"/>
        <source>Confirm: %1</source>
        <translation>确认：%1</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="459"/>
        <source>Review matched maps and uncheck any you want to skip</source>
        <translation>检查匹配的地图，取消勾选不需要的</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="467"/>
        <source>Applying to:</source>
        <translation>应用到：</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="480"/>
        <source>Include</source>
        <translation>包含</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="481"/>
        <source>Map Name</source>
        <translation>地图名称</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="482"/>
        <source>Current Value</source>
        <translation>当前值</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="483"/>
        <source>Action</source>
        <translation>操作</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="506"/>
        <source>%1 of %2 maps selected</source>
        <translation>已选择 %1 / %2 个地图</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="517"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="522"/>
        <source>Apply Changes</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="570"/>
        <source>New value</source>
        <translation>新值</translation>
    </message>
</context>
<context>
    <name>AIFunctionsDlg</name>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="85"/>
        <location filename="../src/aifunctionsdlg.cpp" line="99"/>
        <source>AI Tuning Functions</source>
        <translation>AI 调校功能</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="101"/>
        <source>Select a function to search and modify ECU maps automatically</source>
        <translation>选择要应用到 ECU 标定的功能</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="112"/>
        <source>Project:</source>
        <translation>项目：</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="113"/>
        <source>(none)</source>
        <translation>（无）</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="120"/>
        <source>Apply to:</source>
        <translation>应用到：</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="314"/>
        <source>AI Tuning: %1</source>
        <translation>AI 调校: %1</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="315"/>
        <source>AI tuning functions automatically identify and modify ECU maps based on pattern matching. Incorrect changes can damage your engine or vehicle.

&apos;%1&apos; matched %2 map(s). On the next screen, you will see each map with its current value and proposed new value. Please review every map before confirming.</source>
        <translation>AI 调校功能会根据模式匹配自动识别并修改 ECU 映射。错误的更改可能损坏您的发动机或车辆。

&apos;%1&apos; 匹配了 %2 个映射。下一屏将显示每个映射及其当前值和建议的新值。请在确认前检查每个映射。</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="325"/>
        <source>Continue</source>
        <translation>继续</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="346"/>
        <source>Current ROM (working)</source>
        <translation>当前 ROM（工作中）</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="215"/>
        <source>Decat / Catalyst Off</source>
        <translation>去催化 / 三元催化关闭</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="216"/>
        <source>Disable catalyst monitoring and related DTCs</source>
        <translation>禁用催化器监测和相关 DTC</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="221"/>
        <source>DPF Delete</source>
        <translation>DPF 删除</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="222"/>
        <source>Remove DPF regeneration and soot monitoring</source>
        <translation>移除 DPF 再生和颗粒监测</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="227"/>
        <source>EGR Off</source>
        <translation>EGR 关闭</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="228"/>
        <source>Disable exhaust gas recirculation valve</source>
        <translation>禁用废气再循环阀</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="233"/>
        <source>AdBlue / SCR Off</source>
        <translation>AdBlue / SCR 关闭</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="234"/>
        <source>Disable AdBlue dosing, SCR catalyst and NOx reduction</source>
        <translation>禁用 AdBlue 喷射、SCR 催化和 NOx 还原</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="239"/>
        <source>Swirl Flap Delete</source>
        <translation>涡流阀删除</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="240"/>
        <source>Disable swirl flap / charge motion flap (LBK) control</source>
        <translation>禁用涡流阀/进气运动阀（LBK）控制</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="245"/>
        <source>Speed Limiter Off</source>
        <translation>限速关闭</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="246"/>
        <source>Remove or raise the top speed limiter</source>
        <translation>移除或提高最高限速</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="251"/>
        <source>Start-Stop Disable</source>
        <translation>启停禁用</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="252"/>
        <source>Disable automatic engine start-stop system</source>
        <translation>禁用自动启停系统</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="204"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="131"/>
        <source>[ORI] </source>
        <translation>[原始] </translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="133"/>
        <source> (active)</source>
        <translation> （当前）</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="305"/>
        <source>No Maps Found</source>
        <translation>未找到地图</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="306"/>
        <source>No maps matching the patterns for &lt;b&gt;%1&lt;/b&gt; were found in this project.</source>
        <translation>当前项目没有与 &lt;b&gt;%1&lt;/b&gt; 匹配的标定图。</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="387"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="337"/>
        <source>Version Snapshot Selected</source>
        <translation>已选择版本快照</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="338"/>
        <source>You selected &lt;b&gt;%1&lt;/b&gt;, which is a saved snapshot.&lt;br&gt;&lt;br&gt;Changes will be applied to the &lt;b&gt;Current ROM (working)&lt;/b&gt; data. If you want to modify that version, restore it first from the Versions panel, then apply the AI function.</source>
        <translation>您选择了 &lt;b&gt;%1&lt;/b&gt;，这是一个已保存的快照。&lt;br&gt;&lt;br&gt;更改将应用到 &lt;b&gt;当前 ROM（工作中）&lt;/b&gt; 数据。如需修改该版本，请先从版本面板恢复，然后再应用 AI 功能。</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="368"/>
        <source>Apply AI function: %1</source>
        <translation>应用 AI 功能: %1</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="369"/>
        <source>This will overwrite %1 map(s) in the active ROM. A version snapshot will let you revert if needed.</source>
        <translation>这将覆盖活动 ROM 中的 %1 个映射。版本快照可让您在需要时恢复。</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="375"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="383"/>
        <source>Before AI function: %1</source>
        <translation>AI 功能前: %1</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="387"/>
        <source>Applying changes...</source>
        <translation>正在应用更改...</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="402"/>
        <source>Canceled</source>
        <translation>已取消</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="403"/>
        <source>Apply was canceled and changes have been rolled back.</source>
        <translation>应用已取消,更改已回滚。</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="421"/>
        <source>AI function: %1</source>
        <translation>AI 功能：%1</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="426"/>
        <source>Changes Applied</source>
        <translation>更改已应用</translation>
    </message>
    <message>
        <location filename="../src/aifunctionsdlg.cpp" line="427"/>
        <source>%1 map(s) modified for &lt;b&gt;%2&lt;/b&gt;.</source>
        <translation>已为 &lt;b&gt;%2&lt;/b&gt; 修改了 %1 个地图。</translation>
    </message>
    <message>
        <source>Choose a function to inspect its description and review proposed changes before applying them.</source>
        <translation>选择一项功能，查看说明并预览建议改动，再决定是否应用。</translation>
    </message>
</context>
<context>
    <name>AIToolExecutor</name>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2382"/>
        <source>AI Restore Version</source>
        <translation>AI 恢复版本</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2383"/>
        <source>AI wants to restore the ROM to version:

&quot;%1&quot; (created %2)

This will replace all current data. Continue?</source>
        <translation>AI 想要将 ROM 恢复到版本：

&quot;%1&quot;（创建于 %2）

这将替换所有当前数据。是否继续？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2530"/>
        <source>Approve</source>
        <translation>批准</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2618"/>
        <source>AI Cell Edit</source>
        <translation>AI 单元格编辑</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2680"/>
        <source>AI Zero Map</source>
        <translation>AI 映射图清零</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2681"/>
        <source>AI wants to set all %1 × %2 = %3 cells in &lt;b&gt;%4&lt;/b&gt; to zero.

This is commonly used to disable ECU monitoring functions.

Apply this change?</source>
        <translation>AI 想要将 &lt;b&gt;%4&lt;/b&gt; 中所有 %1 × %2 = %3 个单元格设置为零。

此操作常用于禁用 ECU 监控功能。

是否应用此更改？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2755"/>
        <source>AI Scale Map</source>
        <translation>AI 缩放映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2756"/>
        <source>AI wants to multiply all values in &lt;b&gt;%1&lt;/b&gt; by &lt;b&gt;%2&lt;/b&gt; (%3).

This affects %4 cells. Apply this change?</source>
        <translation>AI 想要将 &lt;b&gt;%1&lt;/b&gt; 中的所有数值乘以 &lt;b&gt;%2&lt;/b&gt;（%3）。

此操作影响 %4 个单元格。是否应用此更改？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2820"/>
        <source>AI Restore Map</source>
        <translation>AI 恢复映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2821"/>
        <source>AI wants to restore &lt;b&gt;%1&lt;/b&gt; to its original stock values.

This will undo all changes to this map. Apply?</source>
        <translation>AI 想要将 &lt;b&gt;%1&lt;/b&gt; 恢复到其原始出厂值。

这将撤销对此映射图的所有更改。是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2879"/>
        <source>AI Fill Map</source>
        <translation>AI 填充映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2880"/>
        <source>AI wants to fill all %1 cells in &lt;b&gt;%2&lt;/b&gt; with &lt;b&gt;%3 %4&lt;/b&gt;.

Apply?</source>
        <translation>AI 想要将 &lt;b&gt;%2&lt;/b&gt; 中的所有 %1 个单元格填充为 &lt;b&gt;%3 %4&lt;/b&gt;。

是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2950"/>
        <source>AI Offset Map</source>
        <translation>AI 偏移映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="2951"/>
        <source>AI wants to add &lt;b&gt;%1&lt;/b&gt; to all %2 cells in &lt;b&gt;%3&lt;/b&gt;.

Apply?</source>
        <translation>AI 想要将 &lt;b&gt;%3&lt;/b&gt; 中的所有 %2 个单元格加上 &lt;b&gt;%1&lt;/b&gt;。

是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3013"/>
        <source>AI Clamp Map</source>
        <translation>AI 限幅映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3014"/>
        <source>AI wants to clamp all values in &lt;b&gt;%1&lt;/b&gt; to range [%2, %3] %4.

Apply?</source>
        <translation>AI 想要将 &lt;b&gt;%1&lt;/b&gt; 中的所有数值限幅到 [%2, %3] %4 范围内。

是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3088"/>
        <source>AI Copy Map</source>
        <translation>AI 复制映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3089"/>
        <source>AI wants to copy all values from &lt;b&gt;%1&lt;/b&gt; to &lt;b&gt;%2&lt;/b&gt; (%3×%4 cells).

Apply?</source>
        <translation>AI 想要将所有数值从 &lt;b&gt;%1&lt;/b&gt; 复制到 &lt;b&gt;%2&lt;/b&gt;（%3×%4 个单元格）。

是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3183"/>
        <source>AI Write ROM Bytes</source>
        <translation>AI 写入 ROM 字节</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3184"/>
        <source>AI wants to write %1 bytes at offset 0x%2:

Current: %3
New:     %4

Apply this raw byte edit?</source>
        <translation>AI 想要在偏移 0x%2 处写入 %1 个字节：

当前： %3
新值： %4

是否应用此原始字节编辑？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3232"/>
        <source>AI Smooth Map</source>
        <translation>AI 平滑映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3233"/>
        <source>AI wants to smooth &lt;b&gt;%1&lt;/b&gt; (%2×%3) with %4 iteration(s).

Each cell will be averaged with its neighbors.
Apply?</source>
        <translation>AI 想要对 &lt;b&gt;%1&lt;/b&gt;（%2×%3）执行 %4 次平滑迭代。

每个单元格将与其相邻单元格取平均值。
是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3356"/>
        <source>AI Set Axis Values</source>
        <translation>AI 设置轴值</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3357"/>
        <source>AI wants to modify the &lt;b&gt;%1 axis&lt;/b&gt; of &lt;b&gt;%2&lt;/b&gt; (%3 breakpoints):

Current: %4
New:     %5

Apply?</source>
        <translation>AI 想要修改 &lt;b&gt;%2&lt;/b&gt; 的 &lt;b&gt;%1 轴&lt;/b&gt;（%3 个断点）：

当前： %4
新值： %5

是否应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3411"/>
        <source>AI Undo</source>
        <translation>AI 撤销</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3412"/>
        <source>Undo last change? This will restore to:

&quot;%1&quot; (%2)

Continue?</source>
        <translation>是否撤销上次更改？这将恢复到：

&quot;%1&quot; (%2)

是否继续？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3464"/>
        <source>AI Batch Zero Maps</source>
        <translation>AI 批量清零映射图</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3465"/>
        <source>AI wants to zero &lt;b&gt;%1 maps&lt;/b&gt; matching &apos;%2&apos;:

%3
Apply all?</source>
        <translation>AI 想要清零匹配 &apos;%2&apos; 的 &lt;b&gt;%1 个映射图&lt;/b&gt;：

%3
是否全部应用？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3594"/>
        <source>AI Version Snapshot</source>
        <translation>AI 版本快照</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3595"/>
        <source>AI wants to save a version snapshot:

&quot;%1&quot;

Create this snapshot?</source>
        <translation>AI 想要保存一个版本快照：

&quot;%1&quot;

是否创建此快照？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3671"/>
        <source>AI Batch Modification</source>
        <translation>AI 批量修改</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="3672"/>
        <source>The AI wants to modify %1 map(s):

%2
Reason: %3

Approve all changes?</source>
        <translation>AI 要修改 %1 个 MAP：

%2
原因：%3

批准所有更改？</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4647"/>
        <source>AI: Apply Expression</source>
        <translation>AI:应用表达式</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4648"/>
        <source>Apply expression &apos;%1&apos; to map &apos;%2&apos;?

%3 cells will change (%4 total).

Preview:
%5
Apply?</source>
        <translation>将表达式 &apos;%1&apos; 应用到图表 &apos;%2&apos;?

共 %4 个单元格中的 %3 个将被修改。

预览:
%5
是否应用?</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4773"/>
        <source>AI: Apply Delta from Linked ROM</source>
        <translation>AI:从关联 ROM 应用差异</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4774"/>
        <source>Apply modifications from &apos;%1&apos; to current ROM?

%2 maps will be updated:
%3
Apply?</source>
        <translation>将 &apos;%1&apos; 的修改应用到当前 ROM?

将更新 %2 个图表:
%3
是否应用?</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4925"/>
        <source>AI: Rollback ROM</source>
        <translation>AI:回滚 ROM</translation>
    </message>
    <message>
        <location filename="../src/aitoolexecutor.cpp" line="4926"/>
        <source>Restore ROM to version:
&quot;%1&quot; (%2)

Reason: %3

Proceed?</source>
        <translation>将 ROM 恢复到版本:
&quot;%1&quot; (%2)

原因:%3

是否继续?</translation>
    </message>
    <message>
        <source>Review AI Grid Changes</source>
        <translation>复核 AI 网格修改</translation>
    </message>
    <message>
        <source>AI proposes changing %1 rows × %2 columns in “%3”.</source>
        <translation>AI 建议修改「%3」的 %1 行 × %2 列数据。</translation>
    </message>
    <message>
        <source>Not specified</source>
        <translation>未指定</translation>
    </message>
    <message>
        <source>Unit %1. Compare the current and proposed values. Changed values are highlighted.</source>
        <translation>单位：%1。请核对每列的当前值与建议值，颜色标出变化。</translation>
    </message>
    <message>
        <source>Col %1 · Current</source>
        <translation>列 %1 当前</translation>
    </message>
    <message>
        <source>Col %1 · Proposed</source>
        <translation>列 %1 建议</translation>
    </message>
    <message>
        <source>Preview shows the first %1 rows × %2 columns of %3 rows × %4 columns.</source>
        <translation>共有 %3 行 × %4 列。此处预览前 %1 行 × %2 列。</translation>
    </message>
    <message>
        <source>Approve Changes</source>
        <translation>批准修改</translation>
    </message>
    <message>
        <source>Current value to be replaced</source>
        <translation>将被替换的当前值</translation>
    </message>
    <message>
        <source>Proposed new value</source>
        <translation>建议写入的新值</translation>
    </message>
    <message>
        <source>Approve when you are ready to write these values to the ROM.</source>
        <translation>核对数值后，点击批准写入 ROM。</translation>
    </message>
</context>
<context>
    <name>AboutDialog</name>
    <message>
        <location filename="../src/aboutdialog.cpp" line="112"/>
        <source>About romHEX14</source>
        <translation>关于 romHEX14</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="337"/>
        <source>%ABOUT_EXTRA%</source>
        <translation>开发者：刘彦鹏</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="197"/>
        <source>Multi-project ECU ROM editor with A2L support.</source>
        <translation>支持 A2L 格式的多项目 ECU ROM 编辑器。</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="217"/>
        <source>Multi-project MDI workspace with ROM comparison</source>
        <translation>多项目 MDI 工作区，支持 ROM 比较</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="218"/>
        <source>A2L map import — group structure &amp; auto-grouping</source>
        <translation>A2L 地图导入 — 组结构与自动分组</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="219"/>
        <source>Version snapshots — save and restore ROM states</source>
        <translation>版本快照 — 保存和恢复 ROM 状态</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="220"/>
        <source>2D waveform &amp; interactive 3D map visualization</source>
        <translation>2D 波形与交互式 3D 地图可视化</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="221"/>
        <source>Heat-map cell display with custom scaling factors</source>
        <translation>热图单元格显示，支持自定义缩放系数</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="222"/>
        <source>Hex editor with map region highlighting</source>
        <translation>十六进制编辑器，支持地图区域高亮显示</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="381"/>
        <source>Contributors</source>
        <translation>贡献者</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="389"/>
        <source>Edit ops, annotations, savepoints, diff panel, map fingerprint, bulk edit</source>
        <translation>编辑操作、标注、存档点、差异面板、图谱指纹、批量编辑</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="391"/>
        <source>ADS docking workspace, centralized patch engine, multi-view sync, versioned KP codec, Dutch translation</source>
        <translation>可停靠的工作区、统一补丁引擎、多视图同步、支持多版本 KP 文件和荷兰语界面</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="417"/>
        <source>© 2025 CT14 GARAGE CO., LTD — Bangkok, Thailand. All rights reserved.</source>
        <translation>© 2025 CT14 GARAGE CO., LTD — 泰国·曼谷。保留所有权利。</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="423"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="161"/>
        <source>AI Assisted Hex Editor  ·  Powered by CT14 Garage</source>
        <translation>AI 辅助十六进制编辑器  ·  由 CT14 Garage 提供技术支持</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="209"/>
        <source>HIGHLIGHTS</source>
        <translation>核心亮点</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="304"/>
        <source>Creator  ·  Lead Developer</source>
        <translation>创作者  ·  首席开发者</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="312"/>
        <source>Automotive software engineer and founder of CT14 Garage. Passionate about ECU tuning, reverse engineering, and building tools that bridge AI with deep automotive expertise.</source>
        <translation>汽车软件工程师，CT14 Garage 创始人。热衷于 ECU 调校、逆向工程，以及打造融合 AI 与深厚汽车专业知识的工具。</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="327"/>
        <source>CT14 GARAGE</source>
        <translation>CT14 GARAGE</translation>
    </message>
    <message>
        <location filename="../src/aboutdialog.cpp" line="328"/>
        <source>BANGKOK</source>
        <translation>曼谷</translation>
    </message>
    <message>
        <source>A2L describes the location and interpretation of ECU calibration data.</source>
        <translation>A2L 说明 ECU 标定数据的存放位置和读取方式。</translation>
    </message>
    <message>
        <source>Feature overview</source>
        <translation>功能概览</translation>
    </message>
    <message>
        <source>A2L calibration definition import and automatic grouping</source>
        <translation>导入 A2L 标定定义并自动分组</translation>
    </message>
    <message>
        <source>2D waveforms and interactive 3D calibration maps</source>
        <translation>2D 波形与交互式 3D 标定图</translation>
    </message>
    <message>
        <source>Hex editor with highlighted calibration regions</source>
        <translation>十六进制编辑器，支持高亮标定区域</translation>
    </message>
    <message>
        <source>Inspect and compare ECU calibration projects. Supports A2L.</source>
        <translation>查看和对比 ECU 标定项目，支持 A2L。</translation>
    </message>
    <message>
        <source>Open several projects and compare their ROM data</source>
        <translation>同时打开多个项目，对比各自的 ROM 数据</translation>
    </message>
</context>
<context>
    <name>BcmProfile</name>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="41"/>
        <source>Front</source>
        <translation>前部</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="43"/>
        <source>Key-programming CS</source>
        <translation>密钥编程校验和</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="44"/>
        <source>for adding keys</source>
        <translation>用于添加密钥</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="45"/>
        <source>ECU-sync CS</source>
        <translation>ECU 同步校验和</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="46"/>
        <source>must match the engine ECU (EDC17)</source>
        <translation>必须与发动机 ECU (EDC17) 匹配</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="50"/>
        <source>Rear</source>
        <translation>后部</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="52"/>
        <source>CS (front-derived mix)</source>
        <translation>校验和（源自前部的混合）</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="53"/>
        <source>ECU-sync CS with bytes 5,6,11,12 from key-programming CS</source>
        <translation>ECU 同步校验和，其中第 5、6、11、12 字节来自密钥编程校验和</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="109"/>
        <source>Body Control Module (BCM)</source>
        <translation>车身控制模块 (BCM)</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="126"/>
        <source>Part number</source>
        <translation>零件号</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="127"/>
        <source>Supplier</source>
        <translation>供应商</translation>
    </message>
    <message>
        <location filename="../src/module/BcmProfile.cpp" line="131"/>
        <source>VIN</source>
        <translation>VIN</translation>
    </message>
</context>
<context>
    <name>ByteDiffWidget</name>
    <message>
        <location filename="../src/bytediffwidget.cpp" line="190"/>
        <source>Reference</source>
        <translation>参考</translation>
    </message>
    <message>
        <location filename="../src/bytediffwidget.cpp" line="192"/>
        <source>Compare</source>
        <translation>比较</translation>
    </message>
    <message>
        <source>Byte differences</source>
        <translation>字节差异</translation>
    </message>
</context>
<context>
    <name>ChecksumManager</name>
    <message>
        <location filename="../src/checksummanager.cpp" line="520"/>
        <source>checksumhelper.exe not found.

The checksum DLLs are 32-bit and require a 32-bit bridge process.
Please build checksumhelper.exe (see tools/checksumhelper/) or
place it next to rx14.exe.

Expected path: %1</source>
        <translation>未找到 checksumhelper.exe。

校验和 DLL 为 32 位,需要 32 位桥接进程。
请先编译 checksumhelper.exe(参见 tools/checksumhelper/),
或将其与 rx14.exe 放置在同一目录。

预期路径:%1</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="529"/>
        <source>DLL not found: %1</source>
        <translation>未找到 DLL:%1</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="541"/>
        <location filename="../src/checksummanager.cpp" line="552"/>
        <source>Failed to create temporary files</source>
        <translation>创建临时文件失败</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="566"/>
        <source>Checksum helper process timed out</source>
        <translation>校验和辅助进程超时</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="591"/>
        <source>Failed to read corrected ROM from helper</source>
        <translation>无法从辅助进程读取校正后的ROM</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="608"/>
        <source>Invalid JSON response from checksum helper</source>
        <translation>checksum 助手返回的 JSON 响应无效</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="612"/>
        <source>Checksum helper returned exit code %1</source>
        <translation>校验和辅助进程返回退出码 %1</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="615"/>
        <source> (Windows error %1)</source>
        <translation>（Windows 错误 %1）</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="620"/>
        <source>The checksum DLL could not be loaded because a runtime dependency is missing. Please install the Microsoft Visual C++ 2005 SP1 Redistributable (x86) and try again.</source>
        <translation>无法加载校验和 DLL，因为缺少运行时依赖项。请安装 Microsoft Visual C++ 2005 SP1 Redistributable (x86) 后重试。</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="624"/>
        <source>The DLL is not a valid 32-bit library.</source>
        <translation>该 DLL 不是有效的 32 位库。</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="630"/>
        <source>DLL bridge not available on this platform (Windows only)</source>
        <translation>此平台不支持 DLL 桥接(仅限 Windows)</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="654"/>
        <location filename="../src/checksummanager.cpp" line="688"/>
        <source>Unknown ECU — no checksum DLL matched</source>
        <translation>未知ECU — 没有匹配的校验和DLL</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="677"/>
        <location filename="../src/checksummanager.cpp" line="709"/>
        <source>checksumhelper.exe or DLL not found for %1</source>
        <translation>未找到 %1 对应的 checksumhelper.exe 或 DLL</translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="679"/>
        <location filename="../src/checksummanager.cpp" line="711"/>
        <source>Checksum support for %1 requires the Windows DLL bridge (checksumhelper.exe + the vendor checksum DLLs).</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/checksummanager.cpp" line="734"/>
        <source>Checksum verify/correct requires the Windows DLL bridge (checksumhelper.exe + the vendor checksum DLLs), so it is unavailable on this platform.</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ChecksumSelectDlg</name>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="20"/>
        <source>Select Checksum Algorithm</source>
        <translation>选择校验和算法</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="59"/>
        <source>(not set)</source>
        <translation>（未设置）</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="60"/>
        <source>ECU type: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>ECU 类型：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="66"/>
        <source>Auto-detected algorithm: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>自动检测的算法：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="68"/>
        <source>Auto-detected algorithm: &lt;b&gt;(no match found)&lt;/b&gt;</source>
        <translation>自动检测的算法：&lt;b&gt;（未找到匹配项）&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="77"/>
        <source>Select algorithm:</source>
        <translation>选择算法：</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="86"/>
        <source> (built-in)</source>
        <translation>（内置）</translation>
    </message>
    <message>
        <location filename="../src/checksumelectdlg.cpp" line="96"/>
        <source>⚠ Some algorithms are only available on Windows.</source>
        <translation>⚠ 部分算法仅在 Windows 上可用。</translation>
    </message>
    <message>
        <source>The checksum helps verify whether a ROM file is intact. The applicable algorithm depends on the ECU family.</source>
        <translation>校验和用于验证 ROM 文件的完整性。适用算法取决于 ECU 系列。</translation>
    </message>
    <message>
        <source>Suggested algorithm: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>系统建议的算法：&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <source>No algorithm was matched automatically.</source>
        <translation>未能自动匹配算法。</translation>
    </message>
    <message>
        <source>Checksum algorithm</source>
        <translation>校验和算法</translation>
    </message>
    <message>
        <source>Choose an algorithm</source>
        <translation>请选择算法</translation>
    </message>
    <message>
        <source>This installation has no checksum algorithms in its list.</source>
        <translation>当前安装的算法列表为空。</translation>
    </message>
    <message>
        <source>Check the ECU model against the algorithm before continuing.</source>
        <translation>继续前，请核对所选算法是否适用于实际 ECU 型号。</translation>
    </message>
    <message>
        <source>Use Selected Algorithm</source>
        <translation>使用所选算法</translation>
    </message>
</context>
<context>
    <name>CloudClient</name>
    <message>
        <location filename="../src/cloud/CloudClient.cpp" line="132"/>
        <source>Cloud server not configured. Open Configure… and set the URL.</source>
        <translation>云服务器未配置。请打开配置…并设置 URL。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudClient.cpp" line="209"/>
        <source>Cloud server not configured.</source>
        <translation>云服务器未配置。</translation>
    </message>
</context>
<context>
    <name>CloudToolsDlg</name>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="39"/>
        <source>Cloud Tools — DTC &amp; Features</source>
        <translation>云工具 — DTC 与功能</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="93"/>
        <source>ECU: (not detected yet)</source>
        <translation>ECU:(尚未检测到)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="102"/>
        <source>Configure…</source>
        <translation>配置…</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="107"/>
        <source>Analyse ROM</source>
        <translation>分析 ROM</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="119"/>
        <source>Hint: (none — auto-detect on server)</source>
        <translation>提示:(无 — 由服务器自动检测)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="120"/>
        <source>Hint from Project Properties → Producer: &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>来自项目属性 → 制造商的提示:&lt;b&gt;%1&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="133"/>
        <source>Click Analyse to fetch DTC list.</source>
        <translation>点击“分析”以获取 DTC 列表。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="141"/>
        <source>Search code / description (P0420, EGR, lambda, …)</source>
        <translation>搜索代码/描述(P0420、EGR、lambda 等)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="147"/>
        <source>Select all currently-ON</source>
        <translation>选择所有当前为 ON 的项</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="153"/>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="164"/>
        <source>Code</source>
        <translation>代码</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="164"/>
        <source>Mfr</source>
        <translation>厂商</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="164"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="164"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="180"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="439"/>
        <source>0 selected</source>
        <translation>已选 0 项</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="184"/>
        <source>Disable selected → save patched ROM</source>
        <translation>禁用所选项 → 保存修补后的 ROM</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="191"/>
        <source>DTCs (free)</source>
        <translation>DTC(免费)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="199"/>
        <source>Pro tier — requires API token.</source>
        <translation>专业版 — 需要 API 令牌。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="209"/>
        <source>Apply log will appear here.</source>
        <translation>应用日志将显示在此处。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="215"/>
        <source>Apply selected → save patched ROM</source>
        <translation>应用所选项 → 保存修补后的 ROM</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="222"/>
        <source>Features (pro)</source>
        <translation>功能(专业版)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="249"/>
        <source>PRO</source>
        <translation>PRO</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="254"/>
        <source>FREE</source>
        <translation>免费</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="261"/>
        <source>Pro tier — token configured.  Click Analyse to fetch features.</source>
        <translation>专业版 — 已配置令牌。点击“分析”以获取功能。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="262"/>
        <source>Pro tier — requires API token.  Click Configure… to set one.</source>
        <translation>专业版 — 需要 API 令牌。点击“配置…”进行设置。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="288"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="330"/>
        <source>Cloud configuration</source>
        <translation>云配置</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="293"/>
        <source>romHEX14 does not ship with a default cloud server.  Point this client at any compatible backend — the protocol and a reference implementation are documented under &lt;code&gt;server/&lt;/code&gt; in the source tree.</source>
        <translation>romHEX14 不附带默认云服务器。请将此客户端指向任何兼容的后端 — 协议及参考实现的文档位于源码树的 &lt;code&gt;server/&lt;/code&gt; 目录下。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="302"/>
        <source>Server URL</source>
        <translation>服务器 URL</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="308"/>
        <source>API token  (optional — required for Pro features)</source>
        <translation>API 令牌(可选 — 专业版功能必需)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="312"/>
        <source>leave empty to use the free DTC tier</source>
        <translation>留空则使用免费 DTC 层级</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="331"/>
        <source>Server URL must start with http:// or https://</source>
        <translation>服务器 URL 必须以 http:// 或 https:// 开头</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="340"/>
        <source>Cloud disabled — set a server URL to enable.</source>
        <translation>云功能已禁用 — 设置服务器 URL 以启用。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="342"/>
        <source>Server saved (free tier — no token).</source>
        <translation>服务器已保存(免费层级 — 无令牌)。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="343"/>
        <source>Server + token saved (Pro tier active).</source>
        <translation>服务器与令牌已保存(专业版已激活)。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="349"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="546"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="562"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="579"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="588"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="601"/>
        <source>Cloud Tools</source>
        <translation>云工具</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="350"/>
        <source>No ROM data available in the current project.</source>
        <translation>当前项目中没有可用的 ROM 数据。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="353"/>
        <source>Analysing on server…</source>
        <translation>正在服务器上分析…</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="364"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="590"/>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="603"/>
        <source>server error</source>
        <translation>服务器错误</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="365"/>
        <source>Analyse failed: %1%2</source>
        <translation>分析失败:%1%2</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="375"/>
        <source>ECU: %1  (%2)</source>
        <translation>ECU:%1(%2)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="376"/>
        <source>unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="377"/>
        <source>no match</source>
        <translation>无匹配</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="382"/>
        <source>Found %1 DTCs  —  %2 currently ON, %3 OFF</source>
        <translation>找到 %1 个 DTC — %2 个当前为 ON,%3 个为 OFF</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="447"/>
        <source>not authorised</source>
        <translation>未授权</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="448"/>
        <source>Features detect failed: %1</source>
        <translation>功能检测失败:%1</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="453"/>
        <source>No features available for this ECU.</source>
        <translation>此 ECU 没有可用功能。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="456"/>
        <source>%1 features available — select to apply.</source>
        <translation>%1 项功能可用 — 选择后应用。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="468"/>
        <source>  (%1 DTCs)</source>
        <translation>  (%1 个 DTC)</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="527"/>
        <source>%1 selected</source>
        <translation>已选 %1 项</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="547"/>
        <source>No DTCs selected.</source>
        <translation>未选择任何 DTC。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="550"/>
        <source>Disabling %1 DTC(s)…</source>
        <translation>正在禁用 %1 个 DTC…</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="563"/>
        <source>Select at least one feature to apply.</source>
        <translation>请至少选择一项要应用的功能。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="566"/>
        <source>Applying %1 feature(s)…</source>
        <translation>正在应用 %1 项功能…</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="580"/>
        <source>Patched ROM applied to the active project.  Save to persist.</source>
        <translation>已将修补后的 ROM 应用到当前项目。请保存以持久化。</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="589"/>
        <source>Disable DTCs failed: %1</source>
        <translation>禁用 DTC 失败:%1</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="602"/>
        <source>Apply features failed: %1</source>
        <translation>应用功能失败:%1</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="608"/>
        <source>[%1]  Patched ROM received: %2 bytes</source>
        <translation>[%1] 已接收修补后的 ROM:%2 字节</translation>
    </message>
    <message>
        <location filename="../src/cloud/CloudToolsDlg.cpp" line="618"/>
        <source>Network error (%1): %2</source>
        <translation>网络错误(%1):%2</translation>
    </message>
    <message>
        <source>This window uses the cloud service configured for RX14. The tabs separate diagnostic codes from account-based features.</source>
        <translation>此窗口使用 RX14 中配置的云服务。诊断故障码和需要账户权限的功能分在不同标签页。</translation>
    </message>
    <message>
        <source>The account token identifies your cloud account. It is optional for the free tier.</source>
        <translation>账户令牌用于识别你的云端账户。使用免费服务时可以留空。</translation>
    </message>
    <message>
        <source>Filter codes</source>
        <translation>筛选故障码</translation>
    </message>
    <message>
        <source>Available features</source>
        <translation>可用功能</translation>
    </message>
    <message>
        <source>Application log</source>
        <translation>应用日志</translation>
    </message>
    <message>
        <source>Set the server address and the optional account token.</source>
        <translation>设置服务器地址和可选的账户令牌。</translation>
    </message>
    <message>
        <source>Use Analyse ROM to look up diagnostic trouble codes (DTCs) for this file.</source>
        <translation>点击「分析 ROM」，查询该文件中的诊断故障码（DTC）。</translation>
    </message>
    <message>
        <source>Manufacturer code</source>
        <translation>厂商代码</translation>
    </message>
    <message>
        <source>Pro features require a cloud service token. Open Configure to enter it.</source>
        <translation>专业版功能需要云服务访问令牌。点击「配置」填写。</translation>
    </message>
</context>
<context>
    <name>CommandPalette</name>
    <message>
        <location filename="../src/commandpalette.cpp" line="147"/>
        <source>Search projects, maps, settings, actions…</source>
        <translation>搜索项目、映射图、设置、操作…</translation>
    </message>
    <message>
        <location filename="../src/commandpalette.cpp" line="182"/>
        <source>[Project]</source>
        <translation>[项目]</translation>
    </message>
    <message>
        <location filename="../src/commandpalette.cpp" line="183"/>
        <source>[Map]</source>
        <translation>[映射图]</translation>
    </message>
    <message>
        <location filename="../src/commandpalette.cpp" line="184"/>
        <source>[Action]</source>
        <translation>[操作]</translation>
    </message>
    <message>
        <location filename="../src/commandpalette.cpp" line="185"/>
        <source>[Setting]</source>
        <translation>[设置]</translation>
    </message>
    <message>
        <source>↑ ↓ Navigate  ·  Enter Open  ·  Esc Close</source>
        <translation>↑ ↓ 选择  ·  Enter 确认  ·  Esc 关闭</translation>
    </message>
    <message>
        <source>Command Palette</source>
        <translation>命令面板</translation>
    </message>
    <message>
        <source>No entries match this search.</source>
        <translation>没有找到匹配项。</translation>
    </message>
    <message>
        <source>No matches. Try a parameter name, a Chinese or English term, or a file offset.</source>
        <translation>没有匹配项。试试参数名、中文或英文术语，或文件偏移地址。</translation>
    </message>
    <message>
        <source>Search projects, calibration maps, settings, and actions…</source>
        <translation>搜索项目、标定图、设置和操作…</translation>
    </message>
    <message>
        <source>Search commands and projects</source>
        <translation>搜索命令和项目</translation>
    </message>
</context>
<context>
    <name>ConfigDialog</name>
    <message>
        <source>Changes have not been applied.</source>
        <translation>设置尚未应用。</translation>
    </message>
    <message>
        <source>This provider uses a fixed service address. You can select and copy it.</source>
        <translation>此服务商使用固定地址，你可以选中并复制。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="67"/>
        <source>Configuration</source>
        <translation>配置</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="108"/>
        <source>Colors</source>
        <translation>颜色</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="109"/>
        <source>Display</source>
        <translation>显示</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="110"/>
        <source>AI</source>
        <translation>AI</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="118"/>
        <source>Reset Defaults</source>
        <translation>恢复默认</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="671"/>
        <source>Interface Scale</source>
        <translation>界面缩放</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="680"/>
        <source>Automatic — match this display (recommended: %1%)</source>
        <translation>自动 — 匹配此显示器（推荐：%1%）</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="686"/>
        <source>Custom:</source>
        <translation>自定义：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="712"/>
        <source>Scaling is applied at startup — Apply offers a quick restart. Currently running at %1%. The range is capped at %2% so windows always fit this display.</source>
        <translation>缩放在启动时应用 — “应用”会提供快速重启。当前为 %1%。范围上限为 %2%，以确保窗口始终适合此显示器。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="765"/>
        <source>Restart to Rescale</source>
        <translation>重启以调整缩放</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="766"/>
        <source>The interface scale becomes %1% after a restart. Restart romHEX14 now?</source>
        <translation>重启后界面缩放将变为 %1%。现在重启 romHEX14 吗？</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="874"/>
        <location filename="../src/configdialog.cpp" line="879"/>
        <location filename="../src/configdialog.cpp" line="885"/>
        <location filename="../src/configdialog.cpp" line="895"/>
        <source>Save Theme As</source>
        <translation>主题另存为</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="875"/>
        <source>Theme name:</source>
        <translation>主题名称：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="875"/>
        <source>My Theme</source>
        <translation>我的主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="880"/>
        <location filename="../src/configdialog.cpp" line="923"/>
        <source>“%1” is a built-in theme name — pick another.</source>
        <translation>“%1”是内置主题名称 — 请另选一个。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="886"/>
        <source>A theme named “%1” already exists. Replace it?</source>
        <translation>已存在名为“%1”的主题。要替换它吗？</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="896"/>
        <source>Could not save the theme:
%1</source>
        <translation>无法保存主题：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="902"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ Theme “%1” saved&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ 主题“%1”已保存&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="917"/>
        <location filename="../src/configdialog.cpp" line="922"/>
        <location filename="../src/configdialog.cpp" line="929"/>
        <location filename="../src/configdialog.cpp" line="936"/>
        <source>Rename Theme</source>
        <translation>重命名主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="918"/>
        <source>New name:</source>
        <translation>新名称：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="930"/>
        <source>A theme named “%1” already exists.</source>
        <translation>已存在名为“%1”的主题。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="937"/>
        <source>Could not rename the theme:
%1</source>
        <translation>无法重命名主题：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="951"/>
        <location filename="../src/configdialog.cpp" line="957"/>
        <source>Delete Theme</source>
        <translation>删除主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="952"/>
        <source>Delete theme “%1”? Its file will be removed.</source>
        <translation>删除主题“%1”？其文件将被移除。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="958"/>
        <source>Could not delete the theme:
%1</source>
        <translation>无法删除主题：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="965"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ Theme “%1” deleted&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ 主题“%1”已删除&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="976"/>
        <source>Custom Theme</source>
        <translation>自定义主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="982"/>
        <location filename="../src/configdialog.cpp" line="989"/>
        <source>Export Theme</source>
        <translation>导出主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="983"/>
        <location filename="../src/configdialog.cpp" line="1005"/>
        <source>romHEX14 Themes (*.rx14theme);;All Files (*)</source>
        <translation>romHEX14 主题 (*.rx14theme);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="990"/>
        <source>Could not write the theme file:
%1</source>
        <translation>无法写入主题文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="995"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ Theme exported&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ 主题已导出&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1003"/>
        <location filename="../src/configdialog.cpp" line="1012"/>
        <location filename="../src/configdialog.cpp" line="1034"/>
        <source>Import Theme</source>
        <translation>导入主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1013"/>
        <source>Could not load the theme file:
%1</source>
        <translation>无法加载主题文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1035"/>
        <source>Could not add the theme to your library:
%1</source>
        <translation>无法将主题添加到您的库：
%1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1042"/>
        <source>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ Imported “%1”&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950;&apos;&gt;✓ 已导入“%1”&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1077"/>
        <source>OpenAI</source>
        <translation>OpenAI</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1154"/>
        <source>🔗 API Docs</source>
        <translation>🔗 API 文档</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1155"/>
        <source>Open official model documentation in web browser</source>
        <translation>在浏览器中打开官方模型文档</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1294"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="120"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="274"/>
        <source>Choose Color</source>
        <translation>选择颜色</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="366"/>
        <source>Theme Preset:</source>
        <translation>主题预设：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="800"/>
        <source>Custom</source>
        <translation>自定义</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="448"/>
        <source>Map Highlight Bands</source>
        <translation>地图高亮色带</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="119"/>
        <location filename="../src/configdialog.cpp" line="1294"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="161"/>
        <source>&lt;span style=&apos;color:#3fb950; font-weight:bold;&apos;&gt;✓ Settings applied&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#3fb950; font-weight:bold;&apos;&gt;✓ 设置已应用&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="408"/>
        <source>Save As…</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="409"/>
        <source>Save the current colors as a new theme</source>
        <translation>将当前颜色保存为新主题</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="410"/>
        <source>Rename…</source>
        <translation>重命名…</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="412"/>
        <source>Rename the selected theme (your themes only)</source>
        <translation>重命名所选主题（仅限您的主题）</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="413"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="415"/>
        <source>Delete the selected theme (built-in themes cannot be deleted)</source>
        <translation>删除所选主题（内置主题无法删除）</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="417"/>
        <source>Export…</source>
        <translation>导出…</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="418"/>
        <source>Save the current colors and 2D style as a theme file (.rx14theme)</source>
        <translation>将当前颜色和 2D 样式保存为主题文件（.rx14theme）</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="420"/>
        <source>Import…</source>
        <translation>导入…</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="421"/>
        <source>Load a theme file (.rx14theme) — it is added to your themes and previewed live</source>
        <translation>加载主题文件（.rx14theme）— 会添加到您的主题并实时预览</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="453"/>
        <source>Applied to map regions in the hex editor (cell tint + bar fill), 2D waveform bands, and map overlay table.</source>
        <translation>应用于十六进制编辑器中的地图区域（单元格着色 + 条形填充）、2D 波形色带及地图叠加表格。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="457"/>
        <source>Band 1 — Reds (maps 1, 6, 11...)</source>
        <translation>色带 1 — 红色 (地图 1, 6, 11...)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="458"/>
        <source>Band 2 — Blues (maps 2, 7, 12...)</source>
        <translation>色带 2 — 蓝色 (地图 2, 7, 12...)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="459"/>
        <source>Band 3 — Greens (maps 3, 8, 13...)</source>
        <translation>色带 3 — 绿色 (地图 3, 8, 13...)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="460"/>
        <source>Band 4 — Ambers (maps 4, 9, 14...)</source>
        <translation>色带 4 — 琥珀色 (地图 4, 9, 14...)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="461"/>
        <source>Band 5 — Purples (maps 5, 10, 15...)</source>
        <translation>色带 5 — 紫色 (地图 5, 10, 15...)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="465"/>
        <source>2D View — Curve Colors</source>
        <translation>2D 视图 — 曲线颜色</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="471"/>
        <source>Curve 1 — Row 0 (front)</source>
        <translation>曲线 1 — 行 0 (前)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="472"/>
        <source>Curve 2 — Row 1</source>
        <translation>曲线 2 — 行 1</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="473"/>
        <source>Curve 3 — Row 2</source>
        <translation>曲线 3 — 行 2</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="474"/>
        <source>Curve 4 — Row 3</source>
        <translation>曲线 4 — 行 3</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="475"/>
        <source>Curve 5 — Row 4</source>
        <translation>曲线 5 — 行 4</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="476"/>
        <source>Curve 6 — Row 5</source>
        <translation>曲线 6 — 行 5</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="477"/>
        <source>Curve 7 — Row 6</source>
        <translation>曲线 7 — 行 6</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="478"/>
        <source>Curve 8 — Row 7 (back)</source>
        <translation>曲线 8 — 行 7 (后)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="482"/>
        <source>Hex Editor</source>
        <translation>十六进制编辑器</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="486"/>
        <source>Cell area background</source>
        <translation>单元格区域背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="487"/>
        <source>Normal byte text</source>
        <translation>正常字节文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="488"/>
        <source>Modified byte text / bar</source>
        <translation>已修改字节文本 / 条</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="489"/>
        <source>Selected cell fill</source>
        <translation>选中单元格填充</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="490"/>
        <source>Offset column + sidebar</source>
        <translation>偏移列 + 侧边栏</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="491"/>
        <source>Column header background</source>
        <translation>列标题背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="492"/>
        <source>Column header text</source>
        <translation>列标题文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="493"/>
        <source>Bar view — default bar</source>
        <translation>条形视图 — 默认条</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="501"/>
        <source>Cell background (heat off)</source>
        <translation>单元格背景 (热图关)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="502"/>
        <source>Cell text (heat off)</source>
        <translation>单元格文本 (热图关)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="503"/>
        <source>Modified cell text (heat off)</source>
        <translation>已修改单元格文本 (热图关)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="504"/>
        <source>Grid lines (heat off)</source>
        <translation>网格线 (热图关)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="505"/>
        <source>X axis header background</source>
        <translation>X 轴标题背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="506"/>
        <source>X axis header text</source>
        <translation>X 轴标题文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="507"/>
        <source>Y axis header background</source>
        <translation>Y 轴标题背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="508"/>
        <source>Y axis header text</source>
        <translation>Y 轴标题文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="512"/>
        <source>2D Waveform View</source>
        <translation>2D 波形视图</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="516"/>
        <source>Plot background</source>
        <translation>绘图背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="517"/>
        <source>Major grid lines</source>
        <translation>主网格线</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="518"/>
        <source>Minor grid lines</source>
        <translation>次网格线</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="519"/>
        <source>ROM waveform line</source>
        <translation>ROM 波形线</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="520"/>
        <source>Overview / minimap strip</source>
        <translation>概览 / 小地图条</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="551"/>
        <source>Curve draw style — applies to the ROM waveform and map curves.</source>
        <translation>曲线绘制样式 — 应用于 ROM 波形和地图曲线。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="557"/>
        <source>Line</source>
        <translation>折线</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="558"/>
        <source>Line + points</source>
        <translation>折线 + 点</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="559"/>
        <source>Points only</source>
        <translation>仅点</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="560"/>
        <source>Bars</source>
        <translation>柱状</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="561"/>
        <source>Filled area</source>
        <translation>填充区域</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="563"/>
        <source>Curve shape</source>
        <translation>曲线形状</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="570"/>
        <location filename="../src/configdialog.cpp" line="577"/>
        <source> px</source>
        <translation> px</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="572"/>
        <source>Line thickness</source>
        <translation>线条粗细</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="578"/>
        <source>Auto</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="580"/>
        <source>Point size</source>
        <translation>点大小</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="582"/>
        <source>Fill area under the curve</source>
        <translation>填充曲线下方区域</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="601"/>
        <source>General UI</source>
        <translation>通用界面</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="606"/>
        <source>Main window backgrounds, panels, borders, and text.</source>
        <translation>主窗口背景、面板、边框和文本。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="608"/>
        <source>Window / MDI background</source>
        <translation>窗口 / MDI 背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="609"/>
        <source>Panel / toolbar background</source>
        <translation>面板 / 工具栏背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="610"/>
        <source>Borders and dividers</source>
        <translation>边框和分隔线</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="611"/>
        <source>Primary text</source>
        <translation>主要文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="612"/>
        <source>Secondary / dimmed text</source>
        <translation>次要 / 变暗文本</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="613"/>
        <source>Accent (links, selection)</source>
        <translation>强调色 (链接、选择)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="617"/>
        <source>Bars &amp; Layout</source>
        <translation>栏位与布局</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="621"/>
        <source>Top bar background</source>
        <translation>顶部栏背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="622"/>
        <source>Toolbar background</source>
        <translation>工具栏背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="623"/>
        <source>Status bar background</source>
        <translation>状态栏背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="624"/>
        <source>Project tree background</source>
        <translation>项目树背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="625"/>
        <source>Tree selection highlight</source>
        <translation>树选中高亮</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="626"/>
        <source>Button background</source>
        <translation>按钮背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="627"/>
        <source>Button text</source>
        <translation>按钮文字</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="628"/>
        <source>Input field background</source>
        <translation>输入框背景</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="629"/>
        <source>Input field border</source>
        <translation>输入框边框</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1076"/>
        <source>Claude (Anthropic)</source>
        <translation>Claude (Anthropic)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1078"/>
        <source>Qwen (Alibaba)</source>
        <translation>通义千问 (阿里巴巴)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1079"/>
        <source>DeepSeek</source>
        <translation>DeepSeek (深度求索)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1080"/>
        <source>Gemini (Google)</source>
        <translation>Gemini (Google)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1081"/>
        <source>Groq</source>
        <translation>Groq</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1082"/>
        <source>Ollama (local)</source>
        <translation>Ollama (本地)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1083"/>
        <source>LM Studio (local)</source>
        <translation>LM Studio (本地)</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1084"/>
        <source>Custom OpenAI-compat</source>
        <translation>自定义 OpenAI 兼容</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1094"/>
        <source>AI Provider Configuration</source>
        <translation>AI 提供商配置</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1098"/>
        <source>Configure the AI provider used by the AI Assistant panel. Settings are shared with the assistant.</source>
        <translation>配置 AI 助手面板使用的 AI 提供商。设置与助手共享。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1104"/>
        <source>Provider Settings</source>
        <translation>提供商设置</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1120"/>
        <source>Provider:</source>
        <translation>提供商：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1136"/>
        <source>API Key:</source>
        <translation>API 密钥：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1170"/>
        <source>Model:</source>
        <translation>型号：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1175"/>
        <source>Base URL:</source>
        <translation>基础 URL：</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1180"/>
        <source>Support Level Legend</source>
        <translation>支持级别说明</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1184"/>
        <location filename="../src/configdialog.cpp" line="1258"/>
        <source>Best — native API, full tool-calling and streaming</source>
        <translation>最佳 — 原生 API,完整支持工具调用与流式传输</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1185"/>
        <location filename="../src/configdialog.cpp" line="1259"/>
        <source>Good — OpenAI-compatible, tool-calling available</source>
        <translation>良好 — 兼容 OpenAI,支持工具调用</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1186"/>
        <location filename="../src/configdialog.cpp" line="1260"/>
        <source>Limited — compatibility varies, some features may not work</source>
        <translation>有限 — 兼容性不一,部分功能可能不可用</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="1189"/>
        <source>API keys are stored locally with obfuscation. Changes take effect when you click Apply.</source>
        <translation>API 密钥以混淆方式存储在本地。点击「应用」后生效。</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="497"/>
        <source>Map Overlay</source>
        <translation>地图叠加</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="649"/>
        <source>Map List</source>
        <translation>地图列表</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="656"/>
        <source>Show long map names (description)</source>
        <translation>显示完整地图名称（描述）</translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="663"/>
        <source>When enabled, the map list shows the full description after the short identifier (e.g. &quot;KFMIOP  Kennfeld Momentenindizierter Motor&quot;). The default follows the interface language: Chinese shows descriptions, other languages show short names.</source>
        <translation>启用后，地图列表会在简短标识符后显示完整描述（例如&quot;KFMIOP  Kennfeld Momentenindizierter Motor&quot;）。默认设置跟随界面语言：中文显示完整描述，其他语言显示短名称。</translation>
    </message>
    <message>
        <source>Settings applied.</source>
        <translation>设置已应用。</translation>
    </message>
    <message>
        <source>Theme changes preview immediately. Click Apply to keep them.</source>
        <translation>主题更改会立即预览，点击「应用」后保存。</translation>
    </message>
    <message>
        <source>An API key gives the assistant access to your provider account.</source>
        <translation>API 密钥用于授权助手访问服务商账户。</translation>
    </message>
    <message>
        <source>Base URL is the server address used to reach this provider.</source>
        <translation>Base URL 是连接此服务商的服务器地址。</translation>
    </message>
    <message>
        <source>API Docs</source>
        <translation>API 文档</translation>
    </message>
    <message>
        <source>Set up your workspace, display, and AI connection.</source>
        <translation>设置工作台外观、数据显示方式和 AI 连接。</translation>
    </message>
    <message>
        <source>Workspace</source>
        <translation>工作台</translation>
    </message>
    <message>
        <source>Data editors</source>
        <translation>数据编辑器</translation>
    </message>
    <message>
        <source>Visualizations</source>
        <translation>图表视图</translation>
    </message>
    <message>
        <source>Appearance &amp; Colors</source>
        <translation>外观与配色</translation>
    </message>
    <message>
        <source>Calibration Map List</source>
        <translation>标定图列表</translation>
    </message>
    <message>
        <source>Show full calibration map descriptions</source>
        <translation>显示完整标定图描述</translation>
    </message>
    <message>
        <source>Show the full description after the short identifier, such as KFMIOP. This is enabled by default in Chinese.</source>
        <translation>在短标识（如 KFMIOP）后显示完整描述。中文界面默认开启。</translation>
    </message>
    <message>
        <source>AI provider:</source>
        <translation>服务商：</translation>
    </message>
    <message>
        <source>AI model:</source>
        <translation>模型：</translation>
    </message>
    <message>
        <source>Service URL:</source>
        <translation>服务地址：</translation>
    </message>
    <message>
        <source>Provider API key</source>
        <translation>服务商 API 密钥</translation>
    </message>
    <message>
        <source>Settings sections</source>
        <translation>设置分类</translation>
    </message>
    <message>
        <source>Model name</source>
        <translation>模型名称</translation>
    </message>
    <message>
        <source>Choose a listed model or enter its exact name from the selected provider.</source>
        <translation>选择列表中的模型，或输入服务商提供的完整模型名称。</translation>
    </message>
    <message>
        <source>RX14 stores the key on this computer. Click Apply to save the settings.</source>
        <translation>RX14 将密钥保存在本机。点击「应用」保存设置。</translation>
    </message>
    <message>
        <source>Connection details</source>
        <translation>连接信息</translation>
    </message>
</context>
<context>
    <name>CreateMapDlg</name>
    <message>
        <location filename="../src/createmapdlg.cpp" line="25"/>
        <location filename="../src/createmapdlg.cpp" line="119"/>
        <source>Create Map</source>
        <translation>新建标定图</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="32"/>
        <source>Map templates</source>
        <translation>尺寸模板</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="39"/>
        <source>1D: %1×1 (curve)</source>
        <translation>1D：%1×1（曲线）</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="40"/>
        <source>User 1: 10×10</source>
        <translation>用户 1：10×10</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="41"/>
        <source>User 2: 16×16</source>
        <translation>用户 2：16×16</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="42"/>
        <source>User 3: 20×20</source>
        <translation>用户 3：20×20</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="43"/>
        <source>User 4: 8×8</source>
        <translation>用户 4：8×8</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="44"/>
        <source>User 5: 12×12</source>
        <translation>用户 5：12×12</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="59"/>
        <source>Name:</source>
        <translation>名称:</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="61"/>
        <source>e.g. KFMIOP_Torque_Request</source>
        <translation>例如 KFMIOP_Torque_Request</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="66"/>
        <source>Start address:</source>
        <translation>起始地址:</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="75"/>
        <source>Columns × Rows:</source>
        <translation>列 × 行：</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="91"/>
        <source>Cell size:</source>
        <translation>单元格大小：</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="101"/>
        <source>Data type:</source>
        <translation>数据类型：</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="103"/>
        <source>Unsigned</source>
        <translation>无符号</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="104"/>
        <source>Signed</source>
        <translation>有符号</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="125"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="170"/>
        <source>Total: %1 cells = %2 bytes</source>
        <translation>总计：%1 个单元格 = %2 字节</translation>
    </message>
    <message>
        <location filename="../src/createmapdlg.cpp" line="173"/>
        <source>  |  Selection: %1 bytes (%2%)</source>
        <translation> · 选区 %1 字节，本图占选区的 %2%</translation>
    </message>
    <message>
        <source>A calibration map gives a block of ROM data a name and a table shape. Use a template to fill its dimensions.</source>
        <translation>标定图为 ROM 中的一段数据指定名称和表格形状。可用模板填写行列数。</translation>
    </message>
    <message>
        <source>Hexadecimal position of the first value in the ROM file.</source>
        <translation>标定图第一个值在 ROM 文件中的位置，以十六进制表示。</translation>
    </message>
    <message>
        <source>8-bit (1 byte)</source>
        <translation>8 位（1 字节）</translation>
    </message>
    <message>
        <source>16-bit (2 bytes)</source>
        <translation>16 位（2 字节）</translation>
    </message>
    <message>
        <source>32-bit (4 bytes)</source>
        <translation>32 位（4 字节）</translation>
    </message>
    <message>
        <source>Choose how many bytes make up a single value.</source>
        <translation>选择每个标定值占用多少个字节。</translation>
    </message>
    <message>
        <source>Signed values can be negative. Unsigned values start at zero.</source>
        <translation>有符号值可以为负数，无符号值从零开始。</translation>
    </message>
    <message>
        <source>Map layout</source>
        <translation>标定图结构</translation>
    </message>
    <message>
        <source>Use a name you can find later. Leaving it empty uses the starting address in the name.</source>
        <translation>取一个方便日后查找的名字。留空时，名称会包含起始地址。</translation>
    </message>
    <message>
        <source>Columns</source>
        <translation>列数</translation>
    </message>
    <message>
        <source>Rows</source>
        <translation>行数</translation>
    </message>
</context>
<context>
    <name>DiffPanel</name>
    <message>
        <source>Compare the current ROM data from two open projects. Click a row to jump to that location in the files.</source>
        <translation>对照两个已打开项目的当前 ROM 数据。点一行即可在文件中跳到对应位置。</translation>
    </message>
    <message>
        <source>Reference A</source>
        <translation>基准 A</translation>
    </message>
    <message>
        <source>Compare B</source>
        <translation>对照 B</translation>
    </message>
    <message>
        <source>Align byte positions</source>
        <translation>对齐字节位置</translation>
    </message>
    <message>
        <source>An offset finds the matching bytes in B or the target when they start at a different position. Changing an offset only changes the comparison.</source>
        <translation>偏移量让不同起点的数据对齐，只影响比较位置。</translation>
    </message>
    <message>
        <source>Adjust offset by %1 bytes</source>
        <translation>将偏移量调整 %1 字节</translation>
    </message>
    <message>
        <source>The aligned position is the address in A plus this offset, in bytes.</source>
        <translation>以字节为单位，在 A 的地址上加这个偏移量，就是对齐后的位置。</translation>
    </message>
    <message>
        <source>Copy differences to a project</source>
        <translation>把差异复制到项目</translation>
    </message>
    <message>
        <source>Copying changes the working ROM of the target project. You can undo the copy in that project.</source>
        <translation>写入会改变目标项目的工作 ROM。可在目标项目中撤销这次写入。</translation>
    </message>
    <message>
        <source>Target C</source>
        <translation>目标 C</translation>
    </message>
    <message>
        <source>Write selected rows</source>
        <translation>写入所选行</translation>
    </message>
    <message>
        <source>Write listed rows</source>
        <translation>写入列表各行</translation>
    </message>
    <message>
        <source>Δ = B − A · &lt;span style=&apos;color:%1;&apos;&gt;+ B is higher&lt;/span&gt; · &lt;span style=&apos;color:%2;&apos;&gt;− B is lower&lt;/span&gt;</source>
        <translation>差值 Δ = B − A · &lt;span style=&apos;color:%1;&apos;&gt;+ B 较高&lt;/span&gt; · &lt;span style=&apos;color:%2;&apos;&gt;− B 较低&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Open two projects, then choose them above to compare their ROM data.</source>
        <translation>先打开两个项目，再从上面选择它们，比较各自的 ROM 数据。</translation>
    </message>
    <message>
        <source>Location in reference A. B and the target use their aligned locations.</source>
        <translation>这里显示基准 A 的地址。B 和目标使用各自对齐后的地址。</translation>
    </message>
    <message>
        <source>Differences by address</source>
        <translation>按地址查看差异</translation>
    </message>
    <message>
        <source>Choose a different project for A and B.</source>
        <translation>请给 A 和 B 各选一个不同的项目。</translation>
    </message>
    <message>
        <source>No complete values overlap at this offset and bit width. Check the alignment or bit width.</source>
        <translation>当前偏移量和位宽下，没有完整的数据可以对照。请检查对齐位置或位宽。</translation>
    </message>
    <message>
        <source>The compared values match in the aligned range.</source>
        <translation>已对齐并比较的范围内，数值全部一致。</translation>
    </message>
    <message>
        <source>%1 differences · first %2 listed · %3 bytes per value</source>
        <translation>%1 处差异 · 列出前 %2 处 · 每个值 %3 字节</translation>
    </message>
    <message>
        <source>%1 differences · %2 bytes per value</source>
        <translation>%1 处差异 · 每个值 %2 字节</translation>
    </message>
    <message>
        <source>Choose a target project to enable copying.</source>
        <translation>选好接收差异的目标项目后，就可以复制。</translation>
    </message>
    <message>
        <source>Choose a different project for the source and the target.</source>
        <translation>请分别选择取值来源和写入目标，它们应是不同的项目。</translation>
    </message>
    <message>
        <source>The selected target has no ROM data.</source>
        <translation>所选目标项目没有 ROM 数据。</translation>
    </message>
    <message>
        <source>Run a comparison with differences to enable copying.</source>
        <translation>比较结果里有差异时，才能复制。</translation>
    </message>
    <message>
        <source>Select rows in the table to write only those differences.</source>
        <translation>可先选中表格里的几行，再只写入这些差异。</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="91"/>
        <source>A:</source>
        <translation>A：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="95"/>
        <source>B:</source>
        <translation>B：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="121"/>
        <source>Nudge by %1 byte%2</source>
        <translation>微调 %1 字节%2</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="137"/>
        <source>Offset in bytes; %1 = %1 + offset</source>
        <translation>偏移量（字节）；%1 = %1 + 偏移</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="148"/>
        <source>B offset:</source>
        <translation>B 偏移：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="149"/>
        <source>C offset:</source>
        <translation>C 偏移：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="161"/>
        <source>Target:</source>
        <translation>目标：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="165"/>
        <source>Source:</source>
        <translation>取值来源：</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="166"/>
        <location filename="../src/diffpanel.cpp" line="203"/>
        <source>A</source>
        <translation>A</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="167"/>
        <location filename="../src/diffpanel.cpp" line="203"/>
        <source>B</source>
        <translation>B</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="171"/>
        <source>Reset align</source>
        <translation>重置对齐</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="173"/>
        <source>Clear all alignment regions for this pair</source>
        <translation>清除此配对的所有对齐区域</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="180"/>
        <source>Copy selected → Target</source>
        <translation>复制选中 → 目标</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="181"/>
        <source>Copy all → Target</source>
        <translation>全部复制 → 目标</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="189"/>
        <source>&lt;span style=&apos;color:#ff6b6b;&apos;&gt;● B &amp;gt; A (+)&lt;/span&gt;&amp;nbsp;&amp;nbsp;&lt;span style=&apos;color:#6ba8ff;&apos;&gt;● B &amp;lt; A (−)&lt;/span&gt;</source>
        <translation>&lt;span style=&apos;color:#ff6b6b;&apos;&gt;● B &amp;gt; A (+)&lt;/span&gt;&amp;nbsp;&amp;nbsp;&lt;span style=&apos;color:#6ba8ff;&apos;&gt;● B &amp;lt; A (−)&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="196"/>
        <location filename="../src/diffpanel.cpp" line="709"/>
        <source>No differences</source>
        <translation>无差异</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="203"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="203"/>
        <source>Δ</source>
        <translation>Δ</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="373"/>
        <source>— none —</source>
        <translation>— 无 —</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="607"/>
        <source>Pick two different projects to compare</source>
        <translation>选择两个不同的项目进行比较</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="614"/>
        <source>Empty data — nothing to compare</source>
        <translation>空数据 — 无内容可比较</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="624"/>
        <source>No alignment available</source>
        <translation>无可用对齐</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="713"/>
        <source>%1 differences  (showing first %2 — word size %3)</source>
        <translation>%1 处差异（显示前 %2 个 — 字长 %3）</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="718"/>
        <source>%1 differences  (word size: %2)</source>
        <translation>%1 个差异（字宽：%2）</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="723"/>
        <source>   ·   ΔB=%1, ΔC=%2</source>
        <translation>   ·   ΔB=%1, ΔC=%2</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="726"/>
        <source>   ·   %1 region(s)</source>
        <translation>   ·   %1 region(s)</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="810"/>
        <source>Apply selected diffs (%1 items)</source>
        <translation>应用所选差异（%1 项）</translation>
    </message>
    <message>
        <location filename="../src/diffpanel.cpp" line="811"/>
        <source>Apply all diffs (%1 items)</source>
        <translation>应用全部差异（%1 项）</translation>
    </message>
    <message>
        <source>A and B are the files or versions being compared. Δ is B minus A. Offsets align corresponding bytes when sequences start in different places.</source>
        <translation>A、B 是待比较的文件或版本，Δ 为 B 减 A。两段数据起始位置不同时，可用偏移量对齐对应字节。</translation>
    </message>
    <message>
        <source>The target receives bytes when you use the copy buttons.</source>
        <translation>使用复制按钮时，字节会写入此处选定的目标。</translation>
    </message>
    <message>
        <source>Compare files</source>
        <translation>比较文件</translation>
    </message>
    <message>
        <source>A plus sign means B has the higher value at that location. A minus sign means B has the lower value.</source>
        <translation>加号表示这个位置的 B 值更高。减号表示 B 值更低。</translation>
    </message>
</context>
<context>
    <name>DtcDialog</name>
    <message>
        <location filename="../src/dtcdialog.cpp" line="20"/>
        <location filename="../src/dtcdialog.cpp" line="467"/>
        <location filename="../src/dtcdialog.cpp" line="516"/>
        <source>DTC Manager</source>
        <translation>DTC 管理器</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="54"/>
        <source>DTC Manager — Diagnostic Trouble Codes</source>
        <translation>DTC 管理器 — 诊断故障代码</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="71"/>
        <source>Search by DFC name, P-code, or description... (e.g. P0420, Lambda, Catalyst)</source>
        <translation>按 DFC 名称、P 代码或描述搜索...（例如 P0420、Lambda、Catalyst）</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="86"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="86"/>
        <source>DTC Code</source>
        <translation>DTC 代码</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="86"/>
        <source>DFC Name</source>
        <translation>DFC 名称</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="86"/>
        <source>Control Mask</source>
        <translation>控制掩码</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="86"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="113"/>
        <source>Toggle Selected</source>
        <translation>切换选中</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="120"/>
        <source>All OFF</source>
        <translation>全部关闭</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="132"/>
        <source>Restore All</source>
        <translation>恢复全部</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="143"/>
        <source>Apply Changes</source>
        <translation>应用更改</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="150"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="410"/>
        <source>%1 DTCs total  |  %2 enabled  |  %3 disabled  |  %4 modified</source>
        <translation>共 %1 个 DTC  |  %2 已启用  |  %3 已禁用  |  %4 已修改</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="346"/>
        <source>Original: 0x%1</source>
        <translation>原始值：0x%1</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="482"/>
        <source>OFF</source>
        <translation>关</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="483"/>
        <source>ON</source>
        <translation>开</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/dtcdialog.cpp" line="488"/>
        <source>Modify %n DTC(s)</source>
        <translation>
            <numerusform>修改 %n 个 DTC</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="489"/>
        <source>This will rewrite ECU bytes that control diagnostic trouble codes. The change will be applied to the active ROM. A version snapshot will let you revert if needed.</source>
        <translation>这将重写控制 DTC 的 ECU 字节。更改将应用到活动 ROM。版本快照可让您在需要时恢复。</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="498"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="504"/>
        <source>Before DTC edit</source>
        <translation>DTC 编辑前</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="517"/>
        <source>%1 DTC(s) modified in ROM.

Remember to save the project and export the ROM.</source>
        <translation>已修改 ROM 中的 %1 个 DTC。

请记得保存项目并导出 ROM。</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="467"/>
        <source>No changes to apply.</source>
        <translation>无更改可应用。</translation>
    </message>
    <message>
        <location filename="../src/dtcdialog.cpp" line="61"/>
        <source>Alpha — currently supports Bosch ECUs only (MED17, ME17, EDC17). Requires A2L import with all VALUE maps selected.</source>
        <translation>测试版支持博世 MED17、ME17、EDC17。导入 A2L 标定说明时，需要勾选所有单值（VALUE）标定图。</translation>
    </message>
    <message>
        <source>DTC means Diagnostic Trouble Code. The list links fault codes to labels and descriptions for the open project.</source>
        <translation>DTC 即诊断故障码。列表显示当前项目中故障码对应的名称和说明。</translation>
    </message>
    <message>
        <source>Filter codes</source>
        <translation>筛选故障码</translation>
    </message>
    <message>
        <source>DFC is the name used by the ECU for this fault.</source>
        <translation>DFC 是 ECU 内部用来标识这项故障的名称。</translation>
    </message>
    <message>
        <source>The control mask is the stored value used to determine whether the fault check is enabled.</source>
        <translation>控制掩码是文件里用来判断这项故障检查是否启用的数值。</translation>
    </message>
    <message>
        <source>Fault check enabled</source>
        <translation>此故障检查已启用</translation>
    </message>
    <message>
        <source>Fault check disabled</source>
        <translation>此故障检查已关闭</translation>
    </message>
    <message>
        <source>No supported fault codes were found in this project. For a supported ECU, check that its A2L file and value maps have been imported.</source>
        <translation>当前项目里没有找到支持的故障码。如果 ECU 型号受支持，请确认已导入对应的 A2L 文件与单值标定图。</translation>
    </message>
    <message>
        <source>No fault codes match the filter. Clear the search to see the full list.</source>
        <translation>没有符合搜索条件的故障码。清空搜索框可查看全部。</translation>
    </message>
    <message>
        <source>No supported fault codes found</source>
        <translation>未找到可识别的故障码</translation>
    </message>
    <message>
        <source>No codes match the search</source>
        <translation>没有符合搜索条件的故障码</translation>
    </message>
    <message>
        <source>For a supported ECU, check that its A2L file and value maps have been imported.</source>
        <translation>如果 ECU 型号受支持，请确认已导入对应的 A2L 标定说明和单值标定图。</translation>
    </message>
    <message>
        <source>Clear the search box to see the full list.</source>
        <translation>清空搜索框可查看全部故障码。</translation>
    </message>
    <message>
        <source>On</source>
        <translation>开启</translation>
    </message>
    <message>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
</context>
<context>
    <name>FindSimilarMapsDlg</name>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="25"/>
        <source>Find similar maps — %1</source>
        <translation>查找相似标定图 · %1</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="41"/>
        <source>Threshold: 80%</source>
        <translation>阈值：80%</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="54"/>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="54"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="54"/>
        <source>Dims</source>
        <translation>维度</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="54"/>
        <source>Match</source>
        <translation>匹配</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="67"/>
        <source>Go to map</source>
        <translation>跳转到标定图</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="68"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="88"/>
        <source>Reference map could not be fingerprinted (invalid bounds or zero data).</source>
        <translation>参考标定图无法生成指纹（边界无效或数据为零）。</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="104"/>
        <source>Reference: &lt;b&gt;%1&lt;/b&gt; — %2×%3 cells, %4 bytes.  Other maps to compare: %5.</source>
        <translation>参考标定图：&lt;b&gt;%1&lt;/b&gt;（%2 × %3 个值，%4 字节）。待比较的其他标定图：%5 张。</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="134"/>
        <source> — no matches at this threshold.</source>
        <translation>在此阈值下无匹配</translation>
    </message>
    <message>
        <location filename="../src/edit/FindSimilarMapsDlg.cpp" line="140"/>
        <source>Threshold: %1%</source>
        <translation>阈值：%1%</translation>
    </message>
    <message>
        <source>Set the minimum match score, then double-click a result to open that map.</source>
        <translation>设置最低相似度，再双击结果打开对应标定图。</translation>
    </message>
    <message>
        <source>A higher threshold shows fewer, more similar maps.</source>
        <translation>门槛越高，保留的结果越少，且与参考标定图越相似。</translation>
    </message>
    <message>
        <source>Find similar maps</source>
        <translation>查找相似标定图</translation>
    </message>
    <message>
        <source>Matching maps</source>
        <translation>匹配的标定图</translation>
    </message>
</context>
<context>
    <name>FolderPropertiesDialog</name>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="20"/>
        <source>Folder Properties - %1</source>
        <translation>文件夹属性 · %1</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="25"/>
        <source>Folder Information</source>
        <translation>文件夹信息</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="29"/>
        <source>Folder Name:</source>
        <translation>文件夹名称：</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="32"/>
        <source>(Root)</source>
        <translation>（项目根目录）</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="40"/>
        <source>Parent Folder:</source>
        <translation>上级文件夹：</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="44"/>
        <source>Full Path:</source>
        <translation>完整路径：</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="47"/>
        <source>Direct Maps:</source>
        <translation>直接包含的标定图：</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="51"/>
        <source>Folder Comment / Description</source>
        <translation>文件夹备注</translation>
    </message>
    <message>
        <location filename="../src/folderpropertiesdlg.cpp" line="54"/>
        <source>Enter documentation notes for this map folder...</source>
        <translation>输入此标定图文件夹的说明…</translation>
    </message>
    <message>
        <source>Choose where this folder appears in the project tree. Root means the top level.</source>
        <translation>选择文件夹在项目树中的位置。「根目录」表示项目的最上层。</translation>
    </message>
    <message>
        <source>Number of maps directly in this folder.</source>
        <translation>这个数字统计直接放在本文件夹内的标定图。</translation>
    </message>
    <message>
        <source>Folder properties</source>
        <translation>文件夹属性</translation>
    </message>
    <message>
        <source>Rename the folder, move it in the project tree, or add notes for the maps it contains.</source>
        <translation>可以重命名文件夹、调整它在项目树中的位置，或给其中的标定图添加说明。</translation>
    </message>
    <message>
        <source>This name appears in the project tree.</source>
        <translation>这个名称会显示在项目树中。</translation>
    </message>
</context>
<context>
    <name>FrfImportDlg</name>
    <message>
        <source>Source file</source>
        <translation>源文件</translation>
    </message>
    <message>
        <source>No file selected</source>
        <translation>尚未选择文件</translation>
    </message>
    <message>
        <source>Select a decoded block to enable Save and Open.</source>
        <translation>选中已解码的数据块后，即可保存或作为项目打开。</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="29"/>
        <source>Import VAG FRF / ODX</source>
        <translation>导入 VAG FRF / ODX</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="44"/>
        <source>Container: %1  (%2 bytes)</source>
        <translation>容器：%1  (%2 字节)</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="50"/>
        <source>Keys are never shipped with romHEX14. For a raw .frf, supply the VW frf.key (XOR). Encrypted blocks additionally need a 32-byte AES file (16-byte key followed by 16-byte IV).</source>
        <translation>romHEX14 从不附带密钥。对于原始 .frf，请提供 VW frf.key (XOR)。加密块另需 32 字节的 AES 文件（16 字节密钥后接 16 字节 IV）。</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="72"/>
        <source>Browse…</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="78"/>
        <source>frf.key (XOR):</source>
        <translation>frf.key (XOR)：</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="79"/>
        <source>AES key+IV:</source>
        <translation>AES 密钥+IV：</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="87"/>
        <source>Extract</source>
        <translation>提取</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="105"/>
        <source>Block</source>
        <translation>块</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="105"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="105"/>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="105"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="124"/>
        <source>Save Block…</source>
        <translation>保存块…</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="125"/>
        <source>Open as Project</source>
        <translation>作为项目打开</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="130"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="141"/>
        <source>Select frf.key</source>
        <translation>选择 frf.key</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="142"/>
        <location filename="../src/frfimportdlg.cpp" line="151"/>
        <source>Key files (*.key *.bin);;All files (*)</source>
        <translation>密钥文件 (*.key *.bin);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="150"/>
        <source>Select AES key+IV file (32 bytes)</source>
        <translation>选择 AES 密钥+IV 文件（32 字节）</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="166"/>
        <source>Could not read the container file.</source>
        <translation>无法读取容器文件。</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="184"/>
        <source>Extraction failed at stage “%1”: %2</source>
        <translation>提取在阶段“%1”失败：%2</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="197"/>
        <source>%1 bytes</source>
        <translation>%1 字节</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="199"/>
        <source>Decoded%1%2</source>
        <translation>已解码%1%2</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="200"/>
        <source> · AES</source>
        <translation> · AES</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="201"/>
        <source> · LZSS</source>
        <translation> · LZSS</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="202"/>
        <source>Needs AES key</source>
        <translation>需要 AES 密钥</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="202"/>
        <source>Skipped</source>
        <translation>已跳过</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/frfimportdlg.cpp" line="212"/>
        <source>%n block(s) found</source>
        <translation>
            <numerusform>找到 %n 个块</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/frfimportdlg.cpp" line="213"/>
        <source> · %n decoded</source>
        <translation>
            <numerusform> · 已解码 %n 个</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="215"/>
        <source> · some blocks need an AES key/IV</source>
        <translation> · 部分块需要 AES 密钥/IV</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="246"/>
        <location filename="../src/frfimportdlg.cpp" line="254"/>
        <source>Save Block</source>
        <translation>保存块</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="247"/>
        <source>ROM files (*.bin);;All files (*)</source>
        <translation>ROM 文件 (*.bin);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="252"/>
        <source>Saved %1 bytes to %2</source>
        <translation>已将 %1 字节保存到 %2</translation>
    </message>
    <message>
        <location filename="../src/frfimportdlg.cpp" line="254"/>
        <source>Could not write the file.</source>
        <translation>无法写入文件。</translation>
    </message>
    <message>
        <source>Select a decoded block to save it or open it as a project.</source>
        <translation>选中已解码的数据块后，可将其保存或打开为项目。</translation>
    </message>
    <message>
        <source>Key files</source>
        <translation>密钥文件</translation>
    </message>
    <message>
        <source>Extracted blocks</source>
        <translation>提取的数据块</translation>
    </message>
    <message>
        <source>After extracting, select a decoded block to save it or open it as a project.</source>
        <translation>提取后，选中一行已解码的数据块，即可保存或作为项目打开。</translation>
    </message>
    <message>
        <source>Hexadecimal location assigned to the block in the ECU.</source>
        <translation>这块数据在 ECU 中的存放位置，以十六进制表示。</translation>
    </message>
</context>
<context>
    <name>HexCompareDlg</name>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="27"/>
        <source>Compare hex — side by side</source>
        <translation>十六进制并排比较</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="76"/>
        <source>(unnamed)</source>
        <translation type="unfinished">(未命名)</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="87"/>
        <source>Left:</source>
        <translation>左侧：</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="88"/>
        <source>Right:</source>
        <translation>右侧：</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="99"/>
        <source>no clusters</source>
        <translation>没有连续差异区段</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="107"/>
        <source>Jump to first difference cluster</source>
        <translation>跳到首个连续差异区段</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="108"/>
        <source>Previous cluster</source>
        <translation>上一个差异区段</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="109"/>
        <source>Next cluster</source>
        <translation>下一个差异区段</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="110"/>
        <source>Jump to last cluster</source>
        <translation>跳到最后一个差异区段</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="111"/>
        <source>Cluster:</source>
        <translation>差异区段：</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="141"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="226"/>
        <location filename="../src/hexcomparedlg.cpp" line="230"/>
        <source>—</source>
        <translation type="unfinished">—</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="262"/>
        <source>0 / 0</source>
        <translation>0 / 0</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="263"/>
        <source>- / %1</source>
        <translation>– / %1</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="273"/>
        <source>%1 / %2 · 0x%3–0x%4 · %5 of %6 bytes differ (%7%)</source>
        <translation>第 %1 段，共 %2 段 · 地址 0x%3–0x%4 · %6 个字节中有 %5 个不同（%7%）</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="299"/>
        <source>Pick two projects to compare.</source>
        <translation>选择两个待比较的项目。</translation>
    </message>
    <message>
        <location filename="../src/hexcomparedlg.cpp" line="305"/>
        <source>Size mismatch — Left=%1 B, Right=%2 B (byte-by-byte diff disabled).</source>
        <translation>文件大小不同。左侧 %1 字节，右侧 %2 字节，无法逐字节比较。</translation>
    </message>
    <message>
        <source>Read-only comparison at matching addresses. Scroll either table and the other follows.</source>
        <translation>按相同地址只读比较两份 ROM。滚动任意一张表，另一张会跟着滚动。</translation>
    </message>
    <message>
        <source>For equal-size ROMs, the byte match rate is the share of bytes with the same value at the same address.</source>
        <translation>两份 ROM 大小相同时，字节匹配率就是同一地址的数值相同的字节所占的比例。</translation>
    </message>
    <message>
        <source>Orange highlights bytes that differ at the same address. The arrows follow address order, including single-byte differences.</source>
        <translation>橙色标出同一地址的不同字节。箭头按地址顺序跳转，单个不同字节也能定位。</translation>
    </message>
    <message>
        <source>The rightmost color strip previews the whole ROM. Colors show byte values. The blue frame shows the current view. Click or drag to jump.</source>
        <translation>最右侧的颜色条是整份 ROM 的缩略图。颜色表示数值大小，蓝框标出当前查看范围。点击或拖动可跳转。</translation>
    </message>
    <message>
        <source>ROM overview strip</source>
        <translation>ROM 文件总览条</translation>
    </message>
    <message>
        <source>The length and color of each line reflect byte values in that part of the ROM. In the table, orange highlights bytes that differ at the same address.</source>
        <translation>每条横线的颜色和长短反映对应那段的字节数值。表格里的橙色标出两份 ROM 在同一地址的不同字节。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Byte match&lt;/b&gt; &lt;span style='color:%1; font-size:14pt; font-weight:700;'&gt;%2%&lt;/span&gt;  &lt;span style='color:%3;'&gt;· %4 differing bytes of %5&lt;/span&gt;</source>
        <translation>&lt;b&gt;字节匹配率&lt;/b&gt; &lt;span style='color:%1; font-size:14pt; font-weight:700;'&gt;%2%&lt;/span&gt;  &lt;span style='color:%3;'&gt;· %5 个字节中有 %4 个不同&lt;/span&gt;</translation>
    </message>
    <message>
        <source>Compare ROM bytes</source>
        <translation>ROM 字节比较</translation>
    </message>
    <message>
        <source>First ROM:</source>
        <translation>第一份 ROM：</translation>
    </message>
    <message>
        <source>Second ROM:</source>
        <translation>第二份 ROM：</translation>
    </message>
    <message>
        <source>Choose two ROMs to locate differences.</source>
        <translation>请选择两份 ROM 来定位差异。</translation>
    </message>
    <message>
        <source>No overlapping bytes to compare.</source>
        <translation>两份 ROM 没有可对照的共同地址。</translation>
    </message>
    <message>
        <source>No sections to jump to</source>
        <translation>没有可跳转的差异区段</translation>
    </message>
    <message>
        <source>Both selectors show the same project. Choose a different ROM to compare.</source>
        <translation>两侧目前是同一个项目。请选择另一份 ROM 来比较。</translation>
    </message>
    <message>
        <source>Both ROMs are empty.</source>
        <translation>两份 ROM 都没有数据。</translation>
    </message>
    <message>
        <source>Different sizes · A %1 B, B %2 B. Only shared addresses are compared.</source>
        <translation>两份 ROM 大小不同（A %1 字节，B %2 字节）。只对照两份 ROM 都有的地址。</translation>
    </message>
</context>
<context>
    <name>HexDiffListWidget</name>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="283"/>
        <source>Differences (%1)</source>
        <translation>差异 (%1)</translation>
    </message>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="174"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="175"/>
        <source>Length</source>
        <translation>长度</translation>
    </message>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="176"/>
        <source>Preview</source>
        <translation>预览</translation>
    </message>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="202"/>
        <location filename="../src/hexdifflistwidget.cpp" line="295"/>
        <source>Differences (0)</source>
        <translation>差异 (0)</translation>
    </message>
    <message>
        <location filename="../src/hexdifflistwidget.cpp" line="253"/>
        <source>No differences to list.</source>
        <translation>无差异可显示。</translation>
    </message>
</context>
<context>
    <name>HexDiffWaveform</name>
    <message>
        <location filename="../src/hexdiffwaveform.cpp" line="33"/>
        <source>Difference density across the file — click to jump</source>
        <translation>文件中的差异密度 — 点击跳转</translation>
    </message>
</context>
<context>
    <name>HexWidget</name>
    <message>
        <source>Copy selected bytes</source>
        <translation>复制选中的字节</translation>
    </message>
    <message>
        <source>Choose a ROM to view its bytes.</source>
        <translation>选择一份 ROM，即可查看其中的字节。</translation>
    </message>
    <message>
        <source>ROM overview</source>
        <translation>ROM 全文件缩略条</translation>
    </message>
    <message>
        <source>This strip shows the entire ROM. The outlined area is the part you can see in the table. Click or drag here to move there without changing bytes.</source>
        <translation>缩略条代表整份 ROM。边框圈出表格当前显示的位置。点击或拖动可以跳到其他位置，不会修改数据。</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="176"/>
        <source>Drag to change bytes per row</source>
        <translation>拖动可调整每行显示多少个字节。</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="200"/>
        <source>Marker</source>
        <translation>标记</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="200"/>
        <source>Comment</source>
        <translation>注释</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="212"/>
        <source>&lt;b&gt;Map: %1&lt;/b&gt;&lt;br&gt;Span: 0x%2 – 0x%3 (%4 bytes)</source>
        <translation>&lt;b&gt;标定图：%1&lt;/b&gt;&lt;br&gt;文件位置：0x%2 – 0x%3（%4 字节）</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="700"/>
        <source>%1×%2 (%3 Bit)</source>
        <translation>%1 × %2（每格 %3 位）</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="701"/>
        <source>%1 Bit</source>
        <translation>%1 位</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="708"/>
        <source>Map @ 0x%1: %2</source>
        <translation>地址 0x%1 的标定图：%2</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="710"/>
        <source>%1: %2</source>
        <translation>%1：%2</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1224"/>
        <source>Go to Address</source>
        <translation>转到地址</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1225"/>
        <source>Address (hex):</source>
        <translation>地址（十六进制）：</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1371"/>
        <source>Selection → Map…</source>
        <translation>选区 → 标定图…</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1385"/>
        <source>Edit selection</source>
        <translation>编辑选区</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1389"/>
        <source>Value +1</source>
        <translation>数值 +1</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1390"/>
        <source>Value −1</source>
        <translation>数值 −1</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1391"/>
        <source>Change absolute…</source>
        <translation>绝对值修改…</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1392"/>
        <source>Change relative…</source>
        <translation>相对值修改…</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1393"/>
        <source>Change by slider…</source>
        <translation>滑块修改…</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1394"/>
        <source>Round / limit…</source>
        <translation>取整 / 限制…</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1395"/>
        <source>Restore original value</source>
        <translation>恢复原始值</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1396"/>
        <source>Interpolate</source>
        <translation>插值</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1397"/>
        <source>Smooth</source>
        <translation>平滑</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1398"/>
        <source>Flatten</source>
        <translation>展平</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1409"/>
        <source>ASCII view</source>
        <translation>ASCII 视图</translation>
    </message>
    <message>
        <location filename="../src/hexwidget.cpp" line="1410"/>
        <source>Bar view</source>
        <translation>条形视图</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <source>Bars</source>
        <translation>数值条</translation>
    </message>
</context>
<context>
    <name>IntroWizard</name>
    <message>
        <location filename="../src/introwizard.cpp" line="116"/>
        <source>Skip</source>
        <translation>跳过</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="141"/>
        <source>Back</source>
        <translation>返回</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="149"/>
        <location filename="../src/introwizard.cpp" line="482"/>
        <source>Next  →</source>
        <translation>下一步  →</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="479"/>
        <source>Get Started  ✓</source>
        <translation>开始使用  ✓</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="330"/>
        <source>Welcome to romHEX 14</source>
        <translation>欢迎使用 romHEX 14</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="331"/>
        <source>Professional ECU calibration software with AI-powered assistance. Let’s take a quick tour of what you can do.</source>
        <translation>专业的 ECU 标定软件，配备 AI 智能辅助。让我们快速了解一下您可以做什么。</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="333"/>
        <source>✨ Quick tour — takes 30 seconds</source>
        <translation>✨ 快速导览 — 仅需 30 秒</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="340"/>
        <source>Full A2L / DAMOS Support</source>
        <translation>完整 A2L / DAMOS 支持</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="341"/>
        <source>Import A2L and DAMOS definition files to automatically detect maps, axes, scaling, and data types. Supports Bosch MED17, EDC17, ME7, Siemens, Continental, Denso and more.</source>
        <translation>导入 A2L 和 DAMOS 定义文件，自动检测 MAP 图、轴、缩放和数据类型。支持 Bosch MED17、EDC17、ME7、Siemens、Continental、Denso 等。</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="344"/>
        <source>✓ STD_AXIS · COM_AXIS · FIX_AXIS · COMPU_METHOD · RECORD_LAYOUT</source>
        <translation>✓ STD_AXIS · COM_AXIS · FIX_AXIS · COMPU_METHOD · RECORD_LAYOUT</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="351"/>
        <source>Visual Map Editor</source>
        <translation>可视化 MAP 图编辑器</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="352"/>
        <source>Edit maps with a professional overlay — toggleable heat map, 3D surface view, inline editing. Link modified ROMs to originals for automatic map address detection.</source>
        <translation>使用专业的叠加层编辑 MAP 图 — 可切换热力图、3D 曲面视图、内联编辑。将修改后的 ROM 链接到原始 ROM，实现自动 MAP 图地址检测。</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="355"/>
        <source>✓ Heat Map · 3D View · CSV Export · ROM Linking · Map Packs</source>
        <translation>✓ 热力图 · 3D 视图 · CSV 导出 · ROM 链接 · MAP 图包</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="362"/>
        <source>AI-Powered Tuning</source>
        <translation>AI 智能调校</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="363"/>
        <source>Chat with Claude AI to search maps, modify values, and perform common operations like decat, DPF delete, EGR off, pops &amp; bangs. All changes are versioned — roll back anytime.</source>
        <translation>与 Claude AI 对话来搜索 MAP 图、修改数值，并执行常见操作，如去三元催化、删除 DPF、关闭 EGR、放炮回火等。所有更改均有版本记录 — 随时可回滚。</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="366"/>
        <source>✓ 30+ Tools · Decat · DPF · EGR · Boost · Speed Limiter</source>
        <translation>✓ 30+ 工具 · Decat · DPF · EGR · Boost · Speed Limiter</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="379"/>
        <source>📝  Register Free</source>
        <translation>📝  免费注册</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="388"/>
        <source>🔑  Log In</source>
        <translation>🔑  登录</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="401"/>
        <source>Skip for now — you can register later</source>
        <translation>暂时跳过 — 稍后可以注册</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="410"/>
        <source>Create Your Account</source>
        <translation>创建您的账户</translation>
    </message>
    <message>
        <location filename="../src/introwizard.cpp" line="411"/>
        <source>Register for free to unlock AI map translation, cloud sync, and priority support. Already have an account? Log in to get started.</source>
        <translation>免费注册即可解锁 AI MAP 图翻译、云同步和优先支持。已有账户？登录即可开始使用。</translation>
    </message>
</context>
<context>
    <name>KPImportDlg</name>
    <message>
        <source>ECU</source>
        <translation>ECU</translation>
    </message>
    <message>
        <source>Address range: 0x%1–0x%2 · ROM in file: %3 bytes</source>
        <translation>地址范围 0x%1–0x%2 · 文件内 ROM %3 字节</translation>
    </message>
    <message>
        <source>Enter hexadecimal offsets.</source>
        <translation>偏移量用十六进制填写。</translation>
    </message>
    <message>
        <source>Include maps without a byte dump</source>
        <translation>包含没有字节数据的标定图</translation>
    </message>
    <message>
        <source>%1 of %2 checked</source>
        <translation>已勾选 %1 / %2</translation>
    </message>
    <message>
        <source>Select at least one map to continue.</source>
        <translation>至少勾选一张标定图才能继续。</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="269"/>
        <source>Import Map Pack</source>
        <translation>导入标定图包</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="322"/>
        <source>You are about to import &lt;b&gt;%1&lt;/b&gt; map(s) like &lt;i&gt;%2&lt;/i&gt;</source>
        <translation>即将导入 &lt;b&gt;%1&lt;/b&gt; 个图表,例如 &lt;i&gt;%2&lt;/i&gt;</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="326"/>
        <source>Address range: 0x%1 .. 0x%2  |  ECU: %3 %4  |  ROM in file: %5 bytes</source>
        <translation>地址范围: 0x%1 .. 0x%2  |  ECU: %3 %4  |  文件ROM: %5 字节</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="340"/>
        <location filename="../src/kpimportdlg.cpp" line="657"/>
        <source>Address match: %1% of maps within current ROM (%2 / %3)  |  Project ROM size: %4 bytes</source>
        <translation>地址匹配:%2 / %3 个图表位于当前 ROM 范围内 (%1%)  |  项目 ROM 大小:%4 字节</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="351"/>
        <source>ROM overview:</source>
        <translation>ROM 概览:</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="377"/>
        <source>Offset</source>
        <translation>偏移</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="382"/>
        <source>Offset 1 (+):</source>
        <translation>偏移 1 (+):</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="385"/>
        <source>Positive hex offset added to all map addresses (e.g. 1A0000)</source>
        <translation>加到所有图表地址上的正向十六进制偏移(例如 1A0000)</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="387"/>
        <location filename="../src/kpimportdlg.cpp" line="394"/>
        <source>hex</source>
        <translation>十六进制</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="389"/>
        <source>Offset 2 (-):</source>
        <translation>偏移 2 (-):</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="392"/>
        <source>Negative hex offset subtracted from all map addresses (e.g. 800000)</source>
        <translation>从所有图表地址减去的负向十六进制偏移(例如 800000)</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="396"/>
        <source>Automatically</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="397"/>
        <source>Try to determine the correct offset automatically</source>
        <translation>自动尝试确定正确的偏移量</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="409"/>
        <source>Duplicates</source>
        <translation>重复项</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="414"/>
        <source>Avoid duplicates</source>
        <translation>避免重复</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="422"/>
        <source>when comparing:</source>
        <translation>比较时：</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="425"/>
        <source>Ignore axis</source>
        <translation>忽略坐标轴</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="426"/>
        <source>Ignore texts</source>
        <translation>忽略文本</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="446"/>
        <source>Import options</source>
        <translation>导入选项</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="451"/>
        <source>Map values</source>
        <translation>标定值</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="455"/>
        <source>Map structure</source>
        <translation>标定图定义</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="462"/>
        <source>Also maps for which no hexdump is available</source>
        <translation>也包含没有原始字节数据的标定图</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="464"/>
        <source>Also import empty folders</source>
        <translation>同时导入空文件夹</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="478"/>
        <source>Mark imported maps</source>
        <translation>标记已导入图表</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="483"/>
        <source>Icon map:</source>
        <translation>图标映射:</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="485"/>
        <source>(none)</source>
        <translation>（无）</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="488"/>
        <source>Prefix map name:</source>
        <translation>图表名前缀:</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="490"/>
        <source>e.g. KP_</source>
        <translation>例如 KP_</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="493"/>
        <source>Parent folder:</source>
        <translation>父目录:</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="495"/>
        <source>e.g. KP Import</source>
        <translation>例如 KP Import</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="502"/>
        <source></source>
        <translation></translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="502"/>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="502"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="503"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="503"/>
        <source>Size</source>
        <translation type="unfinished">大小</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="503"/>
        <source>Unit</source>
        <translation type="unfinished">单位</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="504"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="504"/>
        <source>Folder</source>
        <translation>文件夹</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="566"/>
        <source>%1x%2 elements (%3 bytes, %4-bit %5)</source>
        <translation>%1 × %2 个值（%3 字节，%4 位%5）</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="571"/>
        <source>signed</source>
        <translation>有符号</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="571"/>
        <source>unsigned</source>
        <translation>无符号</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="590"/>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="591"/>
        <source>Select none</source>
        <translation>全不选</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="605"/>
        <source>OK</source>
        <translation>确定</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="611"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="668"/>
        <source>(negative)</source>
        <translation>(负向)</translation>
    </message>
    <message>
        <source>Include calibration values supplied by the map pack.</source>
        <translation>同时导入标定图包中提供的标定数值。</translation>
    </message>
    <message>
        <source>Include map definitions such as names, dimensions, addresses, and axes.</source>
        <translation>导入标定图定义，包括名称、行列数、地址及坐标轴等。</translation>
    </message>
    <message>
        <source>Skip definitions that match maps already in the project.</source>
        <translation>跳过与项目中现有标定图重复的定义。</translation>
    </message>
    <message>
        <source>Map: a table with rows and columns.</source>
        <translation>表格（MAP）：由行和列组成。</translation>
    </message>
    <message>
        <source>Curve: values arranged along one axis.</source>
        <translation>曲线（CURVE）：数值沿一个坐标轴排列。</translation>
    </message>
    <message>
        <source>Value: a single calibration value.</source>
        <translation>数值：在这里表示表格、曲线之外的标定值。</translation>
    </message>
    <message>
        <source>Review which maps to import and where they sit in the current ROM.</source>
        <translation>核对要导入的标定图，以及它们在当前 ROM 中的位置。</translation>
    </message>
    <message>
        <source>Maps to import</source>
        <translation>待导入标定图</translation>
    </message>
    <message>
        <source>Import Selected</source>
        <translation>导入所选</translation>
    </message>
    <message>
        <source>Table</source>
        <translation>表格</translation>
    </message>
    <message>
        <source>Curve</source>
        <translation>曲线</translation>
    </message>
    <message>
        <source>Value</source>
        <translation>数值</translation>
    </message>
</context>
<context>
    <name>MainWindow</name>
    <message>
        <source> · ROM data unchanged.</source>
        <translation> · ROM 数据保持原样。</translation>
    </message>
    <message>
        <source>Save a ROM copy for later review or prepare a delivery folder with the exact BIN and its report.</source>
        <translation>可保存 ROM 副本供复核，也可将同一份 BIN 和对应报告保存到交付文件夹。</translation>
    </message>
    <message>
        <source>File fingerprints</source>
        <translation>文件指纹</translation>
    </message>
    <message>
        <source>Output</source>
        <translation>导出文件</translation>
    </message>
    <message>
        <source>Rollback baseline</source>
        <translation>回退基准</translation>
    </message>
    <message>
        <source>Use the identifier shown by the compatible reader/writer.</source>
        <translation>以适配的读写工具显示的标定 ID 为准。</translation>
    </message>
    <message>
        <source>Correct and verify the copy to unlock delivery.</source>
        <translation>请先修正导出副本并重新通过校验。</translation>
    </message>
    <message>
        <source>Delivery requires a passing checksum. You can still save a ROM copy.</source>
        <translation>校验通过后才能生成交付文件夹。当前仍可保存 ROM 副本。</translation>
    </message>
    <message>
        <source>Delivery requires a rollback baseline of the same size.</source>
        <translation>准备交付前需要一份大小相同的回退基准。</translation>
    </message>
    <message>
        <source>Add the controller hardware and software IDs in Project Properties.</source>
        <translation>请先在「项目属性」中补充控制器的硬件号和软件号。</translation>
    </message>
    <message>
        <source>Enter the target calibration ID to continue.</source>
        <translation>请填写目标标定 ID。</translation>
    </message>
    <message>
        <source>Confirm the controller, rollback file and reviewed evidence to continue.</source>
        <translation>请核对控制器、回退文件和证据，再勾选确认。</translation>
    </message>
    <message>
        <source>Ready to save the BIN and its matching report.</source>
        <translation>可保存 BIN 和与其匹配的报告。</translation>
    </message>
    <message>
        <source>%1 bytes · SHA-256</source>
        <translation>%1 字节 · SHA-256</translation>
    </message>
    <message>
        <source>Passed</source>
        <translation>已通过</translation>
    </message>
    <message>
        <source>Mismatch</source>
        <translation>不匹配</translation>
    </message>
    <message>
        <source>Unverified</source>
        <translation>未校验</translation>
    </message>
    <message>
        <source>Verification error</source>
        <translation>校验错误</translation>
    </message>
    <message>
        <source>Algorithm: %1</source>
        <translation>校验算法 %1</translation>
    </message>
    <message>
        <source>Correction returned a different file size. The existing export copy is still selected.</source>
        <translation>修正后的文件长度发生变化，导出仍会使用修正前的数据。</translation>
    </message>
    <message>
        <source>%1 definitions share a name with an existing map at a different address. They will be kept separately.</source>
        <translation>%1 项定义和已有标定图同名，但地址不同。它们会分别保留。</translation>
    </message>
    <message>
        <source>&lt;tr&gt;&lt;td style='padding:2px 12px;'&gt;Selected definitions:&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/td&gt;&lt;/tr&gt;</source>
        <translation>&lt;tr&gt;&lt;td style='padding:2px 12px;'&gt;选中的定义&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/td&gt;&lt;/tr&gt;</translation>
    </message>
    <message>
        <source>A2L identity or layout needs review</source>
        <translation>需要复核 A2L 的控制器标识或数据布局</translation>
    </message>
    <message>
        <source>A2L import applied %1 definitions.</source>
        <translation>已应用 %1 项 A2L 定义。</translation>
    </message>
    <message>
        <source>A2L import preview</source>
        <translation>A2L 导入预览</translation>
    </message>
    <message>
        <source>Add %1 definitions and update %2 matches. Existing names, notes and folders stay intact.</source>
        <translation>新增 %1 项，更新 %2 项匹配定义。保留已有名称、笔记和文件夹。</translation>
    </message>
    <message>
        <source>Add %1 definitions. Leave %2 matches unchanged.</source>
        <translation>新增 %1 项，保留 %2 项匹配定义。</translation>
    </message>
    <message>
        <source>All selected definitions are already in the project.</source>
        <translation>选中的定义已全部存在于项目中。</translation>
    </message>
    <message>
        <source>Append only · keep existing definitions</source>
        <translation>仅新增 · 保留现有定义</translation>
    </message>
    <message>
        <source>Apply definitions</source>
        <translation>应用定义</translation>
    </message>
    <message>
        <source>I reviewed the address mapping and want to remove the existing definitions.</source>
        <translation>我已核对地址，确认移除项目中的现有定义。</translation>
    </message>
    <message>
        <source>I verified that this A2L matches the current ROM.</source>
        <translation>我已核对这份 A2L 与当前 ROM 的匹配关系。</translation>
    </message>
    <message>
        <source>Import A2L</source>
        <translation>导入 A2L</translation>
    </message>
    <message>
        <source>Merge · update matching name and address</source>
        <translation>合并 · 更新名称和地址均相同的定义</translation>
    </message>
    <message>
        <source>Preview A2L import</source>
        <translation>预览 A2L 导入</translation>
    </message>
    <message>
        <source>Replace %1 existing definitions with %2 selected definitions.</source>
        <translation>用选中的 %2 项定义替换现有的 %1 项定义。</translation>
    </message>
    <message>
        <source>Replace · remove the project's current definitions</source>
        <translation>替换 · 移除项目中的现有定义</translation>
    </message>
    <message>
        <source>Review the definitions before applying them. Import changes project metadata and preserves the ROM bytes.</source>
        <translation>先核对定义和地址，再确认导入。导入只改项目里的定义，ROM 字节保持原样。</translation>
    </message>
    <message>
        <source>Sampled layout evidence</source>
        <translation>数据布局抽查</translation>
    </message>
    <message>
        <source>The A2L hardware/software identifier was not found in this ROM. Verify it with the original file before proceeding.</source>
        <translation>当前 ROM 未检出 A2L 声明的控制器标识。请先对照来源文件核验。</translation>
    </message>
    <message>
        <source>The sampled layout checks were weak. Verify the ECU version and a known map before proceeding.</source>
        <translation>数据布局的抽查未达到预期。先核对 ECU 版本，再确认一张已知的标定图。</translation>
    </message>
    <message>
        <source>There was not enough identity or layout evidence to verify this definition.</source>
        <translation>现有控制器标识和布局证据不足，无法确认这份定义的适配性。</translation>
    </message>
    <message>
        <source>This file does not contain any usable A2L characteristics.</source>
        <translation>文件中没有可用的 A2L 参数定义。</translation>
    </message>
    <message>
        <source>%1 bytes · SHA-256 %2
%3</source>
        <translation>%1 字节 · SHA-256 %2
%3</translation>
    </message>
    <message>
        <source>%1 changed bytes · %2 outside known map cells</source>
        <translation>共变更 %1 字节，%2 字节位于已知标定图的数据格之外。</translation>
    </message>
    <message>
        <source>Baseline SHA-256 %1</source>
        <translation>基准文件 SHA-256 %1</translation>
    </message>
    <message>
        <source>Changes cannot be checked without a baseline of the same size.</source>
        <translation>缺少大小相同的基准文件，无法核对改动。</translation>
    </message>
    <message>
        <source>Changes versus baseline</source>
        <translation>与基准文件的差异</translation>
    </message>
    <message>
        <source>Choose a new delivery folder name</source>
        <translation>为交付文件夹选择新名称</translation>
    </message>
    <message>
        <source>Choose a new file to keep the source ROM and project intact.</source>
        <translation>请选择新的文件名，以保留源 ROM 和项目文件。</translation>
    </message>
    <message>
        <source>Correct and verify the export copy</source>
        <translation>修正导出副本的校验和并复核</translation>
    </message>
    <message>
        <source>Correction failed: %1</source>
        <translation>校验和修正失败。%1</translation>
    </message>
    <message>
        <source>Could not create the delivery folder. %1</source>
        <translation>无法创建交付文件夹。%1</translation>
    </message>
    <message>
        <source>Could not write %1.
%2</source>
        <translation>无法写入 %1。
%2</translation>
    </message>
    <message>
        <source>Could not open %1.
%2</source>
        <translation>无法打开 %1。
%2</translation>
    </message>
    <message>
        <source>Delivery files saved to %1</source>
        <translation>交付文件已保存至 %1</translation>
    </message>
    <message>
        <source>Delivery folder (*.rx14-delivery)</source>
        <translation>交付文件夹 (*.rx14-delivery)</translation>
    </message>
    <message>
        <source>Delivery requires a verified checksum, controller details and a rollback baseline.</source>
        <translation>生成交付文件夹前，需要通过校验并核对控制器资料及回退基准。</translation>
    </message>
    <message>
        <source>First outside range: 0x%1–0x%2</source>
        <translation>第一段图外变更位于 0x%1–0x%2。</translation>
    </message>
    <message>
        <source>I reviewed the file differences and the available log evidence.</source>
        <translation>我已复核文件差异和现有日志证据。</translation>
    </message>
    <message>
        <source>I verified the target hardware, software and calibration ID, and identified the rollback file.</source>
        <translation>我已核对目标硬件、软件和标定 ID，并已确认回退文件。</translation>
    </message>
    <message>
        <source>Log evidence for this version</source>
        <translation>这份数据关联的日志</translation>
    </message>
    <message>
        <source>Mismatch — checksum did not pass.</source>
        <translation>校验不匹配。当前数据未通过校验。</translation>
    </message>
    <message>
        <source>No comparable rollback baseline.</source>
        <translation>没有可比对的回退基准。</translation>
    </message>
    <message>
        <source>No log evidence is linked to these exact ROM bytes.</source>
        <translation>当前这份 ROM 数据未关联日志证据。</translation>
    </message>
    <message>
        <source>Not verified — no checksum algorithm identified.</source>
        <translation>未校验。没有识别到可用的算法。</translation>
    </message>
    <message>
        <source>Not verified — this checksum is unsupported on this platform.</source>
        <translation>未校验。本平台暂不支持这项算法。</translation>
    </message>
    <message>
        <source>Open a project with ROM data first. The report compares the current ROM to a baseline.</source>
        <translation>请先打开一个包含 ROM 数据的项目。报告会将当前 ROM 与基准数据比较。</translation>
    </message>
    <message>
        <source>Original ROM snapshot embedded in this project</source>
        <translation>项目内嵌的原始 ROM 快照</translation>
    </message>
    <message>
        <source>Output file and rollback baseline</source>
        <translation>输出文件与回退基准</translation>
    </message>
    <message>
        <source>ROM export review</source>
        <translation>导出 ROM 前的检查</translation>
    </message>
    <message>
        <source>Review the exact bytes you are saving. RX14 creates files for your reader/writer; no ECU is connected here.</source>
        <translation>核对准备保存的数据。导出的文件可交给匹配的读写工具进一步验证，当前步骤只保存文件。</translation>
    </message>
    <message>
        <source>Save ROM copy…</source>
        <translation>保存 ROM 副本…</translation>
    </message>
    <message>
        <source>Save delivery folder…</source>
        <translation>保存交付文件夹…</translation>
    </message>
    <message>
        <source>Target calibration ID</source>
        <translation>目标标定 ID</translation>
    </message>
    <message>
        <source>Target calibration ID from the supported flashing tool</source>
        <translation>输入适配的读写工具显示的目标标定 ID</translation>
    </message>
    <message>
        <source>The corrected copy did not pass verification: %1</source>
        <translation>修正后的副本未通过校验。%1</translation>
    </message>
    <message>
        <source>The delivery destination already exists. Choose a new name.</source>
        <translation>目标位置已经存在。请使用新名称。</translation>
    </message>
    <message>
        <source>This version contains no ROM data.</source>
        <translation>这个版本没有 ROM 数据。</translation>
    </message>
    <message>
        <source>Verification failed — the checksum could not be read.</source>
        <translation>校验失败。未能完成校验运算。</translation>
    </message>
    <message>
        <source>Verified — checksum passed.</source>
        <translation>已验证。校验结果通过。</translation>
    </message>
    <message>
        <source>Version and controller</source>
        <translation>文件版本与控制器</translation>
    </message>
    <message>
        <source>Version: %1
Hardware: %2
Software: %3</source>
        <translation>版本 %1
硬件号 %2
软件号 %3</translation>
    </message>
    <message>
        <source>Checksum correction changed the ROM size.</source>
        <translation>校验修正返回的数据长度发生变化。</translation>
    </message>
    <message>
        <source>Could not apply the corrected checksum to the project.</source>
        <translation>无法将修正后的校验值应用到项目。</translation>
    </message>
    <message>
        <source>Recalculate and write checksum for:

ECU: %1
Algorithm: %2

This changes the working ROM and can be undone. With autosave on, RX14 will also save the project.</source>
        <translation>重新计算并写入校验值。

ECU %1
算法 %2

这会改动工作 ROM，可以撤销。开启自动保存时，RX14 还会写入项目文件。</translation>
    </message>
    <message>
        <source>Open Recovery Copy…</source>
        <translation>打开恢复副本…</translation>
    </message>
    <message>
        <source>Recovery Copies</source>
        <translation>恢复副本</translation>
    </message>
    <message>
        <source>Save Recovered Project</source>
        <translation>保存恢复的项目</translation>
    </message>
    <message>
        <source>Choose a different file name to preserve the original project and its recovery copy.</source>
        <translation>请使用不同的文件名，以保留原项目及其恢复副本。</translation>
    </message>
    <message>
        <source>A recovery copy could not be written. Keep this project open to retain the changes.</source>
        <translation>未能写入恢复副本。请保持项目打开，以保留这次改动。</translation>
    </message>
    <message>
        <source>Unsaved changes</source>
        <translation>当时未保存的改动</translation>
    </message>
    <message>
        <source>Previously saved version</source>
        <translation>上一版已保存项目</translation>
    </message>
    <message>
        <source>Choose a copy to open as a new unsaved project. Use Save As to keep the recovered changes in a separate file.</source>
        <translation>选中副本后，以未保存的新项目打开。需要保留恢复的改动时，请另存为新文件。</translation>
    </message>
    <message>
        <source>Available recovery copies</source>
        <translation>可打开的恢复副本</translation>
    </message>
    <message>
        <source>Copy type</source>
        <translation>副本类型</translation>
    </message>
    <message>
        <source>Copy time</source>
        <translation>副本写入时间</translation>
    </message>
    <message>
        <source>No recovery copies are listed. Browse for a copy saved elsewhere.</source>
        <translation>列表里还没有恢复副本。你也可以浏览并打开保存在其他位置的副本。</translation>
    </message>
    <message>
        <source>Browse for a Copy…</source>
        <translation>浏览其他副本…</translation>
    </message>
    <message>
        <source>Open as Separate Project</source>
        <translation>作为新项目打开</translation>
    </message>
    <message>
        <source>Recovery file: %1</source>
        <translation>恢复文件：%1</translation>
    </message>
    <message>
        <source>Original project: %1</source>
        <translation>原项目：%1</translation>
    </message>
    <message>
        <source>Unsaved recovery copies are available in Project → Open Recovery Copy.</source>
        <translation>发现未保存的恢复副本。可从「项目 → 打开恢复副本」查看。</translation>
    </message>
    <message>
        <source>The project was saved, but its previous version could not be copied to recovery.</source>
        <translation>项目已保存，上一版未能复制到恢复目录。</translation>
    </message>
    <message>
        <source>The project was saved, but its tuning branches could not be copied to the new folder.</source>
        <translation>项目已保存，调校分支未能复制到新目录。</translation>
    </message>
    <message>
        <source>Could not save %1.
%2</source>
        <translation>无法保存 %1。
%2</translation>
    </message>
    <message>
        <source>A recovery copy is available from the Project menu.</source>
        <translation>可从「项目 → 打开恢复副本」找回当前改动。</translation>
    </message>
    <message>
        <source>Recovery projects (*.rx14proj *.autosave *.tmp);;All Files (*)</source>
        <translation>恢复项目 (*.rx14proj *.autosave *.tmp);;所有文件 (*)</translation>
    </message>
    <message>
        <source>Could not read the recovery copy.
%1</source>
        <translation>无法读取恢复副本。
%1</translation>
    </message>
    <message>
        <source>%1 (recovered)</source>
        <translation>%1（已恢复）</translation>
    </message>
    <message>
        <source>Recovery copy opened. Save it as a separate project to keep the recovered changes.</source>
        <translation>恢复副本已打开。请另存为项目来保留恢复的改动。</translation>
    </message>
    <message>
        <source>Save failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <source>Find a Map by Goal</source>
        <translation>按目标找标定图</translation>
    </message>
    <message>
        <source>ECU Training</source>
        <translation>ECU 教学模式</translation>
    </message>
    <message>
        <source>Learn ECU calibration and rehearse flashing with a sample.</source>
        <translation>从零学 ECU 标定，用示例练习标定和刷写流程。</translation>
    </message>
    <message>
        <source>Guide for the Current File</source>
        <translation>当前文件跟练</translation>
    </message>
    <message>
        <source>Open an existing RX14 project, import a ROM into a new project, or start an offline exercise with sample data.</source>
        <translation>可以打开已有 RX14 项目、导入 ROM 来新建项目，或者使用示例数据做离线练习。</translation>
    </message>
    <message>
        <source>Import ROM…</source>
        <translation>导入 ROM…</translation>
    </message>
    <message>
        <source>Open Sample Exercise</source>
        <translation>打开示例练习</translation>
    </message>
    <message>
        <source>Open an RX14 project or ROM first. You can also use the offline exercise in ECU Training.</source>
        <translation>请先打开一个 RX14 项目或 ROM。你也可以在 ECU 教学模式里用示例离线练习。</translation>
    </message>
    <message>
        <source>Finish the current cell edit before changing the preview.</source>
        <translation>请先结束当前单元格编辑，再切换预览。</translation>
    </message>
    <message>
        <source>Target boost pressure. The ECU uses engine speed and load to look up the boost pressure it is aiming for. The table shows a target, which can differ from measured pressure.</source>
        <translation>目标增压压力。发动机电脑按转速和负荷查表，得到希望达到的增压压力。表里是目标值，实际压力可能和它不同。</translation>
    </message>
    <message>
        <source>Diagnostic threshold. The diagnostic logic compares a reading with this limit. The source definition identifies the reading.</source>
        <translation>诊断阈值。发动机电脑把读数和这个界限比较。具体是哪项读数，以原始标定定义为准。</translation>
    </message>
    <message>
        <source>Accelerator pedal demand. This shows the driving request the ECU reads from the pedal input.</source>
        <translation>油门踏板需求。表示发动机电脑根据踩踏板的程度读到的驾驶需求。</translation>
    </message>
    <message>
        <source>Exhaust gas recirculation reference. This describes how much exhaust is routed back to the engine intake.</source>
        <translation>废气再循环参考。表示有多少排出的废气被送回发动机进气侧。</translation>
    </message>
    <message>
        <source>Idle speed target. This is the speed the ECU aims to maintain when the engine is idling.</source>
        <translation>目标怠速。表示发动机怠速运转时，发动机电脑希望维持的转速。</translation>
    </message>
    <message>
        <source>Ignition timing example. This shows when the spark plug fires in the engine cycle.</source>
        <translation>点火时机示例。表示火花塞在发动机运转循环中的什么时候点火。</translation>
    </message>
    <message>
        <source>Injection duration example. This demo shows how long a fuel injection lasts.</source>
        <translation>喷油持续时间示例。表示一次喷油持续多久。</translation>
    </message>
    <message>
        <source>Target lambda. This is the desired air-to-fuel ratio relative to the theoretical ratio. A value of 1 is the theoretical ratio.</source>
        <translation>目标空燃比系数（λ）。表示目标空气与燃油比例是理论比例的几倍。数值为 1 时，目标比例等于理论比例。</translation>
    </message>
    <message>
        <source>Nitrogen oxides model. This is a fictional example of values used by an emissions model.</source>
        <translation>氮氧化物（NOx）模型。这里是排放模型所用数值的虚构示例。</translation>
    </message>
    <message>
        <source>Fuel rail pressure target. This is the pressure the common-rail fuel system aims to reach.</source>
        <translation>目标油轨压力。表示共轨燃油系统希望达到的压力。</translation>
    </message>
    <message>
        <source>Smoke limit. This table limits fueling to reduce excessive black smoke.</source>
        <translation>烟度限制。用这张表限制喷油量，避免产生过多黑烟。</translation>
    </message>
    <message>
        <source>Temperature protection. These values are used by temperature protection logic.</source>
        <translation>温度保护。发动机电脑使用这些数值进行温度保护。</translation>
    </message>
    <message>
        <source>Torque limit. This shows the maximum requested torque allowed for the listed conditions.</source>
        <translation>扭矩上限。表示在表里对应的工况下，允许请求的最大扭矩。</translation>
    </message>
    <message>
        <source>Turbo wastegate request. This is a request for the valve that lets exhaust bypass the turbine.</source>
        <translation>涡轮废气旁通阀请求。表示发给旁通阀的控制指令，这个阀可让废气绕过涡轮。</translation>
    </message>
    <message>
        <source>Original description</source>
        <translation>原始说明</translation>
    </message>
    <message>
        <source>Parameter unit: %1</source>
        <translation>数值单位：%1</translation>
    </message>
    <message>
        <source>Parameter unit is not defined.</source>
        <translation>数值单位未定义。</translation>
    </message>
    <message>
        <source>No confirmed Chinese explanation is available for this parameter. Refer to the source definition.</source>
        <translation>暂无已确认的中文说明。具体用途请以原始标定定义为准。</translation>
    </message>
    <message>
        <source>No description is available for this parameter.</source>
        <translation>这项参数没有提供说明。</translation>
    </message>
    <message>
        <source>Calibration table · %1 columns × %2 rows</source>
        <translation>标定表 · %1 列 × %2 行</translation>
    </message>
    <message>
        <source>Calibration curve · %1 points</source>
        <translation>标定曲线 · %1 个点</translation>
    </message>
    <message>
        <source>Single calibration value</source>
        <translation>单个标定值</translation>
    </message>
    <message>
        <source>Calibration value block</source>
        <translation>一组标定值</translation>
    </message>
    <message>
        <source>ROM file offset %1</source>
        <translation>ROM 文件偏移 %1</translation>
    </message>
    <message>
        <source>Definition starts at ROM offset %1</source>
        <translation>标定图定义起点位于 ROM 文件偏移 %1。</translation>
    </message>
    <message>
        <source>First data cell starts at ROM offset %1</source>
        <translation>第一个数值格位于 ROM 文件偏移 %1。</translation>
    </message>
    <message>
        <source>Project note</source>
        <translation>项目备注</translation>
    </message>
    <message>
        <source>Map values differ from the original ROM.</source>
        <translation>这张标定图的数值与原版 ROM 有差异。</translation>
    </message>
    <message>
        <source>More toolbar actions</source>
        <translation>展开工具栏，查看其他操作</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2446"/>
        <location filename="../src/mainwindow.cpp" line="2971"/>
        <source>New Project…</source>
        <translation>新建项目…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2447"/>
        <location filename="../src/mainwindow.cpp" line="2972"/>
        <source>Open Project…</source>
        <translation>打开项目…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2448"/>
        <location filename="../src/mainwindow.cpp" line="2973"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2449"/>
        <location filename="../src/mainwindow.cpp" line="2974"/>
        <source>Save As…</source>
        <translation>另存为…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2450"/>
        <location filename="../src/mainwindow.cpp" line="2975"/>
        <location filename="../src/mainwindow.cpp" line="6964"/>
        <location filename="../src/mainwindow.cpp" line="7029"/>
        <location filename="../src/mainwindow.cpp" line="8881"/>
        <source>Close Project</source>
        <translation>关闭项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2452"/>
        <location filename="../src/mainwindow.cpp" line="2977"/>
        <source>Import A2L…</source>
        <translation>导入 A2L…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2463"/>
        <location filename="../src/mainwindow.cpp" line="2989"/>
        <source>Save Version Snapshot…</source>
        <translation>保存版本快照…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2464"/>
        <location filename="../src/mainwindow.cpp" line="2990"/>
        <source>Export ROM…</source>
        <translation>导出 ROM…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2474"/>
        <location filename="../src/mainwindow.cpp" line="2994"/>
        <source>Link ROM to Project…</source>
        <translation>将ROM链接到项目…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2475"/>
        <location filename="../src/mainwindow.cpp" line="2995"/>
        <source>Import ROM as Version…</source>
        <translation>将ROM导入为版本…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2476"/>
        <location filename="../src/mainwindow.cpp" line="2996"/>
        <source>Compare ROM / Version…</source>
        <translation>比较ROM/版本…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2477"/>
        <location filename="../src/mainwindow.cpp" line="2997"/>
        <source>Compare Hex…</source>
        <translation>比较十六进制…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2478"/>
        <location filename="../src/mainwindow.cpp" line="2998"/>
        <source>Import Map Pack…</source>
        <translation>导入地图包…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2480"/>
        <location filename="../src/mainwindow.cpp" line="3000"/>
        <source>Open Patch Script…</source>
        <translation>打开补丁脚本…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2491"/>
        <location filename="../src/mainwindow.cpp" line="3066"/>
        <source>Import a .rxpack map pack and apply selected maps to the current ROM</source>
        <translation>导入 .rxpack 地图包并将所选地图应用于当前 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2493"/>
        <location filename="../src/mainwindow.cpp" line="3068"/>
        <source>Open a .rxpatch script file in the patch editor</source>
        <translation>在补丁编辑器中打开 .rxpatch 脚本文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2488"/>
        <location filename="../src/mainwindow.cpp" line="3063"/>
        <source>Link another ROM file to this project and auto-locate all maps</source>
        <translation>将另一个ROM文件链接到此项目并自动定位所有地图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2489"/>
        <location filename="../src/mainwindow.cpp" line="3064"/>
        <source>Import a ROM file as a new version snapshot of this project</source>
        <translation>将ROM文件导入为此项目的新版本快照</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2490"/>
        <location filename="../src/mainwindow.cpp" line="3065"/>
        <source>Compare current ROM against a linked ROM or saved version</source>
        <translation>将当前ROM与链接ROM或已保存版本进行比较</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2498"/>
        <location filename="../src/mainwindow.cpp" line="3014"/>
        <source>Compare Projects…</source>
        <translation>比较项目…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2526"/>
        <location filename="../src/mainwindow.cpp" line="3036"/>
        <source>Sync 2D view scroll across all open projects</source>
        <translation>打开多个项目时，将十六进制和二维波形对齐到相同位置，方便比较。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3093"/>
        <source>&amp;Project</source>
        <translation>项目(&amp;P)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3094"/>
        <source>&amp;Edit</source>
        <translation>编辑(&amp;E)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3095"/>
        <source>&amp;View</source>
        <translation>视图(&amp;V)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3096"/>
        <source>&amp;Selection</source>
        <translation>选择(&amp;S)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3097"/>
        <source>&amp;Find</source>
        <translation>查找(&amp;F)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3098"/>
        <source>&amp;Miscellaneous</source>
        <translation>杂项(&amp;M)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3100"/>
        <source>&amp;Window</source>
        <translation>窗口(&amp;W)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3193"/>
        <source>E&amp;xit</source>
        <translation>退出(&amp;X)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3220"/>
        <source>&amp;Hex Editor</source>
        <translation>十六进制编辑器(&amp;H)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3222"/>
        <source>&amp;Waveform</source>
        <translation>波形(&amp;W)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3224"/>
        <source>&amp;3D Map</source>
        <translation>三维地图(&amp;3)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3259"/>
        <source>Zoom &amp;In</source>
        <translation>放大(&amp;I)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3266"/>
        <source>Zoom &amp;Out</source>
        <translation>缩小(&amp;O)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3283"/>
        <source>Find &amp;Address…</source>
        <translation>查找地址…(&amp;A)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3393"/>
        <source>Project &amp;Info…</source>
        <translation>项目信息…(&amp;I)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3459"/>
        <source>&amp;Language</source>
        <translation>语言(&amp;L)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3495"/>
        <source>&amp;About RX14</source>
        <translation>关于 RX14(&amp;A)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3287"/>
        <source>Go to Address</source>
        <translation>转到地址</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3288"/>
        <source>Address (hex or dec):</source>
        <translation>地址（十六进制或十进制）：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="998"/>
        <location filename="../src/mainwindow.cpp" line="3532"/>
        <source>Map Selection</source>
        <translation>标定图列表</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3534"/>
        <source>Filter maps…</source>
        <translation>筛选标定图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2524"/>
        <location filename="../src/mainwindow.cpp" line="3034"/>
        <source>Move cursor to previous map  (Ctrl+←)</source>
        <translation>跳到上一张标定图的位置（Ctrl+←）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="432"/>
        <location filename="../src/mainwindow.cpp" line="3583"/>
        <source>Ready  —  Open a ROM file or project to begin.</source>
        <translation>就绪  —  打开 ROM 文件或项目以开始。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1428"/>
        <location filename="../src/mainwindow.cpp" line="3536"/>
        <location filename="../src/mainwindow.cpp" line="8560"/>
        <source>Name</source>
        <translation>名称</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1429"/>
        <location filename="../src/mainwindow.cpp" line="3537"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Right-click a column heading to show or hide ID, type, size, or address.</source>
        <translation>右键点击列标题，可以显示或隐藏标识、类型、尺寸和地址。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1685"/>
        <source>Add Comment…</source>
        <translation>添加注释…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="443"/>
        <source>Scanning ROM for maps…</source>
        <translation>正在扫描 ROM 寻找映射图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="546"/>
        <location filename="../src/mainwindow.cpp" line="3573"/>
        <source>Update Now</source>
        <translation>立即更新</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="632"/>
        <location filename="../src/mainwindow.cpp" line="662"/>
        <location filename="../src/mainwindow.cpp" line="4676"/>
        <source>OK</source>
        <translation>确定</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="674"/>
        <source>Downloading update…</source>
        <translation>正在下载更新…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1014"/>
        <source>Decrease list font size</source>
        <translation>缩小标定图列表的字</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1024"/>
        <source>Increase list font size</source>
        <translation>放大标定图列表的字</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1090"/>
        <location filename="../src/mainwindow.cpp" line="1151"/>
        <location filename="../src/mainwindow.cpp" line="1263"/>
        <location filename="../src/mainwindow.cpp" line="2246"/>
        <location filename="../src/mainwindow.cpp" line="2286"/>
        <source>AI Translation</source>
        <translation>AI 翻译</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1096"/>
        <source>&lt;b&gt;Translate %1 maps&lt;/b&gt;</source>
        <translation>&lt;b&gt;翻译 %1 个 MAP&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1098"/>
        <source>Run a sample of 25 maps first to verify quality, or translate everything now.</source>
        <translation>先翻译 25 个 MAP 样本以验证质量，或立即翻译全部。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1104"/>
        <location filename="../src/mainwindow.cpp" line="2256"/>
        <source>Language:</source>
        <translation>语言：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1115"/>
        <location filename="../src/mainwindow.cpp" line="1150"/>
        <location filename="../src/mainwindow.cpp" line="1262"/>
        <location filename="../src/mainwindow.cpp" line="2264"/>
        <location filename="../src/mainwindow.cpp" line="2285"/>
        <location filename="../src/mainwindow.cpp" line="9739"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1116"/>
        <source>Sample (25)</source>
        <translation>样本（25）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1117"/>
        <source>Translate All</source>
        <translation>翻译全部</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1149"/>
        <location filename="../src/mainwindow.cpp" line="1261"/>
        <source>Translating %1 maps…</source>
        <translation>正在翻译 %1 个 MAP…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1230"/>
        <source>AI Translation – Sample Complete</source>
        <translation>AI 翻译 – 样本完成</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1232"/>
        <source>Sample translated &lt;b&gt;%1 of %2&lt;/b&gt; maps successfully.</source>
        <translation>样本已成功翻译 &lt;b&gt;%1 / %2&lt;/b&gt; 个 MAP。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1236"/>
        <source>Does the quality look good? Click &quot;Continue&quot; to translate the remaining %1 maps, or &quot;Done&quot; to keep only the sample.</source>
        <translation>质量是否满意？点击&quot;继续&quot;翻译剩余 %1 个 MAP，或点击&quot;完成&quot;仅保留样本。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1239"/>
        <source>All maps were already in the sample.</source>
        <translation>所有 MAP 已包含在样本中。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1243"/>
        <source>Continue (%1 maps)</source>
        <translation>继续（%1 个 MAP）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1245"/>
        <source>Done (keep sample)</source>
        <translation>完成（保留样本）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1245"/>
        <source>Done</source>
        <translation>完成</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1251"/>
        <source>Sample complete: %1 of %2 maps translated.</source>
        <translation>样本完成：已翻译 %1 / %2 个 MAP。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1327"/>
        <source>筛选地图…</source>
        <translation>筛选地图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1341"/>
        <source>Show only modified maps</source>
        <translation>只显示数值有改动的标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1428"/>
        <location filename="../src/mainwindow.cpp" line="3536"/>
        <source>ID</source>
        <translation>标识</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1429"/>
        <location filename="../src/mainwindow.cpp" line="3537"/>
        <source>Size</source>
        <translation type="unfinished">大小</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1527"/>
        <source>Recent Maps</source>
        <translation>最近查看的标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1540"/>
        <source>No recent maps yet</source>
        <translation>还没有查看过标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1651"/>
        <source>View in hexdump</source>
        <translation>在十六进制视图中定位</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1652"/>
        <source>Search for name</source>
        <translation>按名称搜索</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1653"/>
        <source>Copy name</source>
        <translation>复制名称</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1656"/>
        <source>Close selected map windows</source>
        <translation>关闭所选标定图窗口</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1657"/>
        <source>Close all map windows</source>
        <translation>关闭所有标定图窗口</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1665"/>
        <source>Unstar %1 maps</source>
        <translation>取消收藏 %1 张标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1666"/>
        <source>Unstar map</source>
        <translation>取消收藏标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1667"/>
        <source>Star %1 maps</source>
        <translation>收藏 %1 张标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1668"/>
        <source>Star map</source>
        <translation>收藏标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1670"/>
        <source>Duplicate %1 maps</source>
        <translation>复制 %1 张标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1671"/>
        <source>Duplicate</source>
        <translation>创建副本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1672"/>
        <source>Select…</source>
        <translation>选择…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1673"/>
        <source>All maps</source>
        <translation>全部标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1674"/>
        <source>Starred maps</source>
        <translation>已收藏的标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1675"/>
        <source>Clear selection</source>
        <translation>取消选择</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1677"/>
        <source>New folder with selected maps…</source>
        <translation>将所选标定图放入新文件夹…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1679"/>
        <source>Move to folder…</source>
        <translation>移动到文件夹…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1686"/>
        <source>Edit Comment…</source>
        <translation>编辑注释…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1688"/>
        <source>Clear Comment</source>
        <translation>清除注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1689"/>
        <source>Properties…</source>
        <translation type="unfinished">属性…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1692"/>
        <source>Delete %1 maps…</source>
        <translation>删除 %1 张标定图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1693"/>
        <source>Delete Map…</source>
        <translation>删除标定图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1716"/>
        <source>Rename…</source>
        <translation>重命名…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1722"/>
        <source>Expand All Groups</source>
        <translation>展开所有组</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1723"/>
        <source>Collapse All Groups</source>
        <translation>折叠所有组</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1736"/>
        <location filename="../src/mainwindow.cpp" line="1749"/>
        <source>Expand &quot;%1&quot;</source>
        <translation>展开 &quot;%1&quot;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1737"/>
        <location filename="../src/mainwindow.cpp" line="1750"/>
        <source>Collapse &quot;%1&quot;</source>
        <translation>折叠 &quot;%1&quot;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1748"/>
        <source>Folder Properties…</source>
        <translation>文件夹属性…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1755"/>
        <source>✦ AI Translate Group…</source>
        <translation>✦ AI 翻译分组…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1872"/>
        <source>Copied %1 map name(s)</source>
        <translation>已复制 %1 张标定图的名称</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1929"/>
        <source>Map</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1930"/>
        <source> copy</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1937"/>
        <source> copy %1</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2005"/>
        <location filename="../src/mainwindow.cpp" line="2005"/>
        <source>New folder</source>
        <translation>新建文件夹</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2007"/>
        <source>New Folder</source>
        <translation>新建文件夹</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2008"/>
        <location filename="../src/mainwindow.cpp" line="2020"/>
        <source>Folder path:</source>
        <translation>文件夹路径：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2017"/>
        <location filename="../src/mainwindow.cpp" line="2022"/>
        <source>(Project root)</source>
        <translation>（项目最上层）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2019"/>
        <source>Move to Folder</source>
        <translation>移动到文件夹</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2101"/>
        <source>Delete Map</source>
        <translation>删除标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2103"/>
        <source>Delete %1 selected map definitions?</source>
        <translation>删除所选的 %1 张标定图定义？</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2104"/>
        <source>Delete the map definition &quot;%1&quot;?</source>
        <translation>删除「%1」的标定图定义？</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2130"/>
        <source>Rename</source>
        <translation>重命名</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2131"/>
        <source>New name:</source>
        <translation>新名称：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2171"/>
        <source>Map Comment</source>
        <translation>地图注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2172"/>
        <source>Comment for  &quot;%1&quot;:</source>
        <translation>&quot;%1&quot;的注释：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2265"/>
        <source>Translate</source>
        <translation>翻译</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2340"/>
        <source>API returned %1 results but no translations for group &quot;%2&quot; (possible network/API issue)</source>
        <translation>API 返回了 %1 条结果,但分组 &quot;%2&quot; 没有翻译(可能是网络或 API 问题)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2341"/>
        <source>Translation Issue</source>
        <translation>翻译问题</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2342"/>
        <source>API returned %1 results but no translations were generated.

This usually means:
- The maps already have translations cached
- Or there was an API error

Results received: %1
Applied: %2</source>
        <translation>API 返回了 %1 条结果，但未生成任何翻译。

这通常意味着：
- 映射图已有缓存的翻译
- 或 API 出现错误

收到结果：%1
已应用：%2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2347"/>
        <source>No translation results for group &quot;%1&quot; (API error or network issue)</source>
        <translation>分组 &quot;%1&quot; 无翻译结果(API 错误或网络问题)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2348"/>
        <source>Translation Failed</source>
        <translation>翻译失败</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2349"/>
        <source>No translation results for group &quot;%1&quot;

The API did not return any data.
Possible issues:
- Network error
- API error
- Invalid map names</source>
        <translation>分组 &quot;%1&quot; 无翻译结果

API 未返回任何数据。
可能的问题：
- 网络错误
- API 错误
- 无效的映射图名称</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2400"/>
        <source>AI translation complete: %1 of %2 maps translated.</source>
        <translation>AI 翻译完成：已翻译 %1 / %2 个 MAP。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2414"/>
        <source>Retrying %1 maps…</source>
        <translation>正在重试 %1 个 MAP…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2451"/>
        <location filename="../src/mainwindow.cpp" line="2976"/>
        <source>Home</source>
        <translation>主页</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2454"/>
        <location filename="../src/mainwindow.cpp" line="2980"/>
        <source>Import a .kp map pack and apply map labels to the current project</source>
        <translation>KP 是标定图定义包，可把图名、地址和尺寸等资料加入当前项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2462"/>
        <location filename="../src/mainwindow.cpp" line="2987"/>
        <source>Import OLS…</source>
        <translation>导入 OLS…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2453"/>
        <location filename="../src/mainwindow.cpp" line="2979"/>
        <source>Import KP…</source>
        <translation>导入KP…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="388"/>
        <source>Lua script running...</source>
        <translation>Lua 脚本运行中...</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="699"/>
        <source>Update download failed</source>
        <translation>更新下载失败</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="702"/>
        <source>The installer couldn&apos;t be downloaded.</source>
        <translation>无法下载安装程序。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="704"/>
        <source>Reason: %1

If you are in mainland China, the GFW (防火长城) may be blocking the update server. Try a VPN (梯子) and retry, or click &quot;Open in browser&quot; below to download the installer directly through your browser (which can use your system proxy).</source>
        <translation>原因：%1

如果您在中国大陆，防火长城 (GFW) 可能正在屏蔽更新服务器。请尝试使用 VPN（梯子）重试，或点击下方&quot;在浏览器中打开&quot;通过浏览器直接下载安装程序（浏览器可以使用您的系统代理）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="711"/>
        <source>Open in browser</source>
        <translation>在浏览器中打开</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="725"/>
        <source>Server returned only %1 bytes — likely blocked or rate-limited.</source>
        <translation>服务器仅返回 %1 字节 — 可能被屏蔽或限速。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="820"/>
        <location filename="../src/mainwindow.cpp" line="2660"/>
        <location filename="../src/mainwindow.cpp" line="3058"/>
        <location filename="../src/mainwindow.cpp" line="3089"/>
        <source>Differences</source>
        <translation>差异</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="882"/>
        <source>Module</source>
        <translation>模块</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="854"/>
        <source>Copied %1 word(s) into %2</source>
        <translation>已复制 %1 个字到 %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="868"/>
        <location filename="../src/mainwindow.cpp" line="2712"/>
        <location filename="../src/mainwindow.cpp" line="3059"/>
        <location filename="../src/mainwindow.cpp" line="3090"/>
        <source>Tuning Branches</source>
        <translation>调校分支</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1770"/>
        <source>Bulk edit %1 maps…</source>
        <translation>批量编辑 %1 个标定图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1785"/>
        <source>Find similar maps…</source>
        <translation>查找相似标定图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2455"/>
        <location filename="../src/mainwindow.cpp" line="2981"/>
        <source>Import XDF…</source>
        <translation>导入 XDF…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2456"/>
        <location filename="../src/mainwindow.cpp" line="2982"/>
        <source>Import a TunerPro .xdf definition and apply its maps to the current project</source>
        <translation>XDF 是 TunerPro 的标定图定义文件，可把其中的标定图加入当前项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2457"/>
        <location filename="../src/mainwindow.cpp" line="2984"/>
        <source>Import FRF / ODX…</source>
        <translation>导入 FRF / ODX…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2458"/>
        <location filename="../src/mainwindow.cpp" line="2985"/>
        <source>Extract a VAG .frf / .sgo / .odx flash container to a ROM binary</source>
        <translation>将 VAG .frf / .sgo / .odx 刷写容器提取为 ROM 二进制文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2465"/>
        <location filename="../src/mainwindow.cpp" line="2992"/>
        <source>Export WinOLS Project (.ols)…</source>
        <translation>导出 WinOLS 项目（.ols）…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2479"/>
        <location filename="../src/mainwindow.cpp" line="2999"/>
        <source>Import Map List (CSV)…</source>
        <translation>导入地图列表 (CSV)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2481"/>
        <location filename="../src/mainwindow.cpp" line="3001"/>
        <source>DTC Manager (A2L)…</source>
        <translation>DTC 管理器 (A2L)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2482"/>
        <location filename="../src/mainwindow.cpp" line="3002"/>
        <source>Cloud Tools (DTC &amp;&amp; Features)…</source>
        <translation>云工具（故障码和功能）…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2492"/>
        <location filename="../src/mainwindow.cpp" line="3067"/>
        <source>Import a CSV map list (Address;Name;Size) and add the map definitions to the project</source>
        <translation>从文本清单导入标定图。每行依次填写地址、名称和大小，用分号隔开。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2496"/>
        <location filename="../src/mainwindow.cpp" line="3008"/>
        <source>Restore Workspace Layout</source>
        <translation>恢复默认工作区布局</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2497"/>
        <location filename="../src/mainwindow.cpp" line="3009"/>
        <source>Save Workspace Layout…</source>
        <translation>保存工作区布局…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2499"/>
        <location filename="../src/mainwindow.cpp" line="3013"/>
        <location filename="../src/mainwindow.cpp" line="3071"/>
        <source>Float / Re-dock Active Window</source>
        <translation>浮动当前窗口或移回工作区</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2500"/>
        <location filename="../src/mainwindow.cpp" line="3011"/>
        <source>Load Workspace Layout…</source>
        <translation>载入工作区布局…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2507"/>
        <location filename="../src/mainwindow.cpp" line="3069"/>
        <source>Restore the default per-project tab layout  (Shift+F4)</source>
        <translation>把各项目的标签页恢复到默认位置（Shift+F4）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2508"/>
        <location filename="../src/mainwindow.cpp" line="3070"/>
        <source>Save the current dock arrangement as a named layout  (Shift+F5)</source>
        <translation>为当前面板排列取名，方便下次载入（Shift+F5）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2510"/>
        <source>Float or re-dock the active document  (Alt+F5)</source>
        <translation>把当前窗口单独移到桌面，或移回工作区（Alt+F5）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2511"/>
        <location filename="../src/mainwindow.cpp" line="3072"/>
        <source>Restore a saved workspace layout</source>
        <translation>打开之前保存的面板排列。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2525"/>
        <location filename="../src/mainwindow.cpp" line="3035"/>
        <source>Move cursor to next map  (Ctrl+→)</source>
        <translation>跳到下一张标定图的位置（Ctrl+→）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2532"/>
        <location filename="../src/mainwindow.cpp" line="3006"/>
        <source>Command Palette…</source>
        <translation>命令面板…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2539"/>
        <location filename="../src/mainwindow.cpp" line="3007"/>
        <source>Settings…</source>
        <translation>设置…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2589"/>
        <location filename="../src/mainwindow.cpp" line="3037"/>
        <source>Optimize value range — fit colour scale to current map</source>
        <translation>按当前标定图的数据范围调整颜色，帮助看清高低变化。只改变显示。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2591"/>
        <location filename="../src/mainwindow.cpp" line="3038"/>
        <source>Show difference to original ROM data</source>
        <translation>Δ 表示当前值减去原始 ROM 中的值。切换此按钮只改变显示。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2593"/>
        <location filename="../src/mainwindow.cpp" line="3039"/>
        <source>Ignore this map (exclude from operations)</source>
        <translation>忽略此地图（从操作中排除）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2594"/>
        <location filename="../src/mainwindow.cpp" line="3040"/>
        <source>Apply custom scaling factor</source>
        <translation>应用自定义换算系数，将原始值换算为显示值。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2595"/>
        <location filename="../src/mainwindow.cpp" line="3041"/>
        <source>Reset to original scaling factor</source>
        <translation>恢复原有换算系数。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2602"/>
        <location filename="../src/mainwindow.cpp" line="3042"/>
        <source>8-bit cell width</source>
        <translation>位宽 8 位：每个数值占 1 个字节。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2603"/>
        <location filename="../src/mainwindow.cpp" line="3043"/>
        <source>16-bit cell width</source>
        <translation>位宽 16 位：每个数值占 2 个字节。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2604"/>
        <location filename="../src/mainwindow.cpp" line="3044"/>
        <source>32-bit cell width</source>
        <translation>位宽 32 位：每个数值占 4 个字节。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2605"/>
        <location filename="../src/mainwindow.cpp" line="3045"/>
        <source>32-bit float cell width</source>
        <translation>32 位浮点：使用 4 个字节表示可带小数的数值。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2617"/>
        <location filename="../src/mainwindow.cpp" line="3046"/>
        <source>Low byte first (Little Endian)</source>
        <translation>LE（小端）：读取多字节数值时，低位字节在前。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2618"/>
        <location filename="../src/mainwindow.cpp" line="3047"/>
        <source>High byte first (Big Endian)</source>
        <translation>BE（大端）：读取多字节数值时，高位字节在前。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2628"/>
        <location filename="../src/mainwindow.cpp" line="3048"/>
        <source>Signed integer interpretation</source>
        <translation>有符号整数：可表示负数。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2629"/>
        <location filename="../src/mainwindow.cpp" line="3049"/>
        <source>Unsigned integer interpretation</source>
        <translation>无符号整数：只表示零和正数。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2641"/>
        <location filename="../src/mainwindow.cpp" line="3050"/>
        <source>Display values as decimal</source>
        <translation>以十进制显示，使用 0–9。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2642"/>
        <location filename="../src/mainwindow.cpp" line="3051"/>
        <source>Display values as hexadecimal</source>
        <translation>以十六进制显示，使用 0–9 和 A–F，常用于读取原始字节。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2643"/>
        <location filename="../src/mainwindow.cpp" line="3052"/>
        <source>Display values as binary</source>
        <translation>以二进制显示，使用 0 和 1。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2644"/>
        <location filename="../src/mainwindow.cpp" line="3053"/>
        <source>Display values as percentage</source>
        <translation>以百分比显示数值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2657"/>
        <location filename="../src/mainwindow.cpp" line="3054"/>
        <source>Turn height colours on / off</source>
        <translation>用颜色区分数值高低。切换此按钮只改变显示。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2664"/>
        <source>Show/hide the Differences panel (compare two projects byte-by-byte)</source>
        <translation>显示/隐藏差异面板（逐字节比较两个项目）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2669"/>
        <location filename="../src/mainwindow.cpp" line="3060"/>
        <source>Differences vs Original</source>
        <translation>与原始数据的差异</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2673"/>
        <source>Highlight every cell that differs from the project&apos;s original ROM</source>
        <translation>高亮与项目原始ROM不同的每个单元格</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2681"/>
        <location filename="../src/mainwindow.cpp" line="3084"/>
        <source>Insert comment…</source>
        <translation>插入注释…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2684"/>
        <source>Attach a free-text comment to the current ROM offset</source>
        <translation>在当前ROM偏移处添加文本注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2688"/>
        <location filename="../src/mainwindow.cpp" line="3085"/>
        <source>Insert marker</source>
        <translation>插入标记</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2691"/>
        <source>Pin a quick marker at the current ROM offset (no text)</source>
        <translation>在当前ROM偏移处添加快速标记（无文本）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2695"/>
        <location filename="../src/mainwindow.cpp" line="3086"/>
        <source>Delete annotation here</source>
        <translation>删除此处注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2697"/>
        <source>Remove the comment / marker at the current ROM offset</source>
        <translation>删除当前ROM偏移处的注释/标记</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2701"/>
        <location filename="../src/mainwindow.cpp" line="3087"/>
        <source>Next marker</source>
        <translation>下一个标记</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2706"/>
        <location filename="../src/mainwindow.cpp" line="3088"/>
        <source>Previous marker</source>
        <translation>上一个标记</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2716"/>
        <source>Named snapshots of the active project — save current state, switch back, compare trials</source>
        <translation>活动项目的命名快照 — 保存当前状态、切换回退、比较试验</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2736"/>
        <location filename="../src/mainwindow.cpp" line="3073"/>
        <location filename="../src/mainwindow.cpp" line="10890"/>
        <source>Value +1</source>
        <translation>数值 +1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2738"/>
        <location filename="../src/mainwindow.cpp" line="3074"/>
        <location filename="../src/mainwindow.cpp" line="10890"/>
        <source>Value −1</source>
        <translation>数值 −1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2740"/>
        <location filename="../src/mainwindow.cpp" line="3075"/>
        <source>Change absolute…</source>
        <translation>绝对值修改…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2742"/>
        <location filename="../src/mainwindow.cpp" line="3076"/>
        <source>Change relative…</source>
        <translation>相对值修改…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2744"/>
        <location filename="../src/mainwindow.cpp" line="3077"/>
        <source>Change by slider…</source>
        <translation>滑块修改…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2745"/>
        <location filename="../src/mainwindow.cpp" line="3078"/>
        <source>Round / limit values…</source>
        <translation>取整 / 限制值…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2746"/>
        <location filename="../src/mainwindow.cpp" line="3079"/>
        <source>Restore original value</source>
        <translation>恢复原始值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2748"/>
        <location filename="../src/mainwindow.cpp" line="3080"/>
        <source>Interpolate</source>
        <translation>插值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2749"/>
        <location filename="../src/mainwindow.cpp" line="3081"/>
        <source>Smooth</source>
        <translation>平滑</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2750"/>
        <location filename="../src/mainwindow.cpp" line="3082"/>
        <source>Flatten (set to mean)</source>
        <translation>展平（设为均值）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2751"/>
        <location filename="../src/mainwindow.cpp" line="3083"/>
        <source>Again</source>
        <translation>重复</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2754"/>
        <source>Re-apply the last edit operation on the current selection</source>
        <translation>在当前选区重新应用上次编辑操作</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2800"/>
        <source>Open a project before importing a map list.</source>
        <translation>请先打开项目,再导入地图列表。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2830"/>
        <source>No DFC_CtlMsk maps found in this project.
DTC Manager (A2L) needs DFC definitions from an imported A2L file.

Use “Disable DTC &amp;&amp; Features…” for ROM-based (signature-driven) detection.</source>
        <translation>DTC 管理器 (A2L)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2978"/>
        <source>Import an A2L description file (.a2l) and map labels</source>
        <translation>A2L 是 ECU 标定说明文件，帮助软件识别标定图的位置和名称。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2991"/>
        <source>Export modified ROM file</source>
        <translation>将当前程序和标定数据导出为 ROM 文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3015"/>
        <source>Undo</source>
        <translation type="unfinished">撤销</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3016"/>
        <source>Redo</source>
        <translation type="unfinished">重做</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3017"/>
        <source>Previous Map</source>
        <translation>上一张标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3018"/>
        <source>Next Map</source>
        <translation>下一张标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3019"/>
        <source>Synchronize Cursors</source>
        <translation>同步各项目的查看位置</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3020"/>
        <source>8-bit</source>
        <translation type="unfinished">8 位</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3021"/>
        <source>16-bit</source>
        <translation type="unfinished">16 位</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3022"/>
        <source>32-bit</source>
        <translation type="unfinished">32 位</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3023"/>
        <source>32-bit Float</source>
        <translation>32 位浮点数</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3024"/>
        <source>Little Endian</source>
        <translation type="unfinished">小端</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3025"/>
        <source>Big Endian</source>
        <translation type="unfinished">大端</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3026"/>
        <source>Signed</source>
        <translation type="unfinished">有符号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3027"/>
        <source>Unsigned</source>
        <translation type="unfinished">无符号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3028"/>
        <source>Decimal</source>
        <translation>十进制</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3029"/>
        <source>Hexadecimal</source>
        <translation>十六进制</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3030"/>
        <source>Binary</source>
        <translation>二进制</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3031"/>
        <source>Percentage</source>
        <translation>百分比</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3032"/>
        <source>Show Difference</source>
        <translation>显示差值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3033"/>
        <source>Height Colours</source>
        <translation>用颜色显示数值高低</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3058"/>
        <source>Show / hide the Differences dock</source>
        <translation>显示或隐藏差异面板</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3059"/>
        <source>Show / hide the Tuning Branches (Savepoints) dock</source>
        <translation>显示或隐藏调校分支面板。分支可用来记录和切换不同的调校版本。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3060"/>
        <source>Compare active ROM against the original unmodified file</source>
        <translation>把当前 ROM 和最初载入的 ROM 逐项比较。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3083"/>
        <source>Repeat the last edit operation</source>
        <translation>再执行一次上次的编辑操作。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3084"/>
        <source>Insert comment / annotation at current location</source>
        <translation>给当前位置添加文字备注。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3085"/>
        <source>Insert marker at current location</source>
        <translation>在当前位置放置标记，方便稍后跳回。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3086"/>
        <source>Delete annotation at current location</source>
        <translation>删除当前位置的注释或标记。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3106"/>
        <location filename="../src/mainwindow.cpp" line="3659"/>
        <source>Project</source>
        <translation>项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3107"/>
        <location filename="../src/mainwindow.cpp" line="3697"/>
        <source>Format</source>
        <translation>格式</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3133"/>
        <source>Open Version in New Window</source>
        <translation>在新窗口中打开版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3138"/>
        <source>(no active project)</source>
        <translation>（无活动项目）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3142"/>
        <source>Current (working)</source>
        <translation>当前（工作版本）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3147"/>
        <source>(no extra versions)</source>
        <translation>（无额外版本）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3154"/>
        <location filename="../src/mainwindow.cpp" line="8350"/>
        <source>Version %1</source>
        <translation>版本 %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3182"/>
        <source>Export map list as &amp;CSV…</source>
        <translation>导出标定图列表为 CSV(&amp;C)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3184"/>
        <source>Export map list as &amp;JSON…</source>
        <translation>导出标定图列表为 JSON(&amp;J)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3186"/>
        <source>Export XD&amp;F (TunerPro)…</source>
        <translation>导出 XD&amp;F (TunerPro)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3188"/>
        <source>Export &amp;Tuning Report…</source>
        <translation>导出调校报告 (&amp;T)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3295"/>
        <source>Find &amp;Value…</source>
        <translation>查找值 (&amp;V)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3302"/>
        <source>Find &amp;Similar Files…</source>
        <translation>查找相似文件(&amp;S)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3304"/>
        <source>Catalog Tune &amp;Suggestions…</source>
        <translation>目录调校建议(&amp;S)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3308"/>
        <source>Open a project first to scan the catalog.</source>
        <translation>请先打开项目以扫描目录。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3325"/>
        <source>No applicable catalog suggestions for this ROM.</source>
        <translation>没有适用于此 ROM 的目录建议。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3374"/>
        <source>Applied %1 catalog suggestions (%2 bytes changed). Ctrl+Z to undo.</source>
        <translation>已应用 %1 条目录建议(更改 %2 字节)。按 Ctrl+Z 撤销。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3407"/>
        <source>Auto-scan &amp;ROM on import</source>
        <translation>导入时自动扫描 ROM(&amp;R)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3422"/>
        <source>Auto &amp;Save</source>
        <translation>自动保存(&amp;S)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3443"/>
        <source>Off</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3444"/>
        <source>Manual save only (Ctrl+S)</source>
        <translation>仅手动保存 (Ctrl+S)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3446"/>
        <source>After Delay</source>
        <translation>延迟后</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3447"/>
        <source>Save 5 s after the last edit (recommended)</source>
        <translation>在最后一次编辑后 5 秒保存（推荐）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3449"/>
        <source>On Focus Change</source>
        <translation>焦点切换时</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3450"/>
        <source>Save when switching projects</source>
        <translation>切换项目时保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3452"/>
        <source>On Window Deactivate</source>
        <translation>窗口失活时</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3453"/>
        <source>Save when romHEX14 loses focus</source>
        <translation>romHEX14 失去焦点时保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3557"/>
        <source>N+</source>
        <extracomment>Toolbar icon label for &quot;New Project&quot; (keep very short, 2-3 chars)</extracomment>
        <translation>新建</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3559"/>
        <source>V+</source>
        <comment>toolbar icon</comment>
        <extracomment>Toolbar icon label for &quot;Add Version&quot; (keep very short, 2-3 chars)</extracomment>
        <translation>版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3561"/>
        <source>EXP</source>
        <comment>toolbar icon</comment>
        <extracomment>Toolbar icon label for &quot;Export ROM&quot; (keep very short, 2-3 chars)</extracomment>
        <translation>导出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3563"/>
        <source>LE</source>
        <comment>toolbar icon</comment>
        <extracomment>Toolbar icon label for &quot;Little Endian&quot; byte order (keep very short)</extracomment>
        <translation>小端</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3565"/>
        <source>BE</source>
        <comment>toolbar icon</comment>
        <extracomment>Toolbar icon label for &quot;Big Endian&quot; byte order (keep very short)</extracomment>
        <translation>大端</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3746"/>
        <source>Hex editor font size</source>
        <translation>调整十六进制编辑区的字大小。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4030"/>
        <source>Loading ROM</source>
        <translation>正在加载 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4031"/>
        <location filename="../src/mainwindow.cpp" line="4041"/>
        <source>Reading  %1…</source>
        <translation>正在读取  %1…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4042"/>
        <source>Parsing ROM format…</source>
        <translation>正在解析 ROM 格式…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4043"/>
        <source>Detecting ECU type…</source>
        <translation>正在检测 ECU 类型…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4044"/>
        <location filename="../src/mainwindow.cpp" line="4385"/>
        <source>Almost done…</source>
        <translation>即将完成…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4074"/>
        <source>Cannot load ROM file:
%1

%2</source>
        <translation>无法加载 ROM 文件：
%1

%2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4105"/>
        <source>%1 detected (%2)</source>
        <translation>已检测到 %1（%2）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4140"/>
        <location filename="../src/mainwindow.cpp" line="5029"/>
        <source>ECU detected: %1</source>
        <translation>已检测到 ECU：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4206"/>
        <source>romHEX14 can automatically scan every ROM file you open and highlight the maps it finds in the 2D waveform view.

This is a fallback while you haven&apos;t imported an A2L — once an A2L is loaded, the auto-detected overlays disappear and the real maps take over.</source>
        <translation>romHEX14 可以自动扫描您打开的每个 ROM 文件，并在 2D 波形视图中高亮显示找到的映射图。

这是在您尚未导入 A2L 时的回退方案——一旦加载了 A2L，自动检测的叠加层将消失，真实的映射图将接管。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4215"/>
        <source>Enable automatic map scanning for every ROM I open</source>
        <translation>为我打开的每个 ROM 启用自动映射图扫描</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4286"/>
        <location filename="../src/mainwindow.cpp" line="8633"/>
        <source>Auto-detected: %1</source>
        <translation>自动检测：%1</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="4306"/>
        <source>Auto-detected %n map(s) — visible in 2D view until an A2L is imported</source>
        <translation>
            <numerusform>自动检测到 %n 个映射图——在导入 A2L 之前在 2D 视图中可见</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4342"/>
        <source>Binary DAMOS not supported</source>
        <translation>不支持二进制 DAMOS</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4343"/>
        <source>This looks like a binary DAMOS file, which has no open format and cannot be read directly.

Convert it to A2L (ASAP2) first — e.g. with your OLS/DAMOS toolchain&apos;s &quot;DAMOS/ASAP2 export&quot; — then import the .a2l here. Text-based DAMOS/A2L files import directly.</source>
        <translation>这看起来是二进制 DAMOS 文件，它没有开放格式，无法直接读取。

请先将其转换为 A2L (ASAP2) — 例如使用您的 OLS/DAMOS 工具链的“DAMOS/ASAP2 导出” — 然后在此导入 .a2l。基于文本的 DAMOS/A2L 文件可直接导入。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4622"/>
        <source>&lt;div style=&apos;background:rgba(255,255,255,0.03); border:1px solid rgba(255,255,255,0.08); border-radius:8px; padding:12px; margin:4px 0;&apos;&gt;&lt;b style=&apos;font-size:11pt;&apos;&gt;%1 %2: %3%&lt;/b&gt;&lt;br&gt;&lt;pre style=&apos;color:%5; font-size:8pt; margin-top:6px;&apos;&gt;%4&lt;/pre&gt;&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;background:rgba(255,255,255,0.03); border:1px solid rgba(255,255,255,0.08); border-radius:8px; padding:12px; margin:4px 0;&apos;&gt;&lt;b style=&apos;font-size:11pt;&apos;&gt;%1 %2: %3%&lt;/b&gt;&lt;br&gt;&lt;pre style=&apos;color:%5; font-size:8pt; margin-top:6px;&apos;&gt;%4&lt;/pre&gt;&lt;/div&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4782"/>
        <location filename="../src/mainwindow.cpp" line="4812"/>
        <location filename="../src/mainwindow.cpp" line="4923"/>
        <source>Import KP</source>
        <translation>导入 KP</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4783"/>
        <source>Open a project with ROM data first. KP map packs are added on top of an existing project (the same way A2L files are).</source>
        <translation>请先打开一个含有 ROM 数据的项目。KP 映射图包会被添加到现有项目之上（与 A2L 文件相同）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4791"/>
        <source>Import KP map pack</source>
        <translation>导入 KP 映射图包</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4792"/>
        <source>KP map packs (*.kp);;All files (*)</source>
        <translation>KP 映射图包 (*.kp);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4813"/>
        <source>No maps found in this .kp file.</source>
        <translation>在此 .kp 文件中未找到映射图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4933"/>
        <source>Imported %1 maps from %2</source>
        <translation>已从 %2 导入 %1 个映射图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4936"/>
        <source> (%1 already present, skipped)</source>
        <translation>（%1 已存在，已跳过）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4946"/>
        <source>Import WinOLS Project</source>
        <translation>导入 WinOLS 项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4947"/>
        <source>WinOLS files (*.ols *.kp);;All files (*)</source>
        <translation>WinOLS 文件 (*.ols *.kp);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4978"/>
        <location filename="../src/mainwindow.cpp" line="6826"/>
        <source>No Versions found in WinOLS file.</source>
        <translation>该 WinOLS 文件里没有可导入的版本。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5042"/>
        <source>Imported WinOLS project: %1 — %2 maps, %3 extra version(s)</source>
        <translation>已导入 WinOLS 项目 %1，含 %2 张标定图和 %3 个附加版本。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5047"/>
        <source>Imported WinOLS project: %1 — %2 maps loaded</source>
        <translation>已导入 WinOLS 项目 %1，载入 %2 张标定图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7058"/>
        <source>Import A2L / DAMOS File</source>
        <translation>导入 A2L / DAMOS 文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7059"/>
        <source>A2L / DAMOS (*.a2l *.dam *.damos);;A2L Files (*.a2l);;All Files (*)</source>
        <translation>A2L / DAMOS (*.a2l *.dam *.damos);;A2L 文件 (*.a2l);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7151"/>
        <source>Export WinOLS</source>
        <translation>导出 WinOLS 文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7179"/>
        <source>Cannot Export to WinOLS</source>
        <translation>无法导出为 WinOLS 文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7180"/>
        <source>This project cannot be exported to a WinOLS .ols file.</source>
        <translation>当前项目无法导出为 WinOLS 的 .ols 文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7182"/>
        <source>WinOLS export requires the per-segment metadata that is only captured when importing an existing .ols file. This project was created from a raw ROM (HEX / BIN / SREC), so that metadata isn&apos;t available — WinOLS would reject the resulting file as corrupt.

Alternatives:
  • Save Project (.rx14proj) — preserves all your edits, maps and A2L data
  • Export ROM (.bin) — writes the raw ROM bytes you can flash directly
  • Re-import an existing .ols file as your starting point, then OLS export will work end-to-end</source>
        <translation>WinOLS 导出需要 .ols 文件带来的分段信息。这个项目由 HEX、BIN 或 SREC 原始 ROM 创建，因此缺少这些信息。

你仍可保存 .rx14proj，保留本次编辑、标定图和 A2L 资料，或用「导出 ROM」生成 .bin 文件。需要 .ols 时，请从已有的 .ols 文件导入后开始编辑。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7207"/>
        <source>Export WinOLS Project</source>
        <translation>导出 WinOLS 项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7208"/>
        <source>WinOLS files (*.ols);;All files (*)</source>
        <translation>WinOLS 文件 (*.ols);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7229"/>
        <source>Exported WinOLS project to: %1 (%2 bytes, %3 maps)</source>
        <translation>WinOLS 项目已导出到 %1（%2 字节，%3 张标定图）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8141"/>
        <location filename="../src/mainwindow.cpp" line="8171"/>
        <source>Similarity index</source>
        <translation>相似度索引</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8142"/>
        <source>No scan roots configured.

Open Project Manager → WinOLS Catalog → Settings to import paths from WinOLS&apos; ols.cfg first.</source>
        <translation>还没有设置要扫描的文件夹。

打开「项目管理器 → WinOLS 目录 → 设置」，先从 WinOLS 的 ols.cfg 导入文件夹路径。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8152"/>
        <source>Build similarity index</source>
        <translation>构建相似度索引</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8153"/>
        <source>Scan the following %1 folder(s) recursively for .ols / .kp / .bin / .rom files and build the similarity index?

%2
This may take a while (potentially hours for terabyte collections).  You can pause or cancel at any point — already-processed files are kept.</source>
        <translation>Scan the following %1 folder(s) recursively for .ols / .kp / .bin / .rom files and build the similarity index?

%2
This may take a while (potentially hours for terabyte collections).  You can pause or cancel at any point — already-processed files are kept.</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8172"/>
        <source>Could not open index database:
%1</source>
        <translation>Could not open index database:
%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8181"/>
        <source>Similarity index ready</source>
        <translation>相似度索引就绪</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8189"/>
        <source>Open a project first to find similar files.</source>
        <translation>请先打开项目以查找相似文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8207"/>
        <source>Open similar</source>
        <translation>打开相似文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8208"/>
        <location filename="../src/mainwindow.cpp" line="8268"/>
        <source>Could not read file: %1</source>
        <translation>无法读取文件：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8223"/>
        <location filename="../src/mainwindow.cpp" line="8228"/>
        <location filename="../src/mainwindow.cpp" line="8237"/>
        <location filename="../src/mainwindow.cpp" line="8281"/>
        <location filename="../src/mainwindow.cpp" line="8285"/>
        <location filename="../src/mainwindow.cpp" line="8290"/>
        <source>Import error</source>
        <translation>导入错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8224"/>
        <location filename="../src/mainwindow.cpp" line="8282"/>
        <source>OLS import threw: %1</source>
        <translation>OLS 导入异常：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8229"/>
        <location filename="../src/mainwindow.cpp" line="8286"/>
        <source>OLS import threw an unknown exception</source>
        <translation>OLS 导入引发未知异常</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8267"/>
        <location filename="../src/mainwindow.cpp" line="8274"/>
        <source>Open as comparison</source>
        <translation>作为对比打开</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8275"/>
        <source>File is empty: %1</source>
        <translation>文件为空:%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8325"/>
        <source>Opened %1 as comparison.</source>
        <translation>已将 %1 作为对比打开。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8345"/>
        <source>Current</source>
        <translation>当前</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8352"/>
        <location filename="../src/mainwindow.cpp" line="8357"/>
        <source>Open version</source>
        <translation>打开版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8353"/>
        <source>Version index %1 out of range</source>
        <translation>版本索引 %1 超出范围</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8358"/>
        <source>That version has no ROM data.</source>
        <translation>该版本没有 ROM 数据。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8394"/>
        <source>Opened %1 alongside %2</source>
        <translation>已同时打开 %1 和 %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9078"/>
        <source>Import Map List</source>
        <translation>导入地图列表</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9079"/>
        <source>Open a project with ROM data first to import a map list.</source>
        <translation>请先打开包含 ROM 数据的项目，然后再导入地图列表。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9923"/>
        <source>✓ Checksum OK

ECU: %1
Algorithm: %2

All checksum blocks are valid and match.</source>
        <translation>✓ 校验和通过

ECU：%1
算法：%2

各数据区段的校验值均匹配。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10013"/>
        <source>Unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10017"/>
        <location filename="../src/mainwindow.cpp" line="10044"/>
        <source>Checksum</source>
        <translation>校验和</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10018"/>
        <source>This ROM has an invalid checksum.</source>
        <translation>该 ROM 的校验和无效。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10020"/>
        <source>ECU: %1
Algorithm: %2

Correct the checksum before exporting? Flashing a ROM with an invalid checksum can be rejected by the ECU.</source>
        <translation>ECU：%1
算法：%2

导出前是否修正校验和？刷写校验和无效的 ROM 可能被 ECU 拒绝。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10023"/>
        <source>Correct &amp;&amp; Export</source>
        <translation>修正并导出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10024"/>
        <source>Export Anyway</source>
        <translation>仍然导出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10045"/>
        <source>Checksum correction failed: %1

Export cancelled.</source>
        <translation>校验和修正失败：%1

已取消导出。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10046"/>
        <source>unknown error</source>
        <translation>未知错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10353"/>
        <source>Insert comment</source>
        <translation>插入注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10354"/>
        <source>Comment for offset 0x%1:</source>
        <translation>偏移 0x%1 的注释：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10364"/>
        <source>Comment added at 0x%1</source>
        <translation>已在 0x%1 添加注释</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10377"/>
        <source>Marker added at 0x%1</source>
        <translation>已在 0x%1 添加标记</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10399"/>
        <location filename="../src/mainwindow.cpp" line="10421"/>
        <source>Export map list</source>
        <translation>导出标定图列表</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10400"/>
        <location filename="../src/mainwindow.cpp" line="10422"/>
        <location filename="../src/mainwindow.cpp" line="10664"/>
        <source>Open a project with at least one map first.</source>
        <translation>请先打开至少包含一个标定图的项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10405"/>
        <source>Export map list as CSV</source>
        <translation>导出标定图列表为 CSV</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10406"/>
        <source>CSV (*.csv)</source>
        <translation>CSV (*.csv)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10410"/>
        <location filename="../src/mainwindow.cpp" line="10432"/>
        <source>Export failed</source>
        <translation>导出失败</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10413"/>
        <location filename="../src/mainwindow.cpp" line="10435"/>
        <source>Wrote %1 maps to %2</source>
        <translation>已写入 %1 个标定图到 %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10427"/>
        <source>Export map list as JSON</source>
        <translation>导出标定图列表为 JSON</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10428"/>
        <source>JSON (*.json)</source>
        <translation>JSON (*.json)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10443"/>
        <location filename="../src/mainwindow.cpp" line="10460"/>
        <location filename="../src/mainwindow.cpp" line="10467"/>
        <location filename="../src/mainwindow.cpp" line="10489"/>
        <location filename="../src/mainwindow.cpp" line="10504"/>
        <location filename="../src/mainwindow.cpp" line="10513"/>
        <source>Tuning Report</source>
        <translation>调校报告</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10444"/>
        <source>Open a project with at least one map first. The report compares the current ROM against its original snapshot.</source>
        <translation>请先打开至少包含一个地图的项目。报告会将当前 ROM 与其原始快照进行比较。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10455"/>
        <source>Select the original (baseline) ROM to compare against</source>
        <translation>选择用于比较的原始（基准）ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10456"/>
        <source>ROM files (*.bin *.rom *.ori *.hex);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.rom *.ori *.hex);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10468"/>
        <source>The baseline ROM (%1 bytes) is a different size from the current ROM (%2 bytes); they must match to compare maps.</source>
        <translation>基准 ROM（%1 字节）与当前 ROM（%2 字节）大小不同；比较地图时两者必须一致。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10490"/>
        <source>No differences found between the current ROM and the baseline — nothing to report.</source>
        <translation>当前 ROM 与基准之间未发现差异 — 无内容可报告。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10497"/>
        <source>-tuning-report</source>
        <translation>-调校报告</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10499"/>
        <source>Save Tuning Report</source>
        <translation>保存调校报告</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10499"/>
        <source>HTML report (*.html)</source>
        <translation>HTML 报告 (*.html)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10505"/>
        <location filename="../src/mainwindow.cpp" line="10679"/>
        <source>Could not write %1</source>
        <translation>无法写入 %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10512"/>
        <source>Tuning report: %1 changed maps written to %2</source>
        <translation>调校报告：%1 个已更改的地图已写入 %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10514"/>
        <source>Report saved with %1 changed maps.

Open it now?</source>
        <translation>报告已保存，包含 %1 个已更改的地图。

立即打开？</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10524"/>
        <source>Find Value</source>
        <translation>查找值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10550"/>
        <source>Import VAG FRF / ODX</source>
        <translation>导入 VAG FRF / ODX</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10551"/>
        <source>VAG flash containers (*.frf *.sgo *.odx *.zip);;All files (*)</source>
        <translation>VAG 刷写容器 (*.frf *.sgo *.odx *.zip);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10573"/>
        <source>Import FRF / ODX</source>
        <translation>导入 FRF / ODX</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10574"/>
        <source>Could not stage the extracted ROM to a temporary file.</source>
        <translation>无法将提取的 ROM 暂存到临时文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10593"/>
        <source>Opened extracted ROM: %1 (%2 bytes)</source>
        <translation>已打开提取的 ROM：%1 (%2 字节)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10600"/>
        <location filename="../src/mainwindow.cpp" line="10620"/>
        <location filename="../src/mainwindow.cpp" line="10624"/>
        <location filename="../src/mainwindow.cpp" line="10646"/>
        <source>Import XDF</source>
        <translation>导入 XDF</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10601"/>
        <source>Open a project with ROM data first. XDF definitions are added on top of an existing ROM (the same way A2L files are).</source>
        <translation>请先打开包含 ROM 数据的项目。XDF 定义会叠加在现有 ROM 之上（与 A2L 文件相同）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10608"/>
        <source>Import XDF definition</source>
        <translation>导入 XDF 定义</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10608"/>
        <source>TunerPro XDF (*.xdf);;All files (*)</source>
        <translation>TunerPro XDF (*.xdf);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10625"/>
        <source>No maps with addresses were found in this XDF.</source>
        <translation>在此 XDF 中未找到带地址的地图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10647"/>
        <source>No new maps were added (%1 already present, %2 outside the ROM).</source>
        <translation>未添加新地图（%1 个已存在，%2 个超出 ROM 范围）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10653"/>
        <source>Imported %1 maps from XDF</source>
        <translation>已从 XDF 导入 %1 个地图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10654"/>
        <source>, %1 already present</source>
        <translation>，%1 个已存在</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10655"/>
        <source>, %1 outside ROM</source>
        <translation>，%1 个超出 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10663"/>
        <location filename="../src/mainwindow.cpp" line="10679"/>
        <source>Export XDF</source>
        <translation>导出 XDF</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10669"/>
        <source>Export XDF (TunerPro)</source>
        <translation>导出 XDF (TunerPro)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10669"/>
        <source>TunerPro XDF (*.xdf)</source>
        <translation>TunerPro XDF (*.xdf)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10684"/>
        <source>Exported %1 maps to %2</source>
        <translation>已将 %1 个地图导出到 %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10692"/>
        <source>No annotations in this project.</source>
        <translation>此项目无注释。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10700"/>
        <source>→ 0x%1</source>
        <translation>→ 0x%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10732"/>
        <location filename="../src/mainwindow.cpp" line="10891"/>
        <source>Change absolute</source>
        <translation>绝对值修改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10733"/>
        <source>Set every selected cell to:</source>
        <translation>将每个选中单元格设为：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10742"/>
        <source>Change relative</source>
        <translation>相对值修改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10743"/>
        <source>Enter delta (e.g. +5, -3, *1.10, +5%):</source>
        <translation>输入差值（如 +5、-3、*1.10、+5%）：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10771"/>
        <location filename="../src/mainwindow.cpp" line="10816"/>
        <location filename="../src/mainwindow.cpp" line="10823"/>
        <location filename="../src/mainwindow.cpp" line="10831"/>
        <source>Selection</source>
        <translation>选择</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10794"/>
        <location filename="../src/mainwindow.cpp" line="10797"/>
        <location filename="../src/mainwindow.cpp" line="10800"/>
        <location filename="../src/mainwindow.cpp" line="10893"/>
        <source>Round / limit</source>
        <translation>取整 / 限制</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10795"/>
        <source>Round to nearest multiple of:</source>
        <translation>取整为最近的倍数：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10798"/>
        <source>Minimum allowed value:</source>
        <translation>允许的最小值：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10801"/>
        <source>Maximum allowed value:</source>
        <translation>允许的最大值：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10817"/>
        <source>No active project view.</source>
        <translation>无活动项目视图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10824"/>
        <source>Editor not ready for this view.</source>
        <translation>编辑器未准备好用于此视图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10864"/>
        <source>Find similar</source>
        <translation>查找相似</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10865"/>
        <source>Need at least 2 maps in the project to compare.</source>
        <translation>项目中至少需要2个标定图才能比较。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10891"/>
        <source>Change relative (delta)</source>
        <translation>相对值修改（差值）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10892"/>
        <source>Change relative (scale ×)</source>
        <translation>相对值修改（比例 ×）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10894"/>
        <source>Restore original</source>
        <translation>恢复原始值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10898"/>
        <source>Bulk edit %1 maps</source>
        <translation>批量编辑 %1 个标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10899"/>
        <source>Operation:</source>
        <translation>操作：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10912"/>
        <location filename="../src/mainwindow.cpp" line="10920"/>
        <location filename="../src/mainwindow.cpp" line="10929"/>
        <location filename="../src/mainwindow.cpp" line="10938"/>
        <location filename="../src/mainwindow.cpp" line="10942"/>
        <location filename="../src/mainwindow.cpp" line="10945"/>
        <location filename="../src/mainwindow.cpp" line="10955"/>
        <source>Bulk edit</source>
        <translation>批量编辑</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10912"/>
        <source>Absolute value:</source>
        <translation>绝对值：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10920"/>
        <source>Add delta (raw):</source>
        <translation>添加差值（原始）：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10929"/>
        <source>Scale factor (1.05 = +5%):</source>
        <translation>比例系数（1.05 = +5%）：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10938"/>
        <source>Round to multiple of:</source>
        <translation>取整为倍数：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10942"/>
        <source>Min:</source>
        <translation>最小：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10945"/>
        <source>Max:</source>
        <translation>最大：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10956"/>
        <source>This will modify %1 byte ranges across %2 maps. Proceed?</source>
        <translation>这将修改 %2 个标定图中的 %1 个字节范围。继续？</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10981"/>
        <source>Bulk edit applied to %1 maps</source>
        <translation>已批量编辑 %1 个标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4798"/>
        <location filename="../src/mainwindow.cpp" line="4952"/>
        <location filename="../src/mainwindow.cpp" line="6811"/>
        <location filename="../src/mainwindow.cpp" line="10612"/>
        <source>Cannot open file: %1</source>
        <translation>无法打开文件：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4808"/>
        <location filename="../src/mainwindow.cpp" line="4961"/>
        <location filename="../src/mainwindow.cpp" line="4977"/>
        <location filename="../src/mainwindow.cpp" line="6819"/>
        <location filename="../src/mainwindow.cpp" line="6825"/>
        <source>Import Error</source>
        <translation>导入错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4965"/>
        <source>Import completed with %1 warning(s)</source>
        <translation>导入完成，出现 %1 条警告</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="5225"/>
        <source>%n modules</source>
        <translation>
            <numerusform>%n 个模块</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5226"/>
        <source>Free</source>
        <translation>免费</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5264"/>
        <source>Sign in</source>
        <translation>登录</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5266"/>
        <source>Sign in to your account</source>
        <translation>登录您的账户</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5320"/>
        <source>Help</source>
        <translation>帮助</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5310"/>
        <location filename="../src/mainwindow.cpp" line="5536"/>
        <source>Preferences</source>
        <translation>偏好设置</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4832"/>
        <source>Import KP: no maps selected.</source>
        <translation>导入 KP：未选择映射。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4924"/>
        <source>All %1 selected maps were already present in the project.</source>
        <translation>所选的 %1 个映射均已存在于项目中。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5718"/>
        <source>Recent projects</source>
        <translation>最近项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6361"/>
        <source>Auto-detected  (%1)</source>
        <translation>自动检测  (%1)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6465"/>
        <source>Scanning…</source>
        <translation>正在扫描…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6468"/>
        <source>Linked-ROM reference (ORI)</source>
        <translation>链接 ROM 参考 (ORI)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6471"/>
        <source>Linked-ROM child</source>
        <translation>链接 ROM 子项</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6477"/>
        <location filename="../src/mainwindow.cpp" line="6503"/>
        <source>Saved</source>
        <translation>已保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6496"/>
        <source>Modified — autosave in %1s</source>
        <translation>已修改 — %1 秒后自动保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6505"/>
        <source>Saved · %1s ago</source>
        <translation>已保存 · %1 秒前</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6507"/>
        <source>Saved · %1m ago</source>
        <translation>已保存 · %1 分钟前</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6509"/>
        <source>Saved · %1h ago</source>
        <translation>已保存 · %1 小时前</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6843"/>
        <source>ROM files (*.bin *.hex *.rom *.ori *.bbf *.mot *.s19 *.mpc);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.hex *.rom *.ori *.bbf *.mot *.s19 *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6889"/>
        <source>Open RX14 Project</source>
        <translation>打开 RX14 项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6968"/>
        <location filename="../src/mainwindow.cpp" line="7033"/>
        <source>Save &amp;&amp; Close</source>
        <translation>保存并关闭</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2810"/>
        <location filename="../src/mainwindow.cpp" line="7152"/>
        <location filename="../src/mainwindow.cpp" line="10525"/>
        <source>Open a project with ROM data first.</source>
        <translation>请先打开一个包含 ROM 数据的项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7215"/>
        <source>Export Error</source>
        <translation>导出错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7223"/>
        <source>Could not write file: %1</source>
        <translation>无法写入文件：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7235"/>
        <source> — %1 warning(s)</source>
        <translation> — %1 条警告</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7992"/>
        <source>%1  |  %2  |  Addr: %3  |  %4×%5</source>
        <translation>%1  |  %2  |  地址：%3  |  %4×%5</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8494"/>
        <source>ROM files (*.bin *.hex *.rom *.mpc);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.hex *.rom *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9213"/>
        <source>ECU dumps (*.bin *.hex *.rom *.s19 *.srec *.s28 *.s37 *.mpc);;All files (*)</source>
        <translation>ECU 转储 (*.bin *.hex *.rom *.s19 *.srec *.s28 *.s37 *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9313"/>
        <source>&lt;h3&gt;%1&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;%1&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9330"/>
        <source>No maps in active project</source>
        <translation>活动项目中无标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9331"/>
        <source>The currently active project has no map definitions to match against.

Link ROM to Project works by taking the maps from the ACTIVE project (the reference) and locating them in the ROM you select.  So the active project must be the one WITH metadata — typically the .ols / .kp file, or a project that already has an A2L imported.

Workflow:
  1. Open the reference .ols / .kp / A2L project first (it provides the map names, addresses, scaling).
  2. Make sure that project is the active one.
  3. Then Project → Link ROM to Project… and pick the raw .bin you want to map onto it.</source>
        <translation>当前活动项目没有标定图定义可用于匹配。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9510"/>
        <source>ROM files (*.bin *.hex *.rom *.ori *.mpc);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.hex *.rom *.ori *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9925"/>
        <source>Checksum OK — %1 (%2)</source>
        <translation>校验和正确 — %1 (%2)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9929"/>
        <source>✗ Checksum mismatch

ECU: %1
Algorithm: %2

Use &quot;Correct Checksum&quot; to fix it before flashing.</source>
        <translation>✗ 校验和不匹配

ECU: %1
算法: %2

请在刷写前使用「校正校验和」修复。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9934"/>
        <source>Checksum verification is not supported for this ECU.

ECU: %1</source>
        <translation>此ECU不支持校验和验证。

ECU: %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9936"/>
        <source>Native checksum verification unavailable for this ECU on macOS/Linux.

ECU: %1</source>
        <translation>此ECU在macOS/Linux上不支持原生校验和验证。

ECU: %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9971"/>
        <location filename="../src/mainwindow.cpp" line="10040"/>
        <source>Checksum corrected — %1 (%2)</source>
        <translation>校验和已修正 — %1 (%2)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10095"/>
        <source>open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10111"/>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10112"/>
        <source>Change UI language</source>
        <translation>更改界面语言</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10113"/>
        <source>Auto Save Mode</source>
        <translation>自动保存模式</translation>
    </message>
    <message>
        <source>Current mode: %1. Open to choose when edits are saved.</source>
        <translation>当前为「%1」。打开后可以选择什么时候保存改动。</translation>
    </message>
    <message>
        <source>Choose when RX14 writes changes to the project. Cancel keeps the current mode.</source>
        <translation>请选择什么时候把改动写入项目。取消会保留当前模式。</translation>
    </message>
    <message>
        <source>File offset %1</source>
        <translation>文件偏移 %1</translation>
    </message>
    <message>
        <source>This calibration map has changed. Search again to open it.</source>
        <translation>这张标定图已发生变化。请重新搜索后再打开。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10114"/>
        <source>Off / After Delay / On Focus Change / On Window Deactivate</source>
        <translation>关闭 / 延迟后 / 焦点切换时 / 窗口失活时</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10115"/>
        <source>Byte Order</source>
        <translation>字节顺序</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10116"/>
        <source>Little Endian / Big Endian</source>
        <translation>小端 / 大端</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10117"/>
        <source>Theme &amp; Colors</source>
        <translation>主题和颜色</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10118"/>
        <source>Open Preferences → Colors</source>
        <translation>打开偏好设置 → 颜色</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4073"/>
        <location filename="../src/mainwindow.cpp" line="4321"/>
        <location filename="../src/mainwindow.cpp" line="4797"/>
        <location filename="../src/mainwindow.cpp" line="4952"/>
        <location filename="../src/mainwindow.cpp" line="5941"/>
        <location filename="../src/mainwindow.cpp" line="6796"/>
        <location filename="../src/mainwindow.cpp" line="6810"/>
        <location filename="../src/mainwindow.cpp" line="6895"/>
        <location filename="../src/mainwindow.cpp" line="6911"/>
        <location filename="../src/mainwindow.cpp" line="6951"/>
        <location filename="../src/mainwindow.cpp" line="7141"/>
        <location filename="../src/mainwindow.cpp" line="7222"/>
        <location filename="../src/mainwindow.cpp" line="9515"/>
        <location filename="../src/mainwindow.cpp" line="10162"/>
        <location filename="../src/mainwindow.cpp" line="10612"/>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1381"/>
        <location filename="../src/mainwindow.cpp" line="3544"/>
        <source>All</source>
        <translation>全部</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1382"/>
        <location filename="../src/mainwindow.cpp" line="3545"/>
        <location filename="../src/mainwindow.cpp" line="6474"/>
        <source>Modified</source>
        <translation>已修改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1383"/>
        <location filename="../src/mainwindow.cpp" line="3546"/>
        <source>Starred</source>
        <translation>已收藏</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1384"/>
        <location filename="../src/mainwindow.cpp" line="3547"/>
        <source>Recent</source>
        <translation>最近</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1393"/>
        <location filename="../src/mainwindow.cpp" line="3548"/>
        <source>Values</source>
        <translation>数值</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1395"/>
        <location filename="../src/mainwindow.cpp" line="3549"/>
        <source>Curves</source>
        <translation>曲线</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1397"/>
        <location filename="../src/mainwindow.cpp" line="3550"/>
        <source>Maps</source>
        <translation>表格</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2560"/>
        <location filename="../src/mainwindow.cpp" line="3057"/>
        <source>AI Assistant</source>
        <translation>AI 助手</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2563"/>
        <location filename="../src/mainwindow.cpp" line="3057"/>
        <source>Show / hide the AI Assistant panel  (Ctrl+\)</source>
        <translation>显示/隐藏 AI 助手面板（Ctrl+\uff09</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4321"/>
        <source>Cannot open A2L file:
</source>
        <translation>无法打开 A2L 文件：
</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4364"/>
        <source>Parsing A2L file…</source>
        <translation>正在解析 A2L 文件…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="429"/>
        <source>Parsing A2L…  %1  (%2%)</source>
        <translation>正在解析 A2L…  %1（%2%）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4369"/>
        <source>Importing A2L</source>
        <translation>正在导入 A2L</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4370"/>
        <location filename="../src/mainwindow.cpp" line="4380"/>
        <source>Parsing  %1…</source>
        <translation>正在解析  %1…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4381"/>
        <source>Reading RECORD_LAYOUTs…</source>
        <translation>正在读取 RECORD_LAYOUT…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4382"/>
        <source>Parsing CHARACTERISTIC blocks…</source>
        <translation>正在解析 CHARACTERISTIC 块…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4383"/>
        <source>Resolving COMPU_METHODs…</source>
        <translation>正在解析 COMPU_METHOD…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4384"/>
        <source>Building map list…</source>
        <translation>正在构建地图列表…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4437"/>
        <source>A2L import cancelled.</source>
        <translation>A2L 导入已取消。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6325"/>
        <source>This map has unsaved edits</source>
        <translation>此地图有未保存的编辑</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6881"/>
        <location filename="../src/mainwindow.cpp" line="6908"/>
        <location filename="../src/mainwindow.cpp" line="6932"/>
        <source>Project saved: </source>
        <translation>项目已保存：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6911"/>
        <location filename="../src/mainwindow.cpp" line="6951"/>
        <source>Failed to save project.</source>
        <translation>保存项目失败。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6874"/>
        <location filename="../src/mainwindow.cpp" line="6927"/>
        <location filename="../src/mainwindow.cpp" line="6979"/>
        <location filename="../src/mainwindow.cpp" line="8896"/>
        <location filename="../src/mainwindow.cpp" line="9103"/>
        <location filename="../src/mainwindow.cpp" line="9749"/>
        <source>Save Project As</source>
        <translation>项目另存为</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2988"/>
        <source>Import a WinOLS project file (.ols)</source>
        <translation>导入 WinOLS 项目文件（.ols）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2993"/>
        <source>Export as WinOLS project file (.ols)</source>
        <translation>导出为 WinOLS 项目文件（.ols）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4481"/>
        <source>EPK &quot;%1&quot; found in ROM</source>
        <translation>在 ROM 中找到 EPK &quot;%1&quot;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4484"/>
        <source>EPK &quot;%1&quot; NOT found in ROM</source>
        <translation>在 ROM 中未找到 EPK &quot;%1&quot;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4487"/>
        <source>No EPK in A2L (skipped)</source>
        <translation>A2L 中无 EPK（已跳过）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4512"/>
        <source>Axis header check: %1% match (%2/%3)</source>
        <translation>轴标头检查：%1% 匹配（%2/%3）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4516"/>
        <source>Axis header check: skipped (no STD_AXIS maps)</source>
        <translation>轴标头检查：已跳过（无 STD_AXIS MAP）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4554"/>
        <source>MAP data smoothness: %1% (%2/%3 maps)</source>
        <translation>MAP 数据平滑度：%1%（%2/%3 个 MAP）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4558"/>
        <source>MAP data smoothness: skipped (not enough MAPs)</source>
        <translation>MAP 数据平滑度：已跳过（MAP 数量不足）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4576"/>
        <source>A2L Import Results</source>
        <translation>A2L 导入结果</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4592"/>
        <source>&lt;b&gt;A2L does not match this ROM&lt;/b&gt;</source>
        <translation>&lt;b&gt;A2L 与此 ROM 不匹配&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4593"/>
        <source>&lt;b&gt;A2L Import Complete&lt;/b&gt;</source>
        <translation>&lt;b&gt;A2L 导入完成&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4601"/>
        <source>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px;&apos;&gt;Total maps in A2L:&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/td&gt;&lt;/tr&gt;</source>
        <translation>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px;&apos;&gt;A2L 中 MAP 总数：&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;&lt;/td&gt;&lt;/tr&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4602"/>
        <source>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px; color:#3fb950;&apos;&gt;Valid (in ROM):&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt; (%2%)&lt;/td&gt;&lt;/tr&gt;</source>
        <translation>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px; color:#3fb950;&apos;&gt;有效（在 ROM 中）：&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;（%2%）&lt;/td&gt;&lt;/tr&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4603"/>
        <source>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px; color:#ff7b72;&apos;&gt;Out of bounds:&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt; (%2%)&lt;/td&gt;&lt;/tr&gt;</source>
        <translation>&lt;tr&gt;&lt;td style=&apos;padding:2px 12px; color:#ff7b72;&apos;&gt;超出范围：&lt;/td&gt;&lt;td&gt;&lt;b&gt;%1&lt;/b&gt;（%2%）&lt;/td&gt;&lt;/tr&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4607"/>
        <source>&lt;tr&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;MAPs:&lt;/td&gt;&lt;td&gt;%1&lt;/td&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;CURVEs:&lt;/td&gt;&lt;td&gt;%2&lt;/td&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;VALUEs:&lt;/td&gt;&lt;td&gt;%3&lt;/td&gt;&lt;/tr&gt;</source>
        <translation>&lt;tr&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;MAP：&lt;/td&gt;&lt;td&gt;%1&lt;/td&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;CURVE：&lt;/td&gt;&lt;td&gt;%2&lt;/td&gt;&lt;td style=&apos;padding:1px 8px;&apos;&gt;VALUE：&lt;/td&gt;&lt;td&gt;%3&lt;/td&gt;&lt;/tr&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4628"/>
        <source>Compatibility</source>
        <translation>兼容性</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4638"/>
        <source>&lt;div style=&apos;background:rgba(255,123,114,0.1); border:1px solid rgba(255,123,114,0.3); border-radius:8px; padding:12px; margin:8px 0;&apos;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;%2&lt;br&gt;&lt;br&gt;&lt;b&gt;%3&lt;/b&gt; %4&lt;/div&gt;</source>
        <translation>&lt;div style=&apos;background:rgba(255,123,114,0.1); border:1px solid rgba(255,123,114,0.3); border-radius:8px; padding:12px; margin:8px 0;&apos;&gt;&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;&lt;br&gt;%2&lt;br&gt;&lt;br&gt;&lt;b&gt;%3&lt;/b&gt; %4&lt;/div&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4644"/>
        <source>This A2L file does not match the loaded ROM.</source>
        <translation>此 A2L 文件与已加载的 ROM 不匹配。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4645"/>
        <source>Most map addresses point outside the ROM data, which means this A2L was created for a different firmware version.</source>
        <translation>大多数 MAP 地址指向 ROM 数据范围之外，这意味着此 A2L 是为不同的固件版本创建的。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4647"/>
        <source>Recommendation:</source>
        <translation>建议：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4648"/>
        <source>Import the A2L into the &lt;i&gt;original&lt;/i&gt; matching ROM file first, then use &lt;b&gt;Link ROM&lt;/b&gt; to transfer the maps to this file.</source>
        <translation>请先将 A2L 导入&lt;i&gt;原始&lt;/i&gt;匹配的 ROM 文件，然后使用&lt;b&gt;链接 ROM&lt;/b&gt;将 MAP 传输到此文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4658"/>
        <source>Import %1 valid maps anyway</source>
        <translation>仍然导入 %1 个有效 MAP</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4667"/>
        <source>Cancel import</source>
        <translation>取消导入</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4693"/>
        <source>No valid maps to import.</source>
        <translation>没有可导入的有效 MAP。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5942"/>
        <location filename="../src/mainwindow.cpp" line="6895"/>
        <source>Failed to open project:
%1</source>
        <translation>打开项目失败：
%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6215"/>
        <source>Linked ROMs</source>
        <translation>已链接 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6217"/>
        <source>Versions</source>
        <translation>版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6483"/>
        <source>ORI</source>
        <translation>原始</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6535"/>
        <source>Hexdump  </source>
        <translation>十六进制数据  </translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6547"/>
        <source>Linked ROMs  (%1)</source>
        <translation>已链接 ROM（%1）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6572"/>
        <source>Versions  (%1)</source>
        <translation>版本（%1）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6346"/>
        <source>My maps  (%1)</source>
        <translation>我的标定图（%1）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6599"/>
        <source>Potential maps  (0)</source>
        <translation>候选标定图（0）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6796"/>
        <location filename="../src/mainwindow.cpp" line="10163"/>
        <source>Failed to open project:
</source>
        <translation>无法打开项目：
</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6875"/>
        <location filename="../src/mainwindow.cpp" line="6890"/>
        <location filename="../src/mainwindow.cpp" line="6929"/>
        <location filename="../src/mainwindow.cpp" line="6981"/>
        <location filename="../src/mainwindow.cpp" line="8899"/>
        <location filename="../src/mainwindow.cpp" line="9104"/>
        <location filename="../src/mainwindow.cpp" line="9677"/>
        <location filename="../src/mainwindow.cpp" line="9751"/>
        <source>RX14 Projects (*.rx14proj);;All Files (*)</source>
        <translation>RX14 项目 (*.rx14proj);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9733"/>
        <source>Unsaved Changes</source>
        <translation>未保存的更改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2799"/>
        <location filename="../src/mainwindow.cpp" line="2809"/>
        <location filename="../src/mainwindow.cpp" line="2820"/>
        <location filename="../src/mainwindow.cpp" line="2842"/>
        <location filename="../src/mainwindow.cpp" line="7052"/>
        <location filename="../src/mainwindow.cpp" line="9325"/>
        <location filename="../src/mainwindow.cpp" line="9504"/>
        <location filename="../src/mainwindow.cpp" line="9553"/>
        <location filename="../src/mainwindow.cpp" line="9602"/>
        <location filename="../src/mainwindow.cpp" line="9882"/>
        <source>No project</source>
        <translation>无项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4254"/>
        <source>Scanning  %1  for maps…</source>
        <translation>正在扫描  %1  寻找映射图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4314"/>
        <source>Scanning ROM for maps in the background…</source>
        <translation>正在后台扫描 ROM 寻找映射图…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7053"/>
        <source>Open or create a project first.</source>
        <translation>请先打开或创建一个项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7081"/>
        <location filename="../src/mainwindow.cpp" line="7132"/>
        <source>Export ROM</source>
        <translation>导出 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7084"/>
        <source>Select ROM version to export:</source>
        <translation>选择要导出的 ROM 版本:</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7087"/>
        <source>Current ROM (working)</source>
        <translation>当前 ROM（工作中）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7133"/>
        <source>ROM Files (*.bin *.rom);;All Files (*)</source>
        <translation>ROM 文件 (*.bin *.rom);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7139"/>
        <source>Exported ROM to: </source>
        <translation>ROM 已导出至：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7141"/>
        <source>Could not write file.</source>
        <translation>无法写入文件。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7343"/>
        <source>Compare</source>
        <translation>比较</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7344"/>
        <source>Open at least two projects to compare.</source>
        <translation>请至少打开两个项目进行比较。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7732"/>
        <source>Value not located — %1</source>
        <translation>值未定位 — %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7748"/>
        <source>Reference ROM value: &lt;b&gt;%1&lt;/b&gt; (0x%2)</source>
        <translation>参考 ROM 值：&lt;b&gt;%1&lt;/b&gt;（0x%2）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7752"/>
        <source>&lt;b&gt;%1&lt;/b&gt; could not be located in the linked ROM.</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; 无法在已链接的 ROM 中定位。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7755"/>
        <source>The surrounding maps disagreed on the address shift, so RomHEX 14 cannot safely determine where this value lives in the target ROM.

%1

Description: %2</source>
        <translation>周围的 MAP 在地址偏移上不一致，因此 RomHEX 14 无法安全确定此值在目标 ROM 中的位置。

%1

描述：%2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7759"/>
        <source>(Reference ROM not available)</source>
        <translation>（参考 ROM 不可用）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8024"/>
        <source>Map &quot;%1&quot; address 0x%2 is outside ROM bounds — skipped</source>
        <translation>MAP &quot;%1&quot; 地址 0x%2 超出 ROM 范围 — 已跳过</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8412"/>
        <source>Switch Version</source>
        <translation>切换版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8413"/>
        <source>Switch to version &lt;b&gt;%1&lt;/b&gt;?&lt;br&gt;Unsaved changes to the current ROM will be lost.</source>
        <translation>是否切换到版本 &lt;b&gt;%1&lt;/b&gt;？&lt;br&gt;当前 ROM 中未保存的更改将丢失。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8420"/>
        <source>Switched to version %1</source>
        <translation>已切换到版本 %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6967"/>
        <location filename="../src/mainwindow.cpp" line="7032"/>
        <location filename="../src/mainwindow.cpp" line="8883"/>
        <source>This project has unsaved changes.</source>
        <translation>此项目有未保存的更改。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8884"/>
        <source>Save &amp; Close</source>
        <translation>保存并关闭</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6969"/>
        <location filename="../src/mainwindow.cpp" line="7034"/>
        <location filename="../src/mainwindow.cpp" line="8885"/>
        <source>Close without saving</source>
        <translation>不保存关闭</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5390"/>
        <source>romHEX 14</source>
        <translation>romHEX 14</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5405"/>
        <source>AI-assisted ECU calibration</source>
        <translation>AI 辅助 ECU 标定</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5462"/>
        <source>Drop a ROM file to start</source>
        <translation>拖放 ROM 文件以开始</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5475"/>
        <source>or click to browse</source>
        <translation>或点击浏览</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5491"/>
        <source>Supported: .hex .bin .rom .ori .s19 .mpc</source>
        <translation>支持的格式：.hex .bin .rom .ori .s19 .mpc</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1650"/>
        <location filename="../src/mainwindow.cpp" line="5528"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3228"/>
        <source>Data &amp;Width</source>
        <translation>位宽(&amp;W)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3234"/>
        <source>Byte &amp;Order</source>
        <translation>字节顺序(&amp;O)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3238"/>
        <source>&amp;Sign</source>
        <translation>数值符号(&amp;S)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3242"/>
        <source>Number &amp;Format</source>
        <translation>数字格式(&amp;F)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3296"/>
        <source>Find &amp;Map…</source>
        <translation>查找标定图(&amp;M)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4934"/>
        <source>Updated existing maps from %1</source>
        <translation>已使用 %1 更新现有标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4938"/>
        <source>; %1 data range(s) applied</source>
        <translation>，已应用 %1 段数据</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5530"/>
        <source>New</source>
        <translation>新建</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5532"/>
        <source>Manager</source>
        <translation>管理器</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5534"/>
        <source>Find</source>
        <translation>查找</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5538"/>
        <source>Documentation</source>
        <translation>文档</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5548"/>
        <source>About</source>
        <translation>关于</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5732"/>
        <source>View all  →</source>
        <translation>查看全部  →</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5770"/>
        <source>today</source>
        <translation>今天</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5771"/>
        <source>yesterday</source>
        <translation>昨天</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="5772"/>
        <source>%n days ago</source>
        <translation>
            <numerusform>%n 天前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="5775"/>
        <source>%n weeks ago</source>
        <translation>
            <numerusform>%n 周前</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../src/mainwindow.cpp" line="5778"/>
        <source>%n months ago</source>
        <translation>
            <numerusform>%n 个月前</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="5986"/>
        <source>No projects yet — drop a ROM above to begin.</source>
        <translation>暂无项目 — 拖放 ROM 到上方以开始。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6011"/>
        <source>Recent maps</source>
        <translation>最近查看的标定图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6142"/>
        <source>CT14 Garage · Bangkok, Thailand · © 2026</source>
        <translation>CT14 Garage · 曼谷，泰国 · © 2026</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6390"/>
        <source>Folder — use the arrow to expand or collapse</source>
        <translation>文件夹。点击旁边的小箭头可以展开或收起。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7252"/>
        <source>Save Workspace Layout</source>
        <translation>保存工作区布局</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7253"/>
        <source>Layout name:</source>
        <translation>布局名称：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7300"/>
        <source>No saved workspace layouts.</source>
        <translation>暂无已保存的工作区布局。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7304"/>
        <source>Load Workspace Layout</source>
        <translation>载入工作区布局</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7305"/>
        <source>Layout:</source>
        <translation>布局：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7319"/>
        <source>Saved workspace layout ‘%1’</source>
        <translation>已保存工作区布局「%1」</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="7328"/>
        <source>Restored workspace layout ‘%1’</source>
        <translation>已恢复工作区布局「%1」</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9326"/>
        <source>Please open a project with maps before linking a ROM.</source>
        <translation>请在链接ROM之前打开一个包含地图的项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9474"/>
        <source>  ⇔  Cursors are now synchronized.
       Click this button to unlink them.</source>
        <translation>  ⇔  光标已同步。
       点击此按钮可取消同步。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9494"/>
        <source>Linked ROM &apos;%1&apos; opened — %2/%3 maps located.</source>
        <translation>已打开链接ROM &apos;%1&apos; — 已定位%2/%3个地图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9504"/>
        <location filename="../src/mainwindow.cpp" line="9553"/>
        <location filename="../src/mainwindow.cpp" line="9602"/>
        <source>No active project.</source>
        <translation>没有活动项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9509"/>
        <source>Import ROM as Version</source>
        <translation>将ROM导入为版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9515"/>
        <source>Cannot open file:
%1</source>
        <translation>无法打开文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9522"/>
        <source>Version Label</source>
        <translation>版本标签</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9523"/>
        <source>Enter a name for this ROM version:</source>
        <translation>请输入此ROM版本的名称：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9545"/>
        <source>Version &apos;%1&apos; imported from %2  (%3 bytes).</source>
        <translation>版本&apos;%1&apos;从%2导入（%3字节）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9557"/>
        <source>No ROM</source>
        <translation>没有ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9557"/>
        <source>The active project has no ROM data loaded.</source>
        <translation>活动项目没有加载ROM数据。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9567"/>
        <source>[Linked] %1</source>
        <translation>[已链接] %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9572"/>
        <source>[Version] %1  (%2)</source>
        <translation>[版本] %1  (%2)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9579"/>
        <source>Nothing to compare</source>
        <translation>没有可比较的内容</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9580"/>
        <source>No linked ROMs or saved versions found.
Use &apos;Link ROM to Project…&apos; or &apos;Import ROM as Version…&apos; first.</source>
        <translation>未找到链接ROM或已保存版本。
请先使用&quot;将ROM链接到项目…&quot;或&quot;将ROM导入为版本…&quot;。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9586"/>
        <source>Compare ROM</source>
        <translation>比较ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9587"/>
        <source>Select a ROM to compare against the current data:</source>
        <translation>选择一个ROM与当前数据进行比较：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9675"/>
        <source>Auto-save: choose a location for this project</source>
        <translation>自动保存：为此项目选择保存位置</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9695"/>
        <source>●  Modified</source>
        <translation>●  已修改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9705"/>
        <source>✓  Saved</source>
        <translation>✓  已保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9706"/>
        <source>✓  Saved %1s ago</source>
        <translation>✓  %1 秒前已保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9707"/>
        <source>✓  Saved %1m ago</source>
        <translation>✓  %1 分钟前已保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9708"/>
        <source>✓  Saved %1h ago</source>
        <translation>✓  %1 小时前已保存</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9859"/>
        <source>Display Changed</source>
        <translation>显示器已更改</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9860"/>
        <source>This display looks best at an interface scale of %1%. Restart romHEX14 now to apply it?</source>
        <translation>此显示器在界面缩放 %1% 时效果最佳。现在重启 romHEX14 以应用吗？</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9865"/>
        <source>Restart Now</source>
        <translation>立即重启</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9866"/>
        <source>Later</source>
        <translation>稍后</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9883"/>
        <source>Open a project before importing a map pack.</source>
        <translation>请先打开项目再导入地图包。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3517"/>
        <location filename="../src/mainwindow.cpp" line="3525"/>
        <source>&amp;Account / Sign in…</source>
        <translation>&amp;账号 / 登录…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3515"/>
        <location filename="../src/mainwindow.cpp" line="3523"/>
        <source>&amp;Account: %1</source>
        <translation>&amp;账号：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2444"/>
        <location filename="../src/mainwindow.cpp" line="2970"/>
        <source>Project Manager…</source>
        <translation>项目管理器…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6842"/>
        <source>Select ROM file</source>
        <translation>选择 ROM 文件</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="6855"/>
        <location filename="../src/mainwindow.cpp" line="9090"/>
        <source>New Project — Import</source>
        <translation>新建项目 — 导入</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9735"/>
        <source>The following projects have unsaved changes:</source>
        <translation>以下项目存在未保存的更改：</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9737"/>
        <source>Save All &amp;&amp; Exit</source>
        <translation>全部保存并退出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9738"/>
        <source>Exit Without Saving</source>
        <translation>不保存退出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1051"/>
        <location filename="../src/mainwindow.cpp" line="3541"/>
        <source>✦ AI Translate</source>
        <translation>✦ AI翻译</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1058"/>
        <source>Sign in to use AI map translation</source>
        <translation>登录以使用 AI 地图翻译</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1070"/>
        <source>AI Translation module not active</source>
        <translation>AI 翻译模块未激活</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1072"/>
        <source>Translate all map names using AI</source>
        <translation>使用 AI 翻译所有地图名称</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3500"/>
        <source>Check for &amp;Updates…</source>
        <translation>检查更新(&amp;U)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="606"/>
        <location filename="../src/mainwindow.cpp" line="3576"/>
        <source>Update available: &lt;b&gt;v%1&lt;/b&gt; — %2</source>
        <translation>有可用更新：&lt;b&gt;v%1&lt;/b&gt; — %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="626"/>
        <source>You are running the latest version (v%1).</source>
        <translation>您已在使用最新版本 (v%1)。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="613"/>
        <source>Updates</source>
        <translation>更新</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="644"/>
        <source>Update Check Failed</source>
        <translation>检查更新失败</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="719"/>
        <source>Download failed: %1</source>
        <translation>下载失败：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="727"/>
        <source>Download failed: file too small (%1 bytes)</source>
        <translation>下载失败：文件太小（%1 字节）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="736"/>
        <source>Failed to write installer to disk.</source>
        <translation>写入安装程序到磁盘失败。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="741"/>
        <source>Launching installer…</source>
        <translation>正在启动安装程序…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="743"/>
        <source>Failed to launch installer.</source>
        <translation>启动安装程序失败。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2820"/>
        <source>Open a project with A2L maps first.</source>
        <translation>请先打开包含 A2L 地图的项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2829"/>
        <source>No DTCs Found</source>
        <translation>未找到 DTC</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2483"/>
        <location filename="../src/mainwindow.cpp" line="3003"/>
        <source>AI Functions…</source>
        <translation>AI 功能…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2846"/>
        <location filename="../src/mainwindow.cpp" line="2851"/>
        <source>AI Functions</source>
        <translation>AI 功能</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2852"/>
        <source>AI Functions requires a Pro account.
Purchase from romhex14.com to unlock.</source>
        <translation>AI 功能需要 Pro 账户。
请在 romhex14.com 购买以解锁。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2847"/>
        <source>AI Functions requires map definitions.
Import an A2L file first to define ECU maps.</source>
        <translation>AI 功能需要地图定义。
请先导入 A2L 文件以定义 ECU 地图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2484"/>
        <location filename="../src/mainwindow.cpp" line="3004"/>
        <location filename="../src/mainwindow.cpp" line="9911"/>
        <location filename="../src/mainwindow.cpp" line="9912"/>
        <location filename="../src/mainwindow.cpp" line="9914"/>
        <location filename="../src/mainwindow.cpp" line="9922"/>
        <location filename="../src/mainwindow.cpp" line="9928"/>
        <location filename="../src/mainwindow.cpp" line="9932"/>
        <location filename="../src/mainwindow.cpp" line="9941"/>
        <source>Verify Checksum</source>
        <translation>校验和验证</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2485"/>
        <location filename="../src/mainwindow.cpp" line="3005"/>
        <source>Correct Checksum…</source>
        <translation>修正校验和…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2486"/>
        <location filename="../src/mainwindow.cpp" line="3061"/>
        <source>Verify the ROM checksum using the ECU-specific algorithm</source>
        <translation>校验和（Checksum）用于检查 ROM 数据完整性。此操作按 ECU 对应算法查验。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2487"/>
        <location filename="../src/mainwindow.cpp" line="3062"/>
        <source>Recalculate and write the correct ROM checksum</source>
        <translation>重新计算并写入正确的 ROM 校验和</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2842"/>
        <location filename="../src/mainwindow.cpp" line="9911"/>
        <location filename="../src/mainwindow.cpp" line="9949"/>
        <location filename="../src/mainwindow.cpp" line="10348"/>
        <location filename="../src/mainwindow.cpp" line="10372"/>
        <source>Open a project first.</source>
        <translation>请先打开一个项目。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9912"/>
        <location filename="../src/mainwindow.cpp" line="9950"/>
        <source>No ROM data loaded.</source>
        <translation>未加载 ROM 数据。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9941"/>
        <source>Checksum error: %1</source>
        <translation>校验和错误：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9949"/>
        <location filename="../src/mainwindow.cpp" line="9950"/>
        <location filename="../src/mainwindow.cpp" line="9952"/>
        <location filename="../src/mainwindow.cpp" line="9955"/>
        <location filename="../src/mainwindow.cpp" line="9974"/>
        <location filename="../src/mainwindow.cpp" line="9983"/>
        <source>Correct Checksum</source>
        <translation>校正校验和</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9956"/>
        <source>Recalculate and write checksum for:

ECU: %1
Algorithm: %2

This modifies ROM data in memory (not saved until export).</source>
        <translation>重新计算并写入校验和：

ECU: %1
算法: %2

此操作修改内存中的ROM数据（导出前不会保存）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9976"/>
        <source>Checksum correction is not supported for this ECU.

ECU: %1</source>
        <translation>此ECU不支持校验和校正。

ECU: %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9978"/>
        <source>Native checksum correction unavailable for this ECU on macOS/Linux.

ECU: %1</source>
        <translation>此ECU在macOS/Linux上不支持原生校验和校正。

ECU: %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9983"/>
        <source>Checksum correction failed: %1</source>
        <translation>校验和修正失败：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2251"/>
        <source>&lt;b&gt;Translate group &quot;%1&quot; (%2 maps)&lt;/b&gt;</source>
        <translation>&lt;b&gt;翻译群组&quot;%1&quot;（%2 个地图）&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2284"/>
        <source>Translating group &quot;%1&quot;…</source>
        <translation>正在翻译群组&quot;%1&quot;…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2336"/>
        <source>Translated %1 maps in group &quot;%2&quot;.</source>
        <translation>翻译了群组&quot;%2&quot;中的 %1 个地图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3401"/>
        <source>Auto-detect &amp;Maps…</source>
        <translation>自动检测映射图(&amp;M)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3404"/>
        <source>Auto-detect &amp;ECU…</source>
        <translation>自动检测ECU(&amp;E)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8493"/>
        <source>Select ROM to scan</source>
        <translation>选择要扫描的 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="4201"/>
        <location filename="../src/mainwindow.cpp" line="8498"/>
        <location filename="../src/mainwindow.cpp" line="8506"/>
        <location filename="../src/mainwindow.cpp" line="8516"/>
        <location filename="../src/mainwindow.cpp" line="8540"/>
        <location filename="../src/mainwindow.cpp" line="8620"/>
        <location filename="../src/mainwindow.cpp" line="8659"/>
        <source>Auto-detect Maps</source>
        <translation>自动检测映射图</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8499"/>
        <location filename="../src/mainwindow.cpp" line="9219"/>
        <source>Could not open file:
%1</source>
        <translation>无法打开文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8507"/>
        <source>ROM is empty — nothing to scan.</source>
        <translation>ROM 为空 — 无内容可扫描。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8513"/>
        <source>Scanning ROM for map candidates…
Source: %1
Size: %2 KB</source>
        <translation>正在扫描 ROM 以查找候选映射图…
来源：%1
大小：%2 KB</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8541"/>
        <source>No map candidates found in the ROM.</source>
        <translation>在 ROM 中未找到候选映射图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8547"/>
        <source>Auto-detected Map Candidates — %1 (%2)</source>
        <translation>自动检测到的候选映射图 — %1 (%2)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8552"/>
        <source>Found %1 candidate map(s). Select rows and click “Add selected” to create them in the active project.</source>
        <translation>找到 %1 个候选映射图。选择行并点击&quot;添加所选&quot;以在当前项目中创建它们。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1428"/>
        <location filename="../src/mainwindow.cpp" line="3536"/>
        <location filename="../src/mainwindow.cpp" line="8560"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8560"/>
        <source>W × H</source>
        <translation>宽 × 高</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8561"/>
        <source>Bits</source>
        <translation>位数</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8561"/>
        <source>Score</source>
        <translation>分数</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8561"/>
        <source>Reason</source>
        <translation>原因</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8602"/>
        <source>Add selected to project</source>
        <translation>将所选添加到项目</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8603"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8607"/>
        <source>Open or create a project to import these maps.</source>
        <translation>请打开或创建一个项目以导入这些映射图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8621"/>
        <source>No rows selected.</source>
        <translation>未选择任何行。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="8660"/>
        <source>Added %1 new map(s) to the project.</source>
        <translation>已向项目添加 %1 个新映射图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9211"/>
        <source>Select ROM to identify</source>
        <translation>选择要识别的 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9218"/>
        <location filename="../src/mainwindow.cpp" line="9227"/>
        <location filename="../src/mainwindow.cpp" line="9249"/>
        <location filename="../src/mainwindow.cpp" line="9271"/>
        <source>Auto-detect ECU</source>
        <translation>自动检测 ECU</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9228"/>
        <source>ROM is empty — nothing to detect.</source>
        <translation>ROM 为空——无内容可检测。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9242"/>
        <source>Identifying ECU…
Source: %1
Size: %2 KB%3</source>
        <translation>正在识别 ECU…
来源：%1
大小：%2 KB%3</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9244"/>
        <source> (decoded from %1 to %2 KB)</source>
        <translation>（从 %1 解码为 %2 KB）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9272"/>
        <source>No detector matched. The flash does not contain any of the 73 known ECU family anchors. (See RE/winOLS/winols_analysis/ECU_PATTERN_DB.json for the catalog.)</source>
        <translation>没有匹配的检测器。闪存不包含 73 个已知 ECU 系列锚点中的任何一个。（目录请参见 RE/winOLS/winols_analysis/ECU_PATTERN_DB.json。）</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9285"/>
        <source>Family</source>
        <translation>系列</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9286"/>
        <source>Detector</source>
        <translation>检测器</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9287"/>
        <source>HW number</source>
        <translation>硬件编号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9288"/>
        <source>SW number</source>
        <translation>软件编号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9289"/>
        <source>SW version</source>
        <translation>软件版本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9290"/>
        <source>Production no.</source>
        <translation>生产编号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9291"/>
        <source>HW alt number</source>
        <translation>硬件备用编号</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9292"/>
        <source>Engine code</source>
        <translation>发动机代码</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9294"/>
        <source>ID block offset</source>
        <translation>ID 块偏移</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9299"/>
        <source>Data areas</source>
        <translation>数据区</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9305"/>
        <source>Raw ID block</source>
        <translation>原始 ID 块</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="9310"/>
        <source>Auto-detect ECU — %1</source>
        <translation>自动检测 ECU — %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="3099"/>
        <source>&amp;Datalog</source>
        <translation>数据日志(&amp;D)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11122"/>
        <location filename="../src/mainwindow.cpp" line="11130"/>
        <location filename="../src/mainwindow.cpp" line="11262"/>
        <source>Open datalog</source>
        <translation>打开数据日志</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11123"/>
        <source>Datalog CSV — VehiCAL / Autotuner / VCDS (*.csv);;All files (*)</source>
        <translation>数据日志 CSV — VehiCAL / Autotuner / VCDS (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11131"/>
        <location filename="../src/mainwindow.cpp" line="11263"/>
        <source>Failed to open %1:
%2</source>
        <translation>无法打开 %1:
%2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11151"/>
        <source>&amp;Open Log…</source>
        <translation>打开日志(&amp;O)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11155"/>
        <source>&amp;Compare Logs…</source>
        <translation>对比日志(&amp;C)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11160"/>
        <source>Run &amp;Lua Script…</source>
        <translation>运行 Lua 脚本(&amp;L)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11168"/>
        <location filename="../src/mainwindow.cpp" line="11183"/>
        <source>Run Lua Script</source>
        <translation>运行 Lua 脚本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11169"/>
        <source>Lua scripts (*.lua);;All files (*)</source>
        <translation>Lua 脚本 (*.lua);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10461"/>
        <location filename="../src/mainwindow.cpp" line="11184"/>
        <source>Could not open %1</source>
        <translation>无法打开 %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11197"/>
        <source>Run Lua Script — consent required</source>
        <translation>运行 Lua 脚本 — 需要确认</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11198"/>
        <source>&lt;b&gt;About to execute:&lt;/b&gt;&lt;br&gt;&lt;code&gt;%1&lt;/code&gt;</source>
        <translation>&lt;b&gt;即将执行:&lt;/b&gt;&lt;br&gt;&lt;code&gt;%1&lt;/code&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11200"/>
        <source>This Lua script will run with privileges to:&lt;ul&gt;&lt;li&gt;read and modify the active project&apos;s ROM bytes;&lt;/li&gt;&lt;li&gt;read, write, and delete files inside the project tree     and the system temp directory;&lt;/li&gt;&lt;li&gt;make HTTP requests to allowlisted hosts;&lt;/li&gt;&lt;li&gt;query the WOLS similarity catalog.&lt;/li&gt;&lt;/ul&gt;Code-execution paths (&lt;code&gt;os.execute&lt;/code&gt;, &lt;code&gt;io.popen&lt;/code&gt;, loading native libraries, &lt;code&gt;dofile&lt;/code&gt;) are &lt;b&gt;blocked&lt;/b&gt; by the sandbox.&lt;br&gt;&lt;br&gt;&lt;b&gt;Only run scripts from sources you trust.&lt;/b&gt;&lt;br&gt;SHA-256: &lt;code&gt;%1…&lt;/code&gt;</source>
        <translation>此 Lua 脚本将以下列权限运行:&lt;ul&gt;&lt;li&gt;读取并修改当前项目的 ROM 字节;&lt;/li&gt;&lt;li&gt;读取、写入和删除项目目录及系统临时目录中的文件;&lt;/li&gt;&lt;li&gt;向白名单主机发起 HTTP 请求;&lt;/li&gt;&lt;li&gt;查询 WOLS 相似度目录。&lt;/li&gt;&lt;/ul&gt;代码执行路径(&lt;code&gt;os.execute&lt;/code&gt;、&lt;code&gt;io.popen&lt;/code&gt;、加载本地库、&lt;code&gt;dofile&lt;/code&gt;)已被沙箱&lt;b&gt;阻止&lt;/b&gt;。&lt;br&gt;&lt;br&gt;&lt;b&gt;仅运行来自您信任来源的脚本。&lt;/b&gt;&lt;br&gt;SHA-256:&lt;code&gt;%1…&lt;/code&gt;</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11215"/>
        <source>Run once</source>
        <translation>运行一次</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11217"/>
        <source>Trust this script</source>
        <translation>信任此脚本</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11237"/>
        <source>Lua error</source>
        <translation>Lua 错误</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11242"/>
        <source>Lua output</source>
        <translation>Lua 输出</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11252"/>
        <source>&amp;Recent</source>
        <translation>最近(&amp;R)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="11272"/>
        <source>&amp;Clear list</source>
        <translation>清除列表(&amp;C)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2492"/>
        <location filename="../src/mainwindow.cpp" line="3015"/>
        <source>OBD Unlock (MG1)…</source>
        <translation>OBD 解锁 (MG1)…</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="2495"/>
        <source>Apply the MG1 / MEVD17.2.G OBD unlock patch to the ROM</source>
        <translation>将 MG1 / MEVD17.2.G OBD 解锁补丁应用到 ROM</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10004"/>
        <source>OBD Unlock (MG1)</source>
        <translation>OBD 解锁 (MG1)</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10010"/>
        <source>No MG1/MEVD17 OBD-unlock signature found in this ROM.

Supported: Gen1 MG1, Gen2 MG1 (post-2020), Gen2 MG1 (pre-2020), MEVD17.2.G.</source>
        <translation>在此 ROM 中未找到 MG1/MEVD17 OBD 解锁特征。

支持：Gen1 MG1、Gen2 MG1（2020 年后）、Gen2 MG1（2020 年前）、MEVD17.2.G。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10016"/>
        <source>MEVD17.2.G detected but this ECU version is not supported
(too many patch sites contain unexpected bytes).</source>
        <translation>检测到 MEVD17.2.G，但不支持此 ECU 版本
（补丁位置中包含过多意外字节）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10022"/>
        <source>This ROM is already OBD unlocked.

ECU: %1</source>
        <translation>此 ROM 已完成 OBD 解锁。

ECU：%1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10027"/>
        <source>Apply the OBD unlock patch to the ROM?

ECU: %1

This modifies ROM data in memory (not saved until export).</source>
        <translation>是否将 OBD 解锁补丁应用到 ROM？

ECU：%1

此操作会修改内存中的 ROM 数据（导出前不会保存）。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10040"/>
        <source>OBD unlock applied — %1</source>
        <translation>已应用 OBD 解锁 — %1</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10044"/>
        <source>OBD unlock applied.

ECU: %1

%2</source>
        <translation>已应用 OBD 解锁。

ECU：%1

%2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10049"/>
        <source>OBD unlock could not be fully applied:

%1</source>
        <translation>OBD 解锁未能完全应用：

%1</translation>
    </message>
    <message>
        <source>ECU Calibration</source>
        <translation>ECU 标定工作台</translation>
    </message>
    <message>
        <source>Inspect ROM files, review calibration maps, and compare versions.</source>
        <translation>查看 ROM 和标定图，比较原始数据与修改版。</translation>
    </message>
    <message>
        <source>Start a project from a ROM file read from the ECU.</source>
        <translation>从 ECU 读取的 ROM 文件新建项目。</translation>
    </message>
    <message>
        <source>Continue working on a saved RX14 project.</source>
        <translation>继续查看或编辑已保存的 RX14 项目。</translation>
    </message>
    <message>
        <source>ROM is the program and calibration data read from the ECU.</source>
        <translation>ROM 指从 ECU 读取的程序和标定数据。</translation>
    </message>
    <message>
        <source>ECU is the vehicle’s electronic control unit. A ROM is the program and calibration data read from it.</source>
        <translation>ECU 是车辆的电子控制单元。ROM 指从 ECU 读取的程序和标定数据。</translation>
    </message>
    <message>
        <source>Quick Actions</source>
        <translation>快捷操作</translation>
    </message>
    <message>
        <source>Project Manager</source>
        <translation>项目管理器</translation>
    </message>
    <message>
        <source>Browse and manage your saved projects.</source>
        <translation>查看和管理已保存的项目。</translation>
    </message>
    <message>
        <source>Find a Command</source>
        <translation>查找命令</translation>
    </message>
    <message>
        <source>Search for a menu command or tool by name.</source>
        <translation>按名称查找菜单命令或工具。</translation>
    </message>
    <message>
        <source>Click a map to locate it. Double-click to open.</source>
        <translation>单击定位，双击打开标定图。</translation>
    </message>
    <message>
        <source>A calibration map is a value, curve, or table used by the ECU.</source>
        <translation>标定图（Map）是 ECU 使用的单值、曲线或表格。</translation>
    </message>
    <message>
        <source>Start with a ROM file, then name the RX14 project.</source>
        <translation>先选择 ROM 文件，再为 RX14 项目命名。</translation>
    </message>
    <message>
        <source>Open a project that has already been saved as an .rx14proj file.</source>
        <translation>打开已保存的 .rx14proj 项目文件。</translation>
    </message>
    <message>
        <source>A version snapshot records the current state of the ROM so you can return to it later.</source>
        <translation>版本快照保存当前 ROM 状态，方便以后查看或切换回来。</translation>
    </message>
    <message>
        <source>Export the current ROM as a binary file outside the project.</source>
        <translation>把当前 ROM 导出为项目之外的二进制文件。</translation>
    </message>
    <message>
        <source>Import</source>
        <translation>导入</translation>
    </message>
    <message>
        <source>Views</source>
        <translation>视图</translation>
    </message>
    <message>
        <source>Cell width</source>
        <translation>位宽</translation>
    </message>
    <message>
        <source>Byte order</source>
        <translation>字节序</translation>
    </message>
    <message>
        <source>Display</source>
        <translation>显示</translation>
    </message>
    <message>
        <source>Vehicle / ECU</source>
        <translation>车辆 / ECU</translation>
    </message>
    <message>
        <source>Last modified</source>
        <translation>最近修改</translation>
    </message>
    <message>
        <source>Enter a byte address. Use 0x before a hexadecimal value.</source>
        <translation>输入字节地址。十六进制值请加 0x 前缀。</translation>
    </message>
    <message>
        <source>Give the current arrangement of panels and document tabs a name.</source>
        <translation>为当前面板和文档标签页的排列方式命名。</translation>
    </message>
    <message>
        <source>Choose a saved arrangement of panels and document tabs.</source>
        <translation>选择一个已保存的面板与标签页布局。</translation>
    </message>
    <message>
        <source>The label identifies this imported ROM in the version list.</source>
        <translation>版本列表会用此名称标识导入的 ROM。</translation>
    </message>
    <message>
        <source>Choose a linked ROM or a saved version as the comparison source.</source>
        <translation>选择关联 ROM 或已保存版本作为比较来源。</translation>
    </message>
    <message>
        <source>Choose whether to look for candidate maps when opening a ROM.</source>
        <translation>选择打开 ROM 时是否自动查找候选标定图。</translation>
    </message>
    <message>
        <source>A2L does not match this ROM</source>
        <translation>此 A2L 与当前 ROM 不匹配</translation>
    </message>
    <message>
        <source>A2L Import Complete</source>
        <translation>A2L 导入完成</translation>
    </message>
    <message>
        <source>Review the imported definitions and the match details below.</source>
        <translation>核对下方的导入定义数量和匹配详情。</translation>
    </message>
    <message>
        <source>Candidate maps</source>
        <translation>候选标定图</translation>
    </message>
    <message>
        <source>These locations were inferred from the ROM. Check the address and dimensions before adding them.</source>
        <translation>这些位置是从 ROM 推断的。添加前请核对地址和尺寸。</translation>
    </message>
    <message>
        <source>Target language:</source>
        <translation>目标语言：</translation>
    </message>
    <message>
        <source>Choose the current working ROM or a saved version before selecting the output file.</source>
        <translation>选择当前工作 ROM 或一个已保存版本，然后指定导出文件。</translation>
    </message>
    <message>
        <source>Export</source>
        <translation>导出</translation>
    </message>
    <message>
        <source>Review the identifiers found in the selected ROM.</source>
        <translation>核对所选 ROM 中识别到的信息。</translation>
    </message>
    <message>
        <source>Select an operation for the chosen calibration maps.</source>
        <translation>为所选标定图选择一项操作。</translation>
    </message>
    <message>
        <source>Enter the value for the chosen operation.</source>
        <translation>输入所选操作所需的数值。</translation>
    </message>
    <message>
        <source>File</source>
        <translation>文件</translation>
    </message>
    <message>
        <source>Number sign</source>
        <translation>符号</translation>
    </message>
    <message>
        <source>Number of columns × rows in the proposed table.</source>
        <translation>候选标定表的列数 × 行数。</translation>
    </message>
    <message>
        <source>The score reflects how strongly the byte pattern resembles a calibration map.</source>
        <translation>分数表示这段字节有多像标定图。</translation>
    </message>
    <message>
        <source>Only map names and descriptions in this group are translated.</source>
        <translation>仅翻译这一组里的标定图名称和说明。</translation>
    </message>
    <message>
        <source>History</source>
        <translation>查看记录</translation>
    </message>
    <message>
        <source>Active calibration map</source>
        <translation>当前正在看的标定图</translation>
    </message>
    <message>
        <source>Open calibration map</source>
        <translation>已打开的标定图</translation>
    </message>
    <message>
        <source>Drop a ROM or click to start importing</source>
        <translation>拖放 ROM，或点击开始导入</translation>
    </message>
    <message>
        <source>Cannot load ROM file:
%1

%2

Choose another ROM file to continue.</source>
        <translation>无法加载 ROM 文件：
%1

%2

请重新选择 ROM 文件后继续。</translation>
    </message>
    <message>
        <source>The imported project is in memory. Retry, choose another location, or keep it open and save it later.</source>
        <translation>导入的项目目前只在内存里。可以重试、另选保存位置，或保持打开并稍后手动保存。</translation>
    </message>
    <message>
        <source>Keep Open Without Saving</source>
        <translation>保持打开，稍后保存</translation>
    </message>
    <message>
        <source>Retry</source>
        <translation>重试</translation>
    </message>
    <message>
        <source>Show percentages in the Differences panel</source>
        <translation>在差异面板显示百分比。</translation>
    </message>
    <message>
        <source>Percentages are shown in the Differences panel. The ROM table displays hexadecimal bytes.</source>
        <translation>百分比显示在差异面板。ROM 表格继续以十六进制显示字节。</translation>
    </message>
</context>
<context>
    <name>Map3DSimWidget</name>
    <message>
        <source>3D simulation unavailable</source>
        <translation>当前无法显示 3D 模拟</translation>
    </message>
    <message>
        <source>Back to table</source>
        <translation>返回表格</translation>
    </message>
    <message>
        <source>The table has %1 columns and %2 rows. 3D simulation needs at least 2 columns and 2 rows.</source>
        <translation>此表有 %1 列、%2 行。3D 模拟至少需要 2 列和 2 行。</translation>
    </message>
    <message>
        <source>The table has %1 columns and %2 rows. 3D simulation supports up to %3 rows and %3 columns.</source>
        <translation>此表有 %1 列、%2 行。3D 模拟的行数和列数最多各为 %3。</translation>
    </message>
    <message>
        <source>Row %1, column %2 points beyond the ROM data. Check the map address and cell width in the table.</source>
        <translation>按当前定义读取到第 %1 行、第 %2 列时超出 ROM 文件范围。请在表格中核对标定图地址和位宽。</translation>
    </message>
    <message>
        <source>Row %1, column %2 cannot be converted to a finite value. Check the cell type and conversion in the table.</source>
        <translation>第 %1 行、第 %2 列无法换算成有效数值。请在表格中核对数据类型和换算规则。</translation>
    </message>
    <message>
        <source>The converted values span too large a range for the 3D surface. Inspect the values and conversion in the table.</source>
        <translation>换算值的范围过大，无法绘制三维曲面。请在表格中检查数值和换算规则。</translation>
    </message>
    <message>
        <location filename="../src/map3dsimwidget.cpp" line="39"/>
        <source>RPM:</source>
        <translation>RPM：</translation>
    </message>
    <message>
        <location filename="../src/map3dsimwidget.cpp" line="56"/>
        <source>Load:</source>
        <translation>负载：</translation>
    </message>
    <message>
        <location filename="../src/map3dsimwidget.cpp" line="440"/>
        <source>Open a 2D MAP to view 3D simulation</source>
        <translation>打开一个 2D MAP 以查看 3D 仿真</translation>
    </message>
    <message>
        <source>Open a table with at least two rows and two columns to view the 3D simulation.</source>
        <translation>打开至少两行两列的标定表，即可查看三维模拟。</translation>
    </message>
    <message>
        <source>Row %1, column %2  ·  Hex address %3  ·  Raw value %4  ·  Converted value (Z) %5%6   |   X %7  ·  Y %8</source>
        <translation>行 %1，列 %2  ·  十六进制地址 %3  ·  原始值（raw）%4  ·  换算值（Z）%5%6   |   X %7  ·  Y %8</translation>
    </message>
    <message>
        <source>Rows and columns are numbered from zero. The hex address is the position of this cell’s first byte in the ROM file. $ marks hexadecimal. The raw value is the stored number shown as unsigned. The converted value applies the map’s sign and conversion rules and shows the unit when defined. Z on the plot shows the converted value for this cell.</source>
        <translation>行、列都从 0 开始编号。十六进制地址告诉你这个格子的数据从 ROM 文件的哪个位置开始。$ 表示该地址用 0–9 和 A–F 记录。原始值是文件里存的数字，界面把它当作非负数显示。换算值按标定图的规则识别正负号或做比例等换算，有单位时会一起显示。图上的 Z 就是这个格子的换算值。</translation>
    </message>
    <message>
        <source>Rows and columns start at 0. $ marks the cell’s first-byte offset in ROM. Raw is the unsigned stored value. Z applies map conversion and shows defined units.</source>
        <translation>行列从 0 编号。$ 表示该格首字节的十六进制文件偏移；原始值按无符号显示，Z 按标定规则换算并显示单位。</translation>
    </message>
    <message>
        <source>Row %1, col %2 · ROM offset %3 · Raw %4  |  Converted Z %5%6 · X %7 / Y %8</source>
        <translation>行 %1，列 %2 · 文件偏移 %3 · 原始值（raw）%4  |  换算值（Z）%5%6 · X %7 / Y %8</translation>
    </message>
    <message>
        <source>X-axis preview position</source>
        <translation>X 轴预览位置</translation>
    </message>
    <message>
        <source>Y-axis preview position</source>
        <translation>Y 轴预览位置</translation>
    </message>
    <message>
        <source>The map contains cells that cannot be shown in 3D.</source>
        <translation>这张标定图包含无法在三维视图中显示的格子。请在表格核对数据类型和文件范围。</translation>
    </message>
    <message>
        <source>Rows and columns are numbered from zero. The hex address is the position of this cell’s first byte in the ROM file. $ marks hexadecimal. Raw shows the stored bits as an unsigned number, including for floating-point cells. The converted value applies the map’s sign and conversion rules and shows the unit when defined. The readout shows the nearest stored cell. The surface between cells is drawn by interpolation.</source>
        <translation>行列从 0 开始。$ 代表十六进制，地址指这格第一个字节在 ROM 文件里的位置。原始值把存储位当作不带正负号的数字显示，浮点数也按此规则。换算值按标定定义处理正负号和比例，并显示已定义的单位。底部读的是离滑杆最近的存储格，格子之间的曲面由插值绘制。</translation>
    </message>
    <message>
        <source>X selects the column. The readout uses a column number if a breakpoint is unavailable.</source>
        <translation>X 用来选一列。没有可用轴刻度时，底部显示列号。</translation>
    </message>
    <message>
        <source>Y selects the row. The readout uses a row number if a breakpoint is unavailable.</source>
        <translation>Y 用来选一行。没有可用轴刻度时，底部显示行号。</translation>
    </message>
    <message>
        <source>RPM means engine revolutions per minute.</source>
        <translation>RPM 是发动机转速，单位为转/分。</translation>
    </message>
    <message>
        <source>LOAD means engine load. Its scale and unit come from the map definition.</source>
        <translation>LOAD 是发动机负荷，具体刻度和单位以这张标定图定义为准。</translation>
    </message>
    <message>
        <source>Axis parameter: %1</source>
        <translation>轴参数：%1</translation>
    </message>
    <message>
        <source>Axis unit: %1</source>
        <translation>轴单位：%1</translation>
    </message>
    <message>
        <source>RPM speed</source>
        <translation>RPM 转速</translation>
    </message>
    <message>
        <source>LOAD</source>
        <translation>LOAD 负荷</translation>
    </message>
</context>
<context>
    <name>Map3DWidget</name>
    <message>
        <location filename="../src/map3dwidget.cpp" line="272"/>
        <source>Edit map</source>
        <translation>编辑标定图</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="275"/>
        <source>Value +1</source>
        <translation>数值 +1</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="276"/>
        <source>Value −1</source>
        <translation>数值 −1</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="277"/>
        <source>Change absolute…</source>
        <translation>绝对值修改…</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="278"/>
        <source>Change relative…</source>
        <translation>相对值修改…</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="279"/>
        <source>Change by slider…</source>
        <translation>滑块修改…</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="280"/>
        <source>Round / limit…</source>
        <translation>取整 / 限制…</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="281"/>
        <source>Restore original value</source>
        <translation>恢复原始值</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="282"/>
        <source>Interpolate</source>
        <translation>插值</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="283"/>
        <source>Smooth</source>
        <translation>平滑</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="284"/>
        <source>Flatten</source>
        <translation>展平</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="294"/>
        <source>Reset view</source>
        <translation>重置视图</translation>
    </message>
    <message>
        <location filename="../src/map3dwidget.cpp" line="295"/>
        <source>Wireframe</source>
        <translation>线框</translation>
    </message>
    <message>
        <source>Drag to rotate the surface. Scroll to zoom.</source>
        <translation>拖动可旋转曲面，滚动可缩放。</translation>
    </message>
    <message>
        <source>Select a calibration map to view it in 3D.</source>
        <translation>在左侧选择一张标定图，查看三维曲面。</translation>
    </message>
    <message>
        <source>Select a map with at least two rows and two columns for the 3D view.</source>
        <translation>三维视图需要至少两行两列。请选择符合尺寸的标定图。</translation>
    </message>
    <message>
        <source>The map contains cells that cannot be shown in 3D.</source>
        <translation>这张标定图包含无法在三维视图中显示的格子。请在表格核对数据类型和文件范围。</translation>
    </message>
</context>
<context>
    <name>MapEditorView</name>
    <message>
        <source>Parameter help</source>
        <translation>参数说明</translation>
    </message>
    <message>
        <source>Show the parameter meaning, its unit, the source definition and the first data address.</source>
        <translation>展开此参数的含义、单位、原始定义和数据起始地址。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="286"/>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="313"/>
        <source>Cell:</source>
        <translation>位宽：</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="317"/>
        <location filename="../src/mapeditorview.cpp" line="1289"/>
        <source>8-bit</source>
        <translation>8 位</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="318"/>
        <location filename="../src/mapeditorview.cpp" line="1290"/>
        <source>16-bit</source>
        <translation>16 位</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="319"/>
        <location filename="../src/mapeditorview.cpp" line="1291"/>
        <source>32-bit</source>
        <translation>32 位</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="330"/>
        <source>Order:</source>
        <translation>字节序：</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="334"/>
        <location filename="../src/mapeditorview.cpp" line="1297"/>
        <source>Big Endian</source>
        <translation>大端</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="335"/>
        <location filename="../src/mapeditorview.cpp" line="1298"/>
        <source>Little Endian</source>
        <translation>小端</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="340"/>
        <source>Cols:</source>
        <translation>显示列数：</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="346"/>
        <source>Visual columns only — does not change the map dimensions</source>
        <translation>只调整显示列数，标定图的实际尺寸保持原样。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="352"/>
        <location filename="../src/mapeditorview.cpp" line="2576"/>
        <source>Undo  Ctrl+Z</source>
        <translation>撤销  Ctrl+Z</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="353"/>
        <location filename="../src/mapeditorview.cpp" line="2578"/>
        <source>Redo  Ctrl+Y</source>
        <translation>重做  Ctrl+Y</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="361"/>
        <source>Show original values (read-only)</source>
        <translation>查看原版 ROM 里的值（只读）。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="363"/>
        <source>Heat</source>
        <translation>热图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="366"/>
        <source>Toggle heat map coloring on/off</source>
        <translation type="unfinished">开启/关闭热图着色</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="372"/>
        <source>Toggle 3D view</source>
        <translation type="unfinished">切换 3D 视图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="377"/>
        <source>3D Simulation View</source>
        <translation>3D 模拟视图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="386"/>
        <location filename="../src/mapeditorview.cpp" line="1306"/>
        <source>Values</source>
        <translation>数值</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="387"/>
        <location filename="../src/mapeditorview.cpp" line="1307"/>
        <source>Raw Hex</source>
        <translation>原始十六进制</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="388"/>
        <location filename="../src/mapeditorview.cpp" line="1308"/>
        <source>Raw Dec</source>
        <translation>原始十进制</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="389"/>
        <location filename="../src/mapeditorview.cpp" line="1309"/>
        <source>Δ Original</source>
        <translation>与原版差值</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="390"/>
        <location filename="../src/mapeditorview.cpp" line="1310"/>
        <source>% Original</source>
        <translation>与原版变化 %</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="392"/>
        <location filename="../src/mapeditorview.cpp" line="1312"/>
        <source>Show physical values, raw storage values, or differences from the original ROM</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="404"/>
        <location filename="../src/mapeditorview.cpp" line="437"/>
        <source>Translate</source>
        <translation type="unfinished">翻译</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="405"/>
        <source>AI-translate map name and description (Pro)</source>
        <translation type="unfinished">使用 AI 翻译地图名称和描述（Pro）</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="419"/>
        <source>AI map translation requires a Pro account</source>
        <translation type="unfinished">AI 地图翻译需要 Pro 账户</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="430"/>
        <source>…</source>
        <translation type="unfinished">…</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="456"/>
        <source>AI map explanation — what does this map do?</source>
        <translation type="unfinished">AI地图说明 — 这个地图有什么作用？</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="497"/>
        <source>Configure an AI provider in the AI assistant settings first.</source>
        <translation type="unfinished">请先在AI助手设置中配置AI提供商。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="566"/>
        <source>Analyzing map structure</source>
        <translation type="unfinished">正在分析地图结构</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="567"/>
        <source>Reading ECU parameters</source>
        <translation type="unfinished">正在读取ECU参数</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="568"/>
        <source>Consulting calibration database</source>
        <translation type="unfinished">正在查询标定数据库</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="569"/>
        <source>Cross-referencing complementary maps</source>
        <translation type="unfinished">正在交叉引用关联地图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="570"/>
        <source>Generating explanation</source>
        <translation type="unfinished">正在生成说明</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="571"/>
        <source>Almost there</source>
        <translation type="unfinished">马上就好</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="609"/>
        <source>Streaming...</source>
        <translation type="unfinished">正在接收...</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="626"/>
        <source>Done</source>
        <translation type="unfinished">完成</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="639"/>
        <source>AI error: %1

Please try again.</source>
        <translation type="unfinished">AI错误：%1

请重试。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="642"/>
        <source>Error</source>
        <translation type="unfinished">错误</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="668"/>
        <source>Font size</source>
        <translation>字体大小</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="689"/>
        <source>Δ  </source>
        <translation type="unfinished">Δ  </translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="695"/>
        <source>value</source>
        <translation>值</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="706"/>
        <source>Add %  —  new = old × (1 + Δ÷100)
Applies to all selected cells</source>
        <translation type="unfinished">加百分比  —  新 = 旧 × (1 + Δ÷100)
应用于所有选定单元格</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="709"/>
        <source>Add value  —  new = old + Δ
Applies to all selected cells</source>
        <translation type="unfinished">加值  —  新 = 旧 + Δ
应用于所有选定单元格</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="712"/>
        <source>Set value  —  new = Δ
Applies to all selected cells
Tip: select cells and press Enter to type directly</source>
        <translation type="unfinished">设定值  —  新 = Δ
应用于所有选定单元格
提示：选定单元格后按 Enter 可直接输入</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="723"/>
        <location filename="../src/mapeditorview.cpp" line="1316"/>
        <source>Interp</source>
        <translation>插值</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="726"/>
        <location filename="../src/mapeditorview.cpp" line="1318"/>
        <source>Interpolate the selected cells
Fills a block bilinearly from its four corners; a single row or
column is filled linearly between its ends. Select at least 3 cells.</source>
        <translation type="unfinished">对所选单元格进行插值
从四个角对块进行双线性填充；单行或单列在两端之间线性填充。请至少选择 3 个单元格。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="744"/>
        <source>Select cells  ·  Enter to edit directly  ·  Shift+click / Ctrl+click for multi-select</source>
        <translation type="unfinished">选择单元格  ·  Enter 直接编辑  ·  Shift+点击 / Ctrl+点击多选</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="842"/>
        <source>Float to Desktop (Dual Monitor)  (Alt+F5)</source>
        <translation>浮动到桌面（双显示器）　Alt+F5</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="844"/>
        <source>Re-dock into Main Workspace  (Alt+F5)</source>
        <translation>停靠回主工作区　Alt+F5</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="847"/>
        <source>Properties…</source>
        <translation type="unfinished">属性…</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="849"/>
        <source>Copy selection</source>
        <translation type="unfinished">复制选区</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="850"/>
        <source>Paste values</source>
        <translation type="unfinished">粘贴数值</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="852"/>
        <source>Export to CSV…</source>
        <translation type="unfinished">导出到 CSV…</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="886"/>
        <source>Export CSV</source>
        <translation type="unfinished">导出 CSV</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="944"/>
        <source>Fix address…</source>
        <translation type="unfinished">修正地址…</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="953"/>
        <source>Set Correct Address — %1</source>
        <translation type="unfinished">设置正确地址 — %1</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="958"/>
        <source>&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;RomHEX 14 could not verify this map&apos;s location in the linked ROM.&lt;br&gt;Enter the correct hex address from a trusted source (e.g. DAMOS file, EEPROM editor).</source>
        <translation type="unfinished">&lt;b&gt;%1&lt;/b&gt;&lt;br&gt;RomHEX 14 无法验证此 MAP 在已链接 ROM 中的位置。&lt;br&gt;请从可信来源（例如 DAMOS 文件、EEPROM 编辑器）输入正确的十六进制地址。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="983"/>
        <source>Invalid address</source>
        <translation type="unfinished">无效地址</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="983"/>
        <source>Could not parse address.</source>
        <translation type="unfinished">无法解析地址。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="994"/>
        <source>No map loaded</source>
        <translation type="unfinished">未加载地图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1225"/>
        <source>⚠  RomHEX 14 cannot guarantee this data is correct (link confidence: %1%).  Verify before editing.</source>
        <translation type="unfinished">⚠  RomHEX 14 无法保证此数据的正确性（链接置信度：%1%）。编辑前请核实。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1338"/>
        <source>%1 — %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1368"/>
        <source>%1 — not yet supported</source>
        <translation type="unfinished">%1 — 暂不支持</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1434"/>
        <source>Rows: %1  Cols: %2  Min: %3  Max: %4  Range: %5%6</source>
        <translation type="unfinished">行: %1  列: %2  最小: %3  最大: %4  范围: %5%6</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1452"/>
        <source>ORIGINAL  (read-only)</source>
        <translation type="unfinished">原始数据  （只读）</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1561"/>
        <source>[row %1, col %2]  =  %3  (raw 0x%4)</source>
        <translation type="unfinished">[行 %1, 列 %2]  =  %3  (原始 0x%4)</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1679"/>
        <source>Map edit</source>
        <translation>编辑标定图</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1776"/>
        <source>Clamp selected cells</source>
        <translation>将所选数值限制在允许范围</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1777"/>
        <source>One or more calculated values exceed this cell type&apos;s range and will be clamped. Continue?</source>
        <translation>部分计算结果超出当前数据类型的范围，将取最近的边界值。继续吗？</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1826"/>
        <source>Interpolate needs at least 3 cells across a row, column, or block.</source>
        <translation type="unfinished">插值需要在行、列或块中至少选择 3 个单元格。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1935"/>
        <source>Enter a finite numeric value, or press Esc to cancel.</source>
        <translation>请输入有限数值，或按 Esc 取消。</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1940"/>
        <source>Clamp cell value</source>
        <translation>将数值限制在允许范围</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="1941"/>
        <source>The entered value exceeds this cell&apos;s range and will be clamped. Continue?</source>
        <translation>输入值超出单元格允许的范围，将取最近的边界值。继续吗？</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2293"/>
        <source>Clamp pasted cells</source>
        <translation>将粘贴值限制在允许范围</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2294"/>
        <source>One or more pasted values exceed this cell type&apos;s range and will be clamped. Continue?</source>
        <translation>部分粘贴值超出当前数据类型的范围，将取最近的边界值。继续吗？</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2576"/>
        <location filename="../src/mapeditorview.cpp" line="2584"/>
        <source>Nothing to undo</source>
        <translation type="unfinished">无可撤销操作</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2578"/>
        <location filename="../src/mapeditorview.cpp" line="2587"/>
        <source>Nothing to redo</source>
        <translation type="unfinished">无可重做操作</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2585"/>
        <source>Undo (%1 steps)  Ctrl+Z</source>
        <translation type="unfinished">撤销 (%1 步)  Ctrl+Z</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2588"/>
        <source>Redo (%1 steps)  Ctrl+Y</source>
        <translation type="unfinished">重做 (%1 步)  Ctrl+Y</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2602"/>
        <source>Editing  —  value will be written to %1 selected cells  ·  Enter confirm  ·  Tab next column  ·  ↑↓ next row  ·  Esc cancel</source>
        <translation type="unfinished">编辑中  —  将写入 %1 个选中单元格  ·  Enter 确认  ·  Tab 下一列  ·  ↑↓ 下一行  ·  Esc 取消</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2603"/>
        <source>Editing  —  Enter to confirm  ·  Tab next column  ·  ↑↓ next row  ·  Esc cancel</source>
        <translation type="unfinished">编辑中  —  Enter 确认  ·  Tab 下一列  ·  ↑↓ 下一行  ·  Esc 取消</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2612"/>
        <source>Click a cell to select  ·  Shift+click or Ctrl+click for multi-select  ·  Enter or type to edit</source>
        <translation type="unfinished">点击单元格选择  ·  Shift/Ctrl+点击多选  ·  Enter 或输入内容编辑</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2616"/>
        <source>1 cell selected  [row %1, col %2]  ·  Enter or type to edit  ·  Ctrl+Z undo</source>
        <translation type="unfinished">已选择 1 个单元格  [行 %1, 列 %2]  ·  Enter 或输入编辑  ·  Ctrl+Z 撤销</translation>
    </message>
    <message>
        <location filename="../src/mapeditorview.cpp" line="2620"/>
        <source>%1 cells selected  ·  Enter or type to set all to the same value  ·  Use Δ bar for +% or add  ·  Ctrl+Z undo</source>
        <translation type="unfinished">已选择 %1 个单元格  ·  Enter 或输入内容将所有单元格设为相同值  ·  Δ 栏用于加百分比或加值  ·  Ctrl+Z 撤销</translation>
    </message>
    <message>
        <source>Bit width of each map value. It determines how many ROM bytes form one value.</source>
        <translation>每个标定值的位宽，决定读取多少个 ROM 字节组成一个值。</translation>
    </message>
    <message>
        <source>Byte order controls how the bytes of a multi-byte value are read. Big endian reads the high byte first.</source>
        <translation>字节序决定多字节数值的读取顺序。大端先读高位字节，小端先读低位字节。</translation>
    </message>
    <message>
        <source>Values shows converted physical values. Raw Hex and Raw Dec show the stored values. Δ and % compare against the original ROM.</source>
        <translation>数值显示换算后的物理量。原始十六进制和原始十进制显示存储值。Δ 和 % 分别显示相对原始 ROM 的差值和变化百分比。</translation>
    </message>
    <message>
        <source>Enter to edit selected cells.</source>
        <translation>选中单元格后按回车编辑。</translation>
    </message>
    <message>
        <source>Δ is the amount used by the add, percentage, or set operation on the selected cells.</source>
        <translation>Δ 是对所选单元格执行加值、加百分比或设为指定值时使用的数。</translation>
    </message>
    <message>
        <source>Colors show the relative size of values within this calibration map.</source>
        <translation>用颜色区分这张标定图中数值的相对大小。</translation>
    </message>
    <message>
        <source>View this calibration map as a 3D surface.</source>
        <translation>用三维曲面查看这张标定图的数值分布。</translation>
    </message>
    <message>
        <source>Read-only view. To edit, turn off Original and choose Values, Raw Hex, or Raw Dec.</source>
        <translation>当前视图为只读。若要编辑，请关闭「原版 ROM」，再选择「数值」「原始十六进制」或「原始十进制」。</translation>
    </message>
    <message>
        <source>Display:</source>
        <translation>显示：</translation>
    </message>
    <message>
        <source>3D Sim</source>
        <translation>3D 模拟</translation>
    </message>
    <message>
        <source>Original</source>
        <translation>原版 ROM</translation>
    </message>
    <message>
        <source>Correct map address</source>
        <translation>校正标定图地址</translation>
    </message>
    <message>
        <source>RX14 could not verify the location of this map in the linked ROM. Use a hexadecimal address you have verified.</source>
        <translation>RX14 无法核实此标定图在关联 ROM 中的位置。请输入你已核对的十六进制地址。</translation>
    </message>
    <message>
        <source>Hexadecimal address:</source>
        <translation>十六进制地址：</translation>
    </message>
    <message>
        <source>Surface view · Drag to rotate and scroll to zoom.</source>
        <translation>曲面视图 · 拖动旋转，滚动缩放。</translation>
    </message>
    <message>
        <source>3D simulation · Use the X and Y sliders to read an individual cell.</source>
        <translation>三维模拟 · 用 X/Y 滑块查看某个单元格的值。</translation>
    </message>
    <message>
        <source>Map name:</source>
        <translation>标定图名称：</translation>
    </message>
    <message>
        <source>%1 (engine speed, rev/min)</source>
        <translation>%1（发动机转速，转/分）</translation>
    </message>
    <message>
        <source>%1 (engine load)</source>
        <translation>%1（发动机负荷）</translation>
    </message>
    <message>
        <source>When axis points are unavailable, X and Y show column and row numbers.</source>
        <translation>缺少坐标轴数据时，X 显示列序号，Y 显示行序号。</translation>
    </message>
    <message>
        <source>Bit width chooses how many bytes make up each cell. 8 bits uses 1 byte, 16 uses 2, and 32 uses 4. Changing it does not write data. Check the width before editing because it also affects later writes.</source>
        <translation>位宽决定一个格子用几个字节。8 位读 1 个字节，16 位读 2 个，32 位读 4 个。切换时只换读法，项目数据保持原样。编辑前请核对位宽，因为它也决定之后每次写入几个字节。</translation>
    </message>
    <message>
        <source>Byte order chooses how bytes are combined. For example, bytes 01 02 read as 258 in big endian and 513 in little endian. Switching order does not write data. Check it before editing. Some imported maps specify their own byte order.</source>
        <translation>大端和小端决定字节按什么顺序拼成一个数。例如，同样的 01 02，大端读作 258，小端读作 513。切换时只换读法，编辑前请核对。部分导入的标定图自带字节顺序，以它的定义为准。</translation>
    </message>
    <message>
        <source>The heatmap colors the table so you can spot larger and smaller values. Toggling it changes colors only.</source>
        <translation>热图用表格的底色帮你找出哪些格子的值较高、哪些较低。开关热图只改颜色，格子里的数值保持原样。</translation>
    </message>
    <message>
        <source>Δ is the number used by the three buttons next to this box. Typing here does not edit the map. With Δ set to 5, the percent button increases the selected values by 5%, + adds 5, and = sets them to 5.</source>
        <translation>Δ 是给右边三个按钮用的数字。只输入不会改值。例如填 5，百分比按钮让所选数值增加 5%，「+」把每个值加 5，「=」把每个值设成 5。</translation>
    </message>
    <message>
        <source>Adjust by percentage</source>
        <translation>按百分比增减</translation>
    </message>
    <message>
        <source>Changes the selected cells by the percentage entered in Δ. Use a negative number to reduce them.</source>
        <translation>会改写所选格子。输入 5 表示增加 5%，输入 -5 表示减少 5%。</translation>
    </message>
    <message>
        <source>Add a number</source>
        <translation>加上指定数值</translation>
    </message>
    <message>
        <source>Adds the number entered in Δ to the selected cells. Use a negative number to subtract.</source>
        <translation>会改写所选格子。每个格子都会加上 Δ 里输入的数字，输入负数就会减。</translation>
    </message>
    <message>
        <source>Set to a number</source>
        <translation>设为指定数值</translation>
    </message>
    <message>
        <source>Sets the selected cells to the number in Δ. An empty box is treated as 0.</source>
        <translation>会把所选格子设为 Δ 里输入的数字。输入框留空按 0 处理。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Edits project values&lt;/b&gt; · Typing in Δ alone is safe. The percent, +, and = buttons apply the number to selected cells. = treats blank as 0. Interpolate rewrites the cells between the selected range’s endpoints or corners.</source>
        <translation>&lt;b&gt;会改项目里的标定值&lt;/b&gt;　只填 Δ 不改值，点百分比、「+」或「=」才应用（「=」留空按 0）。插值会改写选区外框内的中间格子。</translation>
    </message>
    <message>
        <source>Select an area at least three rows or three columns across. Interpolate keeps the endpoints of a line or the corners of a block and immediately recalculates the cells between them, including gaps in the selection.</source>
        <translation>先选一段连续的格子，至少跨 3 行或 3 列。插值保留两端或四角，用它们算出更平滑的过渡值。点击后会直接改写选区外框内的中间格子，包括未逐个选中的格子。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Viewing only&lt;/b&gt; · Bit width chooses how many bytes make up each cell (8 bits = 1 byte).</source>
        <translation>&lt;b&gt;只改变查看方式，不写入数据&lt;/b&gt;　位宽决定每个格子读几个字节。8 位读 1 个字节，16 位读 2 个，32 位读 4 个。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Viewing only&lt;/b&gt; · Bit width chooses how many bytes make up each cell (8 bits = 1 byte). Big endian reads the high byte first and little endian reads the low byte first. The heatmap uses color to show value size.</source>
        <translation>&lt;b&gt;只改变查看方式，不写入数据&lt;/b&gt;　位宽选每格读几个字节。大端高位先，小端低位先。热图用颜色区分高低。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save unavailable&lt;/b&gt; · This editor is not attached to a project.</source>
        <translation>&lt;b&gt;自动保存不可用&lt;/b&gt;　这张标定图没有关联到项目。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save is on&lt;/b&gt; · Changes are written to the project file about %1 seconds after the last edit.</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt;　改值后停手约 %1 秒，改动会写入项目文件。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save is on&lt;/b&gt; · RX14 writes pending changes to the project file when you switch workspace tabs or panels.</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt;　切换工作区标签页或面板时，改动会写入项目文件。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save is on&lt;/b&gt; · RX14 writes pending changes to the project file when you switch away from RX14.</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt;　切到其他应用时，改动会写入项目文件。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save is off&lt;/b&gt; · Click Save or press %1 to write changes to the project file.</source>
        <translation>&lt;b&gt;自动保存已关闭&lt;/b&gt;　改完请点「保存」或按 %1，把改动写入项目文件。</translation>
    </message>
    <message>
        <source>If the project does not have a file yet, choose a location when RX14 asks where to save it.</source>
        <translation>如果还没有项目文件，请在 RX14 提示时选择保存位置。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Edits values&lt;/b&gt; · Enter Δ, then apply %+, + or = (blank = uses 0). Interpolate fills between the selection’s endpoints or corners.</source>
        <translation>&lt;b&gt;会改标定值&lt;/b&gt; · 填 Δ 后点 %+、+ 或 =（= 留空按 0）。插值根据两端或四角，计算中间的格子。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save unavailable&lt;/b&gt; · No project attached</source>
        <translation>&lt;b&gt;自动保存不可用&lt;/b&gt; · 当前编辑器未关联项目</translation>
    </message>
    <message>
        <source>&lt;b&gt;Viewing only&lt;/b&gt; · Bit width sets bytes per cell (8 bits = 1 byte).</source>
        <translation>&lt;b&gt;只影响查看&lt;/b&gt; · 位宽决定每格读取几个字节（8 位 = 1 字节）。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Viewing only&lt;/b&gt; · Bit width sets bytes per cell. Big endian is high byte first, little endian low byte first. Heatmap colors show relative values.</source>
        <translation>&lt;b&gt;只影响查看&lt;/b&gt; · 位宽决定每格读几个字节；大端高字节在前，小端低字节在前；热图用颜色区分高低。</translation>
    </message>
    <message>
        <source>3D simulation · X/Y sliders read cells. Without axis points, X is the column and Y is the row.</source>
        <translation>三维模拟 · 拖动 X/Y 滑杆查看格值。图上没有设置坐标值时，X 是列号，Y 是行号。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save on&lt;/b&gt; · Writes the project file about %1 s after edits</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt; · 改完约 %1 秒后写入项目文件</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save on&lt;/b&gt; · Writes the project file when switching workspace tabs or panels</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt; · 切换工作区标签页或面板时写入项目文件</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save on&lt;/b&gt; · Writes the project file when switching to another app</source>
        <translation>&lt;b&gt;自动保存已开启&lt;/b&gt; · 切到其他应用时写入项目文件</translation>
    </message>
    <message>
        <source>&lt;b&gt;Auto-save off&lt;/b&gt; · Press %1 to save manually</source>
        <translation>&lt;b&gt;自动保存已关闭&lt;/b&gt; · 按 %1 手动保存项目</translation>
    </message>
    <message>
        <source>This is the position of the first byte of the map in the ROM.</source>
        <translation>这是标定图第一个字节在 ROM 文件里的位置。</translation>
    </message>
    <message>
        <source>Table</source>
        <translation>表格</translation>
    </message>
    <message>
        <source>Show the calibration cells in a table.</source>
        <translation>用表格查看标定图的每个格子。</translation>
    </message>
    <message>
        <source>3D surface</source>
        <translation>三维曲面</translation>
    </message>
    <message>
        <source>Edits selected values</source>
        <translation>会改所选值</translation>
    </message>
    <message>
        <source>The actions in this row can change the selected calibration values.</source>
        <translation>这一行的操作可能改写选中的标定值。</translation>
    </message>
    <message>
        <source>%1 × %2 · ROM offset %3</source>
        <translation>%1 × %2 · ROM 文件偏移 %3</translation>
    </message>
    <message>
        <source>Selected · Row %1, column %2 · Value %3 · Enter to edit · Ctrl+Z undo</source>
        <translation>已选中 · 行 %1、列 %2 · 显示值 %3 · 回车编辑 · Ctrl+Z 撤销</translation>
    </message>
    <message>
        <source>&lt;b&gt;Viewing only&lt;/b&gt; · Bit width sets bytes per cell. Big endian is high byte first, little endian low byte first. Blue shows lower values and gold shows higher values on the heatmap.</source>
        <translation>&lt;b&gt;只影响查看&lt;/b&gt; · 位宽决定每格读几个字节。大端高字节在前，小端低字节在前。热图蓝色偏低、金色偏高。</translation>
    </message>
    <message>
        <source>RomHEX 14 cannot guarantee this data is correct (link confidence: %1%).  Verify before editing.</source>
        <translation>RomHEX 14 无法确认这些数据是否正确（关联可信度：%1%）。编辑前请核对。</translation>
    </message>
    <message>
        <source>64-bit</source>
        <translation>64 位</translation>
    </message>
    <message>
        <source>Bit width chooses how many bytes make up each cell. 8 bits uses 1 byte, 16 uses 2, 32 uses 4, and 64 uses 8. Changing it does not write data. Check the width before editing because it also affects later writes.</source>
        <translation>位宽决定一个格子用几个字节。8、16、32、64 位分别用 1、2、4、8 个字节。切换位宽只改变读法，也决定之后每格写入几个字节，改数值前请核对。</translation>
    </message>
    <message>
        <source>Δ is the number used by the three buttons next to this box. Typing here does not edit the map. With Δ set to 5, preview an increase of 5%, a gain of 5, or a new value of 5. Changes are made when you confirm.</source>
        <translation>Δ 为右侧三个操作提供数值。示例填 5，可预览每格增加 5%、增加 5 或设为 5。确认应用后才会改值。</translation>
    </message>
    <message>
        <source>Previews adjusting the selected cells by the percentage in Δ. Use a negative number to reduce them.</source>
        <translation>预览所选格子按 Δ 百分比增减。填 5 表示增加 5%，填 -5 表示减少 5%。</translation>
    </message>
    <message>
        <source>Previews adding the number in Δ to the selected cells. Use a negative number to subtract.</source>
        <translation>预览每个选中格子加上 Δ。填负数就会减。</translation>
    </message>
    <message>
        <source>Previews setting the selected cells to the number in Δ. An empty box is treated as 0.</source>
        <translation>预览把所有选中格子设为 Δ 中的数值。输入框留空按 0 处理。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Edits project values after confirmation&lt;/b&gt; · Use %, +, or = to preview a change. = treats blank as 0. Interpolation previews the cells between the selection’s endpoints or corners.</source>
        <translation>&lt;b&gt;确认后才改项目数值&lt;/b&gt; · 用 %+、+ 或 = 打开预览（= 留空按 0）。插值会预览两端或四角之间的格子。</translation>
    </message>
    <message>
        <source>&lt;b&gt;Preview before applying&lt;/b&gt; · %+ changes by a percentage, + adds a number, and = sets a value (blank = uses 0). Interpolation fills between endpoints or corners.</source>
        <translation>&lt;b&gt;先预览，再应用&lt;/b&gt; · %+ 按百分比改，+ 加数值，= 设数值（留空按 0）。插值按两端或四角推算中间值。</translation>
    </message>
    <message>
        <source>Values shows converted physical values. Raw Hex and Raw Dec show the stored values. Δ and % compare against the original ROM. These modes only affect the table.</source>
        <translation>数值显示换算量，原始十六进制和原始十进制显示存储值，Δ 和 % 显示相对原版的差值和变化百分比。这些显示选项适用于表格。</translation>
    </message>
    <message>
        <source>Select an area at least three rows or three columns across. Interpolate keeps the endpoints of a line or the corners of a block. Preview shows all cells that would change, including gaps in the selection.</source>
        <translation>先选至少跨 3 行或 3 列的范围。插值保留两端或四角，预览会列出所有将更改的格子，包括范围中未单独选中的格子。</translation>
    </message>
    <message>
        <source>No usable values in this selection.</source>
        <translation>所选范围里没有可用的数值。</translation>
    </message>
    <message>
        <source>No cell values would change.</source>
        <translation>这次操作没有要更改的格子。</translation>
    </message>
    <message>
        <source>%1 cells will change. Row and column numbers start at 0. Values in parentheses are stored bytes shown in hex.</source>
        <translation>本次会更改 %1 个格子。行列从 0 编号，括号内是十六进制显示的原始存储值。</translation>
    </message>
    <message>
        <source>%1 changed cells were adjusted to the closest allowed value.</source>
        <translation>%1 个格子的结果超出存储范围，预览已按能存下的最近值显示。</translation>
    </message>
    <message>
        <source>%1 values could not be applied and will be skipped.</source>
        <translation>%1 个值无法应用，将跳过。</translation>
    </message>
    <message>
        <source>Row, column</source>
        <translation>行，列</translation>
    </message>
    <message>
        <source>ROM offset</source>
        <translation>文件偏移</translation>
    </message>
    <message>
        <source>Before</source>
        <translation>改动前</translation>
    </message>
    <message>
        <source>After</source>
        <translation>改动后</translation>
    </message>
    <message>
        <source>Apply changes</source>
        <translation>应用改动</translation>
    </message>
    <message>
        <source>The ROM changed during preview. Review and try again.</source>
        <translation>预览期间 ROM 数据发生变化，请重新核对后再预览。</translation>
    </message>
    <message>
        <source>Enter a number in Δ to preview this edit.</source>
        <translation>请在 Δ 中输入数字，再预览这次改动。</translation>
    </message>
    <message>
        <source>Preview selected cell changes</source>
        <translation>预览所选格子改动</translation>
    </message>
    <message>
        <source>Interpolation needs the map's original column count. Restore %1 display columns and select the area again.</source>
        <translation>插值按标定图的实际行列计算。请把显示列数恢复为 %1，再选择范围。</translation>
    </message>
    <message>
        <source>Interpolation needs valid values at the endpoints or corners.</source>
        <translation>插值需要两个端点或四个角都有有效数值。</translation>
    </message>
    <message>
        <source>Preview interpolation</source>
        <translation>预览插值改动</translation>
    </message>
    <message>
        <source>Preview pasted values</source>
        <translation>预览粘贴改动</translation>
    </message>
    <message>
        <source>Original ROM</source>
        <translation>原版 ROM</translation>
    </message>
    <message>
        <source>Working ROM</source>
        <translation>工作版 ROM</translation>
    </message>
    <message>
        <source>%1 · Converted values. Drag to rotate and scroll to zoom.</source>
        <translation>%1 · 显示换算值。拖动旋转，滚动缩放。</translation>
    </message>
    <message>
        <source>%1 · X/Y sliders read cells. Without axis points, X is the column and Y is the row.</source>
        <translation>%1 · 拖动 X/Y 滑杆读格值。没有轴刻度时，X 是列号，Y 是行号。</translation>
    </message>
    <message>
        <source>%1 · Use X/Y to inspect a cell. Hover over the axis labels for help.</source>
        <translation>%1 · 拖动 X/Y 查看格值。悬停轴标签可看说明。</translation>
    </message>
</context>
<context>
    <name>MapListWidget</name>
    <message>
        <location filename="../src/maplistwidget.cpp" line="98"/>
        <location filename="../src/maplistwidget.cpp" line="367"/>
        <source>Find:</source>
        <translation>查找：</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="101"/>
        <location filename="../src/maplistwidget.cpp" line="368"/>
        <source>Filter maps…</source>
        <translation>筛选地图…</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="110"/>
        <location filename="../src/maplistwidget.cpp" line="370"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="110"/>
        <location filename="../src/maplistwidget.cpp" line="370"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="110"/>
        <location filename="../src/maplistwidget.cpp" line="370"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="110"/>
        <location filename="../src/maplistwidget.cpp" line="370"/>
        <source>Dims</source>
        <translation>维度</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="171"/>
        <source>Folder Properties…</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="183"/>
        <source>Bulk edit %1 maps…</source>
        <translation>批量编辑 %1 个标定图…</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="188"/>
        <source>Open map</source>
        <translation>打开标定图</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="217"/>
        <location filename="../src/maplistwidget.cpp" line="509"/>
        <location filename="../src/maplistwidget.cpp" line="521"/>
        <source>%1 maps  |  Base: 0x%2</source>
        <translation>%1 张地图  |  基址：0x%2</translation>
    </message>
    <message>
        <location filename="../src/maplistwidget.cpp" line="511"/>
        <location filename="../src/maplistwidget.cpp" line="565"/>
        <source>%1 of %2 maps shown</source>
        <translation>显示 %1 / %2 张地图</translation>
    </message>
</context>
<context>
    <name>MapPack</name>
    <message>
        <source>Map name matches more than one address: %1</source>
        <translation>标定图「%1」有多个同名地址，已跳过。</translation>
    </message>
    <message>
        <source>Map %1: cell width or layout mismatch — skipped</source>
        <translation>标定图「%1」的单元格位宽或存储排列不匹配，已跳过。</translation>
    </message>
</context>
<context>
    <name>MapPackDlg</name>
    <message>
        <source>The project changed. Reopen the map pack to review it again.</source>
        <translation>项目已变化。请重新打开标定包并核对后再应用。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="60"/>
        <source>&lt;b&gt;Export map pack&lt;/b&gt;  ·  %1 changed map(s) from &lt;i&gt;%2&lt;/i&gt;</source>
        <translation>&lt;b&gt;导出地图包&lt;/b&gt;  ·  来自 &lt;i&gt;%2&lt;/i&gt; 的 %1 个已更改地图</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="108"/>
        <source>&lt;b&gt;Import map list (CSV)&lt;/b&gt;  ·  %1 map definition(s)</source>
        <translation>&lt;b&gt;导入地图列表 (CSV)&lt;/b&gt;  ·  %1 个地图定义</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="110"/>
        <source>&lt;b&gt;Import map pack&lt;/b&gt;  ·  %1 map(s)  ·  created %2</source>
        <translation>&lt;b&gt;导入地图包&lt;/b&gt;  ·  %1 个地图  ·  创建于 %2</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="123"/>
        <source>Map Pack</source>
        <translation>地图包</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="141"/>
        <source>Pack label:</source>
        <translation>包标签：</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="149"/>
        <source>Include</source>
        <translation>包含</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="149"/>
        <source>Map</source>
        <translation>地图</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="149"/>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="149"/>
        <source>Data</source>
        <translation>数据</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="169"/>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="170"/>
        <source>Select none</source>
        <translation>全不选</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="179"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="199"/>
        <location filename="../src/mappackdlg.cpp" line="232"/>
        <source>Save .rxpack…</source>
        <translation>保存 .rxpack…</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="199"/>
        <location filename="../src/mappackdlg.cpp" line="229"/>
        <source>Apply selected to ROM</source>
        <translation>将所选应用到 ROM</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="219"/>
        <source>definition only</source>
        <translation>仅定义</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="224"/>
        <source>%1 map(s)  ·  created %2</source>
        <translation>%1 个地图  ·  创建于 %2</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="229"/>
        <source>Add selected to project</source>
        <translation>将所选项添加到项目</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="266"/>
        <location filename="../src/mappackdlg.cpp" line="303"/>
        <source>Nothing selected</source>
        <translation>未选择任何内容</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="267"/>
        <source>Check at least one map to include in the pack.</source>
        <translation>请至少勾选一个地图以包含在地图包中。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="280"/>
        <source>Save Map Pack</source>
        <translation>保存地图包</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="281"/>
        <source>Map packs (*.rxpack);;CSV map list (*.csv);;All files (*)</source>
        <translation>地图包 (*.rxpack);;CSV 地图列表 (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="290"/>
        <source>Save failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="292"/>
        <source>Saved %1 map(s) to %2</source>
        <translation>已将 %1 个地图保存到 %2</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="304"/>
        <source>Check at least one map to apply.</source>
        <translation>请至少勾选一个地图进行应用。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="333"/>
        <source>Add maps from list: %1</source>
        <translation>从列表添加地图:%1</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="334"/>
        <source>This will add %1 map definition(s) to the project map list. ROM bytes are not modified.</source>
        <translation>这将向项目地图列表添加 %1 个地图定义。不会修改 ROM 字节。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="339"/>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="341"/>
        <source>Apply map pack: %1</source>
        <translation>应用映射包: %1</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="342"/>
        <source>This will overwrite %1 map(s) (%2 cell(s)) in the current ROM. A version snapshot will let you revert if needed.</source>
        <translation>这将覆盖当前 ROM 中的 %1 个映射(%2 个单元格)。版本快照可让您在需要时恢复。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="350"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="358"/>
        <source>Before map pack: %1</source>
        <translation>地图包应用前：%1</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="361"/>
        <source>Applying changes...</source>
        <translation>正在应用更改...</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="361"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="390"/>
        <source>Apply canceled — changes rolled back</source>
        <translation>应用已取消 — 更改已回滚</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="410"/>
        <source>Map outside ROM bounds, not added: %1</source>
        <translation>地图超出 ROM 范围,未添加:%1</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="456"/>
        <source>Added %1 map definition(s) to the project.</source>
        <translation>已向项目添加 %1 个地图定义。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="457"/>
        <source>Applied %1 map(s).</source>
        <translation>已应用 %1 个地图。</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="459"/>
        <source>

Warnings:
</source>
        <translation>

警告：
</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="461"/>
        <source>Map Pack Applied</source>
        <translation>地图包已应用</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="461"/>
        <source>Map List Imported</source>
        <translation>地图列表已导入</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="463"/>
        <source>Added %1 map(s) at %2</source>
        <translation>已于 %2 添加 %1 个地图</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="465"/>
        <source>Applied %1 map(s) at %2</source>
        <translation>已于 %2 应用 %1 个地图</translation>
    </message>
    <message>
        <source>A map pack groups selected calibration maps into one file. Check the Include column to choose its contents.</source>
        <translation>标定图包把多张标定图放进一个文件。勾选「包含」列可选择本次涉及的标定图。</translation>
    </message>
    <message>
        <source>An optional name for the pack, shown when it is opened later.</source>
        <translation>图包名称可留空。再次打开图包时会显示这个名称。</translation>
    </message>
    <message>
        <source>Choose the maps to include and name the exported pack.</source>
        <translation>勾选要导出的标定图并为图包命名。</translation>
    </message>
    <message>
        <source>Export map pack</source>
        <translation>导出标定图包</translation>
    </message>
    <message>
        <source>Calibration maps</source>
        <translation>标定图</translation>
    </message>
    <message>
        <source>Definition-only entries describe where a map is and how it is read. Entries with data also contain its values.</source>
        <translation>仅定义会记录标定图的位置和读取方法。含数据的条目还会带上标定值。</translation>
    </message>
</context>
<context>
    <name>MapPropertiesDialog</name>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="121"/>
        <source>Properties of…  %1</source>
        <translation>%1 的属性…</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="130"/>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="131"/>
        <source>X-Axis</source>
        <translation>X 轴</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="132"/>
        <source>Y-Axis</source>
        <translation>Y 轴</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="133"/>
        <source>Comment</source>
        <translation>注释</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="134"/>
        <source>Tools</source>
        <translation>工具</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="241"/>
        <source>Copy to all linked maps</source>
        <translation>复制到所有关联地图</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="244"/>
        <source>Name:</source>
        <translation>名称:</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="253"/>
        <location filename="../src/mappropertiesdlg.cpp" line="432"/>
        <source>Description:</source>
        <translation>描述：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="258"/>
        <source>Folder:</source>
        <translation type="unfinished">文件夹：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="264"/>
        <location filename="../src/mappropertiesdlg.cpp" line="442"/>
        <source>Id:</source>
        <translation>Id：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="275"/>
        <location filename="../src/mappropertiesdlg.cpp" line="445"/>
        <source>Unit:</source>
        <translation>单位：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="284"/>
        <location filename="../src/mappropertiesdlg.cpp" line="464"/>
        <source>From hexdump cursor</source>
        <translation>从十六进制转储光标</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="288"/>
        <location filename="../src/mappropertiesdlg.cpp" line="466"/>
        <source>Start address:</source>
        <translation>起始地址：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="294"/>
        <source>Type:</source>
        <translation>类型:</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="305"/>
        <source>Columns × rows:</source>
        <translation>列 × 行：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="310"/>
        <location filename="../src/mappropertiesdlg.cpp" line="472"/>
        <source>Skip bytes:</source>
        <translation>跳过字节：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="313"/>
        <source>Line skip:</source>
        <translation>行间跳过字节：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="324"/>
        <location filename="../src/mappropertiesdlg.cpp" line="493"/>
        <source>Data organization:</source>
        <translation>位宽和字节序：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="328"/>
        <source>Decimal   (Base 10 System)</source>
        <translation>十进制（10 进制）</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="329"/>
        <source>Hex       (Base 16 System)</source>
        <translation>十六进制（16 进制）</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="330"/>
        <source>Binary    (Base 2 System)</source>
        <translation>二进制（2 进制）</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="331"/>
        <source>Number format:</source>
        <translation>数字格式：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="337"/>
        <location filename="../src/mappropertiesdlg.cpp" line="497"/>
        <source>Sign</source>
        <translation>符号</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="338"/>
        <location filename="../src/mappropertiesdlg.cpp" line="498"/>
        <source>Reciprocal (1/x)</source>
        <translation>取倒数（1/x）</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="339"/>
        <source>Difference</source>
        <translation>差值</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="340"/>
        <source>Original values</source>
        <translation>原始值</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="341"/>
        <source>Percent</source>
        <translation>百分比</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="359"/>
        <location filename="../src/mappropertiesdlg.cpp" line="511"/>
        <source>Factor, offset</source>
        <translation>因子，偏移</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="376"/>
        <location filename="../src/mappropertiesdlg.cpp" line="528"/>
        <source>Value =</source>
        <translation>值 =</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="396"/>
        <source>Decimals:</source>
        <translation>小数位：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="399"/>
        <location filename="../src/mappropertiesdlg.cpp" line="541"/>
        <source>Precision:</source>
        <translation>精度：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="475"/>
        <source>Sig byte (hex):</source>
        <translation>特征字节（十六进制）：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="482"/>
        <source>Mirror map</source>
        <translation>镜像地图</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="483"/>
        <source>Search axis…</source>
        <translation>搜索轴…</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="455"/>
        <source>Data source:</source>
        <translation>数据源：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="499"/>
        <source>Reverse direction</source>
        <translation>反向排列</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="553"/>
        <source>User notes / comments:</source>
        <translation>用户备注 / 注释：</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="569"/>
        <source>Export map data to CSV…</source>
        <translation>将地图数据导出为 CSV…</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="570"/>
        <source>Copy raw values to clipboard</source>
        <translation>将原始值复制到剪贴板</translation>
    </message>
    <message>
        <location filename="../src/mappropertiesdlg.cpp" line="571"/>
        <source>Search axis in ROM…</source>
        <translation>在 ROM 中搜索轴…</translation>
    </message>
    <message>
        <source>Set the table shape, units, and axis labels on the tabs below. Changes are previewed in the map editor.</source>
        <translation>在下方各标签页中配置表格形状、单位与坐标轴。标定图编辑器会即时预览更改。</translation>
    </message>
    <message>
        <source>Hexadecimal file offset where this map stores its first value.</source>
        <translation>标定图第一个值在文件中的位置，以十六进制表示。</translation>
    </message>
    <message>
        <source>The folder where this map appears in the project tree.</source>
        <translation>这张标定图在项目树中显示的文件夹。</translation>
    </message>
    <message>
        <source>Sets the value width and byte order. LoHi puts the low byte first. HiLo puts the high byte first.</source>
        <translation>位宽决定一个数占几个字节。小端的低位字节在前，大端的高位字节在前。</translation>
    </message>
    <message>
        <source>Number of bytes to skip between rows of map values.</source>
        <translation>读取完一行标定值后，到下一行前需要跳过的字节数。</translation>
    </message>
    <message>
        <source>Number of bytes to skip between consecutive values.</source>
        <translation>读取两个相邻标定值时，中间需要跳过的字节数。</translation>
    </message>
    <message>
        <source>The numeral system used to show the values.</source>
        <translation>选择以十进制、十六进制或二进制显示数值。</translation>
    </message>
    <message>
        <source>Select where the axis gets its values. Fixed / Index uses the index positions.</source>
        <translation>指定坐标轴数值从哪里读取。选择固定值 / 序号时，可按序号显示。</translation>
    </message>
    <message>
        <source>Hexadecimal file offset for axis values stored in the ROM.</source>
        <translation>坐标轴值在 ROM 文件中的位置，以十六进制表示。</translation>
    </message>
    <message>
        <source>Convert a stored value to its displayed value: raw value × factor + offset.</source>
        <translation>把存储值换算成显示值，公式为原始值 × 系数 + 偏移量。</translation>
    </message>
    <message>
        <source>Map properties</source>
        <translation>标定图属性</translation>
    </message>
    <message>
        <source>Map identity</source>
        <translation>标定图信息</translation>
    </message>
    <message>
        <source>Storage and dimensions</source>
        <translation>存储与行列数</translation>
    </message>
    <message>
        <source>Display and comparison</source>
        <translation>显示与比较</translation>
    </message>
    <message>
        <source>Axis identity</source>
        <translation>坐标轴信息</translation>
    </message>
    <message>
        <source>Displayed value = raw value × factor + offset</source>
        <translation>显示值 = 原始值 × 系数 + 偏移量</translation>
    </message>
    <message>
        <source>Factor:</source>
        <translation>系数：</translation>
    </message>
    <message>
        <source>Offset:</source>
        <translation>偏移量：</translation>
    </message>
    <message>
        <source>Axis storage</source>
        <translation>坐标轴存储</translation>
    </message>
    <message>
        <source>Axis display</source>
        <translation>坐标轴显示</translation>
    </message>
    <message>
        <source>Record what the map does or how its values were verified.</source>
        <translation>记录标定图的用途，或记录如何核对其中的数值。</translation>
    </message>
    <message>
        <source>Export map data</source>
        <translation>导出标定图数据</translation>
    </message>
    <message>
        <source>Locate axis values</source>
        <translation>查找坐标轴数值</translation>
    </message>
    <message>
        <source>8-bit (1 byte)</source>
        <translation>8 位（1 字节）</translation>
    </message>
    <message>
        <source>16-bit, little endian</source>
        <translation>16 位 · 小端</translation>
    </message>
    <message>
        <source>16-bit, big endian</source>
        <translation>16 位 · 大端</translation>
    </message>
    <message>
        <source>32-bit, little endian</source>
        <translation>32 位 · 小端</translation>
    </message>
    <message>
        <source>32-bit, big endian</source>
        <translation>32 位 · 大端</translation>
    </message>
    <message>
        <source>Table (MAP)</source>
        <translation>表格（MAP）</translation>
    </message>
    <message>
        <source>Curve (CURVE)</source>
        <translation>曲线（CURVE）</translation>
    </message>
    <message>
        <source>Single value (VALUE)</source>
        <translation>单值（VALUE）</translation>
    </message>
    <message>
        <source>Value block (VAL_BLK)</source>
        <translation>数值块（VAL_BLK）</translation>
    </message>
    <message>
        <source>2D Inverse</source>
        <translation>二维（反向）</translation>
    </message>
    <message>
        <source>3D</source>
        <translation>三维</translation>
    </message>
    <message>
        <source>3D Inverse</source>
        <translation>三维（反向）</translation>
    </message>
    <message>
        <source>A table has rows and columns, a curve uses one axis, and a single value stores one number.</source>
        <translation>表格有行和列，曲线沿一个坐标轴排列，单值只存一个数。</translation>
    </message>
    <message>
        <source>ROM address</source>
        <translation>ROM 文件地址</translation>
    </message>
    <message>
        <source>From the header</source>
        <translation>从数据头读取</translation>
    </message>
    <message>
        <source>Graphic</source>
        <translation>图形</translation>
    </message>
    <message>
        <source>Fixed / index</source>
        <translation>固定值 / 序号</translation>
    </message>
    <message>
        <source>Bytes to skip before the first stored value of this map.</source>
        <translation>这张图的第一个标定值之前要跳过的字节数。</translation>
    </message>
    <message>
        <source>An optional identifying byte recorded with this axis. Enter it in hexadecimal, for example 0xA5.</source>
        <translation>用来标记这条坐标轴的字节，可留空。填写时用十六进制，例如 0xA5。</translation>
    </message>
    <message>
        <source>Number of columns (X axis)</source>
        <translation>列数（X 轴）</translation>
    </message>
    <message>
        <source>Number of rows (Y axis)</source>
        <translation>行数（Y 轴）</translation>
    </message>
    <message>
        <source>CSV files open in a spreadsheet. Raw values are the numbers stored in the ROM.</source>
        <translation>CSV 文件可以用电子表格打开。原始值是直接存放在 ROM 里的数字。</translation>
    </message>
    <message>
        <source>Axis values are the numbers shown along the column and row headers.</source>
        <translation>轴刻度是显示在各列上方或各行左侧的数字。</translation>
    </message>
    <message>
        <source>Copying to linked axes is unavailable.</source>
        <translation>这里暂不能把内容复制到关联的轴。</translation>
    </message>
    <message>
        <source>No identifier is defined for this axis.</source>
        <translation>这条轴没有设置标识。</translation>
    </message>
    <message>
        <source>Choose how RX14 reads and displays this map. Changes are previewed in the editor. Choose OK to apply the properties.</source>
        <translation>这里设置 RX14 如何读取和显示这张标定图。编辑器会即时预览，点「确定」应用属性。</translation>
    </message>
    <message>
        <source>Identifier:</source>
        <translation>标识：</translation>
    </message>
    <message>
        <source>The X axis labels the columns across the top, for example engine speed (RPM).</source>
        <translation>X 轴是表格顶部的列标题，例如发动机转速（RPM）。</translation>
    </message>
    <message>
        <source>The Y axis labels the rows down the left side, for example engine load (LOAD).</source>
        <translation>Y 轴是表格左侧的行标题，例如发动机负荷（LOAD）。</translation>
    </message>
    <message>
        <source>Value display</source>
        <translation>标定值显示</translation>
    </message>
    <message>
        <source>Use Display in the map editor to switch between raw, converted, and difference values.</source>
        <translation>要切换原始值、换算值或差值，请用标定图编辑器的「显示」菜单。</translation>
    </message>
    <message>
        <source>Read integer values as signed, so stored values can represent negative numbers.</source>
        <translation>将整数按有符号格式读取后，部分原始数据会显示为负数。</translation>
    </message>
</context>
<context>
    <name>ModulePanel</name>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="83"/>
        <source>◍

Open a supported control-module dump
to reveal its data here.</source>
        <translation>◍

打开受支持的控制模块转储文件
以在此处显示其数据。</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="159"/>
        <source>Vehicle tracking system</source>
        <translation>车辆追踪系统</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="192"/>
        <source>🔒  Pro subscription · applied on the secure server</source>
        <translation>🔒  Pro 订阅 · 在安全服务器上应用</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="231"/>
        <source>Vehicle</source>
        <translation>车辆</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="267"/>
        <source>🔑 Component protection</source>
        <translation>🔑 组件保护</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="287"/>
        <source>mirror mismatch</source>
        <translation>镜像不匹配</translation>
    </message>
    <message>
        <location filename="../src/module/ModulePanel.cpp" line="330"/>
        <source>Write keys to ROM</source>
        <translation>将密钥写入 ROM</translation>
    </message>
    <message>
        <source>Open a supported control-module file to view its identification and recorded settings here.</source>
        <translation>打开受支持的控制模块文件后，这里会显示模块身份和文件中记录的设置。</translation>
    </message>
    <message>
        <source>VIN is the vehicle identification number. Select the value to copy it.</source>
        <translation>VIN 是车辆识别代号，也叫车架号。可选中号码进行复制。</translation>
    </message>
    <message>
        <source>Pro subscription · applied on the secure server</source>
        <translation>需要 Pro 订阅 · 在安全服务器上执行</translation>
    </message>
    <message>
        <source>Component protection</source>
        <translation>组件保护</translation>
    </message>
</context>
<context>
    <name>NewProjectDialog</name>
    <message>
        <source>e.g. Bosch MED17</source>
        <translation>例如 Bosch MED17</translation>
    </message>
    <message>
        <source>Choose a ROM file to enable Create Project.</source>
        <translation>先选择 ROM 文件，然后就可以创建项目。</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="28"/>
        <source>New Project</source>
        <translation>新建项目</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="37"/>
        <source>ROM File</source>
        <translation>ROM 文件</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="40"/>
        <source>Select ROM binary file…</source>
        <translation>选择 ROM 二进制文件…</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="42"/>
        <source>Browse…</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="48"/>
        <source>Vehicle / ECU Information</source>
        <translation>车辆 / ECU 信息</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="60"/>
        <source>Select or type brand…</source>
        <translation>选择或输入品牌…</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="62"/>
        <source>Brand:</source>
        <translation>品牌：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="69"/>
        <source>Model:</source>
        <translation>型号：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="74"/>
        <source>e.g.  2.0 TDI,  3.0 V6 TFSI</source>
        <translation>例如 2.0 TDI,3.0 V6 TFSI</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="76"/>
        <source>Engine:</source>
        <translation>发动机:</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="85"/>
        <source>ECU Type:</source>
        <translation>ECU 类型：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="89"/>
        <source>e.g. 06E906023A, 0261S04567</source>
        <translation>例如 06E906023A,0261S04567</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="90"/>
        <source>SW Number:</source>
        <translation>软件编号:</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="95"/>
        <source>e.g.  6-speed manual,  DSG 7,  ZF 8HP</source>
        <translation>例如 6速手动,DSG 7,ZF 8HP</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="97"/>
        <source>Transmission:</source>
        <translation>变速箱:</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="101"/>
        <source>Displacement:</source>
        <translation>排量：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="108"/>
        <source>Year:</source>
        <translation>年份：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="113"/>
        <source>Notes:</source>
        <translation>备注：</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="207"/>
        <source>ROM Files (*.bin *.rom *.hex *.dat *.ori *.mod *.full *.mpc);;All Files (*)</source>
        <translation>ROM 文件 (*.bin *.rom *.hex *.dat *.ori *.mod *.full *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="111"/>
        <source>Optional notes (tune purpose, owner, mods…)</source>
        <translation>可选备注（调校目的、车主、改装…）</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="121"/>
        <source>Create Project</source>
        <translation>创建项目</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="206"/>
        <source>Select ROM File</source>
        <translation>选择 ROM 文件</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="67"/>
        <source>e.g.  911 Turbo S,  Golf R,  M3 Competition</source>
        <translation>例如  911 Turbo S、Golf R、M3 Competition</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="83"/>
        <source>e.g.  Bosch ME7.8,  Siemens SDI7,  Bosch EDC17</source>
        <translation>例如  Bosch ME7.8、Siemens SDI7、Bosch EDC17</translation>
    </message>
    <message>
        <location filename="../src/newprojectdialog.cpp" line="100"/>
        <source>e.g.  3.8L,  2000cc,  1984cc</source>
        <translation>例如  3.8L、2000cc、1984cc</translation>
    </message>
    <message>
        <source>Select the file read from the ECU (vehicle electronic control unit) to start a project.</source>
        <translation>选择从 ECU（车辆电子控制单元）读出的文件，即可创建项目。</translation>
    </message>
    <message>
        <source>ECU model or family, such as Bosch MED17.</source>
        <translation>ECU 的型号或系列，例如博世 MED17。</translation>
    </message>
    <message>
        <source>SW Number identifies the software read from the ECU.</source>
        <translation>SW Number 是软件编号，用来识别从 ECU 读出的软件。</translation>
    </message>
    <message>
        <source>Start with a ROM file, then add any vehicle details you know.</source>
        <translation>先选择 ROM 文件，再填写已知的车辆信息。</translation>
    </message>
    <message>
        <source>RX14 can fill in ECU details it recognizes in the file.</source>
        <translation>RX14 可以自动填入从文件中识别到的 ECU 信息。</translation>
    </message>
    <message>
        <source>Vehicle</source>
        <translation>车辆信息</translation>
    </message>
    <message>
        <source>ECU and engine</source>
        <translation>ECU 与发动机</translation>
    </message>
</context>
<context>
    <name>OLSParser</name>
    <message>
        <location filename="../src/olsparser.cpp" line="177"/>
        <source>Finding map records...</source>
        <translation>正在查找 MAP 记录…</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="226"/>
        <source>Parsing map records...</source>
        <translation>正在解析图表记录...</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="426"/>
        <source>Parsing map records... (%1)</source>
        <translation>正在解析图表记录... (%1)</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="431"/>
        <source>Extracting metadata...</source>
        <translation>正在提取元数据...</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="718"/>
        <source>Parsing header...</source>
        <translation>正在解析头部…</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="727"/>
        <source>Extracting ROM data...</source>
        <translation>正在提取 ROM 数据…</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="732"/>
        <source>Could not parse map definitions from this OLS file.
This may be a newer OLS format version that is not yet supported.

ROM data was loaded successfully — you can import an A2L file
to define maps manually.</source>
        <translation>无法从此 OLS 文件解析 MAP 定义。
这可能是尚未支持的较新 OLS 格式版本。

ROM 数据已成功加载 — 您可以导入 A2L 文件
手动定义 MAP。</translation>
    </message>
    <message>
        <location filename="../src/olsparser.cpp" line="738"/>
        <source>Done</source>
        <translation>完成</translation>
    </message>
</context>
<context>
    <name>PatchEditorDlg</name>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="55"/>
        <source>Patch Script Editor</source>
        <translation>补丁脚本编辑器</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="63"/>
        <source>Patch metadata</source>
        <translation>补丁元数据</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="69"/>
        <source>Label:</source>
        <translation>标签：</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="72"/>
        <source>Source:</source>
        <translation>来源：</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="77"/>
        <source>Target:</source>
        <translation>目标：</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="93"/>
        <location filename="../src/patcheditordlg.cpp" line="358"/>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="93"/>
        <source>Changed cells</source>
        <translation>已更改单元格</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="93"/>
        <source>Data size</source>
        <translation>数据大小</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="110"/>
        <source>Raw JSON  (editable — changes update the patch on Apply)</source>
        <translation>原始 JSON（可编辑 — 更改将在应用时更新补丁）</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="135"/>
        <source>Open .rxpatch…</source>
        <translation>打开 .rxpatch…</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="136"/>
        <source>Save .rxpatch…</source>
        <translation>保存 .rxpatch…</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="138"/>
        <source>Apply to current ROM</source>
        <translation>应用到当前 ROM</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="144"/>
        <source>Apply to linked ROM…</source>
        <translation>应用到链接的 ROM…</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="145"/>
        <source>Apply to ROM file…</source>
        <translation>应用到 ROM 文件…</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="151"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="222"/>
        <source>%1 map(s)  ·  %2 cell(s) total  ·  created %3</source>
        <translation>%1 个地图  ·  共 %2 个单元格  ·  创建于 %3</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="252"/>
        <source>This patch contains %1 raw byte change(s) outside A2L map regions (ECU-specific checksums/CRC data).

These are only correct for the exact same ECU variant and base ROM. Applying them to a different base ROM will produce wrong checksums.

Apply checksum bytes anyway?</source>
        <translation>此补丁包含 %1 个 A2L 地图区域外的原始字节更改（ECU 专用校验和/CRC 数据）。

这些数据仅对完全相同的 ECU 变体和基础 ROM 正确。应用于不同基础 ROM 将产生错误的校验和。

仍要应用校验和字节？</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="258"/>
        <source>ECU-Specific Checksum Data</source>
        <translation>ECU 专用校验和数据</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="275"/>
        <source>Applying changes...</source>
        <translation>正在应用更改...</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="329"/>
        <source>Apply canceled — no changes committed</source>
        <translation>应用已取消 — 未提交任何更改</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="335"/>
        <source>Patch Results — %1</source>
        <translation>补丁结果 — %1</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="348"/>
        <source>%1 map(s): %2 applied, %3 with warnings, %4 failed</source>
        <translation>%1 个地图：%2 已应用，%3 有警告，%4 失败</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="351"/>
        <source>  ·  %1 checksum byte(s) applied</source>
        <translation>  ·  已应用 %1 个校验和字节</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="358"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="358"/>
        <source>Detail</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="376"/>
        <location filename="../src/patcheditordlg.cpp" line="400"/>
        <source>OK</source>
        <translation>成功</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="380"/>
        <source>Warning</source>
        <translation>警告</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="384"/>
        <source>Failed</source>
        <translation>失败</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="408"/>
        <source>Applied to %1 at %2 — %3 OK, %4 warn, %5 failed</source>
        <translation>已于 %2 应用至 %1 — %3 成功，%4 警告，%5 失败</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="413"/>
        <source>  ·  %1 checksum byte(s)</source>
        <translation>  ·  %1 个校验和字节</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="422"/>
        <source>Open Patch Script</source>
        <translation>打开补丁脚本</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="423"/>
        <location filename="../src/patcheditordlg.cpp" line="440"/>
        <source>Patch scripts (*.rxpatch);;All files (*)</source>
        <translation>补丁脚本 (*.rxpatch);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="429"/>
        <source>Open failed</source>
        <translation>打开失败</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="438"/>
        <source>Save Patch Script</source>
        <translation>保存补丁脚本</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="446"/>
        <source>Save failed</source>
        <translation>保存失败</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="448"/>
        <source>Saved to %1</source>
        <translation>已保存到 %1</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="495"/>
        <source>Before patch: %1</source>
        <translation>补丁应用前：%1</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="518"/>
        <source>No linked ROMs</source>
        <translation>无链接的 ROM</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="519"/>
        <source>No ROMs are linked to this project.
Link a ROM first via the Compare menu.</source>
        <translation>没有 ROM 链接到此项目。
请先通过比较菜单链接一个 ROM。</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="531"/>
        <source>Select linked ROM</source>
        <translation>选择链接的 ROM</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="534"/>
        <source>Apply patch to:</source>
        <translation>将补丁应用到：</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="487"/>
        <location filename="../src/patcheditordlg.cpp" line="539"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="275"/>
        <location filename="../src/patcheditordlg.cpp" line="540"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/patcheditordlg.cpp" line="463"/>
        <source>%n cell(s)</source>
        <translation>
            <numerusform>%n 个单元格</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="470"/>
        <source>Raw / checksum bytes</source>
        <translation>原始 / checksum 字节</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/patcheditordlg.cpp" line="472"/>
        <source>%n byte(s)</source>
        <translation>
            <numerusform>%n 字节</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="477"/>
        <location filename="../src/patcheditordlg.cpp" line="510"/>
        <source>Apply patch: %1</source>
        <translation>应用补丁: %1</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="478"/>
        <source>(unnamed)</source>
        <translation>(未命名)</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="480"/>
        <source>This patch will rewrite %1 map(s) (%2 cell(s)) in the active ROM. A version snapshot will let you revert if needed.</source>
        <translation>此补丁将重写活动 ROM 中的 %1 个映射(%2 个单元格)。版本快照可让您在需要时恢复。</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="559"/>
        <source>Select ROM file to patch</source>
        <translation>选择要修补的 ROM 文件</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="578"/>
        <source>Save patched ROM as…</source>
        <translation>将修补的 ROM 另存为…</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="566"/>
        <location filename="../src/patcheditordlg.cpp" line="586"/>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="560"/>
        <location filename="../src/patcheditordlg.cpp" line="579"/>
        <source>ROM files (*.bin *.hex *.rom *.ori *.mpc *.HEX);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.hex *.rom *.ori *.mpc *.HEX);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/patcheditordlg.cpp" line="591"/>
        <source>Saved patched ROM to %1</source>
        <translation>已将修补后的 ROM 保存到 %1</translation>
    </message>
    <message>
        <source>An .rxpatch file records a set of changes. The table summarizes the contents of the open script.</source>
        <translation>.rxpatch 文件记录一组改动。左侧表格概览当前脚本包含的内容。</translation>
    </message>
    <message>
        <source>Choose the linked ROM to use as the target.</source>
        <translation>选择要应用补丁的关联 ROM。</translation>
    </message>
    <message>
        <source>Patch contents (JSON). Valid edits are used when you save or apply the patch.</source>
        <translation>补丁内容（JSON）。保存或应用补丁时会使用有效的编辑。</translation>
    </message>
    <message>
        <source>Patch contents (JSON)</source>
        <translation>补丁内容（JSON）</translation>
    </message>
    <message>
        <source>Review the changes before applying them to the ROM open in this project.</source>
        <translation>先查看改动明细，再把补丁应用到当前项目的 ROM。</translation>
    </message>
    <message>
        <source>Choose a ROM already linked to this project as the patch target.</source>
        <translation>从已关联到当前项目的 ROM 中选一个作为补丁目标。</translation>
    </message>
    <message>
        <source>Choose a ROM file to read, then choose where to save the patched result.</source>
        <translation>选好需要读取的 ROM 文件，再选补丁结果要保存的位置。</translation>
    </message>
    <message>
        <source>JSON is the text format used to store the patch. Valid edits are used when you save or apply the patch.</source>
        <translation>JSON 是补丁使用的文本格式。保存或应用补丁时，会采用格式正确的编辑结果。</translation>
    </message>
    <message>
        <source>Result details</source>
        <translation>处理详情</translation>
    </message>
</context>
<context>
    <name>Project</name>
    <message>
        <source>The project file could not be read. %1</source>
        <translation>无法读取项目文件。%1</translation>
    </message>
    <message>
        <source>The project file could not be found. It may have been moved.</source>
        <translation>找不到项目文件。它可能已经移动。</translation>
    </message>
    <message>
        <source>The project file is empty.</source>
        <translation>项目文件是空的。</translation>
    </message>
    <message>
        <source>This file is not a valid RX14 project or its data is damaged.</source>
        <translation>文件格式无法识别，或 RX14 项目数据已损坏。</translation>
    </message>
    <message>
        <location filename="../src/project.cpp" line="190"/>
        <source>ORI</source>
        <translation>原始</translation>
    </message>
</context>
<context>
    <name>ProjectManagerDialog</name>
    <message>
        <source>Locate Project File…</source>
        <translation>重新定位项目文件…</translation>
    </message>
    <message>
        <source>Find the project at its new location and update this list.</source>
        <translation>找到移动后的项目文件，并更新列表中的路径。</translation>
    </message>
    <message>
        <source>Recovery Copies…</source>
        <translation>恢复副本…</translation>
    </message>
    <message>
        <source>Rename in List…</source>
        <translation>修改列表名称…</translation>
    </message>
    <message>
        <source>Change the display name in this list. The project file keeps its name and contents.</source>
        <translation>只修改这里的显示名称，磁盘上的项目文件名和内容保持原样。</translation>
    </message>
    <message>
        <source>Display name in the project list</source>
        <translation>项目列表里的显示名称</translation>
    </message>
    <message>
        <source>File not found. Locate the project file or check recovery copies.</source>
        <translation>找不到文件。请重新定位项目文件，或查看恢复副本。</translation>
    </message>
    <message>
        <source>This project file is not readable. Check access or try recovery copies.</source>
        <translation>无法读取项目文件。请检查访问权限，或查看恢复副本。</translation>
    </message>
    <message>
        <source>Could not update the project list. Try again after checking access.</source>
        <translation>无法更新项目列表。请检查访问权限后重试。</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="90"/>
        <source>Project Manager</source>
        <translation>项目管理器</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="112"/>
        <source>Filter:</source>
        <translation>筛选：</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="114"/>
        <source>Search by name, brand, ECU…</source>
        <translation>按名称、品牌、ECU 搜索…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="118"/>
        <location filename="../src/projectmanagerdlg.cpp" line="477"/>
        <source>Refresh</source>
        <translation>刷新</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="119"/>
        <source>Reload project list from disk</source>
        <translation>从磁盘重新加载项目列表</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="132"/>
        <source>Project</source>
        <translation>项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="132"/>
        <source>Vehicle</source>
        <translation>车辆</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="132"/>
        <source>ECU Type</source>
        <translation>ECU 类型</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="132"/>
        <source>Client</source>
        <translation>客户</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="133"/>
        <source>Last modified</source>
        <translation>最后修改</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="133"/>
        <source>File path</source>
        <translation>文件路径</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="160"/>
        <source>New Project…</source>
        <translation>新建项目…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="161"/>
        <source>Create a new project</source>
        <translation>创建新项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="163"/>
        <location filename="../src/projectmanagerdlg.cpp" line="215"/>
        <location filename="../src/projectmanagerdlg.cpp" line="524"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="165"/>
        <source>Open selected project</source>
        <translation>打开所选项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="168"/>
        <location filename="../src/projectmanagerdlg.cpp" line="216"/>
        <source>Rename…</source>
        <translation>重命名…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="169"/>
        <source>Rename the project</source>
        <translation>重命名项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="172"/>
        <location filename="../src/projectmanagerdlg.cpp" line="220"/>
        <source>Remove from list</source>
        <translation>从列表中移除</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="173"/>
        <source>Remove from project manager (file is kept on disk)</source>
        <translation>从项目管理器中移除（磁盘文件保留）</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="176"/>
        <location filename="../src/projectmanagerdlg.cpp" line="221"/>
        <source>Delete file…</source>
        <translation>删除文件…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="178"/>
        <source>Permanently delete the project file from disk</source>
        <translation>从磁盘永久删除项目文件</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="181"/>
        <location filename="../src/projectmanagerdlg.cpp" line="527"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="218"/>
        <source>Show in Explorer</source>
        <translation>在资源管理器中显示</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="227"/>
        <source>Local Projects</source>
        <translation>本地项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="228"/>
        <source>WOLS Catalog</source>
        <translation>WOLS 目录</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="291"/>
        <source>Unknown</source>
        <translation>未知</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="306"/>
        <location filename="../src/projectmanagerdlg.cpp" line="399"/>
        <location filename="../src/projectmanagerdlg.cpp" line="428"/>
        <source>%1 project(s)</source>
        <translation>%1 个项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="351"/>
        <source>Rename Project</source>
        <translation>重命名项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="352"/>
        <source>New name:</source>
        <translation>新名称:</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="386"/>
        <source>Remove Project</source>
        <translation>移除项目</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="388"/>
        <source>Remove &lt;b&gt;%1&lt;/b&gt; from the project list?</source>
        <translation>从项目列表中移除 &lt;b&gt;%1&lt;/b&gt;？</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="390"/>
        <source>The file on disk is NOT deleted.</source>
        <translation>磁盘上的文件不会被删除。</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="391"/>
        <source>Remove</source>
        <translation>移除</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="410"/>
        <source>Delete Project File</source>
        <translation>删除项目文件</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="412"/>
        <source>Permanently delete &lt;b&gt;%1&lt;/b&gt;?</source>
        <translation>永久删除 &lt;b&gt;%1&lt;/b&gt;？</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="414"/>
        <source>This cannot be undone.</source>
        <translation>此操作无法撤销。</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="415"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="424"/>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="425"/>
        <source>Could not delete file:
%1</source>
        <translation>无法删除文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="471"/>
        <source>Source:</source>
        <translation>来源：</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="474"/>
        <source>Settings…</source>
        <translation>设置…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="475"/>
        <source>Configure WOLS catalog roots and per-cache folder mapping</source>
        <translation>配置 WOLS 目录根和缓存文件夹映射</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="478"/>
        <source>Re-scan WOLS catalog folders</source>
        <translation>重新扫描 WOLS 目录文件夹</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="479"/>
        <source>Build similarity index…</source>
        <translation>构建相似度索引…</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="480"/>
        <source>Walk every .ols / .kp / .bin under the configured roots and compute a fuzzy fingerprint for each.  Required for the Find Similar Files feature.  May take hours for terabyte collections; can be paused and resumed.</source>
        <translation>遍历已配置根目录下的每个 .ols / .kp / .bin 并计算模糊指纹。这是&quot;查找相似文件&quot;功能的必要条件。对于 TB 级文件集可能需要数小时；可暂停和恢复。</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="493"/>
        <source>Search:</source>
        <translation>搜索：</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="495"/>
        <source>e.g. BMW 320d EDC17</source>
        <translation>例如 BMW 320d EDC17</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="505"/>
        <source>Make</source>
        <translation>品牌</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="505"/>
        <source>Model</source>
        <translation>型号</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="505"/>
        <source>Engine</source>
        <translation>发动机</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="506"/>
        <source>Power</source>
        <translation>功率</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="506"/>
        <source>ECU make</source>
        <translation>ECU 品牌</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="506"/>
        <source>ECU model</source>
        <translation>ECU 型号</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="507"/>
        <source>File</source>
        <translation>文件</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="507"/>
        <source>Versions</source>
        <translation>版本</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="565"/>
        <source>(no Cache_*.db found — configure roots)</source>
        <translation>（未找到 Cache_*.db — 请配置根目录）</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="567"/>
        <source>Set WOLS catalog roots in Settings</source>
        <translation>在设置中配置 WOLS 目录根</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="587"/>
        <source>Error: %1</source>
        <translation>错误：%1</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="616"/>
        <source>%1 records</source>
        <translation>%1 条记录</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="638"/>
        <source>%1 / %2 records</source>
        <translation>%1 / %2 条记录</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="664"/>
        <source>WOLS catalog</source>
        <translation>WOLS 目录</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="665"/>
        <source>Could not locate %1.

%2

Use Settings to map %3 to its source folder, or add a scan-fallback root.</source>
        <translation>Could not locate %1.

%2

Use Settings to map %3 to its source folder, or add a scan-fallback root.</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="681"/>
        <location filename="../src/projectmanagerdlg.cpp" line="694"/>
        <location filename="../src/projectmanagerdlg.cpp" line="705"/>
        <source>WOLS Catalog settings</source>
        <translation>WOLS 目录设置</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="682"/>
        <source>Import path list from WinOLS&apos; ols.cfg?

This pulls every folder you configured in WinOLS&apos; &quot;Choose different path&quot; dialog and adds them as scan-fallback roots.  Existing scan-fallback entries are preserved.

Click No to configure paths manually instead.</source>
        <translation>Import path list from WinOLS&apos; ols.cfg?

This pulls every folder you configured in WinOLS&apos; &quot;Choose different path&quot; dialog and adds them as scan-fallback roots.  Existing scan-fallback entries are preserved.

Click No to configure paths manually instead.</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="695"/>
        <source>No paths found in ols.cfg (looked in %1).

Falling back to manual configuration.</source>
        <translation>No paths found in ols.cfg (looked in %1).

Falling back to manual configuration.</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="706"/>
        <source>Imported %1 new path(s) from ols.cfg (%2 already configured).

Total scan-fallback roots: %3.</source>
        <translation>Imported %1 new path(s) from ols.cfg (%2 already configured).

Total scan-fallback roots: %3.</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="719"/>
        <source>Pick a WinOLS database folder (contains Cache_*.db)</source>
        <translation>选择 WinOLS 数据库文件夹（包含 Cache_*.db）</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="729"/>
        <source>Pick the source folder for %1 (contains the .ols files)</source>
        <translation>选择 %1 的源文件夹（包含 .ols 文件）</translation>
    </message>
    <message>
        <location filename="../src/projectmanagerdlg.cpp" line="299"/>
        <source>File not found on disk</source>
        <translation>磁盘上未找到文件</translation>
    </message>
    <message>
        <source>Double-click a project to open it.</source>
        <translation>双击列表中的项目即可打开。</translation>
    </message>
    <message>
        <source>A2L calibration definitions are attached to this project.</source>
        <translation>此项目附带 A2L 标定定义。</translation>
    </message>
    <message>
        <source>WOLS Catalog lists files from an existing WinOLS project collection.</source>
        <translation>WOLS 目录用于浏览现有 WinOLS 项目库中的文件。</translation>
    </message>
    <message>
        <source>Open a saved RX14 project or browse a WinOLS catalog.</source>
        <translation>打开已保存的 RX14 项目，或浏览 WinOLS 项目目录。</translation>
    </message>
    <message>
        <source>Selected project</source>
        <translation>所选项目</translation>
    </message>
    <message>
        <source>Choose a project in the table.</source>
        <translation>在表格中选择一个项目。</translation>
    </message>
    <message>
        <source>Choose an import method</source>
        <translation>选择导入方式</translation>
    </message>
    <message>
        <source>Import from ols.cfg</source>
        <translation>从 ols.cfg 导入</translation>
    </message>
    <message>
        <source>Read the folder list from WinOLS and keep the scan folders already configured.</source>
        <translation>从 WinOLS 读取文件夹列表，并保留已配置的扫描文件夹。</translation>
    </message>
    <message>
        <source>Choose folders manually</source>
        <translation>手动选择文件夹</translation>
    </message>
    <message>
        <source>Choose the folder containing Cache_*.db. You can also locate the .ols files for the active catalog.</source>
        <translation>请选择包含 Cache_*.db 的文件夹。也可以为当前目录定位 .ols 文件。</translation>
    </message>
    <message>
        <source>Configure manually</source>
        <translation>手动配置</translation>
    </message>
    <message>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>ECU Model</source>
        <translation>ECU 型号</translation>
    </message>
    <message>
        <source>No Cache_*.db found</source>
        <translation>未找到 Cache_*.db</translation>
    </message>
    <message>
        <source>Open Settings to import WinOLS folders or choose a folder that contains Cache_*.db.</source>
        <translation>点击「设置」导入 WinOLS 的文件夹列表，或选择包含 Cache_*.db 的文件夹。</translation>
    </message>
    <message>
        <source>No local projects yet. Choose New Project to start.</source>
        <translation>还没有本地项目。点击「新建项目」开始。</translation>
    </message>
    <message>
        <source>No projects match. Try a shorter name or clear the search.</source>
        <translation>没有找到符合条件的项目。缩短关键词，或清空搜索框。</translation>
    </message>
    <message>
        <source>No matching records. Try a shorter search.</source>
        <translation>没有找到符合条件的记录。试试更短的关键词。</translation>
    </message>
    <message>
        <source>No WinOLS projects to display.</source>
        <translation>当前没有可显示的 WinOLS 项目。</translation>
    </message>
    <message>
        <source>Choose where RX14 should look for your WinOLS projects.</source>
        <translation>选择 RX14 从哪里读取 WinOLS 项目。</translation>
    </message>
    <message>
        <source>RX14 Projects (*.rx14proj);;All Files (*)</source>
        <translation>RX14 项目 (*.rx14proj);;所有文件 (*)</translation>
    </message>
</context>
<context>
    <name>ProjectPropertiesDialog</name>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="125"/>
        <source>Project Properties  —  %1</source>
        <translation>项目属性  —  %1</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="133"/>
        <source>e.g. John Q. Public</source>
        <translation>例如：张三</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="134"/>
        <source>e.g. 12345</source>
        <translation>例如：12345</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="135"/>
        <source>e.g. WES-H4900</source>
        <translation>例如：WES-H4900</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="136"/>
        <source>e.g. WAUZZZ8E35A2354</source>
        <translation>例如：WAUZZZ8E35A2354</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="140"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="736"/>
        <source>Passenger car</source>
        <translation>乘用车</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="140"/>
        <source>Truck</source>
        <translation>卡车</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="140"/>
        <source>Motorcycle</source>
        <translation>摩托车</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="141"/>
        <source>Bus</source>
        <translation>客车</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="141"/>
        <source>Agricultural</source>
        <translation>农业机械</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="141"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="161"/>
        <source>Other</source>
        <translation>其他</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="146"/>
        <source>e.g. Porsche</source>
        <translation>例如：保时捷</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="150"/>
        <source>e.g. Panamera S Hybrid</source>
        <translation>例如：Panamera S Hybrid</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="152"/>
        <source>e.g. 6</source>
        <translation>例如：6</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="153"/>
        <source>e.g. 4S</source>
        <translation>例如：4S</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="154"/>
        <source>e.g. R20</source>
        <translation>例如：R20</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="160"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="291"/>
        <source>Engine</source>
        <translation>发动机</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="160"/>
        <source>Gearbox</source>
        <translation>变速箱</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="160"/>
        <source>ABS</source>
        <translation>ABS</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="160"/>
        <source>Airbag</source>
        <translation>安全气囊</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="161"/>
        <source>Instrument</source>
        <translation>仪表</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="161"/>
        <source>Body</source>
        <translation>车身</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="165"/>
        <source>e.g. Bosch</source>
        <translation>例如：博世</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="179"/>
        <source>e.g. MED17.1</source>
        <translation>例如：MED17.1</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="196"/>
        <source>e.g. 03G906016GN</source>
        <translation>例如：03G906016GN</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="197"/>
        <source>e.g. 0281012113</source>
        <translation>例如：0281012113</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="198"/>
        <source>e.g. 518901</source>
        <translation>例如：518901</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="199"/>
        <source>e.g. 0003</source>
        <translation>例如：0003</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="204"/>
        <source>e.g. Deutz</source>
        <translation>例如：道依茨</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="205"/>
        <source>e.g. Z19DTH</source>
        <translation>例如：Z19DTH</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="206"/>
        <source>e.g. Turbo-Diesel</source>
        <translation>例如：涡轮柴油</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="207"/>
        <source>e.g. 2.0</source>
        <translation>例如：2.0</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="214"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="527"/>
        <source>Manual</source>
        <translation>手动</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="214"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="527"/>
        <source>Automatic</source>
        <translation>自动</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="214"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="527"/>
        <source>DSG/PDK</source>
        <translation>DSG/PDK</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="214"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="528"/>
        <source>CVT</source>
        <translation>CVT</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="214"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="528"/>
        <source>Switch gear</source>
        <translation>换挡</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="218"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="764"/>
        <source>in development</source>
        <translation>开发中</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="218"/>
        <source>released</source>
        <translation>已发布</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="218"/>
        <source>archived</source>
        <translation>已归档</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="218"/>
        <source>for sale</source>
        <translation>待售</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="218"/>
        <source>prototype</source>
        <translation>原型</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="227"/>
        <source>Notes…</source>
        <translation>备注…</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="234"/>
        <source>Name:</source>
        <translation>名称：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="235"/>
        <source>Customer nr.:</source>
        <translation>客户编号：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="236"/>
        <source>Licence:</source>
        <translation>许可证：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="237"/>
        <source>VIN:</source>
        <translation>VIN：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="238"/>
        <source>Client</source>
        <translation>客户</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="242"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="285"/>
        <source>Type:</source>
        <translation>类型：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="243"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="269"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="283"/>
        <source>Producer:</source>
        <translation>制造商：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="244"/>
        <source>Series:</source>
        <translation>系列：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="245"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="270"/>
        <source>Build:</source>
        <translation>版本：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="246"/>
        <source>Model:</source>
        <translation>型号：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="247"/>
        <source>Characteristic:</source>
        <translation>特性：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="248"/>
        <source>Model year:</source>
        <translation>车型年份：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="249"/>
        <source>Vehicle</source>
        <translation>车辆</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="254"/>
        <source>User %1:</source>
        <translation>用户 %1：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="485"/>
        <source>Fill in Producer and Build (ECU) to continue</source>
        <translation>请填写制造商和ECU型号以继续</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="837"/>
        <source>Detector: %1
Family: %2
HW: %3
SW: %4
Version: %5
Production: %6
Engine code: %7
ID block offset: %8
Raw ID: %9</source>
        <translation>检测器：%1
系列：%2
硬件：%3
软件：%4
版本：%5
生产号：%6
发动机代码：%7
ID 块偏移：%8
原始 ID：%9</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="670"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="680"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="720"/>
        <source>Auto-detect ECU</source>
        <translation>自动检测 ECU</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="268"/>
        <source>Use:</source>
        <translation>用途：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="271"/>
        <source>ECU-Nr. Prod.:</source>
        <translation>ECU 编号（产品）：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="272"/>
        <source>ECU-Nr. ECU.:</source>
        <translation>ECU 编号（ECU）：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="273"/>
        <source>Software:</source>
        <translation>软件：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="274"/>
        <source>...version:</source>
        <translation>...版本：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="275"/>
        <source>Processor:</source>
        <translation>处理器：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="276"/>
        <source>8-Bit sum:</source>
        <translation>8 位校验和：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="277"/>
        <source>ECU</source>
        <translation>ECU</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="284"/>
        <source>Motorcode:</source>
        <translation>发动机代码：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="287"/>
        <source>Output:</source>
        <translation>功率：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="288"/>
        <source>Max. Torque:</source>
        <translation>最大扭矩：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="289"/>
        <source>Emission:</source>
        <translation>排放：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="290"/>
        <source>Transmission:</source>
        <translation>变速器：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="302"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="315"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="317"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="320"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="322"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="326"/>
        <source>—</source>
        <translation>—</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="306"/>
        <source>(not saved yet)</source>
        <translation>（尚未保存）</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="332"/>
        <source>ROM file:</source>
        <translation>ROM 文件：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="334"/>
        <source>Folder:</source>
        <translation>文件夹：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="335"/>
        <source>Created:</source>
        <translation>创建时间：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="336"/>
        <location filename="../src/projectpropertiesdlg.cpp" line="338"/>
        <source>...by:</source>
        <translation>...由：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="337"/>
        <source>Changed:</source>
        <translation>修改时间：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="339"/>
        <source>Software size:</source>
        <translation>软件大小：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="340"/>
        <source>Project type:</source>
        <translation>项目类型：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="341"/>
        <source>Map lang.:</source>
        <translation>地图语言：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="342"/>
        <source>Project</source>
        <translation>项目</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="348"/>
        <source>Notes</source>
        <translation>备注</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="374"/>
        <source>Finish</source>
        <translation>完成</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="671"/>
        <source>This project has no ROM data loaded.</source>
        <translation>此项目未加载 ROM 数据。</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="681"/>
        <source>No detector matched. The ROM does not contain any of the 73 known ECU family anchors.</source>
        <translation>没有匹配的检测器。ROM 不包含 73 个已知 ECU 系列锚点中的任何一个。</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="721"/>
        <source>ECU detected: %1
%2 field(s) updated.</source>
        <translation>已检测到 ECU：%1
已更新 %2 个字段。</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="333"/>
        <source>File:</source>
        <translation>文件：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="255"/>
        <source>User
defined</source>
        <translation>用户
自定义</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="286"/>
        <source>Displacement:</source>
        <translation>排量：</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="377"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <source>User defined</source>
        <translation>用户自定义</translation>
    </message>
    <message>
        <source>VIN is the vehicle identification number.</source>
        <translation>VIN 是车辆识别代号，也叫车架号。</translation>
    </message>
    <message>
        <source>Part number assigned by the vehicle manufacturer.</source>
        <translation>整车厂分配的零件编号。</translation>
    </message>
    <message>
        <source>Part number assigned by the ECU manufacturer.</source>
        <translation>ECU 制造商分配的零件编号。</translation>
    </message>
    <message>
        <source>Software identifier recorded for this ECU.</source>
        <translation>此 ECU 对应的软件编号。</translation>
    </message>
    <message>
        <source>Read-only sum of the ROM bytes.</source>
        <translation>ROM 字节加总值，此处仅供查看。</translation>
    </message>
    <message>
        <source>ECU model:</source>
        <translation>ECU 型号：</translation>
    </message>
    <message>
        <source>ECU producer and model are required.</source>
        <translation>请填写 ECU 制造商和型号。</translation>
    </message>
    <message>
        <source>Required — choose or enter a value.</source>
        <translation>必填，请选择或输入一个值。</translation>
    </message>
    <message>
        <source>Project Properties</source>
        <translation>项目属性</translation>
    </message>
    <message>
        <source>ECU and engine</source>
        <translation>ECU 与发动机</translation>
    </message>
    <message>
        <source>Vehicle and client</source>
        <translation>车辆与客户</translation>
    </message>
    <message>
        <source>Project and notes</source>
        <translation>项目与备注</translation>
    </message>
    <message>
        <source>RX14 reads these details from the current ROM when it can.</source>
        <translation>RX14 会尝试从当前 ROM 中读取这些信息。</translation>
    </message>
    <message>
        <source>Record noteworthy versions, changes, or test observations…</source>
        <translation>记录版本、变更内容或试验情况…</translation>
    </message>
    <message>
        <source>Created by:</source>
        <translation>创建人：</translation>
    </message>
    <message>
        <source>Modified by:</source>
        <translation>修改人：</translation>
    </message>
    <message>
        <source>Project Details</source>
        <translation>项目信息</translation>
    </message>
    <message>
        <source>License plate:</source>
        <translation>车牌号：</translation>
    </message>
    <message>
        <source>Vehicle maker part no.:</source>
        <translation>整车厂零件编号：</translation>
    </message>
    <message>
        <source>ECU maker part no.:</source>
        <translation>ECU 厂商零件编号：</translation>
    </message>
    <message>
        <source>Software number:</source>
        <translation>软件编号：</translation>
    </message>
    <message>
        <source>Software version:</source>
        <translation>软件版本：</translation>
    </message>
    <message>
        <source>ROM byte sum:</source>
        <translation>ROM 字节加总：</translation>
    </message>
    <message>
        <source>Calibration map language:</source>
        <translation>标定图语言：</translation>
    </message>
    <message>
        <source>VIN is the vehicle identification number, also called the chassis number.</source>
        <translation>VIN 是车辆识别代号，也叫车架号。</translation>
    </message>
    <message>
        <source>Project folder</source>
        <translation>项目所在文件夹</translation>
    </message>
    <message>
        <source>%1 bytes (%2 KiB)</source>
        <translation>%1 字节（%2 KiB）</translation>
    </message>
    <message>
        <source>These fields are saved as project details.</source>
        <translation>这些字段只保存为项目资料。</translation>
    </message>
</context>
<context>
    <name>ProjectView</name>
    <message>
        <source>Enter a hexadecimal address, for example 0x1A0.</source>
        <translation>请输入十六进制地址，例如 0x1A0。</translation>
    </message>
    <message>
        <source>Open a ROM with data before going to an address.</source>
        <translation>请先打开一份包含数据的 ROM，再跳转到指定地址。</translation>
    </message>
    <message>
        <source>Address %1 is outside this ROM. The last file offset is %2.</source>
        <translation>地址 %1 超出这份 ROM 的范围。最后一个字节的文件偏移是 %2。</translation>
    </message>
    <message>
        <source>Address %1</source>
        <translation>地址 %1</translation>
    </message>
    <message>
        <source>Address %1 · file offset %2</source>
        <translation>地址 %1 · 文件偏移 %2</translation>
    </message>
    <message>
        <source>Go to ROM address</source>
        <translation>跳转到 ROM 地址</translation>
    </message>
    <message>
        <source>Enter a hexadecimal address or file offset, for example 0x1A0, then press Enter. A file offset counts bytes from the start of the file.</source>
        <translation>输入十六进制地址或文件偏移，例如 0x1A0，再按回车。文件偏移从文件首字节 0 算起。</translation>
    </message>
    <message>
        <source>Each address identifies bytes in the ROM. Drag the overview strip on the right to move through the file.</source>
        <translation>地址标出字节的位置。拖动右侧缩略条，可以跳到文件的其他位置。</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="42"/>
        <location filename="../src/projectview.cpp" line="271"/>
        <location filename="../src/projectview.cpp" line="605"/>
        <source>No project</source>
        <translation>无项目</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="54"/>
        <location filename="../src/projectview.cpp" line="606"/>
        <source>Version:</source>
        <translation>版本：</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="59"/>
        <source>Switch between saved ROM version snapshots</source>
        <translation>在已保存的 ROM 版本快照之间切换</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="62"/>
        <location filename="../src/projectview.cpp" line="607"/>
        <source>+ Version</source>
        <translation>+ 版本</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="63"/>
        <source>Snapshot the current ROM state as a named version</source>
        <translation>将当前 ROM 状态保存为命名版本快照</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="68"/>
        <location filename="../src/projectview.cpp" line="608"/>
        <source>Compare with:</source>
        <translation>对比版本：</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="74"/>
        <source>Select ROM to compare against current data</source>
        <translation>选择ROM与当前数据进行比较</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="78"/>
        <location filename="../src/projectview.cpp" line="609"/>
        <source>Go to:</source>
        <translation>转到：</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="110"/>
        <location filename="../src/projectview.cpp" line="611"/>
        <source>Text</source>
        <translation>文本</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="111"/>
        <location filename="../src/projectview.cpp" line="612"/>
        <source>2d</source>
        <translation>2D</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="112"/>
        <location filename="../src/projectview.cpp" line="613"/>
        <source>3d</source>
        <translation>3D</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="144"/>
        <source>Open &quot;Current (working)&quot; in new window</source>
        <translation>在新窗口中打开&quot;当前（工作版本）&quot;</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="151"/>
        <source>Version %1</source>
        <translation>版本 %1</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="154"/>
        <source>Open &quot;%1&quot; in new window</source>
        <translation>在新窗口中打开 &quot;%1&quot;</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="160"/>
        <source>(no extra versions)</source>
        <translation>（无额外版本）</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="194"/>
        <source>Hex edit</source>
        <translation>编辑十六进制数据</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="228"/>
        <source>Waveform edit</source>
        <translation>编辑波形对应数据</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="249"/>
        <source>Ctrl+1</source>
        <translation>Ctrl+1</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="251"/>
        <source>Ctrl+2</source>
        <translation>Ctrl+2</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="253"/>
        <source>Ctrl+3</source>
        <translation>Ctrl+3</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="431"/>
        <source>★  Current (working)</source>
        <translation>★  当前（工作中）</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="442"/>
        <source>Restore Version</source>
        <translation>恢复版本</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="444"/>
        <source>Restore snapshot &lt;b&gt;%1&lt;/b&gt;?</source>
        <translation>恢复快照 &lt;b&gt;%1&lt;/b&gt;？</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="446"/>
        <source>Unsaved changes to the current ROM will be lost.</source>
        <translation>当前 ROM 中未保存的更改将丢失。</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="447"/>
        <source>Discard &amp;&amp; Restore</source>
        <translation>放弃并恢复</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="466"/>
        <source>Save Version</source>
        <translation>保存版本</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="467"/>
        <source>Enter a name for this snapshot:</source>
        <translation>输入此快照的名称：</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="492"/>
        <source>%1  [%2 modified]</source>
        <translation>%1  [已修改 %2 处]</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="515"/>
        <source>None</source>
        <translation>无</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="518"/>
        <source>Original</source>
        <translation>原始</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="535"/>
        <source>[Version] %1  (%2)</source>
        <translation>[版本] %1  (%2)</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="616"/>
        <location filename="../src/projectview.cpp" line="734"/>
        <source>No maps in this project yet</source>
        <translation>此项目暂无映射图</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="618"/>
        <source>Import an A2L file to get characteristic-named maps, or run Auto-detect Maps to scan the ROM for likely candidates.</source>
        <translation>导入 A2L 文件以获得带特征名的映射图，或运行&quot;自动检测映射图&quot;扫描 ROM 寻找候选项。</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="620"/>
        <location filename="../src/projectview.cpp" line="758"/>
        <location filename="../src/projectview.cpp" line="768"/>
        <source>Import A2L…</source>
        <translation>导入 A2L…</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="622"/>
        <location filename="../src/projectview.cpp" line="746"/>
        <source>Import an A2L file to get characteristic-named maps. Auto-detection is already running in the background — its results will appear here as they&apos;re found.</source>
        <translation>导入 A2L 文件以获得带特征名的映射图。自动检测已在后台运行 — 结果将在找到时显示在此处。</translation>
    </message>
    <message>
        <location filename="../src/projectview.cpp" line="706"/>
        <source>Dismiss — don&apos;t show this hint again for this project</source>
        <translation>关闭 — 不再为此项目显示此提示</translation>
    </message>
    <message>
        <source>Hex</source>
        <translation>十六进制</translation>
    </message>
    <message>
        <source>2D Waveform</source>
        <translation>2D 波形</translation>
    </message>
    <message>
        <source>3D Map</source>
        <translation>3D 标定图</translation>
    </message>
    <message>
        <source>View the ROM file as addresses and raw bytes.</source>
        <translation>地址是字节在 ROM 文件中的位置。原始字节是文件里直接存放的数值。</translation>
    </message>
    <message>
        <source>View the ROM data as a waveform to compare changes and spot patterns.</source>
        <translation>把 ROM 中的数值连成曲线，方便比较改动、寻找数值变化的位置。</translation>
    </message>
    <message>
        <source>View the selected calibration map as a 3D surface.</source>
        <translation>用三维曲面查看已选标定图的数值分布。</translation>
    </message>
    <message>
        <source>Jump to an address in the ROM file. Enter a hex value such as 0x1A000 and press Enter.</source>
        <translation>定位到 ROM 文件的地址。输入 0x1A000 这类十六进制值，再按回车。</translation>
    </message>
    <message>
        <source>A2L describes the names, addresses, axes, and units of calibration maps.</source>
        <translation>A2L 是标定描述文件，记录标定图的名称、地址、坐标轴和单位。</translation>
    </message>
    <message>
        <source>Import an A2L file to give maps their names, axes, and units. Candidate maps appear as the background scan finds them.</source>
        <translation>导入 A2L 描述文件，补充标定图的名称、坐标轴和单位。后台扫描找到的候选标定图会自动出现。</translation>
    </message>
    <message>
        <source>Drag to rotate the calibration surface. Scroll to zoom.</source>
        <translation>曲面的高低代表数值大小。拖动旋转，滚动缩放。</translation>
    </message>
    <message>
        <source>A version snapshot preserves the current ROM for later comparison.</source>
        <translation>版本快照保存当前 ROM，方便日后比较。</translation>
    </message>
    <message>
        <source>Working ROM:</source>
        <translation>工作 ROM：</translation>
    </message>
    <message>
        <source>Save snapshot…</source>
        <translation>保存快照…</translation>
    </message>
    <message>
        <source>Compare to:</source>
        <translation>对照 ROM：</translation>
    </message>
    <message>
        <source>Selecting a saved snapshot asks to restore it as the working ROM.</source>
        <translation>选择已保存的快照后，会先请你确认是否用它替换工作 ROM。</translation>
    </message>
    <message>
        <source>Choose a reference to highlight differences without modifying the working ROM.</source>
        <translation>选择对照版本会标出不同之处，工作 ROM 的数据保持原样。</translation>
    </message>
    <message>
        <source>Current (working)</source>
        <translation>当前（工作中）</translation>
    </message>
    <message>
        <source>Middle-drag to pan. Left-drag to select. Shift + left-drag changes the working ROM as you draw.</source>
        <translation>中键拖动平移，左键拖动选区。按住 Shift 用左键绘制时，会立即改写工作 ROM。</translation>
    </message>
    <message>
        <source>Undo ROM Edit</source>
        <translation>撤销 ROM 编辑</translation>
    </message>
    <message>
        <source>Undo the latest change to this ROM, including a drawn stroke.</source>
        <translation>撤销这份 ROM 的上一次编辑，也可以撤销一整笔绘制。</translation>
    </message>
</context>
<context>
    <name>QObject</name>
    <message>
        <location filename="../src/romlinker.cpp" line="67"/>
        <source>Phase 1: searching for exact map fingerprints…</source>
        <translation>阶段1：搜索精确地图指纹…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="106"/>
        <source>Phase 2: computing dominant address delta…</source>
        <translation>阶段2：计算主导地址偏移量…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="119"/>
        <source>Phase 3: fuzzy search for unmatched maps…</source>
        <translation>阶段3：模糊搜索未匹配地图…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="168"/>
        <source>Phase 4: locating axis data independently…</source>
        <translation>阶段 4：独立定位轴数据…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="209"/>
        <source>Phase 3.5: recovering unmatched maps via axis data…</source>
        <translation>阶段 3.5：通过轴数据恢复未匹配地图…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="249"/>
        <source>Phase 5: neighbour-interpolated delta for remaining maps…</source>
        <translation>阶段 5：对剩余 MAP 进行邻近插值偏移…</translation>
    </message>
    <message>
        <location filename="../src/romlinker.cpp" line="317"/>
        <source>Done — %1/%2 maps linked (delta: %3%4), %5 axes located</source>
        <translation>完成 — 已链接 %1/%2 个地图（增量：%3%4），已定位 %5 个轴</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="81"/>
        <source>Map packs (*.rxpack)</source>
        <translation>地图包 (*.rxpack)</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="82"/>
        <source>CSV map list (*.csv)</source>
        <translation>CSV 地图列表 (*.csv)</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="85"/>
        <source>Import Map Pack</source>
        <translation>导入图表包</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="87"/>
        <source>All files (*)</source>
        <translation>所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/mappackdlg.cpp" line="97"/>
        <source>Import failed</source>
        <translation>导入失败</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="1174"/>
        <location filename="../src/mainwindow.cpp" line="1284"/>
        <location filename="../src/mainwindow.cpp" line="2306"/>
        <source>Translating maps…  %1 / %2</source>
        <translation>正在转换 MAP…  %1 / %2</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10254"/>
        <source>No active project view.</source>
        <translation>无活动项目视图。</translation>
    </message>
    <message>
        <location filename="../src/mainwindow.cpp" line="10276"/>
        <source>Select a map (or drag a range in the waveform / hex view) first.</source>
        <translation>请先选择标定图（或在波形/十六进制视图中拖拽范围）。</translation>
    </message>
    <message>
        <location filename="../src/projectpropertiesdlg.cpp" line="472"/>
        <source>Required — pick an ECU before continuing</source>
        <translation>必填 — 请先选择ECU</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="64"/>
        <source>Building similarity index</source>
        <translation>正在构建相似度索引</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="103"/>
        <source>Indexing ROM fingerprints</source>
        <translation>正在索引 ROM 指纹</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="107"/>
        <source>Computing similarity fingerprints for every .ols / .kp / .bin below the configured WinOLS roots.  This is a one-time scan; subsequent searches will be instant.</source>
        <translation>正在为已配置的 WinOLS 根目录下的每个 .ols / .kp / .bin 计算相似度指纹。这是一次性扫描；后续搜索将即时完成。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="135"/>
        <source>Files</source>
        <translation>文件</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="136"/>
        <source>Rate</source>
        <translation>速率</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="137"/>
        <source>Elapsed</source>
        <translation>已用时间</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="138"/>
        <source>ETA</source>
        <translation>预计时间</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="142"/>
        <source>Currently</source>
        <translation>当前</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="145"/>
        <source>preparing scan…</source>
        <translation>正在准备扫描…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="153"/>
        <source>Recent activity</source>
        <translation>最近活动</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="162"/>
        <source>Safe to leave running overnight.  Press Pause to suspend, Cancel to stop early — already-processed files are kept.</source>
        <translation>可以放心过夜运行。按暂停挂起，按取消提前停止 — 已处理的文件会保留。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="171"/>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="190"/>
        <source>Pause</source>
        <translation>暂停</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="173"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="189"/>
        <source>Resume</source>
        <translation>继续</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="192"/>
        <source>Paused.  No files are being read.  Click Resume to continue.</source>
        <translation>已暂停。未在读取文件。点击继续以恢复。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="194"/>
        <source>Safe to leave running overnight.  Press Pause to suspend, Cancel to stop.</source>
        <translation>可以放心过夜运行。按暂停挂起，按取消停止。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="200"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="201"/>
        <source>Stopping after the current file finishes…</source>
        <translation>当前文件完成后停止…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="268"/>
        <source>done</source>
        <translation>完成</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="291"/>
        <source>Cancelled by user.  %1 files indexed.</source>
        <translation>用户已取消。已索引 %1 个文件。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="293"/>
        <source>Done — %1 files indexed and ready to query.</source>
        <translation>完成 — 已索引 %1 个文件，可以查询。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="298"/>
        <source>You can close this dialog.</source>
        <translation>可以关闭此对话框。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="300"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="730"/>
        <source>Copying WinOLS catalog: %1</source>
        <translation>正在复制 WinOLS 目录:%1</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="52"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="32"/>
        <source>All agree</source>
        <translation>全部一致</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="53"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="33"/>
        <source>Strong</source>
        <translation>强</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="54"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="34"/>
        <source>Majority</source>
        <translation>多数</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="55"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="35"/>
        <source>Disputed</source>
        <translation>存在分歧</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="56"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="36"/>
        <source>Outlier</source>
        <translation>离群</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="57"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="37"/>
        <source>Checksum</source>
        <translation>校验和</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="58"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="38"/>
        <source>Erase</source>
        <translation>擦除</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="66"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="46"/>
        <source>Scalar</source>
        <translation>标量</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="67"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="47"/>
        <source>Curve</source>
        <translation>曲线</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="68"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="48"/>
        <source>Map</source>
        <translation>地图</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="69"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="49"/>
        <source>Large map</source>
        <translation>大地图</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaEngine.cpp" line="229"/>
        <location filename="../src/lua/LuaApi_Global.cpp" line="274"/>
        <source>Lua script</source>
        <translation>Lua 脚本</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Http.cpp" line="109"/>
        <source>Lua script wants HTTP access</source>
        <translation>Lua 脚本请求 HTTP 访问</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Http.cpp" line="110"/>
        <source>&lt;b&gt;Allow HTTP request to:&lt;/b&gt;&lt;br&gt;&lt;code&gt;%1&lt;/code&gt;?</source>
        <translation>&lt;b&gt;允许向以下主机发起 HTTP 请求:&lt;/b&gt;&lt;br&gt;&lt;code&gt;%1&lt;/code&gt;?</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Http.cpp" line="112"/>
        <source>The script can upload files (including project data) to this host. Only allow hosts you trust.</source>
        <translation>该脚本可向此主机上传文件(包括项目数据)。请仅允许您信任的主机。</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Http.cpp" line="115"/>
        <source>Allow this time</source>
        <translation>本次允许</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Http.cpp" line="117"/>
        <source>Always allow this host</source>
        <translation>始终允许此主机</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="209"/>
        <source>List All Tabs</source>
        <translation>列出所有标签页</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="220"/>
        <source>Detach Group</source>
        <translation>将这组标签页移到独立窗口</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="247"/>
        <source>Minimize</source>
        <translation>最小化</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="274"/>
        <source>Close Tab</source>
        <translation>关闭标签页</translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="28"/>
        <source>Value was clamped to the cell range</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="29"/>
        <source>Cell lies outside the ROM data</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="30"/>
        <source>NaN and infinity cannot be written</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="31"/>
        <source>Scaling cannot convert this value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="304"/>
        <source>Enter a raw value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="313"/>
        <source>Invalid raw decimal value</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/mapvaluecodec.cpp" line="329"/>
        <source>Raw hexadecimal value does not fit this cell</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/configdialog.cpp" line="780"/>
        <source>Custom</source>
        <translation type="unfinished">自定义</translation>
    </message>
    <message>
        <location filename="../src/lua/LuaApi_Project.cpp" line="182"/>
        <source>Lua script write</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>RomCompareDlg</name>
    <message>
        <source>No linked map has an adopted address. Open Byte Diff to view the raw bytes.</source>
        <translation>这份 ROM 暂无已采用的标定图地址。可打开字节差异查看原始数据。</translation>
    </message>
    <message>
        <source>%1 of %2 linked maps changed · Only adopted addresses are compared</source>
        <translation>%2 张已关联的标定图中有 %1 张变化 · 仅比较已采用的地址</translation>
    </message>
    <message>
        <source>No numeric delta could be read for %1 changed cells.</source>
        <translation>有 %1 个已变化的格子无法计算数值差。</translation>
    </message>
    <message>
        <source>Stored bytes: %1</source>
        <translation>存储字节：%1</translation>
    </message>
    <message>
        <source>Δ %1</source>
        <translation>差值 %1</translation>
    </message>
    <message>
        <source>Change from the reference value: %1</source>
        <translation>与参考值的差：%1</translation>
    </message>
    <message>
        <source>A numeric change is unavailable for these bytes.</source>
        <translation>这些字节发生了变化，无法换算出数值差。</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="35"/>
        <source>Compare  —  %1  vs  %2</source>
        <translation>比较 — %1 与 %2</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="54"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="92"/>
        <source>Create Patch Script…</source>
        <translation>创建补丁脚本…</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="93"/>
        <source>Generate a .rxpatch script from these differences and open the script editor</source>
        <translation>从这些差异生成 .rxpatch 脚本并打开脚本编辑器</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="99"/>
        <source>Export Map Pack…</source>
        <translation>导出地图包…</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="100"/>
        <source>Save the modified maps as a .rxpack file that can be applied to other ROMs</source>
        <translation>将修改后的地图保存为 .rxpack 文件，可应用于其他 ROM</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="114"/>
        <source>Create Patch</source>
        <translation>创建补丁</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="120"/>
        <source>&lt;b&gt;What should the patch include?&lt;/b&gt;</source>
        <translation>&lt;b&gt;补丁应包含哪些内容？&lt;/b&gt;</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="125"/>
        <source>Maps only  (cross-ECU compatible)</source>
        <translation>仅地图（跨 ECU 兼容）</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="126"/>
        <source>Only includes A2L map cell changes.
Safe to apply to any ECU with the same map layout.
You will need to recalculate checksums separately.</source>
        <translation>仅包含 A2L 地图单元更改。
可安全应用于具有相同地图布局的任何 ECU。
您需要单独重新计算校验和。</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="136"/>
        <source>Full patch  (exact reproduction — same ECU only)</source>
        <translation>完整补丁（精确复制 — 仅限同款 ECU）</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="137"/>
        <source>Also includes checksum/CRC bytes outside map regions.
Reproduces the target ROM byte-for-byte.
WARNING: Only apply to the same ECU variant and base ROM.</source>
        <translation>还包含地图区域外的校验和/CRC 字节。
逐字节复制目标 ROM。
警告：仅限应用于同款 ECU 变体和基础 ROM。</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="146"/>
        <source>&lt;small style=&apos;color:#8b949e;&apos;&gt;The %1 ROM has byte differences outside A2L maps (likely ECU-specific checksums). A full patch captures these for exact reproduction but will produce incorrect checksums if applied to a different base ROM.&lt;/small&gt;</source>
        <translation>&lt;small style=&apos;color:#8b949e;&apos;&gt;%1 ROM 在 A2L 地图外存在字节差异（可能是 ECU 专用校验和）。完整补丁可捕获这些差异以精确复制，但应用于不同基础 ROM 时会产生错误的校验和。&lt;/small&gt;</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="160"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="197"/>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="197"/>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="197"/>
        <source>Changed cells</source>
        <translation>改动格数</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="197"/>
        <source>Max Δ</source>
        <translation>最大差值</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="197"/>
        <source>Avg Δ</source>
        <translation>平均差值</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="219"/>
        <source>Reference: %1</source>
        <translation>参考：%1</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="241"/>
        <source>Compare: %1</source>
        <translation>比较：%1</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="268"/>
        <source>Map Differences  (%1)</source>
        <translation>标定图差异（%1）</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="320"/>
        <source>&lt;b&gt;%1&lt;/b&gt; of &lt;b&gt;%2&lt;/b&gt; maps have differences.  Reference: &lt;span style=&apos;color:#58a6ff;&apos;&gt;%3&lt;/span&gt;   Compare: &lt;span style=&apos;color:#d29a22;&apos;&gt;%4&lt;/span&gt;</source>
        <translation>&lt;b&gt;%2&lt;/b&gt;个地图中有&lt;b&gt;%1&lt;/b&gt;个存在差异。参考：&lt;span style=&apos;color:#58a6ff;&apos;&gt;%3&lt;/span&gt;   比较：&lt;span style=&apos;color:#d29a22;&apos;&gt;%4&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="527"/>
        <source>Byte-level differences between the two ROMs (same-length comparison):</source>
        <translation>两个ROM之间的字节级差异（等长比较）：</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="537"/>
        <source>Byte Diff  (%1 bytes)</source>
        <translation>字节差异  (%1字节)</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="412"/>
        <source>Reference: %1   —   %2</source>
        <translation>参考：%1   —   %2</translation>
    </message>
    <message>
        <location filename="../src/romcomparedlg.cpp" line="413"/>
        <source>Compare: %1   —   %2</source>
        <translation>比较：%1   —   %2</translation>
    </message>
    <message>
        <source>Select a map to compare its values below. Δ is the difference from the reference value.</source>
        <translation>选择一张标定图，在下方对照两份数值。Δ 表示与参考值的差值。</translation>
    </message>
    <message>
        <source>The %1 ROM has byte differences outside A2L maps (likely ECU-specific checksums). A full patch captures these for exact reproduction but will produce incorrect checksums if applied to a different base ROM.</source>
        <translation>%1 ROM 在 A2L 标定图之外也有字节差异，可能来自该 ECU 的校验和。完整补丁会保留这些差异，应用到不同的基础 ROM 时会产生不正确的校验和。</translation>
    </message>
    <message>
        <source>&lt;b&gt;%1&lt;/b&gt; of &lt;b&gt;%2&lt;/b&gt; maps have differences.  Reference: %3   Compare: %4</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; 张标定图有差异，共 &lt;b&gt;%2&lt;/b&gt; 张。参考 ROM：%3　比较 ROM：%4</translation>
    </message>
    <message>
        <source>ROM comparison</source>
        <translation>ROM 比较</translation>
    </message>
    <message>
        <source>Compare %1 against %2 by calibration map or by individual bytes.</source>
        <translation>按标定图或单个字节，对比 %1 与 %2。</translation>
    </message>
    <message>
        <source>Map cells only</source>
        <translation>仅标定图单元格</translation>
    </message>
    <message>
        <source>Full patch (same ECU)</source>
        <translation>完整补丁（同一 ECU）</translation>
    </message>
    <message>
        <source>Include the changed A2L cells. Checksums are handled separately.</source>
        <translation>包含有差异的 A2L 标定图单元格。校验和需另行处理。</translation>
    </message>
    <message>
        <source>Include byte differences outside the maps. Use the same ECU variant and base ROM.</source>
        <translation>同时包含标定图之外的字节差异。请使用相同的 ECU 型号和基础 ROM。</translation>
    </message>
    <message>
        <source>Number of cells that changed, followed by the total number of cells.</source>
        <translation>先看改动了几格，再看标定图总共有几格。</translation>
    </message>
    <message>
        <source>Largest change in one cell, regardless of direction.</source>
        <translation>单个格子变化的最大幅度，增加或减少都按正数计算。</translation>
    </message>
    <message>
        <source>Average change in magnitude across all cells, including unchanged cells.</source>
        <translation>把全表每格的变化幅度加起来再除以格数。原样的格子按零算。</translation>
    </message>
    <message>
        <source>Review the changed calibration maps or compare individual bytes at matching addresses.</source>
        <translation>查看有改动的标定图，或按同一地址逐字节对照。</translation>
    </message>
    <message>
        <source>Reference ROM</source>
        <translation>参考 ROM</translation>
    </message>
    <message>
        <source>Comparison ROM</source>
        <translation>比较 ROM</translation>
    </message>
    <message>
        <source>No changed calibration maps to show. Open Byte Diff to review changes outside the map definitions.</source>
        <translation>没有标定图改动。可切到「字节差异」查看标定图范围以外的变化。</translation>
    </message>
    <message>
        <source>%1 of %2 calibration maps changed</source>
        <translation>共 %2 张标定图，%1 张有改动</translation>
    </message>
    <message>
        <source>Orange marks different values at the same address. The accent color marks bytes present in only one ROM. Scroll to move both views.</source>
        <translation>橙色标出同一地址上不同的字节，强调色标出仅一份 ROM 中有的字节。滚动时两份数据同步移动。</translation>
    </message>
</context>
<context>
    <name>RomLinkDialog</name>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="24"/>
        <source>Link ROM to Project — %1</source>
        <translation>将ROM链接到项目 — %1</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="38"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="39"/>
        <source>Link</source>
        <translation>链接</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="75"/>
        <source>&lt;b&gt;Step 1 — Select a ROM file to link.&lt;/b&gt;&lt;br&gt;The linker will locate each A2L map in the target ROM automatically.</source>
        <translation>&lt;b&gt;第1步 — 选择要链接的ROM文件。&lt;/b&gt;&lt;br&gt;链接器将自动在目标ROM中定位每个A2L地图。</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="88"/>
        <source>Path to .bin / .hex ROM file…</source>
        <translation>.bin/.hex ROM文件路径…</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="89"/>
        <source>Browse…</source>
        <translation>浏览…</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="96"/>
        <source>e.g. Panamera ORI</source>
        <translation>例如 Panamera ORI</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="98"/>
        <source>Mark as reference / factory ROM</source>
        <translation>标记为参考/出厂ROM</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="101"/>
        <source>ROM file:</source>
        <translation>ROM文件：</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="102"/>
        <source>Label:</source>
        <translation>标签：</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="144"/>
        <source>Map</source>
        <translation>地图</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="144"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="144"/>
        <source>Confidence</source>
        <translation>置信度</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="144"/>
        <source>Address in Target</source>
        <translation>目标地址</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="165"/>
        <source>Exact</source>
        <translation>精确</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="167"/>
        <source>Fuzzy</source>
        <translation>模糊</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="169"/>
        <source>Not found</source>
        <translation>未找到</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="177"/>
        <source>—</source>
        <translation>—</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="192"/>
        <source>Select ROM File</source>
        <translation>选择 ROM 文件</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="193"/>
        <source>ROM files (*.bin *.hex *.rom *.ori *.mpc);;All files (*)</source>
        <translation>ROM 文件 (*.bin *.hex *.rom *.ori *.mpc);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="209"/>
        <source>No file</source>
        <translation>无文件</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="209"/>
        <source>Please select a ROM file first.</source>
        <translation>请先选择ROM文件。</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="216"/>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="216"/>
        <source>Cannot open file:
%1</source>
        <translation>无法打开文件：
%1</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="223"/>
        <source>No reference ROM</source>
        <translation>没有参考ROM</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="224"/>
        <source>The project has no ROM data loaded yet.
Please load the reference HEX file into the project first.</source>
        <translation>项目尚未加载ROM数据。
请先将参考HEX文件加载到项目中。</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="260"/>
        <source>&lt;b&gt;Linking complete.&lt;/b&gt;  Matched &lt;b&gt;%1&lt;/b&gt; of &lt;b&gt;%2&lt;/b&gt; maps.  Dominant address delta: &lt;b&gt;%3%4&lt;/b&gt;  &lt;span style=&apos;color:#8b949e;&apos;&gt;(click Accept to add this ROM to the project)&lt;/span&gt;</source>
        <translation>&lt;b&gt;链接完成。&lt;/b&gt;  匹配了&lt;b&gt;%2&lt;/b&gt;个地图中的&lt;b&gt;%1&lt;/b&gt;个。  主导地址偏移量：&lt;b&gt;%3%4&lt;/b&gt;  &lt;span style=&apos;color:#8b949e;&apos;&gt;（点击接受将此ROM添加到项目）&lt;/span&gt;</translation>
    </message>
    <message>
        <location filename="../src/romlinkdialog.cpp" line="269"/>
        <source>Accept</source>
        <translation>接受</translation>
    </message>
    <message>
        <source>A name to recognize this ROM later when choosing a comparison source.</source>
        <translation>为这份 ROM 起一个好辨认的名称，之后选择比较对象时会显示。</translation>
    </message>
    <message>
        <source>Confidence describes how closely the target data matched the reference map. Check lower-confidence results before using them.</source>
        <translation>置信度表示目标数据与参考标定图的匹配程度。置信度较低的结果请先核对再使用。</translation>
    </message>
    <message>
        <source>Select a ROM to link</source>
        <translation>选择要关联的 ROM</translation>
    </message>
    <message>
        <source>RX14 searches the target ROM for the calibration maps defined by the project’s A2L.</source>
        <translation>RX14 会在目标 ROM 中查找项目 A2L 定义的标定图。</translation>
    </message>
    <message>
        <source>Target ROM</source>
        <translation>目标 ROM</translation>
    </message>
    <message>
        <source>Review linked maps</source>
        <translation>查看关联结果</translation>
    </message>
    <message>
        <source>Link summary</source>
        <translation>关联摘要</translation>
    </message>
    <message>
        <source>Matched maps: %1 / %2 · Dominant address offset: %3%4</source>
        <translation>已匹配标定图：%1 / %2 · 主要地址偏移：%3%4</translation>
    </message>
    <message>
        <source>Use this label for a known original ROM you want to recognize when comparing.</source>
        <translation>如果确认这是出厂原版 ROM，可以勾选。比较时更容易认出这一份。</translation>
    </message>
    <message>
        <source>Only adopted addresses appear as maps in the linked ROM. Review estimated addresses against the target definition before editing.</source>
        <translation>已采用地址的图才会出现在关联 ROM 的标定图列表中。编辑前，请对照目标文件的定义核对估算地址。</translation>
    </message>
    <message>
        <source>Adopted File Offset</source>
        <translation>采用的文件偏移</translation>
    </message>
    <message>
        <source>%1 · reference file offset 0x%2</source>
        <translation>%1 · 参考文件偏移 0x%2</translation>
    </message>
    <message>
        <source>Adopted · exact</source>
        <translation>已采用 · 精确匹配</translation>
    </message>
    <message>
        <source>Adopted · estimated</source>
        <translation>已采用 · 估算</translation>
    </message>
    <message>
        <source>Confidence shows the strength of the match. An estimated address still needs review before editing.</source>
        <translation>可信度反映数据的匹配程度。估算出的地址需要在编辑前核对。</translation>
    </message>
    <message>
        <source>No address could be found for this map in the target file.</source>
        <translation>在目标文件中没有找到这张标定图的位置。</translation>
    </message>
    <message>
        <source>Needs review</source>
        <translation>待复核</translation>
    </message>
    <message>
        <source>Candidate offset 0x%1 was not adopted. Check confidence, duplicate map names, and whether all map bytes fit in the target file.</source>
        <translation>候选偏移 0x%1 未采用。请核对可信度、是否有同名图，以及整张图的数据是否在目标文件范围内。</translation>
    </message>
    <message>
        <source>Cannot load the target ROM:
%1

%2</source>
        <translation>无法加载目标 ROM：
%1

%2</translation>
    </message>
    <message>
        <source>Adopted %1 · Needs review %2 · Not found %3</source>
        <translation>已采用 %1 张 · 待复核 %2 张 · 未找到 %3 张</translation>
    </message>
    <message>
        <source>Link Reviewed ROM</source>
        <translation>关联已审核的 ROM</translation>
    </message>
    <message>
        <source>Link ROM Data Only</source>
        <translation>仅关联 ROM 数据</translation>
    </message>
</context>
<context>
    <name>RomOverviewBar</name>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="42"/>
        <source>ROM overview — Drag top bar left or right to shift map pack offset over the target ROM</source>
        <translation>上轨显示待导入的标定图包，下轨显示目标 ROM。拖动上轨可调整图包的地址偏移。</translation>
    </message>
    <message>
        <location filename="../src/kpimportdlg.cpp" line="92"/>
        <source>IMPORTED MAP PACK (MOVABLE)</source>
        <translation>待导入图包（可拖动）</translation>
    </message>
    <message>
        <source>Target ROM (0x0 to 0x%1)</source>
        <translation>目标 ROM（0x0 至 0x%1）</translation>
    </message>
</context>
<context>
    <name>SavepointManager</name>
    <message>
        <source>Before switching to %1</source>
        <translation>切换到「%1」前</translation>
    </message>
    <message>
        <source>Switch tuning branch</source>
        <translation>切换调校分支</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointManager.cpp" line="53"/>
        <source>untitled #%1</source>
        <translation>未命名 #%1</translation>
    </message>
</context>
<context>
    <name>SavepointsPanel</name>
    <message>
        <source>Save a named copy of the working ROM so you can restore it later.</source>
        <translation>给当前工作 ROM 留一份有名字的副本，方便之后恢复。</translation>
    </message>
    <message>
        <source>Save branch</source>
        <translation>保存分支</translation>
    </message>
    <message>
        <source>Keep a copy of the working ROM in the branch file next to the project.</source>
        <translation>把当前工作 ROM 的副本保存在项目旁的分支文件里。</translation>
    </message>
    <message>
        <source>Restore</source>
        <translation>恢复</translation>
    </message>
    <message>
        <source>Replace the working ROM with this branch. If the bytes differ, RX14 first saves a version snapshot.</source>
        <translation>用这个分支的数据替换工作 ROM。数据有差异时，RX14 会先保留一份当前版本。</translation>
    </message>
    <message>
        <source>Remove the saved branch. The current ROM data stays as it is.</source>
        <translation>移除已保存的分支副本。当前 ROM 数据会保留。</translation>
    </message>
    <message>
        <source>Open a project to view or save its branches.</source>
        <translation>请先打开项目，再查看或保存它的分支。</translation>
    </message>
    <message>
        <source>%1
Save the project first, then name and save its first branch.</source>
        <translation>%1
保存项目后，就可以命名并保存第一个分支。</translation>
    </message>
    <message>
        <source>%1 · %2 saved branches</source>
        <translation>%1 · 已保存 %2 个分支</translation>
    </message>
    <message>
        <source>%1 bytes differ from the original</source>
        <translation>与原版相差 %1 字节</translation>
    </message>
    <message>
        <source>Saved %1</source>
        <translation>保存于 %1</translation>
    </message>
    <message>
        <source>Active branch. Later edits can change the working ROM while this copy stays saved.</source>
        <translation>当前分支。继续编辑会改变工作 ROM，这份副本仍保留保存时的数据。</translation>
    </message>
    <message>
        <source>Active branch · %1</source>
        <translation>当前分支 · %1</translation>
    </message>
    <message>
        <source>Could not save the branch. Save the project first and check that its original ROM is available.</source>
        <translation>无法保存分支。请先保存项目，并检查是否有原始 ROM。</translation>
    </message>
    <message>
        <source>Switch tuning branch</source>
        <translation>切换调校分支</translation>
    </message>
    <message>
        <source>Restore the ROM from “%1”? If its bytes differ, RX14 saves the current ROM as a version snapshot. Undo can return to it immediately.</source>
        <translation>从「%1」恢复 ROM？如果内容不同，RX14 会先为当前 ROM 保存一个版本快照。可立即撤销切换。</translation>
    </message>
    <message>
        <source>Could not restore the branch. Check that it belongs to this original ROM and that the project folder is writable.</source>
        <translation>无法恢复分支。请确认分支对应当前原始 ROM，并检查项目目录能否写入。</translation>
    </message>
    <message>
        <source>Could not save the branch changes.</source>
        <translation>无法保存分支更改。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="50"/>
        <source>Branch name (e.g. &apos;boost +0.2 trial&apos;)</source>
        <translation>分支名称（例如 &apos;boost +0.2 trial&apos;）</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="56"/>
        <source>Save current</source>
        <translation>保存当前</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="58"/>
        <source>Snapshot the project&apos;s current ROM state under this name.</source>
        <translation>以此名称保存项目当前ROM状态的快照。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="89"/>
        <source>Switch to</source>
        <translation>切换到</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="92"/>
        <source>Restore the project&apos;s ROM data to this savepoint.</source>
        <translation>将项目的ROM数据恢复到此存档点。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="97"/>
        <source>Rename</source>
        <translation>重命名</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="103"/>
        <source>Delete</source>
        <translation>删除</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="118"/>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="134"/>
        <source>Tuning Branches</source>
        <translation>调校分支</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="119"/>
        <source>Open a project first.</source>
        <translation>请先打开一个项目。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="135"/>
        <source>Failed to switch — savepoint may have been created against a different ROM size.</source>
        <translation>切换失败 — 存档点可能是针对不同大小的ROM创建的。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="148"/>
        <source>Rename branch</source>
        <translation>重命名分支</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="149"/>
        <source>New name:</source>
        <translation>新名称：</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="161"/>
        <source>Delete branch</source>
        <translation>删除分支</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="162"/>
        <source>Delete savepoint &quot;%1&quot;?

This cannot be undone.</source>
        <translation>删除存档点 &quot;%1&quot;？

此操作不可撤销。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="184"/>
        <source>No project bound — open a project to use savepoints.</source>
        <translation>未绑定项目 — 请打开一个项目以使用存档点。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="194"/>
        <source>No savepoints yet — type a name and click Save current.</source>
        <translation>尚无存档点 — 输入名称并点击保存当前。</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="196"/>
        <source>%1 savepoint(s)</source>
        <translation>%1 个存档点</translation>
    </message>
    <message>
        <location filename="../src/savepoints/SavepointsPanel.cpp" line="202"/>
        <source>  ·  %1 byte%2  ·  %3</source>
        <translation>  ·  %1 byte%2  ·  %3</translation>
    </message>
    <message>
        <source>A savepoint keeps a copy of the current ROM in a named branch. Pick a branch to see its details.</source>
        <translation>保存点把当前 ROM 状态存成一个有名称的分支。选中分支可查看详情。</translation>
    </message>
    <message>
        <source>Saved branches</source>
        <translation>已保存分支</translation>
    </message>
    <message>
        <source>Branch name</source>
        <translation>分支名称</translation>
    </message>
    <message>
        <source>Name the branch so you can recognize it later. Example: Baseline before test.</source>
        <translation>使用便于日后辨认的名称，例如“测试前基准”。</translation>
    </message>
    <message>
        <source>Current branch</source>
        <translation>当前分支</translation>
    </message>
</context>
<context>
    <name>SliderEditDlg</name>
    <message>
        <location filename="../src/edit/SliderEditDlg.cpp" line="43"/>
        <source>Change by slider</source>
        <translation>滑块修改</translation>
    </message>
    <message>
        <location filename="../src/edit/SliderEditDlg.cpp" line="52"/>
        <source>Drag the slider — the selection updates live.</source>
        <translation>拖动滑块 — 选区实时更新。</translation>
    </message>
    <message>
        <source>Drag the slider or enter an exact value. The selection updates as you work. Cancel restores the previous values.</source>
        <translation>拖动滑块或输入精确数值，选区会即时更新。取消可恢复原来的数值。</translation>
    </message>
    <message>
        <source>Enter the same value for every point in the selection.</source>
        <translation>为选区内的所有数据点输入相同的数值。</translation>
    </message>
    <message>
        <source>Exact value</source>
        <translation>精确数值</translation>
    </message>
    <message>
        <source>Minimum allowed value</source>
        <translation>允许的最小值</translation>
    </message>
    <message>
        <source>Maximum allowed value</source>
        <translation>允许的最大值</translation>
    </message>
    <message>
        <source>Preview value for selected points</source>
        <translation>所选点的预览数值</translation>
    </message>
</context>
<context>
    <name>UI::RiskyChangeConfirmDialog</name>
    <message>
        <location filename="../src/uiwidgets.cpp" line="365"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="417"/>
        <source>Item</source>
        <translation>项目</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="418"/>
        <source>Before</source>
        <translation>之前</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="419"/>
        <source>After</source>
        <translation>之后</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="420"/>
        <source>Δ</source>
        <translation>Δ</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="445"/>
        <source>No per-cell breakdown available</source>
        <translation>无每单元格详细信息</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="463"/>
        <source>Save a version snapshot before applying</source>
        <translation>应用前保存版本快照</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="472"/>
        <source>(recommended — lets you undo)</source>
        <translation>(推荐 — 可撤销)</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="505"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="587"/>
        <source>Type &apos;%1&apos; to confirm</source>
        <translation>输入 &apos;%1&apos; 确认</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="608"/>
        <source>INFO</source>
        <translation>信息</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="613"/>
        <source>CAUTION</source>
        <translation>注意</translation>
    </message>
    <message>
        <location filename="../src/uiwidgets.cpp" line="618"/>
        <source>DESTRUCTIVE</source>
        <translation>破坏性</translation>
    </message>
    <message>
        <source>Review changes</source>
        <translation>核对变更</translation>
    </message>
</context>
<context>
    <name>ValueSearchDlg</name>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="28"/>
        <source>Find Value in ROM</source>
        <translation>在 ROM 中查找值</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="56"/>
        <source>e.g. 6500  — physical value to find</source>
        <translation>例如 6500  — 要查找的物理值</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="57"/>
        <source>Value:</source>
        <translation>值：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="62"/>
        <source>8-bit</source>
        <translation>8 位</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="63"/>
        <source>16-bit</source>
        <translation>16 位</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="64"/>
        <source>32-bit</source>
        <translation>32 位</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="65"/>
        <source>Float 32</source>
        <translation>浮点 32</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="67"/>
        <source>Data type:</source>
        <translation>数据类型：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="72"/>
        <source>Big Endian</source>
        <translation>大端</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="73"/>
        <source>Little Endian</source>
        <translation>小端</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="75"/>
        <source>Byte order:</source>
        <translation>字节序：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="78"/>
        <source>Signed</source>
        <translation>有符号</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="79"/>
        <source>Aligned only</source>
        <translation>仅对齐</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="81"/>
        <source>Only match at offsets that are a multiple of the data width</source>
        <translation>仅匹配为数据宽度整数倍的偏移</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="90"/>
        <source>Tolerance ±:</source>
        <translation>容差 ±：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="103"/>
        <source>Scale factor:</source>
        <translation>比例因子：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="105"/>
        <source>Offset:</source>
        <translation>偏移：</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="110"/>
        <source>Searches every address whose stored value equals the target. Scaling is applied as physical = raw × factor + offset before comparison — leave at 1 / 0 to match the raw number.</source>
        <translation>搜索存储值等于目标值的所有地址。比较前按 物理值 = 原始值 × 因子 + 偏移 进行换算 — 保持 1 / 0 则匹配原始数值。</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="118"/>
        <source>Search</source>
        <translation>搜索</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="135"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="135"/>
        <source>Raw</source>
        <translation>原始值</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="135"/>
        <source>Physical</source>
        <translation>换算值</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="150"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="152"/>
        <source>Create Map Here</source>
        <translation>在此新建标定图</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="154"/>
        <source>Go To Address</source>
        <translation>跳转到地址</translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="170"/>
        <source>Enter a numeric value to search for.</source>
        <translation>请输入要搜索的数值。</translation>
    </message>
    <message numerus="yes">
        <location filename="../src/valuesearchdlg.cpp" line="220"/>
        <source>%n match(es)</source>
        <translation>
            <numerusform>%n 个匹配</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../src/valuesearchdlg.cpp" line="221"/>
        <source> — showing first %1</source>
        <translation> — 显示前 %1 个</translation>
    </message>
    <message>
        <source>A tolerance of 2 includes values up to 2 units above or below your target.</source>
        <translation>容差设为 2 时，会匹配目标值上下各 2 个单位内的数据。</translation>
    </message>
    <message>
        <source>Choose how many bytes form a value, or select Float 32 for decimal numbers stored as floating point.</source>
        <translation>选择每个值的位宽；如果数据按浮点格式存储，请选 32 位浮点。</translation>
    </message>
    <message>
        <source>Big endian reads the high byte first. Little endian reads the low byte first.</source>
        <translation>大端先读高位字节，小端先读低位字节。</translation>
    </message>
    <message>
        <source>Search results appear below. Double-click a result to go to its address.</source>
        <translation>搜索结果会显示在下方。双击一行即可跳到该地址。</translation>
    </message>
    <message>
        <source>Find values by number, then open a matching address in the workspace.</source>
        <translation>按数值查找数据，再在工作区打开匹配的地址。</translation>
    </message>
    <message>
        <source>Search criteria</source>
        <translation>搜索条件</translation>
    </message>
    <message>
        <source>Matching addresses</source>
        <translation>匹配地址</translation>
    </message>
    <message>
        <source>ROM encoding</source>
        <translation>ROM 编码</translation>
    </message>
    <message>
        <source>Scale to physical values</source>
        <translation>换算为物理量</translation>
    </message>
    <message>
        <source>For integer data, allow stored values to represent negative numbers.</source>
        <translation>读取整数时，勾选后可以把部分存储值识别为负数。</translation>
    </message>
    <message>
        <source>For a 2-byte value, search addresses 0, 2, 4 and so on. Clear the box to test every address.</source>
        <translation>以 2 字节的值为例，勾选后查地址 0、2、4 等。取消勾选会从每个地址尝试读取。</translation>
    </message>
    <message>
        <source>Compared value = decoded value × factor + offset. Keep factor 1 and offset 0 to compare the decoded value as read.</source>
        <translation>换算值 = 读出的原始值 × 系数 + 偏移。系数为 1、偏移为 0 时直接比较读出的数值。</translation>
    </message>
    <message>
        <source>Hexadecimal position of the matching value in the ROM.</source>
        <translation>匹配值存放在 ROM 文件中的位置，用十六进制表示。</translation>
    </message>
    <message>
        <source>Value before applying factor and offset. Floating-point raw values show the stored hexadecimal bits.</source>
        <translation>应用系数和偏移前的值。浮点数在这里显示文件中存储的十六进制数据。</translation>
    </message>
    <message>
        <source>Value after applying the factor and offset. This is the value compared with your target.</source>
        <translation>应用系数和偏移得到的数值，软件用它与搜索目标比较。</translation>
    </message>
    <message>
        <source>Search is read-only. Open a match to see where the value is stored in the ROM.</source>
        <translation>查找是只读操作。打开匹配项可以看到这个值存放在 ROM 文件的哪里。</translation>
    </message>
    <message>
        <source>e.g. 6500 or 12.5</source>
        <translation>例如 6500 或 12.5</translation>
    </message>
    <message>
        <source>Target value:</source>
        <translation>目标值：</translation>
    </message>
    <message>
        <source>Value offset:</source>
        <translation>换算偏移量：</translation>
    </message>
    <message>
        <source>Multiply the value read from the ROM by this factor before comparing it.</source>
        <translation>比较前，将从 ROM 读出的数值乘以该系数。</translation>
    </message>
    <message>
        <source>Add this number after applying the factor. It adjusts the compared value.</source>
        <translation>乘以系数后再加上这个数，得到用于比较的换算值。</translation>
    </message>
    <message>
        <source>Enter a target and choose Search. Double-click a result to open its address.</source>
        <translation>填好目标值后点「搜索」。双击一条结果可跳到对应地址。</translation>
    </message>
    <message>
        <source>Open the new map dialog at the selected ROM address.</source>
        <translation>以当前选中的 ROM 地址打开新建标定图弹窗。</translation>
    </message>
    <message>
        <source>Move the workspace cursor to the selected ROM address.</source>
        <translation>将工作区光标移到当前选中的 ROM 地址。</translation>
    </message>
    <message>
        <source>Enter a decimal number for the target, such as 6500 or 12.5.</source>
        <translation>请输入十进制目标值，例如 6500 或 12.5。</translation>
    </message>
    <message>
        <source>No matches. Check the bit width and byte order, or try a larger tolerance.</source>
        <translation>没有找到匹配值。请核对位宽和字节序，或试着增大容差。</translation>
    </message>
</context>
<context>
    <name>WaveformWidget</name>
    <message>
        <location filename="../src/waveformwidget.cpp" line="54"/>
        <source>Size:</source>
        <translation>尺寸：</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="56"/>
        <location filename="../src/waveformwidget.cpp" line="2133"/>
        <source>8-bit</source>
        <translation>8 位</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="57"/>
        <location filename="../src/waveformwidget.cpp" line="2134"/>
        <source>16-bit</source>
        <translation>16 位</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="58"/>
        <source>32-bit</source>
        <translation>32 位</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="63"/>
        <location filename="../src/waveformwidget.cpp" line="2140"/>
        <source>Big Endian</source>
        <translation>大端</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="64"/>
        <location filename="../src/waveformwidget.cpp" line="2141"/>
        <source>Little Endian</source>
        <translation>小端</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="67"/>
        <source>Zoom:</source>
        <translation>缩放：</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="80"/>
        <location filename="../src/waveformwidget.cpp" line="2122"/>
        <location filename="../src/waveformwidget.cpp" line="2146"/>
        <source>Scroll or drag to explore ROM</source>
        <translation>滚动或拖动以浏览 ROM</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="432"/>
        <source>Selection → Map</source>
        <translation>选区 → MAP</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="441"/>
        <source>Value + 1</source>
        <translation>值 + 1</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="448"/>
        <source>Value - 1</source>
        <translation>值 - 1</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="457"/>
        <source>Change absolute...</source>
        <translation>绝对值修改…</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="462"/>
        <location filename="../src/waveformwidget.cpp" line="2212"/>
        <source>Set Value</source>
        <translation>设置数值</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="462"/>
        <source>New value:</source>
        <translation>新值：</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="467"/>
        <source>Change relative...</source>
        <translation>相对值修改…</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="472"/>
        <source>Add Value</source>
        <translation>添加数值</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="472"/>
        <source>Value to add (+/-):</source>
        <translation>要添加的值 (+/-)：</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="480"/>
        <source>Copy selection</source>
        <translation>复制选区</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="486"/>
        <source>Select all</source>
        <translation>全选</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="494"/>
        <source>Deselect</source>
        <translation>取消选择</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="504"/>
        <source>Zoom to selection</source>
        <translation>缩放至选区</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="519"/>
        <source>Original value</source>
        <translation>原始值</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="529"/>
        <source>Scale %...</source>
        <translation>缩放 %...</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="534"/>
        <source>Scale</source>
        <translation>缩放</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="534"/>
        <source>Factor (e.g. 1.10 = +10%):</source>
        <translation>系数（例如 1.10 = +10%）：</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="539"/>
        <source>Interpolate</source>
        <translation>插值</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="546"/>
        <source>Smooth</source>
        <translation>平滑</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="553"/>
        <source>Flatten</source>
        <translation>平整</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="563"/>
        <source>Undo</source>
        <translation>撤销</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="571"/>
        <source>Redo</source>
        <translation>重做</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="630"/>
        <source>No ROM loaded</source>
        <translation>未加载 ROM</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="665"/>
        <source>2D view render error — see log for details
%1</source>
        <translation>2D 视图渲染错误 — 详情请查看日志
%1</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="672"/>
        <source>2D view render error — see log for details</source>
        <translation>2D 视图渲染错误 — 详情请查看日志</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="944"/>
        <source>Current</source>
        <translation>当前</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="950"/>
        <source>Stock</source>
        <translation>原始</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="1622"/>
        <source>Click a map in the left panel to highlight it</source>
        <translation>点击左侧面板中的映射图以高亮显示</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="1627"/>
        <source>Auto-detected maps shown — import an A2L to replace them</source>
        <translation>显示自动检测的映射图——导入 A2L 以替换它们</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="2052"/>
        <source>Marker</source>
        <translation>标记</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="2052"/>
        <source>Comment</source>
        <translation>注释</translation>
    </message>
    <message>
        <location filename="../src/waveformwidget.cpp" line="2213"/>
        <source>Set all selected cells to:</source>
        <translation>将所有选定单元格设置为：</translation>
    </message>
    <message>
        <source>Move over the trace to inspect values</source>
        <translation>在曲线上移动鼠标可看读数</translation>
    </message>
    <message>
        <source>Drawing changes ROM values</source>
        <translation>正在绘制并改写数值</translation>
    </message>
    <message>
        <source>ROM values changed · Undo available</source>
        <translation>数值已修改 · 可撤销</translation>
    </message>
</context>
<context>
    <name>WelcomeWidget</name>
    <message>
        <location filename="../src/aiassistant.cpp" line="626"/>
        <source>AI Assistant for RX14</source>
        <translation>RX14 AI 助手</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="633"/>
        <source>ECU calibration AI assistant</source>
        <translation>ECU标定AI助手</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="659"/>
        <source>Tune</source>
        <translation>调校</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="660"/>
        <source>decat</source>
        <translation>除三元</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="660"/>
        <source>dpf off</source>
        <translation>关闭 DPF</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="661"/>
        <source>egr off</source>
        <translation>关闭 EGR</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="661"/>
        <source>pops and bangs</source>
        <translation>放炮回火</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="662"/>
        <source>Analyze</source>
        <translation>分析</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="663"/>
        <source>Detect anomalies in modified maps</source>
        <translation>检测已修改图表中的异常</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="664"/>
        <source>Describe the shape of the selected map</source>
        <translation>描述所选图表的形状</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="665"/>
        <source>What does this map do?</source>
        <translation>这个图表有什么作用?</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="666"/>
        <source>Find maps related to the selected map</source>
        <translation>查找与所选图表相关的图表</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="667"/>
        <source>Review</source>
        <translation>审查</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="669"/>
        <source>Summarize all differences from original</source>
        <translation>总结与原始 ROM 的所有差异</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="670"/>
        <source>What changed from original?</source>
        <translation>与原始版本相比改了什么?</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="671"/>
        <source>Log</source>
        <translation>日志</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="672"/>
        <source>Log a dyno result</source>
        <translation>记录测功机结果</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="673"/>
        <source>Show tuning history</source>
        <translation>显示调校历史</translation>
    </message>
    <message>
        <location filename="../src/aiassistant.cpp" line="668"/>
        <source>Show all modified maps</source>
        <translation>显示所有已修改的图表</translation>
    </message>
    <message>
        <source>Choose a prompt below or type your own question.</source>
        <translation>选择下方的提示，或输入自己的问题。</translation>
    </message>
</context>
<context>
    <name>ads::CAutoHideTab</name>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="394"/>
        <source>Detach</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="399"/>
        <source>Pin To...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="401"/>
        <source>Top</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="402"/>
        <source>Left</source>
        <translation type="unfinished">左侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="403"/>
        <source>Right</source>
        <translation type="unfinished">右侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="404"/>
        <source>Bottom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="406"/>
        <source>Unpin (Dock)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/AutoHideTab.cpp" line="408"/>
        <source>Close</source>
        <translation type="unfinished">关闭</translation>
    </message>
</context>
<context>
    <name>ads::CDockAreaTitleBar</name>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="885"/>
        <source>Detach</source>
        <translation>移到独立窗口</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="885"/>
        <source>Detach Group</source>
        <translation>将这组标签页移到独立窗口</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="890"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="946"/>
        <source>Unpin (Dock)</source>
        <translation>取消固定并停靠</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="890"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="951"/>
        <source>Pin Group</source>
        <translation>固定这组标签页</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="896"/>
        <source>Pin Group To...</source>
        <translation>固定这组标签页到…</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="898"/>
        <source>Top</source>
        <translation>顶部</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="899"/>
        <source>Left</source>
        <translation type="unfinished">左侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="900"/>
        <source>Right</source>
        <translation type="unfinished">右侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="901"/>
        <source>Bottom</source>
        <translation>底部</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="909"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="963"/>
        <source>Minimize</source>
        <translation>最小化</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="910"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="914"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="963"/>
        <source>Close</source>
        <translation type="unfinished">关闭</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="914"/>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="972"/>
        <source>Close Group</source>
        <translation>关闭这组标签页</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="920"/>
        <source>Close Other Groups</source>
        <translation>关闭其他标签页组</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="955"/>
        <source>Pin Active Tab (Press Ctrl to Pin Group)</source>
        <translation>固定当前标签页（按 Ctrl 固定整组）</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockAreaTitleBar.cpp" line="968"/>
        <source>Close Active Tab</source>
        <translation>关闭当前标签页</translation>
    </message>
</context>
<context>
    <name>ads::CDockManager</name>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockManager.cpp" line="537"/>
        <source>Show View</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ads::CDockWidgetTab</name>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="636"/>
        <source>Detach</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="640"/>
        <source>Pin</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="644"/>
        <source>Pin To...</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="646"/>
        <source>Top</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="647"/>
        <source>Left</source>
        <translation type="unfinished">左侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="648"/>
        <source>Right</source>
        <translation type="unfinished">右侧</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="649"/>
        <source>Bottom</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="654"/>
        <source>Close</source>
        <translation type="unfinished">关闭</translation>
    </message>
    <message>
        <location filename="../build-macos/_deps/qtadvanceddockingsystem-src/src/DockWidgetTab.cpp" line="658"/>
        <source>Close Others</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>datalog::ChannelTreeWidget</name>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="29"/>
        <source>Search channels…</source>
        <translation>搜索通道…</translation>
    </message>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="33"/>
        <source>Uncheck all</source>
        <translation>全不选</translation>
    </message>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="34"/>
        <source>Deselect all channels</source>
        <translation>取消选择所有通道</translation>
    </message>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="42"/>
        <source>Channel</source>
        <translation>通道</translation>
    </message>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="42"/>
        <source>Unit</source>
        <translation>单位</translation>
    </message>
    <message>
        <location filename="../src/datalog/ChannelTreeWidget.cpp" line="169"/>
        <source>Other (raw)</source>
        <translation>其他（原始）</translation>
    </message>
    <message>
        <source>A channel is a measured signal stored in the log, such as engine speed or pressure. Check it to show its curve.</source>
        <translation>通道是日志里记录的一项测量信号，例如转速或压力。勾选通道即可显示曲线。</translation>
    </message>
    <message>
        <source>Cylinder %1</source>
        <translation>第 %1 缸</translation>
    </message>
    <message>
        <source>Original CSV column: %1</source>
        <translation>CSV 原始列名：%1</translation>
    </message>
</context>
<context>
    <name>datalog::CompareLogsDialog</name>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="18"/>
        <source>Compare datalogs</source>
        <translation>对比数据日志</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="28"/>
        <source>Pick log A…</source>
        <translation>选择日志 A…</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="29"/>
        <source>Pick log B…</source>
        <translation>选择日志 B…</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="40"/>
        <source>Metric</source>
        <translation>指标</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="40"/>
        <source>Log A</source>
        <translation>日志 A</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="40"/>
        <source>Log B</source>
        <translation>日志 B</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="40"/>
        <source>Δ (B − A)</source>
        <translation>Δ (B − A)</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="48"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="59"/>
        <source>Pick log A</source>
        <translation>选择日志 A</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="61"/>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="77"/>
        <source>Datalog CSV — VehiCAL / Autotuner / VCDS (*.csv);;All files (*)</source>
        <translation>数据日志 CSV — VehiCAL / Autotuner / VCDS (*.csv);;所有文件 (*)</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="69"/>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="102"/>
        <source>A: %1</source>
        <translation>A：%1</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="75"/>
        <source>Pick log B</source>
        <translation>选择日志 B</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="85"/>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="103"/>
        <source>B: %1</source>
        <translation>B：%1</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="125"/>
        <source>Pick two log files to compare.</source>
        <translation>请选择两个日志文件进行对比。</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="132"/>
        <source>No pulls detected in one or both logs — cannot compare.</source>
        <translation>一个或两个日志中未检测到拉力段——无法对比。</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="139"/>
        <source>Comparing best pull from each log (max-duration pull picked).
A family: %1 · B family: %2</source>
        <translation>对比每个日志的最佳拉力段（选择最长时长）。
A 系列：%1 · B 系列：%2</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="154"/>
        <source>Peak boost</source>
        <translation>最大增压</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="155"/>
        <source>Peak torque</source>
        <translation>最大扭矩</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="156"/>
        <source>Peak IAT</source>
        <translation>最高进气温度</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="157"/>
        <source>AFR @ peak boost</source>
        <translation>最大增压时空燃比</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="158"/>
        <source>Knock retard ∑</source>
        <translation>爆震延迟 ∑</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="159"/>
        <source>Pull duration</source>
        <translation>拉力段时长</translation>
    </message>
    <message>
        <location filename="../src/datalog/CompareLogsDialog.cpp" line="162"/>
        <source>Peak RPM</source>
        <translation>最高转速</translation>
    </message>
    <message>
        <source>Choose two CSV logs. The comparison uses the longest detected acceleration interval from each file, and Δ shows B minus A.</source>
        <translation>选取两份 CSV 日志。软件会各自取检测到的最长加速区段进行比较，Δ 表示 B 减 A。</translation>
    </message>
    <message>
        <source>The result is the value in log B minus the value in log A.</source>
        <translation>这个数值是日志 B 的结果减去日志 A 的结果。</translation>
    </message>
    <message>
        <source>Open datalog</source>
        <translation>打开数据日志</translation>
    </message>
</context>
<context>
    <name>datalog::LogViewerWindow</name>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="25"/>
        <source>Datalog Viewer</source>
        <translation>数据日志查看器</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="45"/>
        <source>Channels</source>
        <translation>通道</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="55"/>
        <source>#</source>
        <translation>#</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="55"/>
        <source>Time</source>
        <translation>时间</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="55"/>
        <source>RPM</source>
        <translation>转速</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="55"/>
        <source>Δrpm</source>
        <translation>Δ转速</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="55"/>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="249"/>
        <source>Gear</source>
        <translation>档位</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="66"/>
        <source>Stat</source>
        <translation>统计项</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="66"/>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="90"/>
        <source>Value</source>
        <translation>值</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="71"/>
        <source>Pulls</source>
        <translation>加速区段</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="76"/>
        <source>Pull stats</source>
        <translation>区段统计</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="84"/>
        <source>Code</source>
        <translation>代码</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="84"/>
        <source>OBD</source>
        <translation>OBD</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="84"/>
        <source>Description</source>
        <translation>描述</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="84"/>
        <source>Status</source>
        <translation>状态</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="90"/>
        <source>Key</source>
        <translation>键</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="94"/>
        <source>DTCs</source>
        <translation>故障码</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="99"/>
        <source>ECU ID</source>
        <translation>ECU 标识</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="105"/>
        <source>View</source>
        <translation>视图</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="107"/>
        <source>Reset zoom</source>
        <translation>重置缩放</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="134"/>
        <source>Datalog Viewer — %1  [%2]</source>
        <translation>数据日志查看器 — %1  [%2]</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="141"/>
        <source>%1 rows · %2 channels · %3 pulls · family: %4</source>
        <translation>%1 条采样 · %2 个通道 · %3 个加速区段 · ECU 系列 %4</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="240"/>
        <source>Pull duration</source>
        <translation>拉力段时长</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="241"/>
        <source>RPM range</source>
        <translation>转速范围</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="242"/>
        <source>Peak boost</source>
        <translation>最大增压</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="243"/>
        <source>RPM @ peak boost</source>
        <translation>最大增压时转速</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="244"/>
        <source>Peak torque</source>
        <translation>最大扭矩</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="245"/>
        <source>Peak IAT</source>
        <translation>最高进气温度</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="246"/>
        <source>AFR @ peak boost</source>
        <translation>最大增压时空燃比</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="247"/>
        <source>Knock retard ∑</source>
        <translation>爆震延迟 ∑</translation>
    </message>
    <message>
        <location filename="../src/datalog/LogViewerWindow.cpp" line="248"/>
        <source>Time @ WOT</source>
        <translation>全油门时间</translation>
    </message>
    <message>
        <source>Move the pointer over the chart to read the time and channel values. Select channels on the left to change what is plotted.</source>
        <translation>在图上移动指针可读取时间和通道数值。勾选左侧通道可切换显示曲线。</translation>
    </message>
    <message>
        <source>A pull is an acceleration interval detected in the log. Select one to focus the chart and read its statistics.</source>
        <translation>Pull 指日志中检测到的加速区段。选中一个区段，曲线会定位到该段并显示统计数据。</translation>
    </message>
    <message>
        <source>Show the full time span of this log.</source>
        <translation>显示这份日志的完整时间范围。</translation>
    </message>
    <message>
        <source>Select an acceleration interval (pull) to focus the chart and see its statistics.</source>
        <translation>加速区段也叫拉力段。点选一段可定位曲线并查看统计。</translation>
    </message>
    <message>
        <source>DTC means diagnostic trouble code. OBD is the onboard diagnostics code.</source>
        <translation>DTC 是诊断故障码。OBD 是车载诊断系统，这一列显示该系统记录的代码。</translation>
    </message>
    <message>
        <source>Change in engine speed from the start to the peak of this interval.</source>
        <translation>这段加速从起始转速到最高转速的增量。</translation>
    </message>
    <message>
        <source>Log panels</source>
        <translation>日志面板</translation>
    </message>
    <message>
        <source>Show or hide the channel, acceleration, and companion-file panels.</source>
        <translation>显示或隐藏通道、加速区段、故障码和 ECU 标识面板。</translation>
    </message>
    <message>
        <source>No diagnostic trouble codes were read from the companion file. The file should be next to the CSV, with the same name followed by _DTC.txt.</source>
        <translation>未读取到故障码。如果有配套文件，请放在 CSV 的同一文件夹中，文件名用 CSV 的名称加上 _DTC.txt。</translation>
    </message>
    <message>
        <source>No controller identification was loaded. RX14 looks for an ID*.txt file in the same folder as the CSV.</source>
        <translation>未读取到 ECU 标识。RX14 会在 CSV 的同一文件夹中查找文件名以 ID 开头的 .txt 文件。</translation>
    </message>
    <message>
        <source>No acceleration intervals were detected. You can still select channels to view their curves.</source>
        <translation>这份日志未识别到加速区段。勾选左侧通道仍可查看曲线。</translation>
    </message>
    <message>
        <source>Select an acceleration interval above to see its statistics.</source>
        <translation>选择上方的加速区段，即可查看转速、压力等统计。</translation>
    </message>
    <message>
        <source>Statistics appear when the log contains a detected acceleration interval.</source>
        <translation>选中识别出的加速区段后，这里会显示统计数据。</translation>
    </message>
</context>
<context>
    <name>datalog::TimeSeriesPlotWidget</name>
    <message>
        <location filename="../src/datalog/TimeSeriesPlotWidget.cpp" line="197"/>
        <source>Select channels on the left</source>
        <translation>请在左侧选择通道</translation>
    </message>
    <message>
        <location filename="../src/datalog/TimeSeriesPlotWidget.cpp" line="197"/>
        <source>No log loaded</source>
        <translation>未加载日志</translation>
    </message>
    <message>
        <source>No recorded samples in this interval</source>
        <translation>这段时间内没有记录到样本</translation>
    </message>
</context>
<context>
    <name>legion::LegionDlg</name>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="100"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="294"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="344"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="540"/>
        <source>Catalog Tune Suggestions</source>
        <translation>目录调校建议</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="134"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="346"/>
        <source>Find similar tunes in your catalog and review the changes they share.</source>
        <translation>在目录中查找相似调校,并查看它们共有的更改。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="148"/>
        <source>Scan the catalog for similar tunes (≥%1%% match) and group them by intent.</source>
        <translation>扫描目录以查找相似调校(匹配度 ≥%1%%),并按意图分组。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="155"/>
        <source>Scan catalog</source>
        <translation>扫描目录</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="156"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="369"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="177"/>
        <source>Files</source>
        <translation>文件</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="177"/>
        <source>Label</source>
        <translation>标签</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="178"/>
        <source>Range</source>
        <translation>范围</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="178"/>
        <source>Common addresses</source>
        <translation>共同地址</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="179"/>
        <source>Keywords</source>
        <translation>关键词</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="188"/>
        <source>Analyze group →</source>
        <translation>分析分组 →</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="191"/>
        <location filename="../src/io/legion/LegionDlg.cpp" line="250"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="207"/>
        <source>Min consensus:</source>
        <translation>最低共识:</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="223"/>
        <source>Apply</source>
        <translation>应用</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="223"/>
        <source>Agreement</source>
        <translation>一致度</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="223"/>
        <source>Address</source>
        <translation>地址</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="224"/>
        <source>Size</source>
        <translation>大小</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="224"/>
        <source>Kind</source>
        <translation>类型</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="224"/>
        <source>Cells</source>
        <translation>单元格</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="225"/>
        <source>Coverage</source>
        <translation>覆盖率</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="225"/>
        <source>Consensus</source>
        <translation>共识</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="245"/>
        <source>← Back to groups</source>
        <translation>← 返回分组</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="248"/>
        <source>Apply selected</source>
        <translation>应用所选项</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="295"/>
        <source>Open a project with a ROM loaded first.</source>
        <translation>请先打开已加载 ROM 的项目。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="329"/>
        <source>%1 / %2  ·  %3</source>
        <translation>%1 / %2  ·  %3</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="338"/>
        <source>Scan cancelled.</source>
        <translation>扫描已取消。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="345"/>
        <source>No similar files were found in the catalog for this ROM.</source>
        <translation>未在目录中找到与此 ROM 相似的文件。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="353"/>
        <source>Scan complete. Pick a group to analyze.</source>
        <translation>扫描完成。请选择要分析的分组。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="360"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="361"/>
        <source>Cancelling scan…</source>
        <translation>正在取消扫描…</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="374"/>
        <source>Searching catalog…</source>
        <translation>正在搜索目录…</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="375"/>
        <source>Scanning catalog for similar tunes…</source>
        <translation>正在扫描目录以查找相似调校…</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="429"/>
        <source>Group: %1 files · %2 · range 0x%3..0x%4</source>
        <translation>分组:%1 个文件 · %2 · 范围 0x%3..0x%4</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="436"/>
        <source>Review the suggested changes. Tick the ones you want to apply.</source>
        <translation>查看建议的更改,勾选要应用的项。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="497"/>
        <source>%1 of %2 suggestions shown (≥%3%% consensus)</source>
        <translation>显示 %1/%2 条建议(共识 ≥%3%%)</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="513"/>
        <source>Pick another group, or close.</source>
        <translation>选择其他分组,或关闭。</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionDlg.cpp" line="541"/>
        <source>Nothing selected to apply.</source>
        <translation>未选择要应用的项。</translation>
    </message>
    <message>
        <source>Files is the number of catalog entries in a group. Common addresses are positions that appear in multiple entries.</source>
        <translation>「文件数」表示本组包含的目录条目数量。「共同地址」表示多个条目中出现的相同位置。</translation>
    </message>
    <message>
        <source>Scan and choose a group</source>
        <translation>扫描并选择分组</translation>
    </message>
    <message>
        <source>Review and select changes</source>
        <translation>核对并选择改动</translation>
    </message>
    <message>
        <source>Preview</source>
        <translation>预览</translation>
    </message>
    <message>
        <source>Scan the catalog for similar tunes (at least %1% match) and group them by purpose.</source>
        <translation>扫描目录，查找匹配度至少为 %1% 的调校文件，并按用途分组。</translation>
    </message>
    <message>
        <source>Raise the percentage to show only suggestions with more agreement between files.</source>
        <translation>调高这个百分比，只显示各文件意见更一致的建议。</translation>
    </message>
    <message>
        <source>Select a row to preview it. Only checked suggestions are applied.</source>
        <translation>点击一行可预览。应用时只处理已经勾选的建议。</translation>
    </message>
</context>
<context>
    <name>legion::LegionPreviewWidget</name>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="230"/>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="269"/>
        <source>(select a suggestion)</source>
        <translation>(请选择一条建议)</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="243"/>
        <source>Contributing files</source>
        <translation>参与文件</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="248"/>
        <source>Source</source>
        <translation>来源</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="248"/>
        <source>Match %</source>
        <translation>匹配 %</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="249"/>
        <source>Δ at densest cell</source>
        <translation>最密单元格的 Δ</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="274"/>
        <source>[%1]  0x%2..0x%3   %4 %5×%6</source>
        <translation>[%1]  0x%2..0x%3   %4 %5×%6</translation>
    </message>
    <message>
        <location filename="../src/io/legion/LegionPreviewWidget.cpp" line="280"/>
        <source>Cell size: %1 B · Cells: %2 · Max samples: %3 · Consensus: %4</source>
        <translation>单元大小:%1 B · 单元格:%2 · 最大样本:%3 · 共识:%4</translation>
    </message>
</context>
<context>
    <name>ols::KpImporter</name>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="199"/>
        <source>KP map-value payload was not found; importing structure only</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="1494"/>
        <source>schema-750 folder table is incomplete</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="1593"/>
        <source>legacy KP folder table is incomplete</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="1683"/>
        <source>schema-597 folder table is incomplete</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="1732"/>
        <source>schema-750 object %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="1997"/>
        <source>schema-750 object %1: descriptor range is retained but does not match its decoded dimensions</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2002"/>
        <source>schema-750 object %1: non-positive dimensions or element size cannot be projected into MapInfo</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2079"/>
        <source>schema-750 objects end at 0x%1, intern ends at 0x%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2103"/>
        <source>schema-292 object %1: %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2306"/>
        <source>schema-292 object %1: descriptor range or shape cannot be projected exactly</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2313"/>
        <source>schema-292 objects end at 0x%1, intern ends at 0x%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2388"/>
        <source>No validated embedded ZIP entry named &apos;intern&apos; found</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2400"/>
        <source>File too small for KP header (%1 bytes)</source>
        <translation>文件太小，无法容纳 KP 头 (%1 字节)</translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2410"/>
        <source>Invalid OLS magic header</source>
        <translation>无效的 OLS 魔术头</translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2421"/>
        <source>Header declares file size %1 but actual is %2</source>
        <translation>头部声明文件大小为 %1，但实际为 %2</translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2456"/>
        <source>Schema-750 import-model metadata is invalid at %1 (offset 0x%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2467"/>
        <source>Schema-750 root stream is invalid at %1 (offset 0x%2)</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2474"/>
        <source>Schema-750 root stream ends at 0x%1, expected ZIP at 0x%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2489"/>
        <source>Failed to inflate intern: %1</source>
        <translation>解压 intern 失败：%1</translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2496"/>
        <source>Unsupported ZIP compression method %1</source>
        <translation>不支持的 ZIP 压缩方法 %1</translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2502"/>
        <source>Decompressed intern size %1 != declared %2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2509"/>
        <source>Intern CRC-32 0x%1 != declared 0x%2</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2573"/>
        <source>Schema-292 parser recognized %1 of %2 maps; refusing an incomplete import rather than guessing the remaining layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2585"/>
        <source>Schema-750 parser recognized %1 of %2 maps; refusing an incomplete import rather than guessing the remaining layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2603"/>
        <source>Schema-597 parser recognized %1 of %2 maps; refusing an incomplete import rather than guessing the remaining layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2632"/>
        <location filename="../src/io/ols/KpImporter.cpp" line="2665"/>
        <location filename="../src/io/ols/KpImporter.cpp" line="2665"/>
        <source>Schema-%1 parser recognized %2 of %3 maps; refusing an incomplete import rather than guessing the remaining layout</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2645"/>
        <source>Unsupported KP schema %1: the OLS format accepts schemas 6 through 834</source>
        <translation type="unfinished"></translation>
    </message>
    <message>
        <location filename="../src/io/ols/KpImporter.cpp" line="2654"/>
        <source>Schema-%1 KP files predate the ZIP container (gate 242); only schema 242+ archive-backed containers are supported</source>
        <translation type="unfinished"></translation>
    </message>
</context>
<context>
    <name>ols::MapAutoDetect</name>
    <message>
        <location filename="../src/io/ols/MapAutoDetect.cpp" line="391"/>
        <source>2D %1 %2×%3 @ 0x%4, %5B %6 cells</source>
        <translation>2D %1 %2×%3 @ 0x%4, %5B %6单元格</translation>
    </message>
    <message>
        <location filename="../src/io/ols/MapAutoDetect.cpp" line="429"/>
        <source>1D %1 %2pt @ 0x%3, %4B %5 cells</source>
        <translation>1D %1 %2点 @ 0x%3, %4B %5单元格</translation>
    </message>
</context>
<context>
    <name>ols::OlsHeader</name>
    <message>
        <location filename="../src/io/ols/OlsHeader.cpp" line="24"/>
        <source>File too small for OLS header (%1 bytes, need %2)</source>
        <translation>文件太小，无法容纳 OLS 头 (%1 字节，需要 %2)</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsHeader.cpp" line="34"/>
        <source>Magic mismatch: expected 0x%1, got 0x%2</source>
        <translation>魔术字不匹配：预期 0x%1，实际 0x%2</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsHeader.cpp" line="41"/>
        <source>Signature mismatch: expected &apos;WinOLS File&apos;</source>
        <translation>签名不匹配：预期 &apos;WinOLS File&apos;</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsHeader.cpp" line="46"/>
        <source>Missing NUL terminator after signature</source>
        <translation>签名后缺少 NUL 终止符</translation>
    </message>
</context>
<context>
    <name>ols::OlsImporter</name>
    <message>
        <location filename="../src/io/ols/OlsImporter.cpp" line="38"/>
        <source>Header declares size %1 but actual is %2</source>
        <translation>头部声明大小为 %1，但实际为 %2</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsImporter.cpp" line="53"/>
        <source>Project metadata parse failed: %1</source>
        <translation>项目元数据解析失败：%1</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsImporter.cpp" line="93"/>
        <source>Default</source>
        <translation>默认</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsImporter.cpp" line="134"/>
        <source>Version %1</source>
        <translation>版本 %1</translation>
    </message>
</context>
<context>
    <name>ols::OlsKennfeldParser</name>
    <message>
        <location filename="../src/io/ols/OlsKennfeldParser.cpp" line="817"/>
        <source>intern payload too small (%1 bytes)</source>
        <translation>intern 负载太小 (%1 字节)</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsKennfeldParser.cpp" line="825"/>
        <source>intern payload map count %1 out of range</source>
        <translation>intern 负载映射图数量 %1 超出范围</translation>
    </message>
</context>
<context>
    <name>ols::OlsRomExtractor</name>
    <message>
        <location filename="../src/io/ols/OlsRomExtractor.cpp" line="253"/>
        <source>No ROM segments found (no FADECAFE sentinels and no valid M1-anchored per-Version directory header)</source>
        <translation>未找到 ROM 段（无 FADECAFE 哨兵，也无有效的 M1 锚定每版本目录头）</translation>
    </message>
    <message>
        <location filename="../src/io/ols/OlsRomExtractor.cpp" line="269"/>
        <source>Segment %1: data_start 0x%2 + flash_size 0x%3 exceeds file bounds (%4)</source>
        <translation>段 %1：data_start 0x%2 + flash_size 0x%3 超出文件边界 (%4)</translation>
    </message>
</context>
<context>
    <name>winols::BuildIndexProgressDlg</name>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="43"/>
        <source>Building similarity index</source>
        <translation>正在构建相似度索引</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="81"/>
        <source>Indexing ROM fingerprints</source>
        <translation>正在索引 ROM 指纹</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="85"/>
        <source>Computing similarity fingerprints for every .ols / .kp / .bin below the configured WOLS catalog roots.  This is a one-time scan; subsequent searches will be instant.</source>
        <translation>正在为已配置的 WOLS 目录根下的每个 .ols / .kp / .bin 计算相似度指纹。这是一次性扫描；后续搜索将即时完成。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="109"/>
        <source>Files</source>
        <translation>文件</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="110"/>
        <source>Rate</source>
        <translation>速率</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="111"/>
        <source>Elapsed</source>
        <translation>已用时间</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="112"/>
        <source>ETA</source>
        <translation>预计时间</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="115"/>
        <source>Currently</source>
        <translation>当前</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="118"/>
        <source>preparing scan…</source>
        <translation>正在准备扫描…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="125"/>
        <source>Recent activity</source>
        <translation>最近活动</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="134"/>
        <source>Safe to leave running overnight.  Press Pause to suspend, Cancel to stop early — already-processed files are kept.</source>
        <translation>可以放心过夜运行。按暂停挂起，按取消提前停止 — 已处理的文件会保留。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="142"/>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="160"/>
        <source>Pause</source>
        <translation>暂停</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="144"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="160"/>
        <source>Resume</source>
        <translation>继续</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="162"/>
        <source>Paused.  No files are being read.  Click Resume to continue.</source>
        <translation>已暂停。未在读取文件。点击继续以恢复。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="163"/>
        <source>Safe to leave running overnight.  Press Pause to suspend, Cancel to stop.</source>
        <translation>可以放心过夜运行。按暂停挂起，按取消停止。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="169"/>
        <source>Cancelling…</source>
        <translation>正在取消…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="170"/>
        <source>Stopping after the current file finishes…</source>
        <translation>当前文件完成后停止…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="219"/>
        <source>done</source>
        <translation>完成</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="239"/>
        <source>Cancelled by user.  %1 files indexed.</source>
        <translation>用户已取消。已索引 %1 个文件。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="240"/>
        <source>Done — %1 files indexed and ready to query.</source>
        <translation>完成 — 已索引 %1 个文件，可以查询。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="243"/>
        <source>You can close this dialog.</source>
        <translation>可以关闭此对话框。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/BuildIndexProgressDlg.cpp" line="245"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <source>A fingerprint is a compact comparison record. The index is used to find similar files in future searches.</source>
        <translation>文件指纹是用于比较文件的精简特征记录。相似度索引会供以后的文件搜索使用。</translation>
    </message>
</context>
<context>
    <name>winols::SimilarFilesDlg</name>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="339"/>
        <source>Find similar files / projects</source>
        <translation>查找相似文件/项目</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="345"/>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="677"/>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="1201"/>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="1238"/>
        <source>Find similar</source>
        <translation>查找相似</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="346"/>
        <source>Could not open similarity index:
%1</source>
        <translation>Could not open similarity index:
%1</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="358"/>
        <source>Index: %1 files cached</source>
        <translation>索引：已缓存 %1 个文件</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="364"/>
        <source>Fuzzy index empty — showing exact WinOLS twins. Click “Rebuild index” for fuzzy similarity.</source>
        <translation>模糊索引为空 — 仅显示 WinOLS 完全相同的孪生文件。点击“重建索引”以启用模糊相似度。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="403"/>
        <source>Source:</source>
        <translation>来源：</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="405"/>
        <source>&lt;active project&gt;</source>
        <translation>&lt;当前项目&gt;</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="413"/>
        <source>Min similarity:</source>
        <translation>最低相似度：</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="428"/>
        <source>% Match</source>
        <translation>% 匹配</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="428"/>
        <source>Source</source>
        <translation>源</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="428"/>
        <source>Byte%</source>
        <translation>字节%</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="429"/>
        <source>Make</source>
        <translation>品牌</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="429"/>
        <source>Model</source>
        <translation>型号</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="429"/>
        <source>ECU</source>
        <translation>ECU</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="429"/>
        <source>SW</source>
        <translation>软件版本</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="429"/>
        <source>File</source>
        <translation>文件</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="448"/>
        <source>Sync WinOLS</source>
        <translation>同步 WinOLS</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="449"/>
        <source>Copy the WinOLS catalog into a local database (read-only, one-time; survives WinOLS format changes)</source>
        <translation>将 WinOLS 目录复制到本地数据库(只读、一次性;WinOLS 格式变更后仍可用)</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="451"/>
        <source>Rebuild index</source>
        <translation>重建索引</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="452"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="455"/>
        <source>Open as comparison</source>
        <translation>作为对比打开</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="457"/>
        <source>Close</source>
        <translation>关闭</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="509"/>
        <source>Could not fingerprint source ROM: %1</source>
        <translation>无法对源 ROM 进行指纹识别：%1</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="514"/>
        <source>Could not fingerprint source ROM</source>
        <translation>无法对源 ROM 进行指纹识别</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="520"/>
        <source>Source ROM is empty or all-padding — nothing to compare.</source>
        <translation>源 ROM 为空或全是填充数据 — 无法对比。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="530"/>
        <source>Searching %1 files…</source>
        <translation>正在搜索 %1 个文件…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="552"/>
        <source>Search failed: %1</source>
        <translation>搜索失败：%1</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="559"/>
        <source>Search failed</source>
        <translation>搜索失败</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="579"/>
        <source>%1 matches · %2 ms · index size %3</source>
        <translation>%1 个匹配 · %2 毫秒 · 索引大小 %3</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="638"/>
        <source>(file)</source>
        <translation>（文件）</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="645"/>
        <source>Jaccard %1%  ·  containment %2%</source>
        <translation>Jaccard %1% · 包含度 %2%</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="678"/>
        <source>The WinOLS catalog hasn&apos;t been copied locally yet.

Copy it now? This reads your WinOLS Cache_*.db once (read-only) into a local database, so similarity search works without touching WinOLS again — and keeps working even if WinOLS later changes its format.</source>
        <translation>WinOLS 目录尚未复制到本地。

现在复制吗?此操作将一次性(只读)读取您的 WinOLS Cache_*.db 到本地数据库,使相似度搜索无需再访问 WinOLS — 即使 WinOLS 之后更改格式也能继续工作。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="686"/>
        <source>WinOLS catalog not copied locally — click “Sync WinOLS” to enable similarity search.</source>
        <translation>WinOLS 目录未复制到本地 — 点击“同步 WinOLS”以启用相似度搜索。</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="696"/>
        <source>Copying WinOLS catalog locally (one-time)…</source>
        <translation>正在将 WinOLS 目录复制到本地(一次性)…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="698"/>
        <source>Sync WinOLS catalog</source>
        <translation>同步 WinOLS 目录</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="713"/>
        <source>WinOLS catalog copied: %1 files · %2 source DBs (%3 unreadable) · %4 ms</source>
        <translation>WinOLS 目录已复制:%1 个文件 · %2 个源数据库(%3 个不可读)· %4 毫秒</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="809"/>
        <source>WinOLS similar (data area)</source>
        <translation>WinOLS 相似(数据区)</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="817"/>
        <source>WinOLS twin (project + data)</source>
        <translation>WinOLS 孪生(项目 + 数据)</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="818"/>
        <source>WinOLS twin (project)</source>
        <translation>WinOLS 孪生(项目)</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="819"/>
        <source>WinOLS twin (data area)</source>
        <translation>WinOLS 孪生(数据区)</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="833"/>
        <source>%1 (catalog: %2) — double-click to locate &amp; open</source>
        <translation>%1(目录:%2)— 双击以定位并打开</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="843"/>
        <source>%1 exact + %2 similar WinOLS match(es) — computing exact %…</source>
        <translation>%1 个完全 + %2 个相似 WinOLS 匹配 — 正在计算精确 %…</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="1006"/>
        <source>n/a</source>
        <translation>不适用</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="1202"/>
        <source>Could not locate the file on disk:
%1

%2</source>
        <translation>无法在磁盘上找到该文件:
%1

%2</translation>
    </message>
    <message>
        <location filename="../src/io/winols/SimilarFilesDlg.cpp" line="1239"/>
        <source>No scan roots configured.  Open Project Manager → WOLS Catalog → Settings to import paths from ols.cfg first.</source>
        <translation>未配置扫描根目录。请打开项目管理器 → WOLS 目录 → 设置，先从 ols.cfg 导入路径。</translation>
    </message>
    <message>
        <source>The minimum similarity filters the results. % Match summarizes fingerprint similarity. Byte% is the share of bytes compared that match when available.</source>
        <translation>最低相似度用于筛选结果。「匹配百分比」反映特征相似度。「字节百分比」有数据时表示比较过的字节中完全相同的比例。</translation>
    </message>
    <message>
        <source>Raise this percentage to show only closer matches.</source>
        <translation>提高百分比，只显示更相近的结果。</translation>
    </message>
    <message>
        <source>Rebuild the index of ROM fingerprints used to find similar files.</source>
        <translation>重新建立 ROM 特征索引，用于查找相似文件。</translation>
    </message>
    <message>
        <source>Similarity of the files’ fingerprints. A fingerprint is a compact summary for comparisons.</source>
        <translation>比较文件指纹后得出的相似度。文件指纹是一份方便比较的简短摘要。</translation>
    </message>
    <message>
        <source>Percentage of the compared bytes that contain the same value.</source>
        <translation>参与比较的字节中，数值完全相同的占比。</translation>
    </message>
    <message>
        <source>Reading the WinOLS catalog and copying its entries to RX14’s local database. The original catalog stays unchanged.</source>
        <translation>正在读取 WinOLS 目录，并把目录记录复制到 RX14 的本地数据库。WinOLS 原目录会保留原样。</translation>
    </message>
</context>
<context>
    <name>BubbleWidget</name>
    <message>
        <source>You</source>
        <translation>你</translation>
    </message>
    <message>
        <source>AI Assistant</source>
        <translation>AI 助手</translation>
    </message>
</context>
<context>
    <name>Datalog</name>
    <message>
        <source>Engine protection active</source>
        <translation>发动机保护状态</translation>
    </message>
    <message>
        <source>Time</source>
        <translation>时间</translation>
    </message>
    <message>
        <source>Engine RPM</source>
        <translation>发动机转速</translation>
    </message>
    <message>
        <source>Engine torque</source>
        <translation>发动机扭矩</translation>
    </message>
    <message>
        <source>Engine torque setpoint</source>
        <translation>目标发动机扭矩</translation>
    </message>
    <message>
        <source>Boost (intake mfd)</source>
        <translation>进气歧管压力</translation>
    </message>
    <message>
        <source>Boost setpoint</source>
        <translation>目标增压压力</translation>
    </message>
    <message>
        <source>Ambient pressure</source>
        <translation>环境气压</translation>
    </message>
    <message>
        <source>Lambda actual</source>
        <translation>实际空燃比系数 λ</translation>
    </message>
    <message>
        <source>Lambda target</source>
        <translation>目标空燃比系数 λ</translation>
    </message>
    <message>
        <source>Lambda controller</source>
        <translation>空燃比反馈调节</translation>
    </message>
    <message>
        <source>Intake air temp</source>
        <translation>进气温度</translation>
    </message>
    <message>
        <source>Coolant temp</source>
        <translation>冷却液温度</translation>
    </message>
    <message>
        <source>Oil temp</source>
        <translation>机油温度</translation>
    </message>
    <message>
        <source>Oil pressure</source>
        <translation>机油压力</translation>
    </message>
    <message>
        <source>Throttle</source>
        <translation>节气门开度</translation>
    </message>
    <message>
        <source>Accelerator pedal</source>
        <translation>油门踏板位置</translation>
    </message>
    <message>
        <source>Rail pressure (actual)</source>
        <translation>实际燃油轨压</translation>
    </message>
    <message>
        <source>Rail pressure (setpoint)</source>
        <translation>目标燃油轨压</translation>
    </message>
    <message>
        <source>Fuel low pressure setpoint</source>
        <translation>目标低压燃油压力</translation>
    </message>
    <message>
        <source>Injection duration</source>
        <translation>喷油持续时间</translation>
    </message>
    <message>
        <source>Long term fuel trim</source>
        <translation>长期燃油修正</translation>
    </message>
    <message>
        <source>Short term fuel trim</source>
        <translation>短期燃油修正</translation>
    </message>
    <message>
        <source>Ignition timing</source>
        <translation>点火角</translation>
    </message>
    <message>
        <source>Knock retard</source>
        <translation>爆震点火延迟</translation>
    </message>
    <message>
        <source>Knock detected</source>
        <translation>检测到爆震</translation>
    </message>
    <message>
        <source>Misfire counter</source>
        <translation>失火次数</translation>
    </message>
    <message>
        <source>Wastegate</source>
        <translation>涡轮废气旁通阀位置</translation>
    </message>
    <message>
        <source>MAF</source>
        <translation>进气质量流量</translation>
    </message>
    <message>
        <source>MAF setpoint</source>
        <translation>目标进气质量流量</translation>
    </message>
    <message>
        <source>Relative load</source>
        <translation>相对负荷</translation>
    </message>
    <message>
        <source>Gear</source>
        <translation>挡位</translation>
    </message>
    <message>
        <source>Exhaust temp</source>
        <translation>排气温度</translation>
    </message>
    <message>
        <source>Speed</source>
        <translation>车速</translation>
    </message>
    <message>
        <source>(unknown)</source>
        <translation>（未知信号）</translation>
    </message>
    <message>
        <source>Engine</source>
        <translation>发动机</translation>
    </message>
    <message>
        <source>Boost &amp; Air</source>
        <translation>增压和进气</translation>
    </message>
    <message>
        <source>Lambda &amp; Exhaust</source>
        <translation>空燃比和排气</translation>
    </message>
    <message>
        <source>Ignition</source>
        <translation>点火</translation>
    </message>
    <message>
        <source>Fuel</source>
        <translation>燃油</translation>
    </message>
    <message>
        <source>Aux</source>
        <translation>其他信号</translation>
    </message>
</context>
<context>
    <name>RomPatch</name>
    <message>
        <source>address mismatch (project: 0x%1, patch: 0x%2) — using project address</source>
        <translation>地址不一致（项目 0x%1，补丁 0x%2），已采用项目地址。</translation>
    </message>
    <message>
        <source>map not found by name, applying by stored address 0x%1</source>
        <translation>按名称未找到标定图，已按补丁记录的地址 0x%1 应用。</translation>
    </message>
    <message>
        <source>map not found in project and no source address stored</source>
        <translation>项目里没有找到标定图，补丁也没有记录来源地址。</translation>
    </message>
    <message>
        <source>out of ROM bounds (base=0x%1 off=%2 len=%3 romLen=%4)</source>
        <translation>数据超出 ROM 范围（起点 0x%1，偏移 %2，长度 %3，ROM 长度 %4）。</translation>
    </message>
    <message>
        <source>CRC mismatch — ROM region differs from source (applied anyway)</source>
        <translation>CRC 校验值不同，说明这段 ROM 数据与补丁来源不同，已继续应用。</translation>
    </message>
    <message>
        <source>%1 cell(s) had unexpected values (applied anyway)</source>
        <translation>%1 个格子的当前值与补丁预期不同，已继续应用。</translation>
    </message>
    <message>
        <source>%1 cell(s) applied</source>
        <translation>已应用 %1 个格子的改动。</translation>
    </message>
    <message>
        <source>%1 cell(s) applied — </source>
        <translation>已应用 %1 个格子的改动。</translation>
    </message>
</context>
<context>
    <name>TuneReport</name>
    <message>
        <source>Project</source>
        <translation>项目</translation>
    </message>
    <message>
        <source>Vehicle</source>
        <translation>车辆</translation>
    </message>
    <message>
        <source>ECU</source>
        <translation>控制器</translation>
    </message>
    <message>
        <source>Project software ID</source>
        <translation>项目记录的软件号</translation>
    </message>
    <message>
        <source>Project hardware ID</source>
        <translation>项目记录的硬件号</translation>
    </message>
    <message>
        <source>Target calibration ID (entered by operator)</source>
        <translation>操作者填写的目标标定 ID</translation>
    </message>
    <message>
        <source>Author</source>
        <translation>作者</translation>
    </message>
    <message>
        <source>Generated</source>
        <translation>生成时间</translation>
    </message>
    <message>
        <source>Baseline SHA-256</source>
        <translation>基准文件 SHA-256</translation>
    </message>
    <message>
        <source>Output SHA-256</source>
        <translation>导出文件 SHA-256</translation>
    </message>
    <message>
        <source>Output size (bytes)</source>
        <translation>导出文件大小（字节）</translation>
    </message>
    <message>
        <source>Rollback source</source>
        <translation>回退基准来源</translation>
    </message>
    <message>
        <source>%1 bytes differ from the baseline. %2 bytes in %3 ranges are outside known map cells.</source>
        <translation>与基准文件相比，共变更 %1 字节。其中 %2 字节分布在已知标定格之外的 %3 个区段。</translation>
    </message>
    <message>
        <source>File comparison</source>
        <translation>文件差异</translation>
    </message>
    <message>
        <source>These offsets can include axes, headers, checksum areas, or undefined data.</source>
        <translation>这些偏移可能涉及坐标轴、文件头、校验区域或缺少定义的数据。</translation>
    </message>
    <message>
        <source>Checksum</source>
        <translation>校验和</translation>
    </message>
    <message>
        <source>Log evidence</source>
        <translation>日志证据</translation>
    </message>
    <message>
        <source>No evidence is linked to this ROM.</source>
        <translation>这份 ROM 尚未关联日志证据。</translation>
    </message>
    <message>
        <source>No mapped cell differences to display.</source>
        <translation>已知标定格没有需要显示的差异。</translation>
    </message>
    <message>
        <source>Map</source>
        <translation>标定图</translation>
    </message>
    <message>
        <source>Type</source>
        <translation>类型</translation>
    </message>
    <message>
        <source>Address</source>
        <translation>文件偏移</translation>
    </message>
    <message>
        <source>Dimensions</source>
        <translation>尺寸</translation>
    </message>
    <message>
        <source>%1 (min/max)</source>
        <translation>%1（最小值 / 最大值）</translation>
    </message>
    <message>
        <source>Mean difference</source>
        <translation>均值变化</translation>
    </message>
    <message>
        <source>Changed cells</source>
        <translation>变更格数</translation>
    </message>
    <message>
        <source>Decoded pairs</source>
        <translation>成功换算的格数</translation>
    </message>
    <message>
        <source>Ranges and means use cells that could be decoded in both files. Changed cells count byte differences.</source>
        <translation>范围和均值只使用两个文件都能换算的格子。变更格数按底层字节比较。</translation>
    </message>
    <message>
        <source>Tuning Report</source>
        <translation>调校报告</translation>
    </message>
    <message>
        <source>%1 — Tuning Report</source>
        <translation>%1 · 调校报告</translation>
    </message>
    <message>
        <source>%1 of %2 maps changed, with %3 modified cells.</source>
        <translation>比较了 %2 张标定图，%1 张有变化，共变更 %3 个格子。</translation>
    </message>
    <message>
        <source>en</source>
        <translation>zh-CN</translation>
    </message>
    <message>
        <source>Calibration maps</source>
        <translation>标定图差异</translation>
    </message>
    <message>
        <source>Generated by romHEX14.</source>
        <translation>由 romHEX14 生成。</translation>
    </message>
</context>
</TS>
