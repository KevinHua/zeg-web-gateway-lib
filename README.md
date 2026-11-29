# zeg-web-gateway-lib

Prebuilt static libraries for the **zeg web gateway**.

This package is consumed as a binary dependency: link the archive that matches
your target, call the C ABI declared in `include/zeg_web_gateway.h`, and ship
the terminal page if your installer exposes `share/zeg/web/`.

## Contents

```
include/zeg_web_gateway.h                 public C ABI (ABI version 1)
vendor/<target>/libzeg_web_gateway.a      static library, one per target
vendor/<target>/SHA256SUMS                integrity check for that archive
share/zeg/web/index.html                  terminal page for packagers
NOTES.md                                  artifact/toolchain notes for this release
```

Targets:

```
aarch64-macos          x86_64-macos
x86_64-linux-gnu       aarch64-linux-gnu
x86_64-linux-musl      aarch64-linux-musl
```

## Consuming

1. Pick the archive matching the target of the host executable.
2. Verify it before linking:

   ```sh
   cd vendor/x86_64-linux-gnu
   sha256sum -c SHA256SUMS
   ```

3. Link the archive into a host that also links libc. With Zig:

   ```zig
   host_mod.link_libc = true;
   host_mod.addObjectFile(b.path("vendor/x86_64-linux-gnu/libzeg_web_gateway.a"));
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

The archive is built for:

- Zig **0.17.0**;
- **ReleaseSmall** optimization;
- the target's default **CPU baseline** (no `-mcpu=native`);
- **libc** linked (`link_libc = true`).

The host must use the same target, libc mode and CPU baseline. A different Zig
version, target ABI or CPU baseline is unsupported even when the C header still
compiles. The ABI version is checked at runtime through
`zeg_web_gateway_abi_version()`.

The terminal page is embedded in the archive; `share/zeg/web/index.html` is the
same file for installers that also serve/inspect it from disk. Nothing is
loaded from a CDN.
