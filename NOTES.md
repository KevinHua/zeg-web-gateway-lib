# Artifact notes

## 2026-12-22 — binary render frames over the route fd (ABI 4)

- **Source**: `zeg-web-gateway` `0470467` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: `4` (bumped so a host that sends binary render frames fails
  closed against an older, JSON-only archive)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - the session server now ships render frames as binary
    (`[0x01][u16 cols][u16 rows][raw VTE bytes]`) instead of JSON-escaping the
    content on every frame; the gateway detects the binary frame on the route
    fd and forwards it as a WebSocket **binary** frame (opcode 0x02) instead of
    a text frame;
  - the embedded terminal page sets `binaryType="arraybuffer"` and writes the
    decoded content straight to xterm.js (same stale-size/repaint guards as the
    JSON path);
  - JSON messages still ride text frames, so the gateway stays backward
    compatible with a JSON-only host; the tag byte (0x01) cannot collide with a
    JSON message (those always start with `{`).

## 2026-12-22 — uploads stored in user Downloads/zeg

- **Source**: `zeg-web-gateway` `5c7ec91` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - default web upload storage root moved from `<data dir>/incoming` to
    `<user Downloads>/zeg` (`<Downloads>/zeg/<session>/<name>`);
  - resolves Linux `XDG_DOWNLOAD_DIR` from `user-dirs.dirs` (supporting
    `$HOME` / `${HOME}` / `~` expansion and localized paths), falling back to
    `~/Downloads`; macOS uses `~/Downloads` and Windows `%USERPROFILE%\Downloads`.

## 2026-12-22 — unauthenticated file links redirect to portal login

- **Source**: `zeg-web-gateway` `5f8c478` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - a browser (`Accept: text/html`) opening a file download/list URL without
    the portal session now gets a "Sign in to download" HTML page that
    redirects to `<portal origin>/login` after three seconds (`Refresh`
    header, meta refresh and JS fallback);
  - non-browser/API requests keep the JSON 401/403 error;
  - login URL origin comes from `web_public_url` (or forwarded host on a
    `/user/<uid>` base path); local loopback gateways keep the JSON error.

## 2026-12-21 — fix 401 behind portal ForwardAuth (X-Zeg-Token)

- **Source**: `zeg-web-gateway` `98c2242` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - browser upload/fetch and the remote-attach file downloader now send the
    session token in `X-Zeg-Token: <token>` instead of `Authorization: Bearer`;
  - the gateway also accepts `X-Zeg-Token` for normal auth (query/Bearer/cookie
    unchanged); behind portal ForwardAuth, `Authorization` is the portal's own
    bearer and a zeg session token there was rejected with 401;
  - embedded terminal page and all six archives rebuilt.

## 2026-12-21 — terminal upload/download UI, file-tree downloads

- **Source**: `zeg-web-gateway` `af24db9` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - web terminal header **Upload** button (hidden until connected; checks the
    `/preflight` per-file limit, PUTs to `<base>files/<session>/<name>`, shows
    the server-local stored path and download address);
  - upload response now includes `path` (resolved real absolute path) and
    `/preflight` exposes `files_max_file_bytes` / `files_max_session_bytes`;
  - new `GET`/`HEAD <base>files/<session>/?path=<absolute>` for server-local
    regular files selected by the file tree (`d`), with
    `Content-Disposition: attachment`; writable credentials only (read-only
    tokens get 403);
  - page handles the new `download_file` server message and triggers a browser
    download (Bearer fetch for local tokens, signed-cookie link for portal);
  - fixed `minify-index.mjs` replacing `$&`/`$'` patterns in minified JS.

## 2026-12-17 — F1 HTTP file transfer endpoints

- **Source**: `zeg-web-gateway` `07c1003` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Compiler**: Zig 0.17.0 (all six targets rebuilt)
- **Changes**:
  - `<base>files/<session>/` list and `<base>files/<session>/<name>`
    `GET`/`HEAD`/`PUT`/`DELETE` endpoints, using the existing base-path and
    token/portal auth (read-only tokens cannot upload/delete);
  - request body reading for uploads: `Content-Length`, chunked decoding,
    `Expect: 100-continue`, idle timeout, atomic temp-file + rename,
    `?gzip=1` decompression, per-file/session quotas and upload concurrency cap;
  - downloads support `HEAD`, byte ranges (206/416), `ETag`/`If-None-Match`,
    `Last-Modified`/`If-Modified-Since`, and per-type dynamic gzip;
  - embedded assets gained `HEAD`/`Range`/`ETag` support; terminal page gained
    `HEAD`; file storage defaults to `<data dir>/incoming/<session>/`.

## 2026-12-03 — security refresh (read-only bypass, credential paths)

- **Source**: `zeg-web-gateway` `0c47637` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (no layout or wire change)
- **Why rebuilt**: the gateway code changed; `zeg` links the archive, so every
  safety fix has to ship inside it.
- **Changes**:
  - a read-only login token can no longer send input: client frames are
    classified by their **parsed** JSON tag (`{"ke\u0079":…}` slipped past the
    old substring check), unknown/malformed frames are dropped;
  - the token store no longer falls back to `/tmp` when `HOME` is unset, and
    token/state files are opened `O_NOFOLLOW`;
  - session names are validated inside the library (token/state/socket paths)
    with the same alphabet `zeg` accepts;
  - random + `exclusive` staging files for `config.key`/`frpc.toml`; keys and
    AEAD nonces never come from a non-CSPRNG;
  - WebSocket frames larger than the 256 KB buffer are refused instead of
    truncated, frames are written with a full-write loop, the HTTP handshake
    is read to `\r\n\r\n`, upstream sockets are `FD_CLOEXEC`, and
    `struct_size` is validated on the C ABI structs.

## 2026-11-29 — ABI 3 (rev 2: connection cap + preflight)

- **Source**: `zeg-web-gateway` (see `vendor/0.17.0/SOURCE_COMMIT`)
- **ABI version**: still `3` (unreleased; fields appended, no bump)
- **Changes since the first ABI 3 archive**:
  - `ZegWebGatewayConfig.max_connections` (live WebSocket cap, 0 = unlimited)
    and `ZegWebGatewayLoginReply.max_sessions` (portal plan);
  - `GET <base>/preflight?session=…` JSON (`code`/`message`/`action`/`limit`/
    `current`/`sessions`) for the page's failure modal;
  - 20s WebSocket ping watchdog (dead tabs release their slot after ~60s);
  - the embedded terminal page gained the preflight + modal and closes its
    socket on `pagehide`;
  - the cap itself is enforced by the portal (forwardAuth); the archive only
    reports `current`/`limit`/`sessions` through `/preflight` (rev 3).

## 2026-11-29 — ABI 3

- **Library**: `libzeg_web_gateway.a`
- **ABI version**: `3`
- **Optimization**: `ReleaseSmall`
- **CPU**: each target's default baseline
- **libc**: required (`link_libc = true`)
- **Artifact layout**: `vendor/<zig-version>/<target>/`
- **Compiler versions in this set**:
  - `0.17.0` — `aarch64-macos`, `x86_64-macos`, `x86_64-linux-gnu`,
    `aarch64-linux-gnu`, `x86_64-linux-musl`, `aarch64-linux-musl`
- **Source**: `zeg-web-gateway` `e5e566f`
- **Changes**:
  - `zeg web --login`'s security-sensitive half moved into the archive:
    `frpc.toml` rendering/writing, the ZEGS1 encrypted-at-rest copy and its
    32-byte key (created/loaded inside the library), `credential.json`
    (same key, `cred:v1` AAD), `gateway-auth.key` rendering, the
    `<data dir>/frp/*` default paths, and the `POST /api/frp/login`
    request/response wire format.
  - New ABI: `ZegWebGatewayTunnel` + `zeg_web_gateway_tunnel_write` /
    `_tunnel_encrypted` / `_tunnel_secret_fd`, `_gateway_auth_write`,
    `_credential_write` / `_credential_read` / `_credential_public_url`,
    `_default_{key,tunnel,credential,gateway_auth}_path`, `_login_body`,
    `_login_reply`. Only paths and rendered text cross the boundary; the raw
    key never does.
  - Hardening: placeholder/zero-diversity auth keys and conflicting kids are
    rejected when parsing the key set; a group/world-readable key file is
    refused; WebSocket upgrades reject cross-site `Origin`, opaque `null`
    origins and DNS-rebinding `Host` values before authentication.
- **Header licence**: `include/zeg_web_gateway.h` is MIT (`include/LICENSE`),
  so third parties can implement the ABI; the library itself is licensed
  separately.
- **Compatibility**: hosts must link an ABI 3 archive. `zeg` (branch
  `web-static-lib`) checks `zeg_web_gateway_abi_version()` and fails closed on
  a mismatch, so an ABI 2 archive produces a clear error instead of a silent
  behavioural difference.
- **Checksums**: `vendor/0.17.0/<target>/SHA256SUMS` (per target, first line).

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
