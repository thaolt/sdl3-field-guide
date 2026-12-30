# Hello SDL3

This is the runnable companion to Chapters 1-4 of the SDL3 Field Guide. It
creates a resizable window and a colored panel. Click the window or press
Space to cycle the panel color; press Escape or close the window to quit.

From this directory, with SDL3 development files and GNU Make installed:

```sh
pkg-config --modversion sdl3
make -j8
make run
```

The executable and generated object/dependency files are kept under
`build/native/`. `make clean` removes that generated directory.

To cross-compile a Windows executable from Fedora with the matching MinGW-w64
SDL3 package installed:

```sh
make -j8 \
    CC=x86_64-w64-mingw32-gcc \
    PKG_CONFIG=x86_64-w64-mingw32-pkg-config \
    PLATFORM=windows EXE=.exe
```

That builds the `.exe`; it does not package Windows runtime DLLs or replace
testing on a Windows computer. See Chapter 6 for those steps.
