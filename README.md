# LumenForge — Headless Direct3D 11 Procedural VFX Generator & MCP Server for Games

<p align="center">
  <img src="assets/previews/og-cover.png" alt="LumenForge — Procedural VFX Foundry for AI Coding Agents and Games" width="100%" />
</p>

<p align="center">
  <img src="assets/badges/version-1.0.0.svg" alt="Release v1.0.0" />
  <img src="assets/badges/platform-windows-x64.svg" alt="Platform Windows x64" />
  <img src="assets/badges/stack-cpp20-d3d11.svg" alt="Engine C++20 D3D11 HLSL" />
  <img src="assets/badges/mcp-stdio.svg" alt="MCP stdio JSON-RPC 2.0" />
  <img src="assets/badges/license-mit.svg" alt="MIT License" />
</p>

<p align="center">
  <strong>English</strong> | <a href="README_CN.md">简体中文</a> | <a href="recipes/CATALOG.md">70-Move Catalog</a> | <a href="https://waterdolphinkiller.github.io/lumenforge/">Live Web Gallery</a> | <a href="https://github.com/waterdolphinkiller/lumenforge/releases">Releases</a> | <a href="https://waterdolphinkiller.github.io/lumenforge/llms.txt">llms.txt</a>
</p>

> **TL;DR:** **LumenForge** is a zero-dependency, single-binary Windows x64 procedural VFX renderer (`C++20` · `HLSL` · `Direct3D 11` with automatic WARP CPU fallback) and **stdio MCP server** for **vibe coding game VFX**, indie game studios, and AI coding agents (**Claude Code, Cursor, Windsurf, Codex**). Pass a declarative JSON recipe and deterministically export straight-alpha **flipbook sprite sheets**, PNG sequences, still frames, or silent 60fps MP4 clips ready for **Three.js, Phaser, PixiJS, Godot, Unity, and Unreal**—with zero API fees, cloud uploads, or heavy editor installs.

---

## Visual Showcase (Real D3D11 Renders)

### Flagship 1080p60 Visual Crit Ultimates (`recipes/catalog/visual-crit/`)
Every move in the 70-move catalog has been verified frame-by-frame with **zero dead-air gaps**, balanced HDR exposure, real 3D `pitch`/`roll` orientations, and bespoke camera choreography:

![LumenForge Top 5 Visual Crit Ultimates Showcase](assets/previews/ultimates-top5.png)

### 12 Built-In GPU Primitives + 17 Visual Styles & 3D Orientation
Each core primitive unlocks distinct geometric & volumetric silhouettes via `style`, `pitch` (`-90..90°`), and `roll` (`-180..180°`):

![LumenForge 12 Built-In GPU Primitives](assets/previews/primitives-12.png)

![LumenForge 17 Style Variants and 3D Orientations](assets/previews/styles-showcase.png)

---

## Why LumenForge vs Cloud AI Video & Heavy Game Engines

| Capability | LumenForge (Local D3D11 / MCP) | Cloud AI Video / SaaS VFX | Heavy Engines (Unity / Unreal) |
| --- | --- | --- | --- |
| **Runtime Dependencies** | Single `lumen.exe` + Windows D3D11 (auto WARP fallback) | Cloud API key, credits, internet | Multi-GB editor & project setup |
| **Alpha & Sprite Sheets** | Clean **8-bit straight-alpha** PNG sequence & flipbook atlas (`8192px` max, half-pixel UV inset) | Rarely clean alpha; edge halos & flicker | Manual scene, camera & export graph |
| **Determinism & Seeds** | Exact `seed` repeatability + direct frame seek + `manifest.json` | Non-deterministic; hard to iterate | Manual timeline baking |
| **AI Agent Integration** | Native **stdio MCP** (`vfx_catalog`, `vfx_validate`, `vfx_render`) + JSON Schema + `SKILL.md` | Prompt-only; no schema validation | Complex editor bridge plugins |
| **Cost & Privacy** | **MIT open source**, \$0 per render, 100% offline | Per-generation fees, cloud upload | Heavy local footprint / royalties |

---

## Quick Start (Windows x64)

Download the prebuilt `LumenForge-v1.0.0-win64.zip` from [**GitHub Releases**](https://github.com/waterdolphinkiller/lumenforge/releases) (or [build from source](#build--verify) with MinGW-w64 + CMake + Ninja), then run in PowerShell:

```powershell
# Inspect all 12 primitives, default colors, peak timings, and supported styles
.\bin\lumen.exe list

# Print the full JSON Schema (matches recipe.schema.json)
.\bin\lumen.exe schema

# Dry-run validation (checks schema + cross-field rules, writes no files)
.\bin\lumen.exe validate .\recipes\catalog\visual-crit\54-celestial-railgun-orbital-annihilation.json

# Render a still frame, flipbook sprite sheet, or 60fps MP4
.\bin\lumen.exe render .\recipes\eclipse.json --out .\renders
.\bin\lumen.exe render .\recipes\sunburst-atlas.json --out .\renders
.\bin\lumen.exe render .\recipes\catalog\visual-crit\63-quantum-prism-refraction-burst.json --out .\renders

# Pipe custom JSON over stdin (ideal for scripts & agents)
'{"format":"png","background":"transparent","layers":[{"type":"sanctum","style":"lotus","color":"ff4081","edge":"ffe57f"}]}' | .\bin\lumen.exe render - --out .\renders
```

- **Requirements**: Windows 10/11 x64 with Direct3D 11 (`11_0` feature level). Automatically falls back to **Windows WARP** software rendering when no GPU is available.
- **Outputs**: PNG, sequences, and flipbook atlases use built-in Windows WIC (zero external tools). Silent H.264 MP4 requires a trusted `ffmpeg` binary with `libx264` on `PATH` (even dimensions, opaque background).
- **Task Isolation**: Every render creates a unique `lf-*` folder containing `recipe.json`, rendered assets, and `manifest.json`. `stdout` emits UTF-8 JSON only (exit `0` = success, exit `2` = error).

---

## AI Coding Agent Integration (MCP & Agent Skill)

### Option 1: Stdio MCP Server (Claude Code, Cursor, Windsurf, Codex)
Start `bin/lumen.exe mcp --out <output-root>` over stdio. Merge [`mcp.example.json`](mcp.example.json) or [`codex.example.toml`](codex.example.toml) into your client config and replace `C:/path/to/...` with your actual local absolute paths.

| MCP Tool | Arguments | Purpose |
| --- | --- | --- |
| `vfx_catalog` | `{}` | List all 12 primitives, default hex colors, peak fractions, and available `styles` |
| `vfx_validate` | Recipe JSON object | Dry-run schema & cross-field check without writing files |
| `vfx_render` | Recipe JSON object | Render locally and return absolute output path + `manifest` + `elapsedMs` |

One JSON-RPC 2.0 request per line on `stdin` (`initialize`, `ping`, `tools/list`, `tools/call`). No HTTP listener, no remote telemetry, no arbitrary shell execution. Set a generous client timeout (e.g., `600s`) for high-resolution MP4 or sequence renders.

### Option 2: Agent Skill (`SKILL.md`)
Give [`skills/lumenforge-vfx/SKILL.md`](skills/lumenforge-vfx/SKILL.md) to any AI agent that can run local processes. If copied outside this repository, set `LUMENFORGE_HOME` to the LumenForge root folder.

---

## Drop-In Game Engine Consumption (Flipbook Sprite Sheets)

Export a transparent, game-ready sprite sheet (`format: "atlas"`, `background: "transparent"`):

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

Use the emitted `atlas.png` (straight-alpha, half-pixel UV inset to prevent bleed across cells) and `manifest.json` (`columns`, `rows`, `frames`, `fps`) directly in **Three.js, Phaser, PixiJS, Godot, Unity, or Unreal**:

```js
// Example: Three.js / WebGL flipbook UV advance using manifest.json
const col = frameIndex % manifest.columns;
const row = Math.floor(frameIndex / manifest.columns);
texture.repeat.set(1 / manifest.columns, 1 / manifest.rows);
texture.offset.set(col / manifest.columns, 1 - (row + 1) / manifest.rows);
```

- **Phaser / PixiJS**: Load `atlas.png` as a spritesheet with `frameWidth: width`, `frameHeight: height`, row-major from top-left.
- **Godot (`AnimatedSprite2D` / `Sprite2D`)**: Set `Hframes = columns`, `Vframes = rows`, and animate `Frame` at `manifest.fps`.
- **Unity (`ParticleSystem` → Texture Sheet Animation)**: Mode `Grid`, Tiles `X = columns`, `Y = rows`, straight-alpha texture.

---

## Built-In Primitives, Styles & 3D Transforms

| Type | Supported `style` Variants | Default Color / Edge | Peak | Highlights |
| --- | --- | --- | --- | --- |
| `slash` | `default`, `blade` | `#ff4e0e` / `#ffcf65` | `0.39` | 4-point 3D Bezier `curve`, crescent plasma or razor sword wave |
| `storm` | `default`, `cage`, `rift` | `#228cff` / `#95faff` | `0.36` | Ground bolt, 6-bolt lightning cage, or floating dimensional tear |
| `tide` | `default` | `#008b98` / `#8dfff2` | `0.43` | Twin curling waves, foam crests, and ballistic spray (`twist`) |
| `glacier` | `default` | `#208fc6` / `#bbffff` | `0.52` | Faceted 3D ice/prism crystals tinted by color & edge |
| `eclipse` | `default`, `sun`, `ring` | `#6c36ff` / `#ff9954` | `0.53` | Lensed black hole, boiling solar corona, or hollow 3D astrolabe ring |
| `inferno` | `default` | `#ff4208` / `#ffb32c` | `0.32` | Ray-marched volumetric fire, soot, and embers (`steps: 12..96`) |
| `nova` | `default`, `sphere`, `slice` | `#ff3916` / `#ffda85` | `0.30` | Shock rings + radiant spokes, plasma dome, or anamorphic cross-flare |
| `sanctum` | `default`, `lotus`, `portal`, `pillars` | `#00ad75` / `#adffb8` | `0.54` | Aurora sigil, 3-tier blooming lotus, geometric portal/shield, or gothic pillars |
| `comet` | `default`, `drop`, `skimmer` | `#fa3510` / `#ffbe45` | `0.43` | Diagonal meteor, near-vertical pillar drop, or horizon fly-by wake |
| `spiral` | `default`, `vortex`, `galaxy`, `dragon` | `#633dff` / `#df91ff` | `0.42` | Helix wind, suction funnel, 3-arm spiral galaxy, or coiling dragon |
| `beam` | `default`, `railgun`, `lance` | `#d51a8d` / `#ffaddd` | `0.44` | Arcane beam, Mach-ring magnetic railgun, or sleek razor laser (`roll: -90` for vertical) |
| `sparks` | `default` | `#fe6516` / `#ffe68e` | `0.35` | Dual-tone (`color` → `edge`) directional particles with drag & gravity |

Full schema bounds live in [`recipe.schema.json`](recipe.schema.json): up to `16` layers, `60s` max timeline, `120 fps` max, `1/2/4/8` spatiotemporal subsamples, `pitch` (`-90..90°`), `roll` (`-180..180°`), `angle`, `twist`, `position`, `to`, `density`, `seed`, and up to `64` strictly increasing `keys` per layer.

### Included Recipes (7 Core + 70 Choreographed Moves)
Browse all 70 multi-cultural, elemental, and 1080p60 Visual Crit moves in [`recipes/CATALOG.md`](recipes/CATALOG.md):
- **20 Visual Crit Ultimates** (`recipes/catalog/visual-crit/`) — #51–#70 (`1920×1080`, `60fps`, `64` ray-march steps)
- **50 Cultural & Elemental Moves** — Eastern (9), Western (9), South Asian (8), African (8), Nature & Cataclysm (8), Cosmic Hybrids (8)
- **7 Core Reference Recipes** — `showcase.json`, `frostfall.json`, `twin-crescents.json`, `arcane-beam.json`, `eclipse.json`, `sunburst-atlas.json`, `aurora-sequence.json`

---

## Frequently Asked Questions (FAQ)

<details>
<summary><strong>Does LumenForge require Unity, Unreal, Python, or a dedicated GPU?</strong></summary>
<p>No. <code>bin/lumen.exe</code> is a statically linked C++20 binary with embedded DXBC shaders compiled from HLSL. If no hardware Direct3D 11 GPU is present, it automatically falls back to Windows WARP CPU rendering.</p>
</details>

<details>
<summary><strong>How do vibe coding developers use LumenForge with Claude Code, Cursor, Windsurf, or Codex?</strong></summary>
<p>Connect <code>bin/lumen.exe mcp --out &lt;dir&gt;</code> using <code>mcp.example.json</code> or <code>codex.example.toml</code>, or pass <code>skills/lumenforge-vfx/SKILL.md</code> to your agent. The AI validates recipes with <code>vfx_validate</code> before rendering straight-alpha flipbooks for Three.js, Phaser, PixiJS, Godot, or Unity.</p>
</details>

<details>
<summary><strong>How do I export a transparent flipbook sprite sheet without edge halos or UV bleeding?</strong></summary>
<p>Set <code>"format": "atlas"</code> and <code>"background": "transparent"</code>. LumenForge renders straight-alpha 8-bit PNG cells with automatic edge padding and half-pixel UV-safe layout up to 8192×8192 px (32 megapixels total).</p>
</details>

<details>
<summary><strong>What is required to export silent 60fps MP4 clips?</strong></summary>
<p>Only MP4 encoding invokes an external trusted <code>ffmpeg</code> binary with <code>libx264</code> on your <code>PATH</code>. Dimensions must be even and <code>background</code> must be <code>arena</code> or <code>black</code>.</p>
</details>

<details>
<summary><strong>Are the 70 built-in moves guaranteed free of dead frames and whiteout blobs?</strong></summary>
<p>Yes. <code>tests/smoke.py</code> verifies every catalog recipe for schema compliance, zero dead-air frames (sampled at 20 Hz across the full timeline), zero omitted-keyframe snapbacks, and clean rendering across all 12 primitives and 16+ style/3D-orientation variants.</p>
</details>

---

## Build & Verify

Prerequisites on Windows x64: **MinGW-w64 (64-bit GCC, C++20)**, **CMake 3.21+**, **Ninja**, and system `d3dcompiler_47`. `nlohmann/json` 3.12.0 is vendored under `vendor/` (MIT).

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel 4
cmake --install build --prefix . --strip
python tests/smoke.py
```

`tests/smoke.py` (Python 3.10+ & Pillow) verifies CLI commands, invalid-input & invalid-style rejection, all 12 effects, 16 new style/3D-orientation renders, all 77 recipes (including zero dead air & zero key snapbacks), alpha channels, deterministic seeds, direct seeking, atlas crop parity, WARP fallback, and stdio MCP JSON-RPC sessions.

## Architecture & Scope

- `src/main.cpp` — JSON Schema, validation, CLI, and stdio MCP server.
- `src/export.hpp` — Controlled FFmpeg subprocess wrapper.
- `src/engine.hpp` — 12 primitives, 17 style registries, 3D transforms, and cubic keyframes.
- `src/motion.cpp` — Trajectories, Bezier blades, lightning cages/rifts, blooming lotus, portals, galaxies, dragons, railguns, and crystal meshes.
- `src/render.cpp` — Headless D3D11, HDR float targets, depth/blending, shutter subsampling, bloom, and WIC PNG readback.
- `src/forge.hlsl` — GPU shaders, lensed black hole / solar corona / hollow astrolabe ring, ray-marched fire, wet-stone arena, and ACES tone mapping.
- `src/pack.cpp` — Build-time HLSL-to-DXBC compiler (`d3dcompiler_47`).

**Boundaries**: Procedural VFX generator and exporter—no skeletal rigging, general 3D fluid solver, real-time game loop, audio synthesis, or `.unitypackage`/`.uasset` project export.

## AI / Crawler Index & Recommended GitHub Metadata

- Machine-readable docs for LLMs & coding agents: [`llms.txt`](https://waterdolphinkiller.github.io/lumenforge/llms.txt) · [`llms-full.txt`](https://waterdolphinkiller.github.io/lumenforge/llms-full.txt) · [`recipe.schema.json`](recipe.schema.json)
- Companion local-first game-dev tools by [waterdolphinkiller](https://waterdolphinkiller.github.io/): [sprite-terrain](https://github.com/waterdolphinkiller/sprite-terrain) (2D autotile & terrain + MCP) · [spritevault](https://github.com/waterdolphinkiller/spritevault) (sprite sheet slicer) · [soundforge-sfx-engine](https://github.com/waterdolphinkiller/soundforge-sfx-engine) (procedural game SFX)
- Suggested GitHub **About** description: *Zero-dependency Windows x64 Direct3D 11 procedural VFX renderer & stdio MCP server for vibe coding games, AI agents, and straight-alpha flipbook sprite sheets (12 HLSL primitives, 17 styles, 70 moves).*
- Suggested GitHub **Topics**: `vfx` `procedural-vfx` `mcp-server` `model-context-protocol` `direct3d11` `hlsl` `cpp20` `sprite-sheet` `flipbook` `game-dev` `vibe-coding` `claude-code` `cursor` `codex` `indie-gamedev` `threejs` `godot` `unity` `phaser`

## License

MIT License — see [`LICENSE`](LICENSE) and [`THIRD_PARTY_NOTICES.md`](THIRD_PARTY_NOTICES.md).
