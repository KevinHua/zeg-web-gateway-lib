# zeg-web-gateway-lib

Prebuilt static-library artifacts for the **zeg** web gateway, produced by the
`zeg-web-gateway` source project and linked by `zeg`.

This repository exists so that `zeg` never contains or compiles the web server
sources: `zeg` pins this repository as a submodule and links the archive that
matches its target. Together with the sibling source project the chain is

```
zigzeg                       superproject
├── zeg                      the multiplexer (one small binary)
│   └── zeg-web-gateway-lib  this repo: the .a artifacts zeg links
└── zeg-web-gateway          the gateway sources that build those .a files
```

## Status

**Scaffold only — no artifacts and no code yet.** This first commit just
creates the repository so `zeg` can pin it as a submodule and the split can
start from a fixed point.

## What will live here

- `vendor/<zig-target>/libzeg_web_gateway.a` — one archive per target that
  `zeg` ships (the six `dist` targets: two macOS, and linux gnu/musl on x86_64
  and aarch64), built by `zeg-web-gateway`.
- `vendor/<zig-target>/SHA256SUMS` (or a single `MANIFEST` per release) so a
  mismatched or stale archive is rejected at build time instead of silently
  linking.
- A short `NOTES.md` per release: the gateway source commit, the Zig version,
  the optimization mode and the CPU baseline the archive was built with (all
  four must match the `zeg` build, otherwise linking is refused).
- No Zig code: the glue that links these archives lives in `zeg`'s own
  `build.zig`, behind a small C ABI declared in the gateway project.

## Rules for updating it

1. Build all six archives from a tagged `zeg-web-gateway` commit.
2. Add them under `vendor/<zig-target>/` together with their checksums.
3. Record the gateway commit and toolchain versions in `NOTES.md`.
4. Bump this submodule in `zeg` in the same commit that starts using it.
