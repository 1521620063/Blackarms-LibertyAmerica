# 《自由美利坚 LibertyAmerica》CS/CF 式 FPS 实施计划

**Goal:** 在现有 UE5.9 工程（Variant_Shooter + 第一人称模板）上，交付一张原创写实大地图与可玩的爆破/团队竞技闭环。

**Architecture:** 继承不重构：规则层 `Source/LibertyAmerica/Game/` 继承 `AShooterGameMode/Character`，新增回合状态机、C4、包点、HUD；关卡 `Lvl_LA_Yard` 由灰盒→Fab/Blender/pixelweave 资产替换；三 MCP 流水线协同。

**Tech Stack:** UE 5.9 C++（Nanite/Lumen/VSM/TSR）、Enhanced Input、StateTree/EQS（AI）、UMG；unreal-mcp / blender-mcp / pixelweave；Fab 免费资产。

**Spec:** `docs/superpowers/specs/2026-12-31-liberty-america-fps-design.md`

## Global Constraints

- 引擎 UE 5.9；DX12 + SM6；模块名 `LibertyAmerica`；不改动模板基类签名，仅继承/扩展。
- 工程当前非 git → Task 0 先 `git init` 并提交基线，后续每任务一提交。
- 地图 `Content/Maps/Lvl_LA_Yard.umap`；全图 150×130m、核心 110×90m；通道宽 3.5–4.5m、掩体高 1.2m、门 2.2×1.1m。
- 节奏：T→A/B 16–20s、T→中 9–11s、CT→A/B 8–10s、CT 转点 14–16s；出生点不可直视包点。
- 画质：Nanite+Lumen+VSM+TSR；4K PBR；RTX 4070 1440p≈60fps。
- 三 MCP 交换目录 `D:\ai\LibertyAmerica\.temp\exchange`；Fab 主体量 ~80%。
- Fab 许可：CC-BY 成品署名；Personal 免费档；aiTrainingForbidden 不用于训练。
- TDD：代码先写失败自动化测试再实现；资产先写验收清单再搭建再核对。
- 命名：C++ 前缀 `LA`；蓝图 `BP_LA_*`；材质 `M_LA_*`；贴图 `T_LA_*`。

## Review Focus

- C4 拆除中断/重复安装/非法点 → 拒绝且 HUD 提示（Task 2 补测试）。
- 回合超时/平局/换边 → 状态机默认裁决不卡死（Task 1 补测试）。
- 回合结束瞬间死亡/重生 → 不计入下回合比分（Task 1/3 补测试）。
- 资产引擎版本<5.9 导入 → 无丢失材质/碰撞（Task 8 验收）。
- Nanite 网格碰撞缺失 → 玩家不穿模（Task 8/10 验收）。
- 性能超标 → 自动降档保 60fps（Task 10 验收）。

---

### Task 0: 工程纪律与测试基座

**Files:**
- Create: `.gitignore`、`Source/LibertyAmerica/Tests/LATestBase.h`
- Modify: `LibertyAmerica.uproject`（如需加测试模块依赖）

**Interfaces:**
- Produces: 自动化测试命名空间 `LibertyAmerica.*`；git 基线提交。

- [ ] Step 1: `git init` + 写 `.gitignore`（Binaries/Intermediate/Saved/DerivedDataCache/.vs/.temp）+ 基线提交。
- [ ] Step 2: 编译确认基线可构建：`Run: UBT LibertyAmericaEditor Win64 Development`，Expected: 0 error。
- [ ] Step 3: 建 `LATestBase.h`（包含 Automation.h 的公共头），提交。

### Task 1: 回合状态机与比分（TDD）

**Files:**
- Create: `Source/LibertyAmerica/Game/LAMatchGameMode.{h,cpp}`、`Game/LAMatchState.{h,cpp}`、`Game/LARulesTypes.h`
- Test: `Source/LibertyAmerica/Tests/LAMatchTests.cpp`

**Interfaces:**
- Consumes: `AShooterGameMode`。
- Produces: `enum class ELARoundPhase{Warmup,Live,RoundEnd,MatchEnd}`、`ELATeam{T,CT}`；
  `void StartWarmup(); void StartLiveRound(); void EndRound(ELATeam Winner); int32 GetScore(ELATeam) const; ELARoundPhase GetRoundPhase() const;`

- [ ] Step 1: 写失败测试 `LAMatchTests.cpp`：
```cpp
#include "CoreMinimal.h"
#include "Misc/Automation.h"
#include "Game/LAMatchGameMode.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLARoundTest, "LibertyAmerica.Match.RoundTransition",
  EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FLARoundTest::RunTest(const FString&) {
  ALAMatchGameMode* GM = NewObject<ALAMatchGameMode>();
  GM->StartWarmup();
  TestEqual(TEXT("warmup"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::Warmup);
  GM->StartLiveRound();
  TestEqual(TEXT("live"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::Live);
  GM->EndRound(ELATeam::T);
  TestEqual(TEXT("roundend"), (int32)GM->GetRoundPhase(), (int32)ELARoundPhase::RoundEnd);
  TestEqual(TEXT("T score"), GM->GetScore(ELATeam::T), 1);
  return true;
}
```
- [ ] Step 2: 运行确认失败（类型未定义）。Run: 编辑器 `Automation RunTests LibertyAmerica.Match`。
- [ ] Step 3: 最小实现 `LARulesTypes.h` + `LAMatchGameMode`（状态机+比分+超时裁决）。
- [ ] Step 4: 运行确认通过；补「超时/平局/换边」测试并过。
- [ ] Step 5: 提交 `feat: match round state machine`。

### Task 2: C4 与包点（TDD）

**Files:**
- Create: `Game/AC4Bomb.{h,cpp}`（命名 `AC4Bomb` 类前缀 A）、`Game/ABombSite.{h,cpp}`
- Test: `Tests/LAC4Tests.cpp`

**Interfaces:**
- Produces: `bool IsPlanted() const; bool IsDefused() const; void Plant(ABombSite* Site); void StartDefuse(); void InterruptDefuse(); float GetDefuseProgress() const;`

- [ ] Step 1: 写失败测试：
```cpp
#include "CoreMinimal.h"
#include "Misc/Automation.h"
#include "Game/C4Bomb.h"
IMPLEMENT_SIMPLE_AUTOMATION_TEST(FLAC4Test, "LibertyAmerica.C4.PlantDefuse",
  EAutomationTestFlags::ApplicationContextMask | EAutomationTestFlags::ProductFilter)
bool FLAC4Test::RunTest(const FString&) {
  AC4Bomb* B = NewObject<AC4Bomb>();
  TestFalse(TEXT("not planted"), B->IsPlanted());
  B->Plant(nullptr);
  TestTrue(TEXT("planted"), B->IsPlanted());
  B->StartDefuse(); B->InterruptDefuse();
  TestFalse(TEXT("interrupted not defused"), B->IsDefused());
  return true;
}
```
- [ ] Step 2: 运行确认失败。
- [ ] Step 3: 实现 C4（计时/拆除进度/爆炸半径伤害）+ ABombSite（安装合法性）。
- [ ] Step 4: 运行通过；补「非法点/重复安装」测试并过。
- [ ] Step 5: 提交 `feat: c4 bomb and bomb sites`。

### Task 3: 角色扩展与 HUD（TDD 部分）

**Files:**
- Create: `Game/LACharacter.{h,cpp}`（继承 AShooterCharacter）、`UI/LAHUD.{h,cpp}`（继承 ShooterUI）
- Modify: `BP_LA_*` 蓝图挂接；`Content/FirstPerson` 输入映射复用。
- Test: `Tests/LACharacterTests.cpp`（护甲减伤/买菜单开关/钳子拆除加速）。

**Interfaces:**
- Consumes: Task1/2 的回合与 C4 接口。
- Produces: `void BuyWeapon(TSubclassOf<AShooterWeapon>); void SetArmor(float); bool HasDefuseKit() const;`

- [ ] Step 1: 写失败测试（护甲减伤比例、钳子使拆除时间减半）。
- [ ] Step 2: 运行确认失败。
- [ ] Step 3: 实现 LACharacter + LAHUD（回合/比分/金钱/C4 进度/准星）。
- [ ] Step 4: 运行通过；PIE 手动核对 HUD 显示。
- [ ] Step 5: 提交 `feat: la character and hud`。

### Task 4: 地图灰盒与走图验收

**Files:**
- Create: `Content/Maps/Lvl_LA_Yard.umap`；`Source/LibertyAmerica/Map/LAMapBuilder`（编辑器批处理）。

**验收清单（先写后搭）:**
- [ ] 用 unreal LevelToolset/PrimitiveToolset 按 Global Constraints 尺寸搭三线双点+外环+两层仓库灰盒。
- [ ] PIE + InputToolset 走 T/CT 路线记时，核对节奏目标；查出生点视线不直视包点。
- [ ] SceneCapture 出俯视灰盒图存档 `.temp/exchange/blockout_top.png`。
- [ ] 提交 `feat: yard blockout`。

### Task 5: Fab 免费资产批量安装

**Files:** 资产落入 `/Game/Fab/…`（安装目录）。

**验收清单:**
- [ ] FabToolset.search(bFreeOnly)→get_details 核对→install_fab_listing（按 installOptions）。
- [ ] 清单：Shipping Container PBR、Cargo 蓝/红/绿、Rigged Red、Freight 锈/橙、Dock Pier、Mooring Bollards、Quixel Industrial Dock、KALMAR DRU450、Mobile Crane、Warehouse(Quixel)、Industry Props 6、Construction Site VOL.2、Working Pallet Truck、Street Lamp、Crate 系列。
- [ ] complete_project（Free Modular Dock Kit）走 Fab 页下载→StaticMeshToolset 导入。
- [ ] 核对每个资产无丢失材质；记录 CC-BY 署名清单。
- [ ] 提交 `feat: fab asset intake`。

### Task 6: Blender 地标与缺件

**Files:** `.temp/exchange/*.fbx|glb`（Blender 导出）。

**验收清单:**
- [ ] blender execute_blender_code 精修龙门吊/reach stacker、模块墙/栈桥；UV+法线/AO 烘焙。
- [ ] 导出 FBX/GLB 到交换目录；get_object_detail_summary 核对尺寸/三角面。
- [ ] 提交 `feat: blender landmarks`。

### Task 7: pixelweave 概念与贴图

**Files:** `D:\ai\PixelWeave\output\*`→拷贝 `.temp/exchange/tex/`。

**验收清单:**
- [ ] generate_image 出黄昏港区概念图定调；无缝 PBR（锈金属/混凝土/沥青/箱漆）、贴花（锈/油/水/编号 LA-7）、天空。
- [ ] edit_image 修无缝/变体；核对分辨率≥2K、无文字畸变。
- [ ] 提交 `feat: pixelweave textures`。

### Task 8: 导入 + Nanite + 材质 + 替换

**Files:** `/Game/Maps/…`、`M_LA_*`、`T_LA_*`。

**验收清单:**
- [ ] StaticMeshToolset 导入交换目录模型，开 Nanite、加碰撞；TextureToolset 导入贴图；MaterialToolset 建 PBR/贴花。
- [ ] 用资产替换灰盒（主视线无灰盒残留）；摆箱/油桶/叉车/吊机。
- [ ] PIE 核对无穿模、可跳 1.2m 掩体；截图对比灰盒。
- [ ] 提交 `feat: asset replace and materials`。

### Task 9: 黄昏光照与后期（AAA）

**验收清单:**
- [ ] Lumen GI+反射、VSM、TSR；黄昏低角太阳+HDRI+体积雾+光轴；灯具自发光。
- [ ] 后期色调/轻 DOF/bloom/颗粒；ConfigSettings 设档。
- [ ] SceneCapture 出第一人称/俯视成品图。
- [ ] 提交 `feat: dusk lighting and post`。

### Task 10: 性能 / 碰撞 / 穿模复查

**验收清单:**
- [ ] PerfToolset.Stats/GpuProfiler 测 1440p 帧率；不达标降 Nanite/阴影/贴图档至≈60fps。
- [ ] 全图走查穿模/卡点；修复后复测。
- [ ] 提交 `fix: perf and collision pass`。

### Task 11: 交付与分支收尾

**验收清单:**
- [ ] 自动化测试全绿（`Automation RunTests LibertyAmerica`）。
- [ ] SceneCapture 录 30s 展示视频 + 俯视/第一人称对比图。
- [ ] finishing-branch：整支评审→合并→打包（Windows）验证可运行。
- [ ] 提交 `chore: release vertical slice`。

> AI生成
