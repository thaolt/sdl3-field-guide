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

## A complete starter Makefile

This compact Makefile builds the one-file starter from its project directory.
The same rules are in the local `examples/hello-sdl3/Makefile`:

```make
APP := hello-sdl3
PLATFORM ?= native
BUILD_DIR ?= build/$(PLATFORM)
EXE ?=
CC ?= cc
PKG_CONFIG ?= pkg-config

SDL_CFLAGS := $(shell $(PKG_CONFIG) --cflags sdl3)
SDL_LIBS := $(shell $(PKG_CONFIG) --libs sdl3)
CPPFLAGS += $(SDL_CFLAGS)
CFLAGS ?= -O2 -g
CFLAGS += -std=c17 -Wall -Wextra -Wpedantic
LDLIBS += $(SDL_LIBS)

SOURCE := src/main.c
OBJECT := $(BUILD_DIR)/main.o
TARGET := $(BUILD_DIR)/$(APP)$(EXE)

.DEFAULT_GOAL := all
.PHONY: all run clean
all: $(TARGET)

$(TARGET): $(OBJECT)
	@mkdir -p $(@D)
	$(CC) $(LDFLAGS) $^ $(LDLIBS) -o $@

$(OBJECT): $(SOURCE)
	@mkdir -p $(@D)
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

-include $(OBJECT:.o=.d)

run: $(TARGET)
	$(TARGET)

clean:
	$(RM) -r $(BUILD_DIR)
```

`pkg-config` reads SDL3's installed metadata, so paths do not need to be
hard-coded. `CPPFLAGS` carries include options, `CFLAGS` carries C compiler
options, and `LDLIBS` lists libraries. `$@` means “the target being built,”
`$<` is the first prerequisite, and `$^` is the full prerequisite list.
`-MMD -MP` writes a small dependency file so a changed header rebuilds the
affected object. The tab at the start of each recipe line is required.

If SDL3 is installed in a custom prefix, point `PKG_CONFIG_PATH` to the
directory containing `sdl3.pc`, or pass a target-specific `PKG_CONFIG`
executable. Do not use host SDL3 flags when cross-compiling.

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

## Put the pieces together

```text
examples/portable-make/
  Makefile            choose a platform
  mk/                 shared rules and platform settings
  src/*.c             application source
  build/<platform>/<arch>/<configuration>/
```

The top-level file selects a toolchain fragment, then loads shared rules:

```make
PLATFORM ?= linux
APP := portable-demo
CONFIG ?= debug
include mk/$(PLATFORM).mk
include mk/common.mk
```

The shared rules keep outputs apart and turn every C file into its own object:

```make
BUILD_DIR ?= build/$(PLATFORM)/$(ARCH)/$(CONFIG)
SOURCES ?= $(wildcard src/*.c)
OBJECTS := $(patsubst src/%.c,$(BUILD_DIR)/obj/%.o,$(SOURCES))
```

For example, `linux.mk` provides the host compiler and SDL3 flags, while
`windows.mk` provides the Windows compiler and matching SDL3 metadata. The C
sources stay the same; the selected toolchain and output folder change.

Run the working example from the checkout root:

```sh
make -C examples/portable-make -j8 info
make -C examples/portable-make -j8 run
make -C examples/portable-make -n PLATFORM=web
```

`-n` prints the Web build commands without running them. Android and iOS also
reuse the C application, but their activity/app projects and SDK packaging
steps need separate Make wrappers; a desktop link rule cannot create an APK
or a signed iOS app.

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

From the checkout root, compare the debug and release output directories:

```sh
make -C examples/portable-make info
make -C examples/portable-make -j8 CONFIG=release
find examples/portable-make/build -type f
```

The `CONFIG=release` value creates a different output path, so Make cannot
reuse debug objects accidentally.
