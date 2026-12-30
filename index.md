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

## What you will learn

- Write a small SDL3 C program and understand its setup, event, render, and cleanup steps.
- Use GNU Make to compile, link, run, and clean a project without hard-coding SDL paths.
- Keep one application portable while producing separate builds for desktop, mobile, and web.
- Handle window resizing, high-density displays, keyboard and text input, files, and platform lifecycles.
- Package the SDL runtime and test the actual target instead of trusting a successful compile alone.

## The route

| Chapters | What you will do |
| --- | --- |
| 1-2 | Build a window, draw a shape, and learn the SDL event loop. |
| 3-4 | Read the Makefile and make application choices that survive different screens and input devices. |
| 5-6 | Build for Linux, macOS, and Windows. |
| 7-8 | Learn what changes for Android and iOS. |
| 9 | Compile to WebAssembly and run inside a browser. |
| 10 | Package, test, and troubleshoot a release. |

## Set up the first lab

You need a C compiler, GNU Make, `pkg-config` (sometimes named `pkgconf`), and
the SDL3 development package for your computer. The exact package name depends
on your operating system. Chapter 1 gives installation examples and a quick
check that the SDL3 headers and libraries are visible.

The starter project is under
[`examples/hello-sdl3/`](examples/hello-sdl3/). Each chapter builds on ideas
from that same small program, so you can run it, change it, and compare your
result with the explanations.

## A note about platform builds

“Cross-platform” does not mean that one binary runs everywhere. It means we
reuse the application logic and build a separate native program or package for
each target. A Windows `.exe`, an Android APK, an iOS app, and a browser
WebAssembly build all need different toolchains and packaging steps.

The guide keeps the C application and GNU Make at the center. Where a platform
needs its official SDK, Make will call that SDK's compiler or packaging tools.
The CMake build system is an advanced alternative you can research separately;
it is not used in these lessons.
