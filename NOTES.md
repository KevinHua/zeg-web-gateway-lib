# Artifact notes

## 2026-11-29 — ABI 1

- **Library**: `libzeg_web_gateway.a`
- **ABI version**: `1`
- **Zig**: `0.17.0`
- **Optimization**: `ReleaseSmall`
- **CPU**: each target's default baseline
- **libc**: required (`link_libc = true`)
- **Targets**: `aarch64-macos`, `x86_64-macos`, `x86_64-linux-gnu`,
  `aarch64-linux-gnu`, `x86_64-linux-musl`, `aarch64-linux-musl`
- **Contents**: multi-session WebSocket gateway, per-session HTTP/WebSocket
  listener, token/state helpers, and the embedded terminal page
- **Page asset**: `share/zeg/web/index.html` (88915 bytes) is the exact file
  embedded in the archives
- **Integrity**: every `vendor/<target>/` has a `SHA256SUMS` file covering its
  archive; verify it before linking
- **Compatibility**: consumers must use the same Zig version, target, libc mode
  and CPU baseline; the runtime ABI version is `1`
