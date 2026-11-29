# Artifact notes

## 2026-11-29 — ABI 2

- **Library**: `libzeg_web_gateway.a`
- **ABI version**: `2`
- **Optimization**: `ReleaseSmall`
- **CPU**: each target's default baseline
- **libc**: required (`link_libc = true`)
- **Artifact layout**: `vendor/<zig-version>/<target>/`
- **Compiler versions in this set**:
  - `0.17.0` — `aarch64-macos`, `x86_64-macos`, `x86_64-linux-gnu`,
    `aarch64-linux-gnu`, `x86_64-linux-musl`, `aarch64-linux-musl`
- **Changes**: signed portal auth (`X-Zeg-Auth`, HMAC-SHA256),
  `auth_keys`/`require_signed_auth`/`trusted_proxy_cidrs` in
  `ZegWebGatewayConfig`; non-loopback bind without signed auth stays usable
  for session tokens but disables portal shortcuts; key files with comment
  headers (including `;`) parse correctly. The embedded terminal page now
  shows `********` as the token-field placeholder.
- **Compatibility**: hosts must link an ABI 2 archive; an old ABI 1 archive is
  rejected by `zeg_web_gateway_abi_version()`.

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
