---
layout: chapter
title: Run SDL3 in a browser
overline: Browser
lede: Compile C to WebAssembly with Emscripten, serve the generated files, and account for browser rules.
nav_label: WebAssembly
nav_group: Browser
nav_order: 9
permalink: /chapters/09-webassembly/
---

## What the browser build contains

WebAssembly (often shortened to Wasm) is a compact program format that modern
browsers can run. Emscripten provides the compiler and connects SDL3 to browser
services such as a canvas, audio, and input.

Install and activate the
[Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).
Then use `emcc`, not the host `cc`, and enable Emscripten's SDL3 port. For a
single-file teaching example, the essential link step looks like:

```sh
mkdir -p build/web
emcc -std=c17 -Wall -Wextra -Wpedantic --use-port=sdl3 \
    -sASYNCIFY -sALLOW_MEMORY_GROWTH \
    src/main.c -o build/web/hello-sdl3.html
```

In a multi-file project, GNU Make should track each C source and header just
like the desktop build, but use `emcc` and the Emscripten SDL3 port for
compilation and linking. `pkg-config` for the host computer is not a substitute
for the Emscripten port. The link step produces an HTML shell plus JavaScript
and Wasm files; publish all generated files and any assets together.

The example uses `-sASYNCIFY` to let an ordinary synchronous C loop yield when
it reaches supported blocking operations. This can increase code size and
runtime overhead. SDL3's callback-based main pattern is another option for
applications designed around a per-frame callback. In either case, do not run
a tight loop that prevents the browser from painting or delivering events.

## Serve over HTTP

Do not open the generated `.html` file directly with `file://`. Browsers apply
security rules to locally opened files, and Wasm loading can fail even though
the files were generated correctly.

From the output directory, start a simple local web server:

```sh
cd build/web
python3 -m http.server 8000
```

Open `http://localhost:8000/hello-sdl3.html`. For a project with an Emscripten
SDK active, `emrun` can also serve the page and open a browser. GitHub Pages
serves the published files over HTTPS.

## Browser-specific details

- **Canvas sizing:** The canvas is the browser's window. Create it with the
  rendering context your app expects, and test resizing at both 100% and
  fractional browser zoom (for example 125%). CSS pixels and drawable pixels
  are not always the same.
- **One window:** A browser page normally gives the app one canvas. Do not
  make a second window required for completing a task.
- **Storage:** Browser file systems may be temporary. If saving through
  `SDL_GetPrefPath`, wire up Emscripten persistence and test a reload. Offer an
  export for data users cannot afford to lose.
- **Input and clipboard:** Browser permission prompts, clipboard access, file
  pickers, and text input methods follow browser rules. Some operations must
  begin from a user gesture and complete asynchronously.
- **Testing:** Try keyboard, touch, resize, a real text input method, browser
  reload, and the developer console. A desktop browser at one zoom level is
  not enough coverage.

## Try it yourself

Add a GNU Make `web` target that builds into `build/web/`, then serve that
directory locally. Verify that the canvas resizes and the event loop keeps
working while the browser tab is visible. For persistent data, restart the
page and confirm that your storage setup really saved it.

Read the current
[SDL3 Emscripten notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-emscripten.md)
and Emscripten documentation for the compiler options supported by your
installed SDK.
