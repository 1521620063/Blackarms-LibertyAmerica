# 《自由美利坚 LibertyAmerica》CS/CF 式 FPS 设计 Spec

> 状态：待用户审阅批准。批准后才进入 writing-plans / 实现。
> 路径分类：Architectural（新子系统：关卡 + 玩法规则 + 美术管线）。

## 1. 目标与成功标准

做一款类似 CS / CF 的第一人称射击游戏《自由美利坚 LibertyAmerica》，复用工程现有
`Variant_Shooter` 与第一人称模板，交付一张**原创**大地图与可玩的爆破 / 团队竞技闭环，
画面走写实 3A 观感。

成功标准（可验证）：
- 一张原创地图 `Lvl_LA_Yard`（150×130m，核心 110×90m），三线双点 + 外环 + 两层仓库。
- 可玩闭环：T/CT 两队、回合制、A/B 包点、C4 安装/拆除、死亡/重生、比分与 HUD。
- 写实画质：Nanite + Lumen + VSM + TSR，Quixel/PBR 4K，黄昏体积雾；RTX 4070 1440p≈60fps。
- 全程三 MCP 协同：unreal-mcp（总装/Fab/PIE/截图/性能）、blender-mcp（地标/烘焙）、pixelweave（概念/贴图/贴花）。
- 主体量资产来自 Fab 免费（unreal-mcp FabToolset 安装），自制仅补地标与缺件。

## 2. 既有资产（只读探索结论，跟随不重构）

- C++ 模块 `LibertyAmerica`（UE 5.9，Runtime，依赖 Engine/AIModule/UMG）。
- 第一人称模板：`ALibertyAmericaCharacter`（输入/相机/第一人称网格）、
  `Content/FirstPerson/Blueprints/BP_FirstPerson{Character,PlayerController,GameMode}`、`ABP_FP_Copy`、`Lvl_FirstPerson`。
- 射击变体 `Variant_Shooter`：`AShooterCharacter`（HP/Team/Respawn/武器库存 IShooterWeaponHolder）、
  `AShooterWeapon`/`AShooterProjectile`/`AShooterPickup`、`AShooterGameMode`/`AShooterPlayerController`、
  AI（`ShooterNPC`/`ShooterAIController`/`ShooterNPCSpawner`/StateTree/EQS）、UI（`ShooterUI`/`ShooterBulletCounterUI`）。
- 武器资产：`Content/Weapons/{Rifle,Pistol,GrenadeLauncher}`。
- 插件：StateTree、GameplayStateTree、ControlRig、FullBodyIK、ModelingToolsEditorMode。
- 工程**非 git 仓库** → 计划 Task 0 初始化 git 以启用账本/提交/收尾。

## 3. 架构与组件

新增代码集中在 `Source/LibertyAmerica/Game/`（规则）与 `Source/LibertyAmerica/Map/`（关卡工具），
不改动模板基类签名，仅继承/扩展：

| 组件 | 职责 | 基类/接口 |
|---|---|---|
| `ALAMatchGameMode` | 回合状态机（Warmup→Live→RoundEnd→MatchEnd）、比分、换边 | 继承 `AShooterGameMode` |
| `ALAMatchState` | 复制回合/比分/时间到客户端 | `AGameStateBase` |
| `ALAPlayerState` | 击杀/死亡/金钱/队籍 | `APlayerState` |
| `AC4Bomb` | 安装/倒计时/拆除/爆炸半径伤害 | `AActor` + 接口 |
| `ABombSite` | 包点体积、安装合法性判定 | `AActor`（Box 触发） |
| `ALACharacter` | 继承 `AShooterCharacter`，加买菜单/护甲/钳子 | 继承 |
| `ALAHUD` | 回合/比分/金钱/C4 进度/准星 | 继承 `ShooterUI` |
| `ULAMapBuilder`（编辑器） | 灰盒→资产替换的批处理脚本入口 | Python/EditorUtility |

数据流：输入→`ALACharacter`→`AShooterWeapon`→`ShooterProjectile`/hitscan→`TakeDamage`→
`ALAMatchState` 复制→`ALAHUD`。C4：`AC4Bomb` 计时→爆炸→`ALAMatchGameMode` 判回合。

## 4. 地图设计（原创，只借结构）

- 名称候选：自由港 Liberty Harbor / 七号堆场 YARD 7 / 北堤 NORTH WHARF（默认自由港）。
- 主题：黄昏集装箱港口堆场；冷蓝灰 + 橙；地标龙门吊/reach stacker；编号「LA-7」。
- 布局：三线（长堤/闸口/仓区）+ 双包点 A/B + 外环 + 两层仓库；出生点对称、不可直视包点。
- 尺寸与节奏见计划 Global Constraints。

## 5. 美术管线（三 MCP + Fab）

- Fab（unreal-mcp FabToolset）：集装箱/码头/仓库/工业道具/吊机/叉车/路灯/箱体，~80% 体量。
- blender-mcp：地标精修、缺件模块墙/栈桥、UV/法线/AO 烘焙、导出 FBX/GLB 到 `.temp/exchange`。
- pixelweave：概念图、无缝 PBR（锈金属/混凝土/沥青/箱漆）、贴花、天空、加载图。
- unreal-mcp：导入（StaticMesh+Nanite+碰撞 / Texture / Material）、摆放、灯光、PIE、截图、性能。

## 6. 错误处理与边界

- Fab 安装失败/未登录 → 回退手动下载导入；complete_project 不直接 install。
- 资产引擎版本低于 5.9 → 导入时升级/重定向，验证无丢失材质。
- C4 非法安装点/重复安装/拆除中断 → 明确拒绝并 HUD 提示。
- 回合超时/平局/掉线 → 状态机有默认裁决，不卡死。
- 性能超标 → 降 Nanite/阴影/贴图档，保 60fps 目标。

## 7. 测试策略（TDD 适配 UE）

- 逻辑用 C++ 自动化测试（`FAutomationTestBase`）：伤害/弹药/回合状态机/C4/包点判定。
- 关卡/美术用「先定验收检查→搭建→PIE/SceneCapture 验证」：走图计时、视线、碰撞、截图对比、Perf 帧率。
- 每个代码任务先写失败测试再实现；每个资产任务先写验收清单再搭建再核对。

## 8. 范围（YAGNI）

首版只做：1 张地图 + 爆破/团队竞技闭环 + 写实美术 + HUD。**不做**：多地图、大逃杀、
完整经济商店皮肤、语音、反作弊、联机大厅（留待后续计划）。

> AI生成
