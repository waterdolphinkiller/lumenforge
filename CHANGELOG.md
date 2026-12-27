# Changelog

All notable changes to LumenForge will be documented in this file.

## [1.0.0] - 2026-12-28

### Added
- Headless Windows x64 Direct3D 11 (`11_0` + automatic WARP fallback) procedural VFX renderer in C++20 and HLSL.
- 12 built-in procedural primitives (`slash`, `storm`, `tide`, `glacier`, `eclipse`, `inferno`, `nova`, `sanctum`, `comet`, `spiral`, `beam`, `sparks`) plus **17 visual `style` variants** (`blade`, `cage`, `rift`, `sun`, `ring`, `sphere`, `slice`, `lotus`, `portal`, `pillars`, `drop`, `skimmer`, `vortex`, `galaxy`, `dragon`, `railgun`, `lance`).
- True 3D layer orientation via `pitch` (`-90..90°`) and `roll` (`-180..180°`), seamless closed ribbons, dual-tone `sparks` color gradients, radiant `nova` spokes, and restrained ACES bloom to prevent climax whiteout.
- Four export formats: `png`, `mp4` (via external FFmpeg `libx264`), `sequence` (PNG frames), and `atlas` (straight-alpha flipbook sprite sheet).
- Declarative JSON recipe schema (`recipe.schema.json`), cubic keyframe interpolation (`keys`), and 4-point 3D Bezier `slash` curves.
- Built-in stdio MCP server (`vfx_catalog`, `vfx_validate`, `vfx_render`) and Agent Skill (`skills/lumenforge-vfx/SKILL.md`).
- 7 core reference recipes + **70 re-choreographed VFX moves** (50 multi-cultural & elemental + 20 1080p60 Visual Crit ultimates), all passing zero dead-air (20 Hz) and zero keyframe-snapback gates in `tests/smoke.py`.
- GitHub Pages interactive showcase (`docs/`), rendered preview gallery (`assets/previews/`), 1200×630 `og-cover.png`, v2.1 `llms.txt`, `llms-full.txt`, 2026 `robots.txt` with `Content-Signal`, custom `404.html`, and validated `@graph` JSON-LD schema.
