# Artifact notes

## 2026-11-29 — ABI 1

- **Library**: `libzeg_web_gateway.a`
- **ABI version**: `1`
- **Optimization**: `ReleaseSmall`
- **CPU**: each target's default baseline
- **libc**: required (`link_libc = true`)
- **Artifact layout**: `vendor/<zig-version>/<target>/`
- **Compiler versions in this set**:
  - `0.17.0` — `aarch64-macos`, `x86_64-macos`, `x86_64-linux-gnu`,
    `aarch64-linux-gnu`, `x86_64-linux-musl`, `aarch64-linux-musl`
- **Contents**: multi-session WebSocket gateway, per-session HTTP/WebSocket
  listener, token/state helpers, and the embedded terminal page
- **Shared files**: `include/zeg_web_gateway.h` and
  `share/zeg/web/index.html` (38578 bytes, minified) are used by every
  compiler version
- **Script handling**: the page's inline module script is minified (comments
  and whitespace removed, local identifiers shortened) before compression
- **Integrity**: every `vendor/<zig-version>/<target>/` has a `SHA256SUMS` file
  covering its archive; verify it before linking
- **Compatibility**: use the archive from your compiler's version directory
  with the same target, libc mode and CPU baseline; the runtime ABI version is
  `1`
