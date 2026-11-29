# zeg-web-gateway-lib

Prebuilt static-library artifacts for the **zeg** web implementation, produced
by the `zeg-web-gateway` source project and linked by `zeg`.

This repository exists so that `zeg` never contains or compiles the web server
sources: `zeg` pins this repository as a submodule and links the archive that
matches its target. Together with the sibling source project the chain is

```
zigzeg                       superproject
├── zeg                      the multiplexer (one binary)
│   └── zeg-web-gateway-lib  this repo: the .a artifacts zeg links
└── zeg-web-gateway          the gateway sources that build those .a files
```

## Contents

- `vendor/<zig-target>/libzeg_web_gateway.a` — one archive per target that
  `zeg` ships (the six `dist` targets: two macOS, and linux gnu/musl on x86_64
  and aarch64).
- `vendor/<zig-target>/SHA256SUMS` — checked by `zeg/build.zig`; a missing,
  stale or mismatched archive is a configure-time error.
- `share/zeg/web/index.html` — the built-in terminal page for packagers who
  install `share/zeg/web/` next to the binary. It is the same file embedded in
  the archive.
- `SOURCE_COMMIT` — the full `zeg-web-gateway` commit the archives were built
  from. `zeg-web-gateway/Makefile: artifacts` writes it and is a no-op while it
  matches HEAD, so ordinary builds/deploys cannot dirty this repository.
- `NOTES.md` — per release: the gateway source commit, Zig version, optimize
  mode and CPU baseline.

## Rules for updating it

1. Build all six archives from a tagged `zeg-web-gateway` commit:
   `make -C ../zeg-web-gateway artifacts` (or the six explicit `zig build`
   commands).
2. Refresh `vendor/<zig-target>/SHA256SUMS`, `share/zeg/web/index.html` and
   `SOURCE_COMMIT`.
3. Record the gateway commit and toolchain versions in `NOTES.md`.
4. Bump this submodule in `zeg` in the same commit that starts using it
   (`make -C zeg lib-bump`; see `AGENTS.md` in the superproject).
