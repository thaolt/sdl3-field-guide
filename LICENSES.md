# Licenses and scope

This repository contains both educational writing and runnable software, so
different licenses apply to different material:

| Material | License | Scope |
| --- | --- | --- |
| Original documentation prose, tables, diagrams, and illustrations | CC BY 4.0 | `README.md`, `index.md`, `chapters/**/*.md`, `assets/workshop/*.svg`, `assets/workshop/color-counter.png`, and prose in `examples/**/README.md` |
| Original source code, Makefiles, build configuration, and code/command examples in Markdown | MIT | `examples/**/*.c`, `examples/**/*.h`, `examples/**/Makefile`, `examples/**/*.mk`, `scripts/*.py`, `scripts/*.sh`, `examples/**/*.py`, Xcode project configuration, `_config.yaml`, and fenced code or command blocks in Markdown |

The full MIT terms are in `LICENSE`. The documentation notice and attribution
guidance are in `LICENSE-DOCS.md`. When a Markdown file contains both prose and
code, the prose, diagrams, and illustrations are CC BY 4.0; the code and
command blocks are MIT. Third-party excerpts and assets are excluded from
these licenses when identified with their own notices.

SDL3, Emscripten, the remote Jekyll theme, and other external tools or
dependencies are not relicensed by this repository. Any third-party material
that is added must retain its own license and attribution.
