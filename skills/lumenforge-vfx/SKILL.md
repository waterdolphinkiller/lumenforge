---
name: lumenforge-vfx
description: 用 LumenForge 在 Windows 本地生成原创法术、技能连招、能量轨迹或游戏特效素材，输出 MP4、单帧 PNG、透明序列或 Flipbook 图集。适用于用户要求实际渲染、修改配方和批量变体的任务。
---

# LumenForge

优先使用已连接的 vfx_catalog、vfx_validate、vfx_render 工具。工具参数直接传配方对象。若没有 MCP，使用本包内相对本文件的 `../../bin/lumen.exe`，也可用环境变量 LUMENFORGE_HOME 指向包根目录。另存配方，避免覆盖示例。

## 制作

- 运行 `lumen.exe list` 获取元素及建议峰值时间比例，`lumen.exe schema` 查看所有合法字段。参考包内 recipes。CLI 可以用 `lumen.exe render recipe.json --out DIR` 或 `lumen.exe render - --out DIR` 接收 UTF-8 JSON，读取标准输出的 output 和 manifest。CLI 校验使用 `lumen.exe validate recipe.json`。
- 将意图拆为蓄势、主形、命中和余韵。控制同一时刻的高亮面积。先用单一主色，辅色用于转折。两个效果可以有 0.2 至 0.5 秒重叠。用种子固定布局，调色、相机或时间时保留种子。
- 默认相机朝 +Z，Y 向上，世界原点在地面中心。图层支持 `angle`（偏航）、`pitch`（俯仰 -90..90）和 `roll`（横滚 -180..180），也支持按类型选择 `style`（见 `lumen.exe list` 的 `styles` 字段：例如 `slash` 的 `blade`，`storm` 的 `cage`/`rift`，`eclipse` 的 `sun`/`ring`，`nova` 的 `sphere`/`slice`，`sanctum` 的 `lotus`/`portal`/`pillars`，`comet` 的 `drop`/`skimmer`，`spiral` 的 `vortex`/`galaxy`/`dragon`，`beam` 的 `railgun`/`lance`）。`beam` 设置 `style` 或 `pitch`/`roll` 后以 `position` 为中心旋转（例如 `roll: -90`、`position: [0, 3.15, 0]` 为垂直天基光柱）。
- slash 的 curve 是四个局部三维控制点。默认 `slash` 落点约在 start + duration × 0.58（`blade` 约 0.46），`comet` 约在 0.47（`drop` 约 0.45，`skimmer` 横掠至 0.82），`eclipse` 收缩约在 0.88。让后续光源或粒子的 position 与落点一致。
- keys 的 t 为单层归一化时间，必须严格递增。scale 和 power 是乘数，angle 和 offset 是增量。每个关键点省略的字段都恢复默认值。需要持续变化时在相邻键明确写出数值。
- 预览使用 format 为 png、width 为 640、height 为 360、samples 为 1，time 是全局秒。保持成片比例，检查主形峰值、前后交接及画面边缘。要保持机位和图像一致，保留 seconds、fps、samples 等参数，仅修改 format、time。移除 atlas 专用的 columns。
- 成片一般用 60 fps、4 samples、shutter 0.6 至 0.8。透明素材用 sequence 或 atlas，background 设为 transparent。图集按行排列，原点在左上。透明边缘会渐隐，给光晕留出空白。可用相机 distance 拉远。
- 核对实际输出的宽高、帧数、关键帧和透明通道。返回成品与可复现的 JSON。渲染耗时取 manifest 中的 elapsedMs。实际招式由程序化图层组成，不能承诺完整流体物理或实时游戏帧率。
