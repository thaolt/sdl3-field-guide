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

## Run Color Counter in a browser

Install and activate an Emscripten SDK with the SDL3 port. From the guide
root, run

```sh
make -C examples/workshop web
python3 -m http.server 8000 --directory examples/workshop/build/web
```

Open [http://localhost:8000/color-counter.html](http://localhost:8000/color-counter.html).
Click the button and resize the browser. Keep the HTML, JavaScript and Wasm
files together when publishing. The workshop web target does not configure
persistent browser storage, so a reload can reset the color. See the
reference below for persistence options. The browser build needs verification
with an activated SDK.

<details markdown="1">
<summary>Platform reference</summary>

## What the browser build contains

WebAssembly (often shortened to Wasm) is a compact program format that modern
browsers can run. Emscripten provides the compiler and connects SDL3 to browser
services such as a canvas, audio, and input.

Install and activate the
[Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).
Then use `emcc`, not the host `cc`, and enable Emscripten's SDL3 port. The
lesson Makefile builds a callback-based example this way:

```sh
git clone https://github.com/emscripten-core/emsdk.git "$HOME/emsdk"
cd "$HOME/emsdk"
./emsdk install latest
./emsdk activate latest
source "$HOME/emsdk/emsdk_env.sh"
# Replace this example path with the directory containing your guide checkout.
cd /path/to/tl-sdl3-field-guide
make -C examples/lessons web LESSON=03-counter
```

The lesson's Makefile keeps the browser target small. `SOURCE` and `LESSON`
are selected by the lesson name; this rule changes the compiler, SDL3 port,
and output format for the Web build:

```make
EMCC ?= emcc
WEB_DIR ?= build/web
WEB_TARGET := $(WEB_DIR)/$(LESSON).html

$(WEB_TARGET): $(SOURCE)
	@mkdir -p $(@D)
	$(EMCC) $(CFLAGS) --use-port=sdl3 \
	    -sALLOW_MEMORY_GROWTH $< -o $@

.PHONY: web
web: $(WEB_TARGET)
```

`latest` is convenient while learning; pin a specific Emscripten release when
you need repeatable release builds.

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

From the repository root, start a simple local web server that serves the
generated output directory:

```sh
python3 -m http.server 8000 --directory examples/lessons/build/web
```

Open `http://localhost:8000/03-counter.html`. Keep the HTML, JavaScript, Wasm,
and any preloaded assets from the same build together. For a project with an
Emscripten SDK active, `emrun` can also serve the page and open a browser.
GitHub Pages serves files that are actually included in its published source.
This handbook excludes generated `build/` directories, so this command does
not publish the lesson to the handbook site. To host your own browser app,
deploy the generated HTML, JavaScript, and Wasm files as a separate static
site.

## Browser-specific details

- **Canvas sizing:** The canvas is the browser's window. Create it with the
  rendering context your app expects, and test resizing at both 100% and
  fractional browser zoom (for example 125%). CSS pixels and drawable pixels
  are not always the same.
- **One window:** A browser page normally gives the app one canvas. Do not
  make a second window required for completing a task.
- **Storage:** Emscripten's default in-memory file system keeps data only until
  the browser tab closes. Making saves survive a reload needs extra setup;
  the `04-save` lesson does not configure browser persistence. See the
  optional advanced section below before adding it to your app.
- **Input and clipboard:** Browser permission prompts, clipboard access, file
  pickers, and text input methods follow browser rules. Some operations must
  begin from a user gesture and complete asynchronously.
- **Testing:** Try keyboard, touch, resize, a real text input method, browser
  reload, and the developer console. A desktop browser at one zoom level is
  not enough coverage.

## Optional advanced topic: persistent browser saves

Skip this section for the first browser build. Emscripten's in-memory file
system keeps files in RAM; **IDBFS** is a filesystem backed by the browser's
IndexedDB database, so its files can survive a reload. SDL's
`SDL_GetPrefPath()` must point inside the mounted persistent directory.

There are two approaches; use one, not both:

1. **SDL automount:** When building SDL itself for Emscripten, set its
   `SDL_EMSCRIPTEN_PERSISTENT_PATH` build option (for example, `/storage`) and
   link `-lidbfs.js`. This option configures SDL; it does not replace GNU Make
   for building your app. SDL waits for saved files before starting the app.
   The standard `emcc --use-port=sdl3` lesson does not configure this custom
   SDL build.
2. **JavaScript mount:** Add a `--pre-js` file to the app build. `preRun` is
   JavaScript that Emscripten executes before calling the C app. The run
   dependency keeps startup paused until the first sync finishes:

   ```js
   Module.preRun = Module.preRun || [];
   Module.preRun.push(() => {
     const root = "/libsdl"; // Must match SDL_GetPrefPath's root for this build.
     FS.mkdirTree(root);
     FS.mount(IDBFS, { autoPersist: true }, root);
     addRunDependency("field-guide-storage");
     FS.syncfs(true, (error) => {
       if (error) console.error("Could not load saved files", error);
       removeRunDependency("field-guide-storage");
     });
   });
   ```

   Pass the file with `--pre-js path/to/storage.js` and link with
   `-lidbfs.js`. With `autoPersist: true`, Emscripten syncs file changes to
   IndexedDB. This JavaScript setup is not included in the lesson Makefile;
   add it only after verifying the exact path returned by `SDL_GetPrefPath()`.
   Show an error or offer a retry if loading saved data fails, and offer an
   export for data users cannot afford to lose.

The official
[SDL3 Emscripten notes](https://wiki.libsdl.org/SDL3/README-emscripten) explain
the SDL-side automount option and its requirements.

## Try it yourself

Serve the lesson output locally and compare it with the desktop build. Verify
that the canvas resizes and event handling works while the browser tab is
visible. For persistent data, restart the page and confirm that your storage
setup really saved it.

Read the current
[SDL3 Emscripten notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-emscripten.md)
and Emscripten documentation for the compiler options supported by your
installed SDK.

</details>
