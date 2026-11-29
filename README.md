# zeg-web-gateway-lib

Prebuilt static libraries for the **zeg web gateway**.

This package is consumed as a binary dependency: choose the archive that
matches both your compiler version and target, call the C ABI declared in
`include/zeg_web_gateway.h`, and ship the terminal page if your installer
exposes `share/zeg/web/`.

## Contents

```
include/zeg_web_gateway.h                        public C ABI (ABI version 1)
vendor/<zig-version>/<target>/libzeg_web_gateway.a
vendor/<zig-version>/<target>/SHA256SUMS         integrity check
share/zeg/web/index.html                         minified terminal page for packagers
NOTES.md                                         artifact/version notes
```

Archives are grouped by the compiler version that built them. Pick the
directory whose name is exactly your compiler's version:

```sh
zig version
# 0.17.0  -> vendor/0.17.0/
```

Targets in each version directory:

```
aarch64-macos          x86_64-macos
x86_64-linux-gnu       aarch64-linux-gnu
x86_64-linux-musl      aarch64-linux-musl
```

The header, page and notes are shared by every compiler version.

## Consuming

1. Pick `vendor/<zig-version>/<target>/` matching the host executable.
2. Verify it before linking:

   ```sh
   cd vendor/0.17.0/x86_64-linux-gnu
   sha256sum -c SHA256SUMS
   ```

3. Link the archive into a host that also links libc. With Zig:

   ```zig
   host_mod.link_libc = true;
   host_mod.addObjectFile(
       b.path("vendor/0.17.0/x86_64-linux-gnu/libzeg_web_gateway.a"),
   );
   ```

4. Check the ABI before using it:

   ```c
   #include <zeg_web_gateway.h>
   if (zeg_web_gateway_abi_version() != ZEG_WEB_GATEWAY_ABI_VERSION) {
       /* incompatible package */
   }
   ```

The host owns the allocator and logging callbacks (`ZegWebGatewayHost`); the
library never hands ownership of a Zig allocation back to the caller. Token and
state helpers write into caller-provided buffers.

## Compatibility

Each archive is built with the compiler version in its directory name, with:

- **ReleaseSmall** optimization;
- the target's default **CPU baseline** (no `-mcpu=native`);
- **libc** linked (`link_libc = true`).

Use the archive from your compiler's version directory. If that exact directory
is absent, the host may fall back to the highest older patch in the same
major.minor series (for example Zig 0.18.1 -> `vendor/0.18.0/`) and prints a
warning; it never crosses a minor version. An exact match is recommended, and
a different major.minor, target ABI or CPU baseline is unsupported even when
the C header still compiles. The ABI version is checked at runtime through
`zeg_web_gateway_abi_version()`.

The terminal page is embedded in the archive; `share/zeg/web/index.html` is the
same file for installers that also serve/inspect it from disk. Nothing is
loaded from a CDN.
