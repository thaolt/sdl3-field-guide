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
Then use `emcc`, not the host `cc`, and enable Emscripten's SDL3 port. The
lesson Makefile builds a callback-based example this way:

```sh
git clone https://github.com/emscripten-core/emsdk.git
cd emsdk
./emsdk install latest
./emsdk activate latest
source ./emsdk_env.sh
cd /path/to/tl-sdl3-field-guide
make -C examples/lessons web LESSON=03-counter
```

That target invokes `emcc --use-port=sdl3` and writes an HTML shell,
JavaScript, and Wasm under `examples/lessons/build/web/`. The examples return
from each callback instead of blocking in their own loop, so they do not need
`-sASYNCIFY`. In a multi-file project, GNU Make should track each C source and
header, but use the Emscripten compiler and SDL3 port rather than the host's
SDL library from `pkg-config`.

If you keep a classic blocking `main` loop, `-sASYNCIFY` can adapt supported
blocking operations so the browser can run other work. It can increase code
size and runtime overhead. Prefer SDL callbacks and asynchronous platform APIs
for new browser work; never block the browser main thread with network access,
sleeps, or a private infinite loop.

## Serve over HTTP

Do not open the generated `.html` file directly with `file://`. Browsers apply
security rules to locally opened files, and Wasm loading can fail even though
the files were generated correctly.

From the output directory, start a simple local web server:

```sh
python3 -m http.server 8000 --directory examples/lessons/build/web
```

Open `http://localhost:8000/03-counter.html`. Keep the HTML, JavaScript, Wasm,
and any preloaded assets from the same build together. For a project with an
Emscripten SDK active, `emrun` can also serve the page and open a browser.
GitHub Pages serves the published files over HTTPS.

## Browser-specific details

- **Canvas sizing:** The canvas is the browser's window. Create it with the
  rendering context your app expects, and test resizing at both 100% and
  fractional browser zoom (for example 125%). CSS pixels and drawable pixels
  are not always the same.
- **One window:** A browser page normally gives the app one canvas. Do not
  make a second window required for completing a task.
- **Storage:** Emscripten's default in-memory file system is temporary. SDL3
  can mount IDBFS at a configured persistent path and wait for existing files
  before calling your app. When building SDL for Emscripten, configure it with
  `SDL_EMSCRIPTEN_PERSISTENT_PATH=/storage` and link IDBFS with `-lidbfs.js`;
  `SDL_GetPrefPath()` then returns a directory below that mount. If mounting
  IDBFS yourself in JavaScript, mount the same path your C code writes to and
  wait for the initial `FS.syncfs(true, ...)` before loading saves. For the
  default SDL3 Emscripten preference root, that mount point is `/libsdl`; use
  the configured root instead if you changed it. A custom pre-JS file can use
  this pattern:

  ```js
  Module.preRun = Module.preRun || [];
  Module.preRun.push(() => {
    const root = "/libsdl"; // Match SDL_GetPrefPath's configured prefix.
    FS.mkdirTree(root);
    FS.mount(IDBFS, { autoPersist: true }, root);
    addRunDependency("field-guide-storage");
    FS.syncfs(true, (error) => {
      if (error) console.error("Could not load saved files", error);
      removeRunDependency("field-guide-storage");
    });
  });

  function savePersistentFiles(done) {
    FS.syncfs(false, (error) => done(!error));
  }
  ```

  Pass the file to Emscripten with `--pre-js path/to/storage.js` and link with
  `-lidbfs.js`. Use either SDL's configured automount or a manual JavaScript
  mount, not both. In a real app, do not silently claim a save loaded when
  `syncfs` reports an error; show a retry/error state. Test reloads and offer
  export for data users cannot afford to lose.
- **Input and clipboard:** Browser permission prompts, clipboard access, file
  pickers, and text input methods follow browser rules. Some operations must
  begin from a user gesture and complete asynchronously.
- **Testing:** Try keyboard, touch, resize, a real text input method, browser
  reload, and the developer console. A desktop browser at one zoom level is
  not enough coverage.

## Try it yourself

Serve the lesson output locally and compare it with the desktop build. Verify
that the canvas resizes and event handling works while the browser tab is
visible. For persistent data, restart the page and confirm that your storage
setup really saved it.

Read the current
[SDL3 Emscripten notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-emscripten.md)
and Emscripten documentation for the compiler options supported by your
installed SDK.
