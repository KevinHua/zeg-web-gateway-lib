# Artifact notes

## 2026-11-29 — first static-library release

- **Gateway source**: `zeg-web-gateway` commit
  `ba254dc5337f4de11ed55da53a3161a10002bb67`
  (`feat(gateway): move zeg web into a C-ABI static library`)
- **ABI version**: `1` (`zeg_web_gateway_abi_version`)
- **Zig**: `0.17.0`
- **Optimize**: `ReleaseSmall`
- **CPU**: each target's default baseline (cross builds, no `-mcpu=native`)
- **libc**: linked (`link_libc = true`), as the `zeg` host does
- **Targets**:
  `aarch64-macos`, `x86_64-macos`, `x86_64-linux-gnu`,
  `aarch64-linux-gnu`, `x86_64-linux-musl`, `aarch64-linux-musl`
- **Page**: `share/zeg/web/index.html` is the exact file embedded in the
  archives (88915 bytes).
- **Source marker**: `SOURCE_COMMIT` contains the gateway commit above;
  `zeg-web-gateway/Makefile: artifacts` is a no-op while it matches HEAD, and
  `zeg/build.zig` still hard-fails a missing/mismatched archive; the root
  `make web-gateway-check` only warns about stale metadata before deploy.

Rebuild with:

```sh
make -C ../zeg-web-gateway artifacts           # only if SOURCE_COMMIT changed
make -C ../zeg-web-gateway artifacts FORCE=1   # after a Zig/toolchain upgrade
```

`zeg/build.zig` verifies `vendor/<target>/SHA256SUMS` against the archive and
refuses to configure when a target is missing or the checksum does not match.
