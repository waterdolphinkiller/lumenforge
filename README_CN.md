# LumenForge — 无界面 Direct3D 11 程序化游戏特效铸造引擎与 MCP 服务

<p align="center">
  <img src="assets/previews/og-cover.png" alt="LumenForge — 面向 AI 编程代理与游戏开发的程序化 VFX 渲染器" width="100%" />
</p>

<p align="center">
  <img src="assets/badges/version-1.0.0.svg" alt="Release v1.0.0" />
  <img src="assets/badges/platform-windows-x64.svg" alt="Platform Windows x64" />
  <img src="assets/badges/stack-cpp20-d3d11.svg" alt="Engine C++20 D3D11 HLSL" />
  <img src="assets/badges/mcp-stdio.svg" alt="MCP stdio JSON-RPC 2.0" />
  <img src="assets/badges/license-mit.svg" alt="MIT License" />
</p>

<p align="center">
  <a href="README.md">English</a> | <strong>简体中文</strong> | <a href="recipes/CATALOG.md">70 款招式图鉴</a> | <a href="https://waterdolphinkiller.github.io/lumenforge/">在线交互展示页</a> | <a href="https://github.com/waterdolphinkiller/lumenforge/releases">Releases 下载</a> | <a href="https://waterdolphinkiller.github.io/lumenforge/llms.txt">llms.txt</a>
</p>

> **TL;DR：** **LumenForge** 是一款零运行时依赖的单文件 Windows x64 程序化特效渲染器（`C++20` · `HLSL` · `Direct3D 11` + 自动 WARP CPU 回退）与原生 **stdio MCP 服务**，专为 **Vibe Coding 做游戏、独立游戏开发者与 AI 编程助手（Claude Code、Cursor、Windsurf、Codex）**打造。输入声明式 JSON 配方，即可确定性导出干净直通 Alpha 的 **Flipbook 精灵图集、PNG 序列、单帧图或无声 60fps MP4**，直接贴入 **Three.js、Phaser、PixiJS、Godot、Unity 与 Unreal**——零 API 费用、零云端上传、无需安装重型引擎编辑器。

---

## 实渲染效果展示（Direct3D 11 原生输出）

### 旗舰级 1080p60「视觉暴击」终极招式（`recipes/catalog/visual-crit/`）
全部 70 款内建招式均已完成逐帧校验与重排：**零空帧断档、收敛过曝白雾、启用真实三维 `pitch`/`roll` 倾角与专属机位**：

![LumenForge 五大旗舰视觉暴击招式展示](assets/previews/ultimates-top5.png)

### 12 基础 GPU 图元 + 17 种新样式与三维姿态
每个基础图元均可透过 `style`、`pitch`（`-90..90°`）与 `roll`（`-180..180°`）衍生出完全不同的几何与体积形态：

![LumenForge 12 基础 GPU 图元总览](assets/previews/primitives-12.png)

![LumenForge 17 种视觉样式与三维姿态展示](assets/previews/styles-showcase.png)

---

## 对比云端 AI 视频与重型游戏引擎

| 维度 | LumenForge（本地 D3D11 / MCP） | 云端 AI 视频 / SaaS VFX | 重型游戏引擎（Unity / Unreal） |
| --- | --- | --- | --- |
| **运行时依赖** | 单文件 `lumen.exe` + Windows D3D11（自动 WARP 回退） | 云端 API Key、积分与持续联网 | 数 GB 编辑器与工程初始化 |
| **透明通道与精灵图集** | **8 位直通 Alpha** 序列帧与 Flipbook 图集（单边最高 8192px，边缘渐隐防串色） | 极少提供干净透明边缘，容易闪边 | 需手动搭场景、机位与导出管线 |
| **确定性与复现** | 精确 `seed` 复现 + 任意时刻跳帧 + `manifest.json` | 随机不可控，难以精修迭代 | 需手动烘焙时间轴 |
| **AI Agent 控制力** | 原生 **stdio MCP**（3 工具）+ JSON Schema + `SKILL.md` | 仅自然语言提示词，无结构校验 | 需复杂编辑器桥接插件 |
| **成本与隐私** | **MIT 开源免费**，100% 本地离线执行 | 按次计费，素材上传云端 | 本地资源占用高，构建链路重 |

---

## 快速开始（Windows x64）

从 [**GitHub Releases**](https://github.com/waterdolphinkiller/lumenforge/releases) 下载预编译 `LumenForge-v1.0.0-win64.zip`（或按下方说明[从源码构建](#构建与验证)），在 PowerShell 中直接运行：

```powershell
# 查阅 12 基础图元、默认配色、建议峰值时刻及支持的 style 列表
.\bin\lumen.exe list

# 输出完整 JSON Schema（与 recipe.schema.json 一致）
.\bin\lumen.exe schema

# 仅校验配方（不写文件，拦截非法字段/越界/非法 style）
.\bin\lumen.exe validate .\recipes\catalog\visual-crit\54-celestial-railgun-orbital-annihilation.json

# 渲染单帧、透明 Flipbook 图集或 60fps MP4
.\bin\lumen.exe render .\recipes\eclipse.json --out .\renders
.\bin\lumen.exe render .\recipes\sunburst-atlas.json --out .\renders
.\bin\lumen.exe render .\recipes\catalog\visual-crit\63-quantum-prism-refraction-burst.json --out .\renders

# 直接通过 stdin 传入自定义 JSON（适合脚本与 AI Agent）
'{"format":"png","background":"transparent","layers":[{"type":"sanctum","style":"lotus","color":"ff4081","edge":"ffe57f"}]}' | .\bin\lumen.exe render - --out .\renders
```

- **环境要求**：Windows 10/11 x64 与 Direct3D 11（`11_0` 功能级别）；无可用 GPU 时自动回退至 **Windows WARP** 软件渲染。
- **输出格式**：PNG、序列帧与 Flipbook 图集使用系统内置 WIC；无声 MP4 需 `PATH` 中存在支持 `libx264` 的可信 `ffmpeg`（宽高须为偶数且背景不透明）。
- **任务隔离**：每次渲染在输出根目录新建唯一 `lf-*` 文件夹，保留 `recipe.json`、成品文件与 `manifest.json`。标准输出仅写 UTF-8 JSON（退出码 `0` 成功，`2` 错误）。

---

## 让 AI 编程助手调用（MCP 与 Agent Skill）

### 方式一：Stdio MCP 服务（Claude Code、Cursor、Windsurf、Codex）
启动命令为 `bin/lumen.exe mcp --out <输出根目录>`。参考 [`mcp.example.json`](mcp.example.json) 或 [`codex.example.toml`](codex.example.toml) 合并至客户端配置，并将 `C:/path/to/...` 替换为本机实际绝对路径。

| MCP 工具 | 参数 | 用途 |
| --- | --- | --- |
| `vfx_catalog` | `{}` | 查阅 12 个基础图元、默认色值、峰值比例与可用 `styles` |
| `vfx_validate` | 配方 JSON 对象 | 预检 Schema 与跨字段规则，不写入文件 |
| `vfx_render` | 配方 JSON 对象 | 本地渲染并返回绝对输出路径、`manifest` 与 `elapsedMs` |

每行一条 JSON-RPC 2.0 请求（支持 `initialize`、`ping`、`tools/list`、`tools/call`）。无 HTTP 端口、无远端监听、无任意命令执行。高分辨率视频建议把客户端超时设宽（如 `600s`）。

### 方式二：Agent Skill（`SKILL.md`）
将 [`skills/lumenforge-vfx/SKILL.md`](skills/lumenforge-vfx/SKILL.md) 交给可运行本地进程的 AI 助手。若将 Skill 单独移出本目录，设置环境变量 `LUMENFORGE_HOME` 指向本仓库根目录即可。

---

## 游戏引擎一键接入（透明 Flipbook 精灵图集）

设置 `"format": "atlas"`、`"background": "transparent"` 即可输出直通 Alpha 精灵图集与元数据 `manifest.json`：

```json
{
  "format": "atlas",
  "width": 256,
  "height": 256,
  "fps": 24,
  "columns": 8,
  "background": "transparent",
  "layers": [
    { "type": "slash", "style": "blade", "color": "00e5ff", "edge": "ffffff", "duration": 1.2 },
    { "type": "nova", "style": "slice", "start": 0.45, "duration": 0.85, "position": [0, 1.4, 0] }
  ]
}
```

- **Three.js / WebGL**：按 `manifest.columns`、`manifest.rows` 更新纹理 `repeat` 与 `offset` 逐帧播放。
- **Phaser / PixiJS**：以 `frameWidth = width`、`frameHeight = height` 按左上到右下行优先切帧。
- **Godot（`AnimatedSprite2D` / `Sprite2D`）**：填好 `Hframes = columns`、`Vframes = rows`，以 `manifest.fps` 切换 `Frame`。
- **Unity（`ParticleSystem` → Texture Sheet Animation）**：选择 `Grid` 模式填入 `X = columns`、`Y = rows` 并使用直通 Alpha。

---

## 内建 12 图元、17 种变体样式与三维变换

| 图元 `type` | 支持的 `style` 变体 | 默认主色 / 边色 | 峰值 | 效果亮点 |
| --- | --- | --- | --- | --- |
| `slash` | `default`、`blade` | `#ff4e0e` / `#ffcf65` | `0.39` | 四点三维贝塞尔 `curve`，等离子弧斩或锋锐剑光 |
| `storm` | `default`、`cage`、`rift` | `#228cff` / `#95faff` | `0.36` | 分叉落雷、六芒雷牢或悬空次元裂隙（不产生地面裂纹） |
| `tide` | `default` | `#008b98` / `#8dfff2` | `0.43` | 双股卷浪、泡沫峰冠与弹道水花（`twist`） |
| `glacier` | `default` | `#208fc6` / `#bbffff` | `0.52` | 棱面三维冰晶/棱镜柱体，随配色自然折射高光 |
| `eclipse` | `default`、`sun`、`ring` | `#6c36ff` / `#ff9954` | `0.53` | 引力透镜黑洞、沸腾日冕恒星或中心镂空的三维星轨陀螺环 |
| `inferno` | `default` | `#ff4208` / `#ffb32c` | `0.32` | 体积光线步进火焰、烟灰与余烬（`steps: 12..96`） |
| `nova` | `default`、`sphere`、`slice` | `#ff3916` / `#ffda85` | `0.30` | 冲击环+辐射光芒、快速消融等离子球壳或十字耀斑 |
| `sanctum` | `default`、`lotus`、`portal`、`pillars` | `#00ad75` / `#adffb8` | `0.54` | 极光圣阵、三层绽放金莲、精密八芒传送门/竖盾或哥特光柱 |
| `comet` | `default`、`drop`、`skimmer` | `#fa3510` / `#ffbe45` | `0.43` | 斜落陨石、垂直天柱轰落或低空横掠拖尾 |
| `spiral` | `default`、`vortex`、`galaxy`、`dragon` | `#633dff` / `#df91ff` | `0.42` | 上升风旋、向心漏斗漩涡、三旋臂星系或游龙盘旋 |
| `beam` | `default`、`railgun`、`lance` | `#d51a8d` / `#ffaddd` | `0.44` | 能量光束、带马赫激波环的磁约束轨道炮（`roll: -90` 垂直轰地）或锐利激光 |
| `sparks` | `default` | `#fe6516` / `#ffe68e` | `0.35` | 支持 `color` → `edge` 双色渐变的定向阻尼重力粒子 |

所有图层均支持 `start`、`duration`、`position`、`to`、`angle`、`pitch`（`-90..90°`）、`roll`（`-180..180°`）、`scale`、`power`、`density`、`twist`、`seed` 以及最多 64 个严格递增的平滑插值关键帧 `keys`。完整招式索引见 [`recipes/CATALOG.md`](recipes/CATALOG.md)（7 个基础示例 + 50 款多文明/自然招式 + 20 款 1080p60 视觉暴击终极招式）。

---

## 常见问题（FAQ）

<details>
<summary><strong>运行 LumenForge 需要安装 Unity、Unreal、Python 或独立显卡吗？</strong></summary>
<p>不需要。<code>bin/lumen.exe</code> 为静态链接 C++20 可执行程序，HLSL 着色器已在构建期嵌入字节码；无独立显卡时自动回退至 Windows WARP CPU 渲染。</p>
</details>

<details>
<summary><strong>用 Vibe Coding（Claude Code / Cursor / Windsurf / Codex）做游戏时怎么调用？</strong></summary>
<p>通过 <code>mcp.example.json</code> / <code>codex.example.toml</code> 接入 <code>lumen.exe mcp</code>，或把 <code>skills/lumenforge-vfx/SKILL.md</code> 交给 AI。模型先调 <code>vfx_validate</code> 预检，再直接生成透明 Flipbook 图集贴入 Three.js、Phaser、PixiJS、Godot 或 Unity。</p>
</details>

<details>
<summary><strong>如何导出无黑边、无串色的透明精灵图集？</strong></summary>
<p>设置 <code>"format": "atlas"</code> 与 <code>"background": "transparent"</code>，即可得到 8 位直通 Alpha 图集（自动留白边缘并控制半像素 UV，单边最高 8192px、总量最高 3200 万像素）。</p>
</details>

<details>
<summary><strong>导出 60fps MP4 需要什么前置条件？</strong></summary>
<p>仅 MP4 需要系统 <code>PATH</code> 中包含支持 <code>libx264</code> 的可信 <code>ffmpeg</code>，且宽高须为偶数、背景选择 <code>arena</code> 或 <code>black</code>。</p>
</details>

<details>
<summary><strong>70 款内建招式是否已经做过空帧与过曝检查？</strong></summary>
<p>是的。<code>tests/smoke.py</code> 内建了对全部 70 款目录招式的 20Hz 零空帧断档检查与零关键帧跳变检查，并回归测试全部 12 基础图元与 16 个新样式/三维倾角组合。</p>
</details>

---

## 构建与验证

构建环境（Windows x64）：**MinGW-w64 (GCC C++20)**、**CMake 3.21+**、**Ninja** 与系统 `d3dcompiler_47`（已随源码包含 MIT 许可的 `nlohmann/json` 3.12.0）。

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
cmake --install build --prefix . --strip
python tests/smoke.py
```

## 源码结构与边界

- `src/main.cpp`：JSON Schema、配方校验、CLI 与 stdio MCP 服务。
- `src/export.hpp`：受控 FFmpeg 子进程封装。
- `src/engine.hpp`：12 图元预设、17 样式表、三维变换与关键帧插值。
- `src/motion.cpp`：贝塞尔剑光、雷牢/裂隙、立体绽放莲华、星阵、星系、游龙、轨道炮与冰晶网格。
- `src/render.cpp`：无窗口 D3D11、浮点 HDR、深度/混合、快门采样、多级辉光与 WIC PNG 回读。
- `src/forge.hlsl`：GPU 着色器、黑洞/日冕恒星/镂空星轨环、体积火烟、湿石场地与 ACES 色调映射。
- `src/pack.cpp`：构建期 HLSL 字节码打包器（`d3dcompiler_47`）。

边界：程序化 VFX 渲染与导出器，不包含骨骼绑定、通用三维流体解算、实时游戏交互、音频或商业引擎工程导出。

## 机器可读索引 & 许可

- LLM / Agent 索引：[`llms.txt`](https://waterdolphinkiller.github.io/lumenforge/llms.txt) · [`llms-full.txt`](https://waterdolphinkiller.github.io/lumenforge/llms-full.txt) · [`recipe.schema.json`](recipe.schema.json)
- 同作者游戏开发工具矩阵（[waterdolphinkiller](https://waterdolphinkiller.github.io/)）：[sprite-terrain](https://github.com/waterdolphinkiller/sprite-terrain)（2D 地形与自动瓦片 + MCP）· [spritevault](https://github.com/waterdolphinkiller/spritevault)（精灵图集切片）· [soundforge-sfx-engine](https://github.com/waterdolphinkiller/soundforge-sfx-engine)（程序化游戏音效）
- 开源协议：MIT License — 详见 [`LICENSE`](LICENSE) 与 [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md)。
