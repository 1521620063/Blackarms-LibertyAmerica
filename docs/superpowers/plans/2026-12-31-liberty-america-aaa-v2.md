# 《自由美利坚》AAA FPS v2 实施计划

**Goal:** 以概念图为视觉基准，交付对齐概念图的完整原创地图 + CF/CS 完整爆破循环 + 接近 CoD/三角洲的写实质感。

**Architecture:** 继承 Variant_Shooter；三 MCP 流水线（blender 高模、pixelweave 贴图、unreal 总装/Fab/PIE/截图）；回合/C4/经济/HUD 接入可玩循环。

**Tech Stack:** UE5.9 C++（Nanite/Lumen/VSM/TSR）、Enhanced Input、StateTree/EQS、UMG；blender-mcp / unreal-mcp / pixelweave；Fab 免费；Git LFS。

**Spec:** `docs/superpowers/specs/2026-12-31-liberty-america-aaa-v2-design.md`
**视觉基准:** `D:\ai\PixelWeave\output\la_yard_concept.png`

## Global Constraints

- UE5.9 / DX12+SM6；模块 `LibertyAmerica`；继承不重构；单一 `main` 分支；二进制走 Git LFS。
- 地图 `Content/Maps/Lvl_LA_Yard`；150×130m、核心 110×90m；通道 3.5–4.5m、掩体 1.2m、门 2.2×1.1m。
- 画面：Nanite+Lumen+VSM+TSR；4K PBR+贴花；黄昏暖阳+冷蓝阴影+湿反射+体积雾；RTX 4070 1440p≈60fps。
- 交换目录 `.temp/exchange`；概念图逐项验收。
- TDD：逻辑先写失败自动化测试；美术先写验收清单再搭建再核对。
- 命名：C++ `LA*`；蓝图 `BP_LA_*`；材质 `M_LA_*`；贴图 `T_LA_*`。

## Review Focus

- C4 拆除中断/重复/非法点 → 拒绝+提示（Task5 测试）。
- 回合超时/平局/换边 → 默认裁决（Task5 测试）。
- 经济：买枪扣钱/不足拒绝/胜负结算（Task6 测试）。
- 资产<5.9 导入 → 无丢材质/碰撞（Task4 验收）。
- 对齐概念图：地标/仓库/湿地/雾/色调逐项（Task4/9 验收）。
- 性能超标 → 降档保 60fps（Task10 验收）。

---

### Task 0: 基线（main + LFS + 测试基座）
已在 main（bb15764..）。确认编译 0 error；账本建 `.superpowers/sdd/aaa-v2/progress.md`。

### Task 1: 概念拆解与资产清单
Files: `docs/…/aaa-v2-assetlist.md`。
验收：对照概念图列出每个元素的来源（Fab/blender/pixelweave）与目标位置；确认缺件（高模吊机、外梯、灯窗、护栏、叉车）。

### Task 2: Blender 高模与缺件
Files: `.temp/exchange/*.fbx`。
验收：高模龙门吊（桁架+缆绳+吊具）、仓库两层+外梯+卷帘门+灯窗、护栏/灯杆/叉车精修；UV+法线/AO 烘焙；导出并核对尺寸/面数。

### Task 3: pixelweave PBR 材质库
Files: `.temp/exchange/tex/*`。
验收：无缝沥青/混凝土/锈金属/箱漆(橙/蓝)、贴花(锈/油/水/编号LA-7)、细化概念图；≥2K、无缝、无文字畸变。

### Task 4: 地图按概念图重建布局
Files: `Lvl_LA_Yard`、`M_LA_*`。
验收：导入+Nanite+碰撞；按概念图摆放三路/仓库/吊机/湿地；主视线无灰盒；SceneCapture 顶视+透视对照概念图逐项核对。

### Task 5: 爆破循环接入 PIE（TDD）
Files: `Game/LAMatchGameMode`、C4/BombSite、PIE 接线。
Interfaces: `StartWarmup/StartLiveRound/EndRound/OnRoundTimeout`、C4 Plant/Defuse。
验收：先写失败测试（回合/超时/换边/C4）→实现→无头 `Automation RunTests LibertyAmerica` 全绿；PIE 可装/拆/判回合。

### Task 6: 角色/买菜单/经济（TDD）
Files: `Game/LACharacter`、`Game/LAEconomy`。
验收：护甲减伤/钳子/买枪扣钱/不足拒绝/胜负结算测试绿；回合开始冻结可买。

### Task 7: HUD UMG 接线
Files: `BP_LAHUD`(UMG)、`Game/LAHUD`。
验收：回合/比分/金钱/C4进度/准星/弹药/血条 在 PIE 正确显示；蓝图事件绑定。

### Task 8: 敌人 AI 与难度
Files: `ST_Shooter`、EQS、NPCSpawner。
验收：AI 会游走/索敌/射击；难度可调；导航网格覆盖三路。

### Task 9: 灯光/后期对齐概念图
验收：曝光/色调/体积雾/湿地反射/泛光 调到接近概念图；SceneCapture 出对比图；无过曝/全黑。

### Task 10: 碰撞/性能优化
验收：全图无穿模/卡点；PIE 前台实测≈60fps；超标降 Nanite/阴影/贴图档。

### Task 11: 评审 + 打包 + 推送
验收：自动化全绿；对比图+30s 视频；整支评审→修 Critical/Important→打包 Windows 可运行→推 main。

## 执行交接

计划已存 `docs/superpowers/plans/2026-12-31-liberty-america-aaa-v2.md`。推荐**内联执行**（资产任务多为 MCP 顺序操作、代码接口耦合）。请审阅 spec/plan 并选执行方式；批准后从 Task 1 概念拆解开始。

> AI生成
