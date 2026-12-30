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

Try the targets from `examples/hello-sdl3/`:

```sh
make -j8
make run
make clean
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
make -j8 PLATFORM=linux
make -j8 PLATFORM=windows
```

The starter writes to `build/<platform>/`. Larger projects should keep the
compiler, flags, objects, and executable for each platform in its own build
directory. Never let two platforms write different object formats into the
same directory.

For a project with several files, add one object rule per C source and include
all generated `.d` files. Keep recipes for packaging in platform-specific
Makefile fragments, while sharing the common C compilation rules.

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

Open `examples/hello-sdl3/Makefile`. Change the default build directory, rebuild,
then inspect it with `find build -type f`. Add a second source file and update
the build rules so editing either source causes the executable to relink.
