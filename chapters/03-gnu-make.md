---
layout: chapter
title: Make the build understandable
overline: Build skills
lede: Read the small GNU Make file, learn what each variable does, and keep generated files out of your source.
nav_label: GNU Make
nav_group: Build skills
nav_order: 3
permalink: /chapters/03-gnu-make/
---

## What Make does

GNU Make is a recipe runner. A **target** is something you want, such as an
executable. A **prerequisite** is something that target depends on, such as an
object file. A **recipe** is the command Make runs to produce it.

The example's `Makefile` has three useful targets:

- `all` builds the application and is the default.
- `run` builds the application if needed, then launches it.
- `clean` removes generated files from this example's build directory.

From the repository root, try the starter's targets:

```sh
make -C examples/hello-sdl3 -j8
make -C examples/hello-sdl3 run
make -C examples/hello-sdl3 clean
```

GNU Make requires a **tab** at the start of each recipe line. Spaces in place
of that tab cause a “missing separator” error.

## Find SDL3 without guessing paths

The Makefile asks `pkg-config` for SDL3's compiler and linker flags:

```make
PKG_CONFIG ?= pkg-config
SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3)
```

The development package installs a small metadata file that says where its
headers and libraries live. `pkg-config` reads it, so the Makefile does not
need paths such as `/usr/include` or `/usr/local/lib` written into it.

`CPPFLAGS` carries preprocessor and include options. `CFLAGS` carries C
compiler options. `LDFLAGS` carries linker options such as library search
paths. `LDLIBS` lists libraries such as SDL3. Keeping those roles separate
makes the recipe easier to adapt to another compiler.

If SDL3 is installed in a custom prefix, point `PKG_CONFIG_PATH` to the
directory containing its `sdl3.pc` file, or pass a platform-specific
`PKG_CONFIG` executable. Do not take compiler flags from the host's
`pkg-config` when cross-compiling: those flags may point at libraries for the
wrong operating system.

## Compile once, link once

The key build rules look like this:

```make
$(TARGET): $(OBJECT)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJECT): $(SOURCE)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@
```

`$@` means “the target being built.” `$<` means “the first prerequisite,” and
`$^` means “all prerequisites.” The compile command makes an object file;
the link command combines object files and libraries into the executable.

`-MMD -MP` asks the compiler to write a dependency file that lists included
headers. The Makefile includes that file on the next run, so changing a header
can rebuild the right object instead of leaving an old executable behind.
`-j8` lets Make build independent prerequisites in parallel.

## Keep each target's files separate

Make can reuse an existing object file when a variable such as `CC` changes.
It does not know that an object built for Linux is wrong for Windows. Put
outputs in separate directories:

```sh
make -C examples/portable-make -j8 PLATFORM=linux
make -C examples/portable-make -j8 PLATFORM=windows \
    CC=x86_64-w64-mingw32-gcc \
    PKG_CONFIG=x86_64-w64-mingw32-pkg-config
```

The small `examples/hello-sdl3/Makefile` uses `PLATFORM` only to name its output
folder; changing that variable does not select another compiler or SDL3
package. In the complete example above, `PLATFORM=windows` selects a Windows
build fragment, and the command supplies the matching cross-compiler and
target `pkg-config`. Keep each platform's compiler, flags, objects, and
executable in its own build directory. Never let two platforms write
different object formats into the same directory.

For a project with several files, make one object file per C source and include
all generated `.d` files. A pattern rule can share the compile recipe across
those objects. Keep packaging recipes in platform-specific Makefile fragments
while sharing the common C compilation rules.

## Study the complete multi-file example

The earlier fragments explain individual Make ideas. The full
[`examples/portable-make`]({{ site.source_repository }}/tree/{{ site.source_branch }}/examples/portable-make)
project puts them together: a top-level dispatcher, shared compile/link rules,
a shared SDL3 `pkg-config` fragment, and one small file for each supported
toolchain.
You can inspect its actual
[`Makefile`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/Makefile),
[`common.mk`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/mk/common.mk),
[`windows.mk`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/mk/windows.mk),
and [`web.mk`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/mk/web.mk).

```text
examples/portable-make/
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
```

Build and inspect the configuration from the repository root:

```sh
make -C examples/portable-make -j8 info
make -C examples/portable-make -j8
make -C examples/portable-make -j8 run
make -C examples/portable-make -n PLATFORM=web
```

`mk/common.mk` owns the source list, output paths, object rules, generated
header dependencies, and shared `all`, `run`, `info`, and `clean` targets.
`mk/linux.mk` and `mk/macos.mk` use the host SDL3 `pkg-config`; `mk/windows.mk`
selects a Windows compiler and target `pkg-config`; `mk/web.mk` uses `emcc` and
the SDL3 Emscripten port. All targets use the same `src/` files. The actual
commands and prerequisites are in the example README.
Android and iOS also share those C files, but their activity/app-bundle
projects and SDK packaging steps need their own Make wrappers, as Chapters 7
and 8 explain; a desktop link rule cannot create an APK or signed iOS app.

## Grow the Makefile in small steps

1. Add a new `.c` file and make sure it is compiled and linked.
2. Add a `debug` target or pass `CFLAGS="-O0 -g"` for a debug build.
3. Add an `install` or package target only after you know where the target
   platform expects the files.
4. Make `clean` remove only this project's generated build output. Keep source,
   keys, and user data out of that directory.

The guide uses GNU Make throughout. CMake is another build system that larger
projects may choose; treat it as an advanced alternative to research on its
own, not as a prerequisite for these lessons.

## Try it yourself

From the repository root, inspect the portable example's selected paths and
generated files:

```sh
make -C examples/portable-make info
make -C examples/portable-make -j8
find examples/portable-make/build -type f
```

Add a new `.c` file under `examples/portable-make/src/` and call a function
from it. The wildcard source list should compile it without changing
`mk/common.mk`; edit a header and confirm the dependency file causes the
affected object to rebuild. Then run the SDL-free model test:

```sh
make -C examples/portable-make test-model
```

It compiles only the palette model and its test with the host C compiler; it
does not open an SDL window. The test exercises
[`palette_model.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/src/palette_model.c)
against
[`test_palette_model.c`]({{ site.source_repository }}/blob/{{ site.source_branch }}/examples/portable-make/tests/test_palette_model.c).

Then try the lesson selector:

```sh
make -C examples/lessons list
make -C examples/lessons run LESSON=03-counter
```

`LESSON` changes the source and output name; generated objects stay under
`examples/lessons/build/<platform>/`. The `web` target uses `emcc` and
Emscripten's SDL3 port instead of host `pkg-config` flags:

```sh
make -C examples/lessons web LESSON=03-counter
```

Compile each target with the matching toolchain and keep its output separate.
Make does not notice that you changed compilers or flags if it can reuse the
same object file.
