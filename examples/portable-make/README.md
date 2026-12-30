# Portable SDL3 Make example

This is the complete multi-file example for Chapters 3 and 4. One application
and one set of common compile/link rules are selected by small platform
fragments. The fragments currently cover Linux, macOS, MinGW-w64 Windows, and
Emscripten/WebAssembly.

```text
portable-make/
  Makefile
  mk/
    common.mk
    pkg-config-sdl.mk
    linux.mk
    macos.mk
    windows.mk
    web.mk
  src/
    main.c
    app.c
    app.h
    palette_model.c
    palette_model.h
  tests/
    test_palette_model.c
  build/                   generated files, never commit
    <platform>/<arch>/<config>/
    tests/test-palette-model
```

`Makefile` chooses a platform file. That file sets the compiler, SDL3 flags,
architecture, output suffix, and run command. `common.mk` then turns the same
source list into object files, dependency files, and the final program.

## Build on Linux

Install GNU Make, a C compiler, `pkg-config`, and SDL3 development files. From
this directory:

```sh
pkg-config --modversion sdl3
make -j8 info
make -j8
make -j8 run
```

The default selection is `PLATFORM=linux`, the host architecture reported by
`uname -m`, and `CONFIG=debug`. The executable is under
`build/linux/<arch>/debug/`. Use `make clean` with the same
platform/architecture/configuration values to remove that build and the host
model-test binary.

## Select another toolchain

On macOS, use GNU Make (often named `gmake`) and the host SDL3 package:

```sh
gmake -j8 PLATFORM=macos
gmake -j8 PLATFORM=macos run
```

Cross-compile Windows from Linux with a matching MinGW compiler and target
`pkg-config` installation:

```sh
make -j8 PLATFORM=windows \
  CC=x86_64-w64-mingw32-gcc \
  PKG_CONFIG=x86_64-w64-mingw32-pkg-config
make -j8 PLATFORM=windows \
  CC=x86_64-w64-mingw32-gcc \
  PKG_CONFIG=x86_64-w64-mingw32-pkg-config run
```

The `package` prerequisite stages `SDL3.dll` from the prefix reported by the
target `pkg-config`. If it is elsewhere, pass `SDL_DLL=/path/to/SDL3.dll`.
Compiler runtime DLLs are toolchain-specific; inspect the executable with
`x86_64-w64-mingw32-objdump -p` and stage any additional required DLLs beside
it. The `run` target uses Wine by default on non-Windows hosts.

On Windows, use the matching MSYS2 MinGW shell and pass its compiler and
`pkg-config` names if needed:

```sh
make -j8 PLATFORM=windows CC=gcc PKG_CONFIG=pkg-config RUNNER=
make -j8 PLATFORM=windows CC=gcc PKG_CONFIG=pkg-config RUNNER= run
```

The Windows fragment uses Wine as the default runner on non-Windows hosts. A
successful `.exe` build still needs SDL3 and any compiler runtime DLLs beside
it.

With Emscripten activated, build and serve the browser version:

```sh
make -j8 PLATFORM=web
make -j8 PLATFORM=web run
```

The `web` run target starts a local HTTP server on port 8000 by default. Open
`http://localhost:8000/portable-demo.html`; set `WEB_PORT` to choose another
port. `emcc --use-port=sdl3` replaces host `pkg-config` flags for this target.

## Inspect and extend

- Run `make test-model` to test the color-cycle model with the host C compiler;
  it does not open an SDL window or need SDL3 at link time.
- `make -n PLATFORM=windows ...` prints commands without running them.
- `make PLATFORM=linux info` prints the selected compiler and output paths.
- `make PLATFORM=linux CONFIG=release` uses a separate release output tree.
- `SOURCES` is a normal Make variable; add another `src/*.c` file and the
  wildcard, object, and dependency lists update together.
- `app.c` uses the SDL-free `palette_model.c` module; its small test checks the
  initial color, advancing, and wrapping back to the first color.
- `PKG_CONFIG` must describe the target SDL3 when cross-compiling. Never reuse
  host SDL3 flags for another operating system.
- Make does not track compiler flags or SDK versions. If those change while
  `PLATFORM`, `ARCH`, and `CONFIG` stay the same, clean that build or choose a
  different `BUILD_DIR`.

Android and iOS require more than a different C compiler: Android needs its
SDL Java/Gradle project, while iOS needs Xcode SDKs, an app bundle, and signing.
Keep the same `src/` files, but let Make invoke those SDK-owned project steps as
described in Chapters 7 and 8 instead of pretending a desktop link command
creates a mobile app.
