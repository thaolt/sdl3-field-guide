---
layout: chapter
title: Build and package for Windows
overline: Desktop
lede: Build natively in MSYS2 or cross-compile from Fedora Linux with MinGW-w64; use matching SDL3 metadata and package the required DLLs.
nav_label: Windows
nav_group: Desktop
nav_order: 6
permalink: /chapters/06-windows/
---

## Build Color Counter on Windows

In the MSYS2 UCRT64 terminal, install the matching packages listed below, then
enter the guide checkout. Use GNU Make from that terminal.

```sh
pacman -S --needed make mingw-w64-ucrt-x86_64-gcc \
    mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-SDL3
pkg-config --modversion sdl3
make -C examples/workshop run STAGE=05-layout PLATFORM=windows \
    ARCH=x86_64 CONFIG=debug EXE=.exe CC=gcc
cp /ucrt64/bin/SDL3.dll \
    examples/workshop/build/windows/gcc/x86_64/debug/05-layout/
```

The `PLATFORM` value separates this output from Linux and macOS; `CC` and
`pkg-config` still select the actual compiler and SDL3 package. The copy
command stages SDL3 beside the executable for a standalone test. Inspect
other runtime dependencies before distributing it. The native Windows route
below also explains the separate cross-compilation example.

## Platform reference

This page shows two separate host setups: MSYS2 on Windows uses `pacman`;
cross-compiling from Fedora Linux uses `dnf`. Choose the instructions for the
computer that will run Make; do not mix the package commands.

### Build on Windows with MSYS2

This path is for a Windows computer. Open the **UCRT64** terminal installed by
MSYS2, then use MSYS2's `pacman` package manager to install a matching
compiler, GNU Make, `pkg-config`, and SDL3 development package. Run this
command inside that terminal, not PowerShell or Command Prompt:

```sh
pacman -S --needed make mingw-w64-ucrt-x86_64-gcc \
    mingw-w64-ucrt-x86_64-pkgconf mingw-w64-ucrt-x86_64-SDL3
pkg-config --modversion sdl3
make -C examples/hello-sdl3 -j8 PLATFORM=windows EXE=.exe
make -C examples/hello-sdl3 -j8 run PLATFORM=windows EXE=.exe
```

Keep the compiler, headers, libraries, and DLLs in the same MSYS2 environment.
Do not mix UCRT64 files with MINGW64 or MSVC libraries.

### Cross-compile from Fedora Linux

This separate path is for a Fedora Linux computer that will produce a Windows
executable. The compiler must target Windows; it does not turn a Linux
executable into a Windows app after the fact. Package managers belong to the
host system, so use Fedora's `dnf` here rather than MSYS2's `pacman`:

```sh
sudo dnf install mingw64-gcc mingw64-SDL3 wine
```

Check which target `pkg-config` command your toolchain provides. For the
x86-64 Fedora MinGW package it is typically
`x86_64-w64-mingw32-pkg-config`. It must describe the Windows SDL3 package,
not your Linux SDL3 installation.

The multi-file example keeps the Windows compiler and package settings in a
Makefile fragment:

```make
# mk/windows.mk
ifeq ($(origin CC),default)
CC := x86_64-w64-mingw32-gcc
endif
PKG_CONFIG ?= x86_64-w64-mingw32-pkg-config
ARCH ?= x86_64
EXE := .exe

SDL_PREFIX := $(shell $(PKG_CONFIG) --variable=prefix sdl3)
SDL_DLL ?= $(SDL_PREFIX)/bin/SDL3.dll
PACKAGE_COMMAND = cp "$(SDL_DLL)" "$(BUILD_DIR)/"
```

The shared Make rules use these variables to build a Windows executable and
copy `SDL3.dll` beside it. From the repository root, build and stage the sample:

```sh
make -C examples/portable-make -j8 PLATFORM=windows package
```

The result is `examples/portable-make/build/windows/x86_64/debug/portable-demo.exe`
with `SDL3.dll` in the same directory. The platform and architecture settings
keep Windows object files separate from Linux ones.

### Include the runtime DLLs

SDL3 on Windows is commonly delivered as `SDL3.dll`. A target machine needs
that DLL beside the executable or in a directory on its DLL search path. Some
MinGW builds also need compiler runtime DLLs.

If you need to locate or manually stage the SDL runtime, ask target
`pkg-config` where its SDL3 prefix is:

```sh
x86_64-w64-mingw32-pkg-config --variable=prefix sdl3
```

Find the SDL runtime DLL under that prefix, then copy it beside the `.exe`.
Include any other runtime DLL reported by your toolchain. Do not copy a Linux
SDL shared library or a DLL built for a different architecture.

Inspect the executable's imports to see what it expects at startup:

```sh
x86_64-w64-mingw32-objdump -p \
    examples/portable-make/build/windows/x86_64/debug/portable-demo.exe \
    | grep "DLL Name"
```

An executable that starts on the developer's machine may still be missing a
DLL because the development environment already has it on `PATH`. Test a
folder containing only the files you intend to distribute.

### Test honestly

Wine can catch some startup and rendering problems during a Linux-hosted
development cycle. It does not replace a run on Windows: graphics drivers,
input methods, and DLL search behavior can differ.

Use GNU Make for the build, keep the `.exe` and required DLLs together, and
test a native Windows machine before calling the release ready. If you
cross-compile, keep SDL3 headers, libraries, compiler, and `pkg-config` metadata
from the same Windows target package.
