---
layout: chapter
title: Build and package for Windows
overline: Desktop
lede: Cross-compile with MinGW-w64, use target-specific SDL3 metadata, and include the runtime files users need.
nav_label: Windows
nav_group: Desktop
nav_order: 6
permalink: /chapters/06-windows/
---

## The compiler must target Windows

When building on Linux for Windows, install a MinGW-w64 C compiler and the
matching Windows SDL3 development package. The compiler translates C into
Windows machine code; it does not turn a Linux executable into a Windows app
after the fact.

On Fedora, the package names commonly used for this setup are:

```sh
sudo dnf install mingw64-gcc mingw64-SDL3 wine
```

Check which target `pkg-config` command your toolchain provides. For the
x86-64 Fedora MinGW package it is typically
`x86_64-w64-mingw32-pkg-config`. It must describe the Windows SDL3 package,
not your Linux SDL3 installation.

Build the starter executable from its directory:

```sh
make -j8 \
    CC=x86_64-w64-mingw32-gcc \
    PKG_CONFIG=x86_64-w64-mingw32-pkg-config \
    PLATFORM=windows EXE=.exe
```

The result is `build/windows/hello-sdl3.exe`. The `PLATFORM` setting keeps
Windows object files separate from Linux ones.

## Include the runtime DLLs

SDL3 on Windows is commonly delivered as `SDL3.dll`. A target machine needs
that DLL beside the executable or in a directory on its DLL search path. Some
MinGW builds also need `libwinpthread-1.dll`.

Ask the target `pkg-config` installation where its SDL3 prefix is:

```sh
x86_64-w64-mingw32-pkg-config --variable=prefix sdl3
```

Find the SDL runtime DLL under that prefix, then copy it beside the `.exe`.
Include any other runtime DLL reported by your toolchain. Do not copy a Linux
SDL shared library or a DLL built for a different architecture.

An executable that starts on the developer's machine may still be missing a
DLL because the development environment already has it on `PATH`. Test a
folder containing only the files you intend to distribute.

## Test honestly

Wine can catch some startup and rendering problems during a Linux-hosted
development cycle. It does not replace a run on Windows: graphics drivers,
input methods, and DLL search behavior can differ.

Use GNU Make for the build, keep the `.exe` and required DLLs together, and
test a native Windows machine before calling the release ready. If you
cross-compile, keep SDL3 headers, libraries, compiler, and `pkg-config` metadata
from the same Windows target package.
