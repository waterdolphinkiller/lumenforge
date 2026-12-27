# Security Policy

## Trust Model

LumenForge is designed for **local, trusted single-user execution**:
- The MCP server (`lumen.exe mcp`) communicates exclusively over local `stdin`/`stdout` JSON-RPC 2.0. It opens no network sockets and provides no arbitrary command execution interface.
- MP4 export invokes `ffmpeg` from the system `PATH`. Ensure your `PATH` only contains trusted executables.
- Very large resolutions, sample counts, or sequences consume significant GPU, CPU, and disk resources.

## Reporting a Vulnerability

Please report security issues privately using GitHub Security Advisories (under the **Security** tab of this repository) rather than opening a public issue.
