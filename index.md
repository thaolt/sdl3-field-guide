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

The five progressive programs in the
[repository's lessons directory]({{ site.source_repository }}/tree/{{ site.source_branch }}/examples/lessons)
add movement, a clickable counter, saving, and text input. Open that GitHub
directory to read its README and browse the complete source.

## Set up the first lab

You need a C compiler, GNU Make, `pkg-config` (sometimes named `pkgconf`), and
the SDL3 development package for your computer. The exact package name depends
on your operating system. Chapter 1 gives installation examples and a quick
check that the SDL3 headers and libraries are visible.

The starter project is in the
[repository's hello-sdl3 directory]({{ site.source_repository }}/tree/{{ site.source_branch }}/examples/hello-sdl3).
Each chapter builds on ideas from that small program, so you can run it,
change it, and compare your result with the explanations. For a complete
multi-file GNU Make layout with shared rules and platform fragments, browse
the [portable-make example in the repository]({{ site.source_repository }}/tree/{{ site.source_branch }}/examples/portable-make).

## A note about platform builds

“Cross-platform” does not mean that one binary runs everywhere. It means we
reuse the application logic and build a separate native program or package for
each target. A Windows `.exe`, an Android APK, an iOS app, and a browser
WebAssembly build all need different toolchains and packaging steps.

The guide keeps the C application and GNU Make at the center. Where a platform
needs its official SDK, Make will call that SDK's compiler or packaging tools.
The CMake build system is an advanced alternative you can research separately;
it is not used in these lessons.

## Version and testing note

The examples use SDL3 APIs available since SDL 3.2.0 and were built locally
against SDL 3.4.22. Desktop execution is tested here; mobile and browser
chapters describe target-specific recipes that still need testing with your
own SDK, device, and browser. Treat each platform's test table as a record of
what you actually ran, not a promise that every recipe works on every machine.
