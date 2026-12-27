# Contributing to LumenForge

Contributions are welcome!

## Local Setup (Windows x64)

1. Install 64-bit MinGW-w64 (GCC with C++20 support), CMake 3.21+, and Ninja.
2. Build and install:
   ```powershell
   cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
   cmake --build build --parallel 3
   cmake --install build --prefix . --strip
   ```
3. Run the smoke test suite (Python 3.10+ and `Pillow`):
   ```powershell
   pip install pillow
   python tests/smoke.py
   ```

## Pull Request Checklist

- Do not commit compiled binaries (`bin/lumen.exe`, `build/`) or rendered outputs (`renders/`).
- Keep `recipe.schema.json`, `README.md`, `README_CN.md`, and `skills/lumenforge-vfx/SKILL.md` in sync when adding or modifying schema fields or effects.
- Ensure `python tests/smoke.py` passes locally and in GitHub Actions CI.
