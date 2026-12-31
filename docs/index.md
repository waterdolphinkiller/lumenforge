# LumenForge — Headless Direct3D 11 Procedural VFX Renderer & stdio MCP Server

> Last updated: 2026-12-31 | Version: `v1.0.0` | Platform: Windows 10/11 x64 | Stack: C++20, HLSL, Direct3D 11 (auto WARP CPU fallback), Windows WIC, stdio JSON-RPC 2.0 MCP | License: MIT

- **Live Gallery (ZH-CN + Interactive Stage)**: https://waterdolphinkiller.github.io/lumenforge/
- **English Static Guide & Catalog**: https://waterdolphinkiller.github.io/lumenforge/en/
- **GitHub Repository**: https://github.com/waterdolphinkiller/lumenforge
- **v1.0.0 Release**: https://github.com/waterdolphinkiller/lumenforge/releases/tag/v1.0.0
- **Prebuilt Archive**: `LumenForge-v1.0.0-win64.zip` (`5,906,102` bytes / 5.91 MB, SHA-256: `579d4b94744fe5d7642d819a11d6f7a01a8944fb7a22a192f7e8765719468124`)
- **Standalone Binary**: `bin/lumen.exe` (`1,889,294` bytes / 1.89 MB, statically linked C++20 with embedded DXBC bytecode)
- **Checksums**: https://github.com/waterdolphinkiller/lumenforge/releases/download/v1.0.0/SHA256SUMS.txt

## 1. What LumenForge Solves
LumenForge turns declarative JSON VFX recipes into deterministic, game-ready assets locally with zero runtime dependencies, zero API keys, and zero cloud uploads. Developers and AI coding agents (**Claude Code, Cursor, Windsurf, Codex**) can render still PNGs, transparent PNG sequences, straight-alpha **flipbook sprite sheets** (`atlas`, up to 8192px/side, 32M pixels max, half-pixel UV inset), or silent H.264 MP4 clips (via trusted external `ffmpeg` with `libx264`).

## 2. 12 Built-In GPU Primitives & 17 Visual Styles
Every layer supports 3D orientation (`angle` yaw, `pitch` `-90..90°`, `roll` `-180..180°`), `position`, `to`, `scale`, `power`, `density`, `twist`, `color`, `edge`, `seed`, and up to 64 strictly increasing `keys` keyframes (up to 16 layers, 60s max timeline, 120 fps max, 1/2/4/8 spatiotemporal subsamples):

| Type | 中文名 | Styles | Default Color / Edge | Peak | Description |
| --- | --- | --- | --- | --- | --- |
| `slash` | 弧光斩击 | `default`, `blade` | `#ff4e0e` / `#ffcf65` | `0.39` | Sweeping 3D Bezier plasma crescent & embers |
| `storm` | 分支天雷 | `default`, `cage`, `rift` | `#228cff` / `#95faff` | `0.36` | Branching electric discharge with ground arcs |
| `tide` | 卷涌怒涛 | `default` | `#008b98` / `#8dfff2` | `0.43` | Twin curling waves, foam & ballistic spray |
| `glacier` | 棱面冰晶 | `default` | `#208fc6` / `#bbffff` | `0.52` | Staggered faceted crystals & frost splinters |
| `eclipse` | 黑洞吸积 | `default`, `sun`, `ring` | `#6c36ff` / `#ff9954` | `0.53` | Lensed rotating accretion disk & inward stars |
| `inferno` | 体积烈焰 | `default` | `#ff4208` / `#ffb32c` | `0.32` | Ray-marched expanding flame, soot & embers |
| `nova` | 辐射震波 | `default`, `sphere`, `slice` | `#ff3916` / `#ffda85` | `0.30` | Radial shock rings & radiant energy spokes |
| `sanctum` | 极光法阵 | `default`, `lotus`, `portal`, `pillars` | `#00ad75` / `#adffb8` | `0.54` | Rising aurora, rotating sigils & light motes |
| `comet` | 弹道彗星 | `default`, `drop`, `skimmer` | `#fa3510` / `#ffbe45` | `0.43` | Ballistic descent, streaming tail & impact |
| `spiral` | 螺旋风带 | `default`, `vortex`, `galaxy`, `dragon` | `#633dff` / `#df91ff` | `0.42` | Helical wind ribbons & spiralling dust vortex |
| `beam` | 聚能光束 | `default`, `railgun`, `lance` | `#d51a8d` / `#ffaddd` | `0.44` | Gathering energy & horizontal arcane beam |
| `sparks` | 定向星火 | `default` | `#fe6516` / `#ffe68e` | `0.35` | Directional particles with drag & gravity |

## 3. CLI & Stdio MCP Quick Reference
```powershell
.\bin\lumen.exe list
.\bin\lumen.exe schema
.\bin\lumen.exe validate .\recipes\catalog\visual-crit\54-celestial-railgun-orbital-annihilation.json
.\bin\lumen.exe render .\recipes\sunburst-atlas.json --out .\renders
.\bin\lumen.exe mcp --out .\renders
```

- `vfx_catalog` — Lists all 12 primitives, default colors, peak fractions, and `styles`.
- `vfx_validate` — Dry-run schema and cross-field validation without writing files.
- `vfx_render` — Renders locally inside an isolated `lf-*` folder and returns absolute paths + `manifest` + `elapsedMs`.

## 4. Game Engine Integration (Flipbook Atlas)
Set `"format": "atlas"` and `"background": "transparent"`. LumenForge emits `atlas.png` (8-bit straight-alpha) plus `manifest.json` (`columns`, `rows`, `frames`, `fps`).

```js
// Three.js / WebGL flipbook UV advance
const col = frameIndex % manifest.columns;
const row = Math.floor(frameIndex / manifest.columns);
texture.repeat.set(1 / manifest.columns, 1 / manifest.rows);
texture.offset.set(col / manifest.columns, 1 - (row + 1) / manifest.rows);
```

- **Phaser / PixiJS**: Load as spritesheet (`frameWidth = width`, `frameHeight = height`, row-major top-left).
- **Godot**: `Hframes = columns`, `Vframes = rows`, animate `Frame` at `manifest.fps`.
- **Unity**: `ParticleSystem` → Texture Sheet Animation → `Grid` (`X = columns`, `Y = rows`, straight-alpha).

## 5. Comparison Matrix
| Dimension | LumenForge (Local D3D11 / MCP) | Cloud AI Video / SaaS VFX | Heavy Engines (Unity / Unreal) |
| --- | --- | --- | --- |
| Runtime Dependencies | Single `lumen.exe` (1.89 MB) + Windows D3D11 (auto WARP fallback) | Cloud API key, credits, internet | Multi-GB editor & project setup |
| Transparency & Determinism | Exact `seed` repeatability + 8-bit straight-alpha PNG / Flipbook atlas | Non-deterministic; rarely clean alpha | Manual scene, camera & export graph |
| AI Agent Integration | Native stdio MCP (3 tools) + JSON Schema + `SKILL.md` + 77 recipes | Prompt-only; no schema validation | Complex editor bridge plugins |
| Cost & Privacy | MIT open source, $0 per render, 100% offline | Per-generation fees, cloud upload | Heavy local footprint |

## 6. Verification & Honest Engineering Boundaries
- **Verified in `tests/smoke.py`** (Windows CI via GitHub Actions): CLI commands, invalid-input & invalid-style rejection, all 12 primitives, 16+ style/3D-orientation renders, all **77 built-in recipes** (zero dead-air sampled at 20 Hz and zero omitted-keyframe snapbacks), alpha channels, deterministic seeds, direct frame seeking, atlas crop parity, WARP CPU fallback, and stdio MCP JSON-RPC sessions.
- **Explicit Boundaries**: Procedural VFX generator and exporter only — no skeletal rigging, no general 3D fluid solver, no real-time game loop, no audio synthesis, and no `.unitypackage`/`.uasset` project export. Native execution targets Windows 10/11 x64 (Direct3D 11 / WARP).

## 7. Complete 77 Built-In VFX Recipes (7 Core + 70 Choreographed Moves)
Total hosted preview videos: **77** H.264 MP4s (`101.95 MB`, flagship `showcase.mp4` is `1920x1080` @ `30fps` 16s; catalog previews are `1280x720` @ `24fps`; `sunburst-atlas.mp4` is `720x720` @ `24fps`). Total thumbnails: **77** WebP files (`512x288`, `1.07 MB`).

### Original Core Reference Recipes / 原版自带核心配方 (7)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `ORIG-01` | Original Full Showcase | 官方全景演示 (16s) | 11 | 16.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/showcase.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/showcase.mp4) | `slash`, `storm`, `tide`, `glacier`, `eclipse`, `inferno`, `sanctum`, `spiral`, `comet`, `nova` |
| `ORIG-02` | Original Arcane Beam | 奥术射线 | 3 | 3.5s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/arcane-beam.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/arcane-beam.mp4) | `sanctum`, `beam`, `sparks` |
| `ORIG-03` | Original Frostfall | 霜降冰潮 | 3 | 4.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/frostfall.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/frostfall.mp4) | `tide`, `storm`, `glacier` |
| `ORIG-04` | Original Twin Crescents | 双月交斩 | 3 | 3.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/twin-crescents.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/twin-crescents.mp4) | `slash`, `nova` |
| `ORIG-05` | Original Eclipse Still | 奇点日蚀 (单帧基准) | 1 | 3.3s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/eclipse.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/eclipse.mp4) | `eclipse` |
| `ORIG-06` | Original Aurora Sequence | 极光透明序列 | 2 | 2.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/aurora-sequence.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/aurora-sequence.mp4) | `spiral`, `sanctum` |
| `ORIG-07` | Original Sunburst Atlas | 烈日图集 (Flipbook) | 2 | 2.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/sunburst-atlas.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/sunburst-atlas.mp4) | `comet`, `inferno` |

### Visual Crit Ultimates (1080p60 · 64-step) / 顶级视觉暴击终极招式 (20)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `51` | Singularity Implosion Genesis | 奇点坍缩·创世大爆炸 | 8 | 7.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/51-singularity-implosion-genesis.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/51-singularity-implosion-genesis.mp4) | `spiral`, `eclipse`, `nova`, `storm`, `sparks` |
| `52` | Thousand Swords Heavenly Cage | 万剑归宗·天穹剑牢 | 12 | 7.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/52-thousand-swords-heavenly-cage.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/52-thousand-swords-heavenly-cage.mp4) | `sanctum`, `slash`, `nova`, `storm`, `sparks` |
| `53` | Leviathan Abyssal Breach | 利维坦深渊破海 | 8 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/53-leviathan-abyssal-maelstrom-breach.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/53-leviathan-abyssal-maelstrom-breach.mp4) | `tide`, `spiral`, `slash`, `comet`, `storm`, `nova`, `sparks` |
| `54` | Orbital Celestial Railgun | 天基轨道歼星炮 | 8 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/54-celestial-railgun-orbital-annihilation.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/54-celestial-railgun-orbital-annihilation.mp4) | `sanctum`, `comet`, `beam`, `inferno`, `nova`, `sparks` |
| `55` | Twin Galaxies Collision Waltz | 双星系碰撞华尔兹 | 6 | 7.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/55-twin-galaxies-collision-waltz.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/55-twin-galaxies-collision-waltz.mp4) | `spiral`, `eclipse`, `beam`, `nova`, `sparks` |
| `56` | Crimson Dimension Sever | 绯红次元断界斩 | 8 | 6.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/56-crimson-dimension-sever.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/56-crimson-dimension-sever.mp4) | `slash`, `storm`, `eclipse`, `nova`, `inferno`, `sparks` |
| `57` | Phoenix Emperor Solar Corona | 不死鸟皇·日冕焚世 | 9 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/57-phoenix-emperor-solar-corona.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/57-phoenix-emperor-solar-corona.mp4) | `eclipse`, `slash`, `inferno`, `nova`, `sparks` |
| `58` | Hypernova Aurora Cathedral | 超新星极光圣殿 | 7 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/58-hypernova-aurora-cathedral.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/58-hypernova-aurora-cathedral.mp4) | `sanctum`, `comet`, `eclipse`, `nova`, `sparks` |
| `59` | Olympus Sky-Shatter | 奥林匹斯天穹雷罚 | 9 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/59-zeus-olympus-sky-shatter.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/59-zeus-olympus-sky-shatter.mp4) | `sanctum`, `storm`, `beam`, `nova`, `sparks` |
| `60` | Absolute Zero Eternal Palace | 绝对零度·永恒冰宫 | 8 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/60-absolute-zero-eternal-palace.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/60-absolute-zero-eternal-palace.mp4) | `spiral`, `eclipse`, `glacier`, `slash`, `nova`, `sparks` |
| `61` | Karmic Wheel of Samsara | 六道轮回·阿修罗法轮 | 8 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/61-karmic-wheel-of-samsara.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/61-karmic-wheel-of-samsara.mp4) | `sanctum`, `eclipse`, `slash`, `nova`, `sparks` |
| `62` | Shango Solar-Eclipse Cataclysm | 尚戈日蚀灭世雷暴 | 8 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/62-shango-solar-eclipse-cataclysm.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/62-shango-solar-eclipse-cataclysm.mp4) | `eclipse`, `slash`, `storm`, `inferno`, `nova`, `sparks` |
| `63` | Quantum Prism Refraction Burst | 量子棱镜七彩折射爆 | 9 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/63-quantum-prism-refraction-burst.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/63-quantum-prism-refraction-burst.mp4) | `glacier`, `beam`, `nova`, `sparks` |
| `64` | Dragon Emperor Nine-Realm Descent | 真龙天帝·九霄降临 | 8 | 7.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/64-dragon-emperor-nine-realm-descent.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/64-dragon-emperor-nine-realm-descent.mp4) | `tide`, `slash`, `spiral`, `storm`, `sanctum`, `nova`, `sparks` |
| `65` | Abyssal Void Devourer | 深渊虚空吞星巨口 | 8 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/65-abyssal-void-dragon-devour.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/65-abyssal-void-dragon-devour.mp4) | `eclipse`, `spiral`, `slash`, `beam`, `storm`, `nova`, `sparks` |
| `66` | Supervolcano Caldera Apocalypse | 超级火山破灭天幕 | 8 | 7.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/66-supervolcano-caldera-apocalypse.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/66-supervolcano-caldera-apocalypse.mp4) | `inferno`, `comet`, `storm`, `nova`, `sparks` |
| `67` | Time Lord Chronosphere Collapse | 时间领主·时球崩塌 | 8 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/67-time-lord-chronosphere-collapse.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/67-time-lord-chronosphere-collapse.mp4) | `sanctum`, `eclipse`, `glacier`, `nova`, `sparks` |
| `68` | Ragnarok Valkyrie Spear Barrage | 诸神黄昏·女武神枪雨 | 9 | 7.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/68-valkyrie-ragnarok-spear-barrage.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/68-valkyrie-ragnarok-spear-barrage.mp4) | `sanctum`, `comet`, `nova`, `sparks` |
| `69` | Astral Lotus Universe Bloom | 星穹金莲·宇宙绽放 | 8 | 7.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/69-astral-lotus-universe-bloom.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/69-astral-lotus-universe-bloom.mp4) | `sanctum`, `eclipse`, `spiral`, `nova`, `sparks` |
| `70` | Omega Trinity Elemental Finale | 终焉三位一体·元素交响 | 14 | 8.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/visual-crit/70-omega-trinity-elemental-finale.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/70-omega-trinity-elemental-finale.mp4) | `tide`, `glacier`, `inferno`, `storm`, `sanctum`, `spiral`, `slash`, `eclipse`, `nova`, `sparks` |

### Eastern Xianxia & Mythos / 东方仙侠与神话 (9)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `01` | Azure Dragon Ascent | 青龙出海 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/01-azure-dragon-ascent.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/01-azure-dragon-ascent.mp4) | `tide`, `spiral`, `slash`, `storm`, `sparks` |
| `02` | Vermilion Bird Rebirth | 朱雀焚天 | 6 | 5.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/02-vermilion-bird-rebirth.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/02-vermilion-bird-rebirth.mp4) | `sanctum`, `slash`, `eclipse`, `inferno`, `sparks` |
| `03` | Nine-Heavens Sword Array | 九天剑阵 | 8 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/03-nine-heavens-sword-array.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/03-nine-heavens-sword-array.mp4) | `sanctum`, `slash`, `nova`, `sparks` |
| `04` | Taiji Yin-Yang Reversal | 太极两仪逆转 | 5 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/04-taiji-yin-yang-reversal.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/04-taiji-yin-yang-reversal.mp4) | `spiral`, `eclipse`, `nova`, `sparks` |
| `05` | Kunpeng Abyssal Leap | 鲲鹏破渊 | 5 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/05-kunpeng-abyssal-leap.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/05-kunpeng-abyssal-leap.mp4) | `tide`, `spiral`, `slash`, `comet`, `storm` |
| `06` | Golden Lotus Dharma Bloom | 金莲法界 | 5 | 5.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/06-lotus-dharma-bloom.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/06-lotus-dharma-bloom.mp4) | `sanctum`, `nova`, `sparks` |
| `07` | Eight-Trigram Thunder Palms | 奔雷八卦掌 | 5 | 5.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/07-thunder-palms-of-wudang.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/07-thunder-palms-of-wudang.mp4) | `sanctum`, `storm`, `beam`, `sparks` |
| `08` | Frost-Moon Guqin Wave | 寒月广陵散 | 6 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/08-frost-moon-guqin-wave.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/08-frost-moon-guqin-wave.mp4) | `eclipse`, `slash`, `glacier`, `sparks` |
| `09` | Ruyi Jingu Bang Sky-Splitter | 定海神针破苍穹 | 5 | 5.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/eastern/09-monkey-king-golden-cudgel.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/09-monkey-king-golden-cudgel.mp4) | `sanctum`, `comet`, `inferno`, `nova`, `sparks` |

### Western Arcane & High Fantasy / 西方魔幻与史诗 (9)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `10` | Excalibur Radiant Cleave | 圣剑断光斩 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/10-excalibur-radiant-cleave.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/10-excalibur-radiant-cleave.mp4) | `sanctum`, `slash`, `beam`, `nova`, `sparks` |
| `11` | Valkyrie Bifrost Descent | 女武神彩虹桥降临 | 7 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/11-valkyrie-bifrost-descent.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/11-valkyrie-bifrost-descent.mp4) | `sanctum`, `spiral`, `comet`, `nova`, `sparks` |
| `12` | Archmage Meteor Cataclysm | 大魔导师陨星灾变 | 7 | 6.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/12-archmage-meteor-cataclysm.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/12-archmage-meteor-cataclysm.mp4) | `sanctum`, `comet`, `inferno`, `nova`, `sparks` |
| `13` | Void Lich Soul Harvest | 虚空巫妖灵魂收割 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/13-void-lich-soul-harvest.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/13-void-lich-soul-harvest.mp4) | `eclipse`, `slash`, `spiral`, `storm`, `sparks` |
| `14` | Obsidian Dragonbreath | 黑曜古龙吐息 | 4 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/14-dragonbreath-obsidian-forge.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/14-dragonbreath-obsidian-forge.mp4) | `inferno`, `beam`, `sparks` |
| `15` | Chronomancer Time Fracture | 时空法师裂隙静止 | 5 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/15-chronomancer-time-fracture.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/15-chronomancer-time-fracture.mp4) | `sanctum`, `eclipse`, `glacier`, `nova` |
| `16` | Paladin Aegis Bastion | 圣骑士神盾结界 | 5 | 5.6s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/16-paladin-aegis-bastion.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/16-paladin-aegis-bastion.mp4) | `sanctum`, `beam`, `nova`, `sparks` |
| `17` | Eldritch Blood-Moon Rift | 克苏鲁血月裂隙 | 5 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/17-eldritch-blood-moon-rift.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/17-eldritch-blood-moon-rift.mp4) | `eclipse`, `spiral`, `storm`, `slash`, `sparks` |
| `18` | Runesmith Anvil Quaker | 符文铁匠裂地重锤 | 5 | 5.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/western/18-runesmith-anvil-quaker.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/18-runesmith-anvil-quaker.mp4) | `sanctum`, `comet`, `inferno`, `nova`, `sparks` |

### South Asian Vedic & Mythic / 南亚吠陀与神话 (8)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `19` | Sudarshana Chakra Tempest | 妙见神轮风暴 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/19-sudarshana-chakra-tempest.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/19-sudarshana-chakra-tempest.mp4) | `eclipse`, `spiral`, `slash`, `nova`, `sparks` |
| `20` | Shiva Tandava Cosmic Dance | 湿婆坦达瓦宇宙之舞 | 6 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/20-shiva-tandava-cosmic-drum.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/20-shiva-tandava-cosmic-drum.mp4) | `sanctum`, `nova`, `eclipse`, `inferno`, `storm` |
| `21` | Indra's Vajra Monsoon | 因陀罗金刚杵雷暴 | 6 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/21-indra-vajra-monsoon.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/21-indra-vajra-monsoon.mp4) | `tide`, `spiral`, `storm`, `beam`, `sparks` |
| `22` | Brahmastra Solar Convergence | 梵天法宝耀日聚变 | 6 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/22-brahmastra-solar-convergence.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/22-brahmastra-solar-convergence.mp4) | `sanctum`, `beam`, `eclipse`, `inferno`, `nova` |
| `23` | Naga Serpent Coil Deluge | 那伽神蛇缠渊怒涛 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/23-naga-serpent-coil-deluge.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/23-naga-serpent-coil-deluge.mp4) | `tide`, `spiral`, `storm`, `sparks` |
| `24` | Agni Sacred Pyre Pillar | 阿耆尼圣火通天柱 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/24-agni-sacred-pyre-pillar.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/24-agni-sacred-pyre-pillar.mp4) | `sanctum`, `inferno`, `spiral`, `nova`, `sparks` |
| `25` | Kali Crimson Eclipse Dance | 迦梨猩红蚀月舞 | 6 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/25-kali-crimson-eclipse-dance.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/25-kali-crimson-eclipse-dance.mp4) | `eclipse`, `slash`, `storm`, `sparks` |
| `26` | Surya Chariot Dawnbreak | 苏利耶太阳战车破晓 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/south-asian/26-surya-chariot-dawnbreak.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/26-surya-chariot-dawnbreak.mp4) | `comet`, `beam`, `eclipse`, `nova`, `sparks` |

### African Mythos & Savanna / 非洲神话与原野秘法 (8)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `27` | Shango Double-Axe Thunder | 尚戈双刃雷斧 | 6 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/27-shango-double-axe-thunder.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/27-shango-double-axe-thunder.mp4) | `sanctum`, `slash`, `storm`, `inferno`, `sparks` |
| `28` | Oshun Golden River Cascade | 奥孙黄金圣河涌流 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/28-oshun-golden-river-cascade.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/28-oshun-golden-river-cascade.mp4) | `tide`, `spiral`, `sanctum`, `nova`, `sparks` |
| `29` | Oya Whirlwind Tempest Blade | 奥雅飓风雷刃 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/29-oya-whirlwind-tempest-blade.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/29-oya-whirlwind-tempest-blade.mp4) | `spiral`, `slash`, `storm`, `nova` |
| `30` | Ra Solar Barque Judgment | 拉神太阳圣船审判 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/30-ra-solar-barque-judgment.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/30-ra-solar-barque-judgment.mp4) | `eclipse`, `comet`, `beam`, `nova`, `sparks` |
| `31` | Anubis Duat Obsidian Gate | 阿努比斯冥界黑曜之门 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/31-anubis-duat-obsidian-gate.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/31-anubis-duat-obsidian-gate.mp4) | `sanctum`, `eclipse`, `spiral`, `slash`, `sparks` |
| `32` | Kilimanjaro Frost-Savanna Flare | 乞力马扎罗雪火双生 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/32-kilimanjaro-frost-savanna-flare.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/32-kilimanjaro-frost-savanna-flare.mp4) | `glacier`, `inferno`, `storm`, `nova`, `sparks` |
| `33` | Nyaminyami Zambezi Maelstrom | 赞比西河神旋涡 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/33-nyaminyami-zambezi-maelstrom.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/33-nyaminyami-zambezi-maelstrom.mp4) | `tide`, `spiral`, `storm`, `nova`, `sparks` |
| `34` | Ancestral Drum Starlight Call | 远古星鼓唤灵 | 6 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/african/34-ancestral-drum-starlight-call.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/34-ancestral-drum-starlight-call.mp4) | `sanctum`, `nova`, `spiral`, `sparks` |

### Pure Nature & Cataclysm / 极致自然与天灾 (8)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `35` | Supercell Tornado Touchdown | 超级单体龙卷风触地 | 5 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/35-supercell-tornado-touchdown.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/35-supercell-tornado-touchdown.mp4) | `spiral`, `storm`, `nova`, `sparks` |
| `36` | Volcanic Pyroclastic Eruption | 火山碎屑流爆发 | 6 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/36-volcanic-pyroclastic-eruption.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/36-volcanic-pyroclastic-eruption.mp4) | `inferno`, `comet`, `nova`, `sparks` |
| `37` | Arctic Aurora Glacier Shatter | 极光冰川崩裂 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/37-arctic-aurora-glacier-shatter.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/37-arctic-aurora-glacier-shatter.mp4) | `sanctum`, `glacier`, `slash`, `nova`, `sparks` |
| `38` | Abyssal Tsunami Wall | 深渊海啸巨壁 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/38-abyssal-tsunami-wall.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/38-abyssal-tsunami-wall.mp4) | `tide`, `spiral`, `nova`, `sparks` |
| `39` | Geomagnetic Solar Storm | 地磁极光暴 | 4 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/39-magnetic-geomagnetic-storm.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/39-magnetic-geomagnetic-storm.mp4) | `eclipse`, `sanctum`, `storm`, `sparks` |
| `40` | Desert Haboob Lightning Wall | 撒哈拉沙暴雷墙 | 4 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/40-desert-haboob-lightning-wall.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/40-desert-haboob-lightning-wall.mp4) | `spiral`, `inferno`, `storm`, `sparks` |
| `41` | Bioluminescent Abyss Bloom | 深海生物荧光盛放 | 4 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/41-bioluminescent-deep-bloom.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/41-bioluminescent-deep-bloom.mp4) | `tide`, `spiral`, `sanctum`, `sparks` |
| `42` | Solar Coronal Mass Ejection | 太阳日冕物质抛射 | 5 | 6.0s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/nature-elemental/42-solar-coronal-mass-ejection.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/42-solar-coronal-mass-ejection.mp4) | `eclipse`, `slash`, `beam`, `inferno`, `sparks` |

### Cross-Cultural & Cosmic Hybrids / 跨文明融合与星海 (8)

| # | English Title | 中文名 | Layers | Duration | Recipe | Preview MP4 | Primitives |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `43` | Cyber-Zen Neon Iaijutsu | 赛博居合·霓虹一闪 | 5 | 5.4s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/43-zen-cyber-neon-iaijutsu.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/43-zen-cyber-neon-iaijutsu.mp4) | `sanctum`, `slash`, `storm`, `nova`, `sparks` |
| `44` | Vedic Black-Hole Lotus | 莲华黑洞·星海寂灭 | 5 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/44-vedic-cosmic-blackhole-lotus.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/44-vedic-cosmic-blackhole-lotus.mp4) | `sanctum`, `eclipse`, `spiral`, `nova`, `sparks` |
| `45` | Frostfire Ragnarok Clash | 冰火诸神黄昏对撞 | 6 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/45-norse-frostfire-ragnarok-clash.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/45-norse-frostfire-ragnarok-clash.mp4) | `glacier`, `inferno`, `beam`, `nova`, `storm`, `sparks` |
| `46` | Xianxia Stellar Jade Galaxy | 星河碧玉剑域 | 7 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/46-xianxia-stellar-jade-galaxy.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/46-xianxia-stellar-jade-galaxy.mp4) | `spiral`, `eclipse`, `slash`, `sanctum`, `sparks` |
| `47` | Savanna Storm & Azure Dragon Convergence | 非洲雷神与东方青龙合击 | 5 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/47-savanna-storm-dragon-convergence.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/47-savanna-storm-dragon-convergence.mp4) | `tide`, `spiral`, `storm`, `nova`, `sparks` |
| `48` | Aether Steampunk Railcannon | 以太蒸汽轨道炮 | 5 | 5.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/48-steampunk-aether-railcannon.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/48-steampunk-aether-railcannon.mp4) | `sanctum`, `storm`, `beam`, `inferno`, `sparks` |
| `49` | Alchemical Prismatic Transmutation | 炼金术贤者之石嬗变 | 6 | 6.2s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/49-alchemical-prismatic-transmutation.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/49-alchemical-prismatic-transmutation.mp4) | `sanctum`, `spiral`, `nova`, `glacier` |
| `50` | Genesis World-Tree Supernova | 创世世界树超新星 | 7 | 6.8s | [JSON](https://github.com/waterdolphinkiller/lumenforge/blob/main/recipes/catalog/cosmic-hybrid/50-genesis-world-tree-supernova.json) | [MP4](https://waterdolphinkiller.github.io/lumenforge/previews/50-genesis-world-tree-supernova.mp4) | `tide`, `sanctum`, `spiral`, `eclipse`, `comet`, `nova`, `sparks` |

## 8. Frequently Asked Questions
- **Does LumenForge require Unity, Unreal, Python, or a dedicated GPU?** No. bin/lumen.exe (1.89 MB) is a statically linked C++20 Windows x64 binary with embedded DXBC shaders compiled from HLSL. If no hardware Direct3D 11 GPU is available, it automatically falls back to Windows WARP CPU rendering.
- **How do AI coding agents (Claude Code, Cursor, Windsurf, Codex) invoke LumenForge?** Start lumen.exe mcp --out <dir> over stdio using mcp.example.json or codex.example.toml. Agents call vfx_catalog, vfx_validate, and vfx_render via JSON-RPC 2.0, optionally guided by skills/lumenforge-vfx/SKILL.md.
- **Can it export transparent flipbook sprite sheets for game engines?** Yes. Set format to atlas or sequence and background to transparent to export 8-bit straight-alpha PNGs or Flipbook sprite sheets (up to 8192px per side, 32M pixels total) with half-pixel UV-safe layout and manifest.json.
- **What is required to export silent 60fps MP4 videos?** PNG stills, sequences, and atlases use built-in Windows WIC with zero external tools. Silent H.264 MP4 export requires a trusted ffmpeg binary with libx264 on PATH, even dimensions, and an opaque background (arena or black).
- **How do vibe coding developers batch-generate AI game skill VFX for Three.js, Phaser, Godot, or Unity?** Connect lumen.exe mcp to Claude Code, Cursor, Windsurf, or Codex—or render any of the 77 built-in JSON recipes (7 core + 70 choreographed moves) to emit straight-alpha flipbooks and manifest.json ready for Three.js, Phaser, PixiJS, Godot, and Unity.
- **Why use a local deterministic HLSL MCP server instead of cloud AI video generators for game skills?** Cloud AI video generators rarely produce clean straight-alpha edges or seed-locked determinism. LumenForge renders 100% locally offline with zero API fees, exact seed repeatability, half-pixel UV anti-bleed, and JSON Schema validation.
