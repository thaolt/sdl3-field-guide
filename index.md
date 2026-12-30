---
layout: chapter
title: Build SDL3 applications that travel
overline: Start here
lede: A beginner-first, hands-on course for building cross-platform applications in C with SDL3 and GNU Make.
nav_label: Welcome
nav_group: Start here
nav_order: 0
permalink: /
---

SDL3 gives a C program a common way to open windows, draw graphics, read input,
and reach platform features. The C code can stay mostly the same, but each
platform still has its own compiler, runtime, packaging rules, and small
surprises.

This handbook takes you through those parts one step at a time. It uses SDL3
and **GNU Make** throughout, with short explanations before each hands-on task.
You do not need a UI framework or a build-system background.

<p><a href="{{ '/chapters/01-first-window/' | relative_url }}">Start Chapter 1: Build your first window</a></p>

## Follow the Color Counter workshop

Build one small application across the chapters. Start with a window, add a
clickable color button, separate its rules, save the selected color and adapt
the button to the window size. Then build the same final sources for each
target you have access to.

| Stage | Command from the repository root |
| --- | --- |
| Window | `make -C examples/workshop run STAGE=01-window` |
| Button | `make -C examples/workshop run STAGE=02-button` |
| Model | `make -C examples/workshop run STAGE=03-model` |
| Save | `make -C examples/workshop run STAGE=04-save` |
| Layout | `make -C examples/workshop run STAGE=05-layout` |

Install SDL3 and the desktop tools in Chapter 1 before running these commands.
On macOS you may need `gmake`. On Windows, use the Chapter 6 form with
`PLATFORM=windows ARCH=x86_64 EXE=.exe CC=gcc`. Each chapter shows the key
idea first. The first two stages show their complete source inline; Chapter 4
links to the multi-file source for later stages. The final stage is the shared
source for the platform exercises. You can follow the desktop route first and
return to mobile later.

## The portability model

Keep your application state and rules in C. SDL3 connects that application to
windows, rendering, events, input, audio, and files. Each target still needs
its own compiler and package.

<div class="diagram">
  <div class="layer core">
    <strong>Application C code</strong>
    <span>state · layout · input · rules</span>
  </div>
  <div class="stem"></div>
  <div class="layer sdl">
    <strong>SDL3</strong>
    <span>windows · rendering · events · audio · files</span>
  </div>
  <div class="stem"></div>
  <div class="targets">
    <div>Linux<small>ELF executable</small></div>
    <div>Windows<small>executable + runtime DLLs</small></div>
    <div>macOS<small>.app bundle</small></div>
    <div>Android<small>APK / App Bundle</small></div>
    <div>iOS<small>signed app</small></div>
    <div>Web<small>HTML + JavaScript + Wasm</small></div>
  </div>
</div>

One source tree does not mean one binary. Keep platform startup and packaging
at the edges; don't scatter operating-system checks through every C file.

| Target | Build tools | What users receive | Check before shipping |
| --- | --- | --- | --- |
| Linux | GCC or Clang, GNU Make | ELF executable + SDL3 runtime | launch on a clean supported system |
| Windows | MinGW-w64, GNU Make | Windows executable + matching runtime DLLs | run on native Windows without developer tools |
| macOS | Apple Clang, GNU Make (`gmake`) | signed `.app` or disk image | inspect linked libraries and signing |
| Android | Android NDK, JDK, Gradle | APK / AAB (Android App Bundle) | install and test on a device |
| iOS | Xcode SDK, `xcrun`, GNU Make | simulator app or signed device app | distinguish simulator from device signing |
| Web | Emscripten SDK | HTML + JavaScript + WebAssembly | serve over HTTP(S) and test browser storage |

ELF stands for **Executable and Linkable Format**, the file format used by
Linux programs. A Windows DLL is a shared library loaded at runtime. An APK is
an Android install package; an AAB (Android App Bundle) is the publishing
package from which Google Play creates device-specific APKs.

## What you will learn

- Write a small SDL3 C program and understand its setup, event, render, and cleanup steps.
- Use GNU Make to compile, link, run, and clean a project without hard-coding SDL paths.
- Keep one application portable while producing separate builds for desktop, mobile, and web.
- Handle window resizing, high-density displays, keyboard and text input, files, and platform lifecycles.
- Package the SDL runtime and test the actual target instead of trusting a successful compile alone.

## The route

There are ten numbered chapters (01-10), plus this welcome page (00). The
navigation counts all eleven pages.

| Chapters | What you will do |
| --- | --- |
| 01-02 | Build a window, then learn events, rendering, and SDL's application callbacks. |
| 03-04 | Understand GNU Make and keep your C code portable across screens and input devices. |
| 05-08 | Build for Linux, macOS, Windows, Android, and iOS. |
| 09-10 | Run in a browser, then test and package a release. |

The Color Counter workshop follows one application through five stages. The separate
`examples/lessons/` programs offer additional movement and text-input practice.

## Run examples from one local checkout

A single local copy contains the runnable starter, lessons, and Make examples.
Clone it once, then run the example Make commands from the checkout root.
Each chapter calls out when a platform SDK command needs a different directory:

```sh
git clone https://github.com/thaolt/sdl3-field-guide.git
cd sdl3-field-guide
```

If you prefer not to use Git, use the repository link below and choose
**Download ZIP**, then run commands from the extracted folder.
You do not need to browse the repository while following the lessons. If you
want to explore the full source tree later, the
[complete source repository]({{ site.source_repository }}) is available as an
optional reference.

## Set up the first lab

You need a C compiler, GNU Make, `pkg-config` (sometimes named `pkgconf`), and
the SDL3 development package for your computer. The exact package name depends
on your operating system. Chapter 1 gives installation examples and a quick
check that the SDL3 headers and libraries are visible. The local checkout
includes the starter at `examples/hello-sdl3/` and the multi-file Make lesson
at `examples/portable-make/`.

## A note about platform builds

“Cross-platform” does not mean that one binary runs everywhere. It means we
reuse the application logic and build a separate native program or package for
each target. A Windows `.exe`, an Android APK, an iOS app, and a browser
WebAssembly build all need different toolchains and packaging steps.

The guide keeps the C application and GNU Make at the center. Where a platform
needs its official SDK, Make will call that SDK's compiler or packaging tools.


## Version and testing note

The examples use SDL3 APIs available since SDL 3.2.0 and were built locally
against SDL 3.4.22. Desktop execution is tested here; mobile and browser
chapters describe target-specific recipes that still need testing with your
own SDK, device, and browser. Treat each platform's test table as a record of
what you actually ran, not a promise that every recipe works on every machine.

## License and reuse

The handbook's original prose, tables, and diagrams are available under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The original C
examples, Makefiles, and code snippets use the
[MIT License](https://opensource.org/license/mit). For text, credit **SDL3
Field Guide by thaolt**, link to this guide and the license, and note changes.
Third-party tools, dependencies, and materials retain their own licenses.
