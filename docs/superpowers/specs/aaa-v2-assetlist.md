# AAA v2 · 概念拆解与资产清单（Task 1）

基准图：`D:\ai\PixelWeave\output\la_yard_concept.png`
单位 cm；地图 X±7500,Y±6500；T北(+Y) CT南(-Y)；A点西(-4500,0) B点东(4500,0)。

## 一、概念元素 → 来源 → 落点 → 验收

| 元素 | 来源 | 资产/自制 | 落点 | 验收 |
|---|---|---|---|---|
| 巨型龙门吊（A点地标） | blender 高模 | SM_LA_GantryCrane（升级为桁架+缆绳+吊具高模） | A点(-4500,0) 横跨 | 剪影+桁架细节接近概念 |
| reach stacker 正面吊 | Fab | KALMAR DRU450(/Game/Fab) | A点旁 | 有驾驶室/吊臂细节 |
| 集装箱群（三路） | Fab+pixelweave | SM_Container20F/40F + 橙/蓝箱漆贴图 | 左长堤/中闸口/仓区 | 成排成层、有锈与编号 |
| 两层仓库（右） | blender+Fab | blender 两层+外梯+卷帘门+灯窗 + Quixel Warehouse 内饰 | 仓区(4750,0) | 两层可进、外梯、亮灯窗 |
| 湿地面反射 | pixelweave+unreal | T_LA_Asphalt + 水渍贴花 + 低粗糙材质 | 全图地面 | 明显湿地反射、不糊 |
| 黄昏暖阳+冷蓝阴影 | unreal | DuskSun+SkyAtmosphere+SkyLight+曝光 | 全场 | 色调接近概念 |
| 海雾/光轴 | unreal | ExponentialHeightFog+泛光 SpotLight | 全场/灯杆 | 有体积光、不过曝 |
| 叉车 | Fab/blender | Working Pallet Truck(UE5.8) 或精修 | 仓区/中闸口 | 有货叉/车体细节 |
| 木箱/油桶/掩体 | Fab | Quixel Warehouse 箱/桶 + 贴花 | 包点/拐角 | 关键点位有掩体 |
| 护栏/灯杆/泛光灯 | blender+Fab | blender 护栏 + Street Lamp + SpotLight | 长堤/四角 | 有灯杆与灯头 |
| 天空/远景海平线 | pixelweave | 天空/远景贴图或 HDRI | 天空 | 与黄昏一致 |

## 二、缺件清单（需自制，Fab 未直接命中）

- 高模桁架龙门吊（现 72 顶点灰模，需重做）。
- 仓库两层结构 + 外梯 + 卷帘门 + 灯窗。
- 码头护栏、灯杆（可先用 Street Lamp 补）。
- 湿地水渍/锈迹/编号贴花。

## 三、Fab 安装/已入核对

- 已入：Sayantan 集装箱、Quixel Warehouse(全套)、Fab KALMAR、Working Pallet Truck(待装)。
- 待装/补搜：Dock 五金、街灯、额外集装箱色（橙/红/绿）。

## 四、验收方式

- 元素逐个在 SceneCapture 对比图中与概念图核对；缺件全部落到 Task 2/3 产出。

Task 1: complete（清单已出，缺件明确）。

> AI生成
