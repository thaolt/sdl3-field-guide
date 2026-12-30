# SDL3 Field Guide

A practical handbook for learning to build cross-platform SDL3 applications in
C. The lessons start with one small, runnable program, then grow it into a
portable project built with GNU Make.

The guide is independent of any UI framework. It focuses on SDL3 itself:
initialization, windows, rendering, events, input, resources, packaging, and
the differences between desktop, mobile, and browser targets.

## Read the guide

Start at [the handbook home page](https://thaolt.github.io/sdl3-field-guide/), then follow the numbered chapters.
The complete, runnable starter project is in
[`examples/hello-sdl3`](examples/hello-sdl3/).
Five additional runnable programs live in
[`examples/lessons`](examples/lessons/); `LESSON=01-window` through
`LESSON=05-text` selects one step at a time.
The main teaching route is the
[`examples/workshop`](examples/workshop/) Color Counter project. It includes
five source stages, a GNU Make build, a model test and platform build entry
points. See its [README](examples/workshop/README.md) for setup and test status.
The complete multi-file Makefile example is in
[`examples/portable-make`](examples/portable-make/).

## Preview locally

Use the `jekyll` command already available on your machine. The local helper
also needs Python 3 for its small HTTP server. This repository does not require
Bundler or a Ruby Gemfile. The Go-based CLI used here does not resolve
`remote_theme`, so it needs a local copy of the theme. Clone it once if
`build/jekyll-document-theme/` is not already present:

```sh
mkdir -p build
git clone https://github.com/thaolt/jekyll-document-theme.git build/jekyll-document-theme
```

Then launch the local preview:

```sh
./scripts/preview-local.sh
```

The helper merges theme and project includes, copies the theme's static
assets, and serves a rendered snapshot at `http://127.0.0.1:8000/`. Rerun it
after editing content to refresh the snapshot. Press Ctrl-C to stop it; its
temporary build files are removed on exit. Set `PORT=8001` to use another
port. GitHub Pages continues to use the configured remote theme.

## Publish with GitHub Pages

In the repository's GitHub settings, open **Pages** and choose **Deploy from a
branch**, select `master`, and select `/(root)` as the folder. The site source
is the repository root; it is not in a `docs/` directory. The `_config.yml`
link points to `_config.yaml`, where the remote theme is configured.

The configured `baseurl` matches this repository's project-site URL. If you
rename the repository, update `baseurl` in `_config.yaml` to `/<new-repository-name>`.

## Licensing

The original handbook prose, tables, diagrams, and illustrations use CC BY
4.0. The runnable C examples, Makefiles, and code or command snippets use the
MIT License.
`LICENSES.md` explains the scope, including how mixed Markdown files are
covered. The remote theme, SDL3, Emscripten, and other dependencies keep their
own licenses.

## Update the workshop listings

After editing workshop C files, regenerate the source listings embedded in
the chapters and check them before committing.

```sh
python3 scripts/workshop-snippets.py
python3 scripts/workshop-snippets.py --check
```
