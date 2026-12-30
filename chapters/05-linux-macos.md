---
layout: chapter
title: Build for Linux and macOS
overline: Desktop
lede: Use the host compiler and SDL3 package on desktop, and learn the differences between the two Unix-like systems.
nav_label: Linux and macOS
nav_group: Desktop
nav_order: 5
permalink: /chapters/05-linux-macos/
---

## Build Color Counter

After Chapter 4, use the final workshop stage on Linux or macOS.

```sh
make -C examples/workshop run STAGE=05-layout
```

Use `gmake` on macOS if needed. Click the button, resize the window and
restart the app. The selected color should be restored. The executable is
under
`examples/workshop/build/<platform>/<toolchain>/<architecture>/debug/05-layout/`.
The platform is detected from the host by default. On Linux, use `ldd` on the
executable to inspect runtime dependencies. On macOS, use `otool -L`.

**Try it** Launch from a different working directory using the executable's
absolute path. The saved setting should still be found. The reference below
covers packaging and the separate portable-make example.

## Platform reference

### Linux: compile against the installed SDL3 package

Install GNU Make, a C compiler, `pkg-config`, and the SDL3 development files.
On Fedora:

```sh
sudo dnf install gcc make pkgconf-pkg-config SDL3-devel
pkg-config --modversion sdl3
make -C examples/hello-sdl3 -j8 PLATFORM=linux
make -C examples/hello-sdl3 -j8 run PLATFORM=linux
```

Other Linux distributions use different package names. Use the development
package for the same architecture and system you are building for. If the
version shipped by the distribution is too old, build or install a newer SDL3
development package, then make sure `pkg-config` finds that copy.

The compile step needs headers; the final executable also needs the SDL3
runtime shared library at run time. A successful link does not prove that the
runtime library is installed or discoverable. Linux distribution packages
usually manage that dependency for users; if you ship a bundle, choose and
test an explicit library layout and launch path. Inspect the executable's
runtime dependencies before packaging:

```sh
ldd examples/hello-sdl3/build/linux/hello-sdl3
readelf -d examples/hello-sdl3/build/linux/hello-sdl3
```

The `PLATFORM=linux` setting keeps these objects under
`examples/hello-sdl3/build/linux/` instead of the starter's default
`build/native/`. It labels the output directory; the host compiler and
`pkg-config` still provide the actual Linux toolchain.

Build on the oldest Linux release you intend to support, because newer
releases may use system libraries that older releases do not have. Test the
staged package on a clean machine that does not already have your development
libraries installed.

### macOS: use GNU Make by its installed name

Install Xcode Command Line Tools for the compiler and linker, then install SDL3
and `pkg-config`:

```sh
xcode-select --install
brew install sdl3 pkgconf make
```

Apple supplies a `make` command that is not GNU Make. Homebrew GNU Make is
usually called `gmake` to avoid replacing the system command:

```sh
gmake -C examples/hello-sdl3 -j8 PLATFORM=macos
gmake -C examples/hello-sdl3 -j8 run PLATFORM=macos
```

The multi-platform Make example keeps the host-specific choices in small
fragments. These excerpts select the host compiler and ask the same shared
SDL3 `pkg-config` rules for flags:

```make
# mk/linux.mk
CC ?= cc
PKG_CONFIG ?= pkg-config
ARCH ?= $(shell uname -m)
include mk/pkg-config-sdl.mk

# mk/macos.mk
ifeq ($(origin CC),default)
CC := clang
endif
PKG_CONFIG ?= pkg-config
ARCH ?= $(shell uname -m)
include mk/pkg-config-sdl.mk
```

On macOS, the `ifeq` block chooses Apple Clang only when the user did not
provide another compiler on the command line. The common rules still build the
same application sources.

The same C source can build on Linux and macOS, but SDL3 may be installed as a
framework or library in a different prefix. Let `pkg-config` provide the
compile and link flags instead of hard-coding Homebrew's current directory.
The `PLATFORM=macos` setting keeps these objects under
`examples/hello-sdl3/build/macos/`, separate from the Linux build. Check the
output architecture and linked libraries with:

```sh
file examples/hello-sdl3/build/macos/hello-sdl3
otool -L examples/hello-sdl3/build/macos/hello-sdl3
```

For distribution, place the executable under
`Demo.app/Contents/MacOS/`, include an `Info.plist`, and put required
resources/frameworks inside the bundle. A **universal** app contains code for
both Intel (`x86_64`) and Apple Silicon (`arm64`); each bundled library must
include the same architectures. Sign nested libraries before the app.
**Notarization** is Apple's automated security check for downloadable Mac
apps; it helps Gatekeeper accept the app on another person's computer.

### Package and test on the actual desktop

For a local learning app, running the executable is enough. A release may need
an app bundle, icons, metadata, signing, or notarization. Those steps are
separate from compiling the C file and should be represented by explicit GNU
Make targets that call the platform's tools.

When a desktop build fails:

- If `SDL3/SDL.h` is missing, the development headers or include flags are missing.
- If the linker cannot find SDL3, inspect `pkg-config --libs sdl3`.
- If the program builds but cannot start, inspect the runtime library search
  path and the error printed by SDL.
- If it opens on your machine but not another, test a clean computer or a
  virtual machine that does not already have your development packages.

Try resizing on both operating systems and, on macOS, check the result on a
Retina display. A build on one desktop is not proof that the other desktop's
runtime and packaging are correct.
