# 《自由美利坚 LibertyAmerica》AAA FPS v2 设计 Spec

> 路径：Architectural（以概念图 + 玩法 + 画质三基准重做）。批准后才实现。
> 视觉基准图：`D:\ai\PixelWeave\output\la_yard_concept.png`（黄昏集装箱港区，本 spec 的验收锚点）。

## 1. 目标与三基准

把《自由美利坚》做成 CF/CS 式爆破 FPS，达到接近使命召唤/三角洲行动的写实质感。

- 视觉基准 = 概念图：黄昏、橙蓝集装箱、巨型龙门吊地标、右侧两层仓库、湿地面反射、海雾、泛光灯、叉车/木箱。
- 玩法基准 = CF/CS：T/CT 两队、回合制、A/B 包点、C4 安装/拆除、买菜单/经济、死亡重生、比分换边。
- 画质基准 = 写实 3A：高模 + 4K PBR + 贴花 + Lumen + 体积雾 + 湿地反射 + 电影级后期。

## 2. 现状差距（为什么重做）

当前 Lvl_LA_Yard 是灰盒+少量资产：地面铺装、布局走向、材质精度、光照氛围均未对齐概念图；回合/C4/HUD 只有测试未接入 PIE。v2 以概念图逐项验收。

## 3. 架构（继承不重构）

- 复用 `Variant_Shooter` + 第一人称模板；新增 `Source/LibertyAmerica/Game/`（回合/C4/角色/HUD 已有，本次接入循环）。
- 地图 `Content/Maps/Lvl_LA_Yard` 按概念图重建为完整场景。
- 三 MCP：blender 高模/烘焙；pixelweave 概念细化/PBR/贴花；unreal-mcp Fab 安装/导入/总装/PIE/截图/性能。

## 4. 概念图拆解 → 验收清单

| 概念元素 | 来源 | 验收 |
|---|---|---|
| 巨型龙门吊（A点地标） | blender 高模（桁架/缆绳/吊具） | 剪影+细节接近概念 |
| 橙蓝集装箱群（三路） | Fab + blender 细节 + pixelweave 箱漆 | 成排成层、有锈/编号 |
| 右侧两层仓库（卷帘门/外梯/灯窗） | blender + Fab Warehouse | 两层、可进、有灯窗 |
| 湿地面反射 | pixelweave 沥青/水渍 + unreal 材质 | 低粗糙+反射明显 |
| 黄昏暖阳+冷蓝阴影 | unreal Lumen/天空/曝光 | 色调接近概念 |
| 海雾/光轴 | unreal 体积雾+泛光 | 有体积光、不过曝 |
| 叉车/木箱/油桶/掩体 | Fab + pixelweave 贴花 | 关键点位有掩体 |

## 5. 玩法数据流

输入→`ALACharacter`→`AShooterWeapon`→命中→`TakeDamage`→`ALAMatchState`→`ALAHUD`。
C4：`AC4Bomb` 计时/拆除→`ALAMatchGameMode` 判回合→换边/比分。
买菜单：回合开始冻结→`BuyWeapon` 扣钱→经济结算（击杀/胜负/拆弹）。

## 6. 错误与边界

Fab 安装失败→下载导入；资产版本<5.9→升级核对；C4 非法/重复/中断→拒绝+提示；回合超时/平局→默认裁决；性能超标→降档保 60fps。

## 7. 测试与验收

- 逻辑 C++ 自动化测试（回合/C4/经济/护甲），先红后绿。
- 地图/画面：对照概念图逐项验收 + SceneCapture 对比图；PIE 前台实测 60fps。
- 每个任务：先写验收/失败测试→实现→本回合内运行证据。

## 8. 范围（YAGNI）

首版只做：1 张对齐概念图的完整地图 + 完整爆破循环 + 买菜单 + HUD + 写实 3A 打磨。
不做：多地图、大逃杀、皮肤、语音、反作弊、联机大厅。

> AI生成
