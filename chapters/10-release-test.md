---
layout: chapter
title: Test and package a release
overline: Finish
lede: Turn a successful local build into a package that works on the platform you intend to support.
nav_label: Test and release
nav_group: Finish
nav_order: 10
permalink: /chapters/10-release-test/
---

## Finish the workshop

Run the model test and final desktop build from the guide root.

```sh
make -C examples/workshop test
make -C examples/workshop run STAGE=05-layout
```

For each available target, record the SDK version, build command, package
location and what you actually tested. Click or tap the button, resize or
rotate, and restart the app to check persistence where configured.

| Check | Expected result |
| --- | --- |
| Input | One color change per click, tap or Space press |
| Layout | The button remains centered and clickable |
| Storage | Color survives a native app restart |
| Browser | Canvas works over HTTP; saves require extra persistence setup |

**Independent exercise** Add a fourth color to the model and every stage
that uses the model. Update the test and verify the wraparound. Build on a
second platform and record any differences.

The reference below provides a release checklist and common failure messages.

<details markdown="1">
<summary>Platform reference</summary>

## A build is only one kind of evidence

There are several separate questions:

1. Did the C files compile?
2. Did the linker find SDL3 for the intended target?
3. Does the executable or package contain the runtime pieces SDL3 needs?
4. Does the program launch and respond to input on the actual target?
5. Does the release survive resizing, rotation, suspension, and the file paths
   users will have?

A green compiler exit code answers only the first few questions.

## Record the version and the evidence

The runnable examples use SDL3 APIs available since SDL 3.2.0 and were built
locally against SDL 3.4.22. The desktop examples were built and smoke-tested
here; the Android, iOS, and browser recipes still need their target SDKs,
devices, and browsers to verify them. Keep those claims separate. If you use
an API newer than your baseline, check its `Since` version in the SDL
documentation and update every target deliberately.

Pin an exact SDL release or source revision for a release build. Android's SDL
Java activity and native `libSDL3.so` should use compatible revisions. Also
record the compiler, SDK/NDK version, architecture, and artifact tested.

## Keep a small test matrix

For every platform you claim to support, write down the machine and checks you
used. A useful first matrix is:

| Target | Build check | Run check |
| --- | --- | --- |
| Linux | Host compiler, SDL3 development package, GNU Make | Launch, resize, keyboard, mouse |
| macOS | Xcode compiler, SDL3 package, GNU Make (`gmake`) | Launch on a Retina display and check packaged app |
| Windows | MinGW-w64 target compiler and target SDL3 package | Run with required DLLs on native Windows |
| Android | NDK, SDK, chosen ABIs, app package | Install on a device; test touch, rotation, and text input |
| iOS | Xcode simulator and device SDKs | Check simulator; install a signed build on a device |
| Web | Emscripten compiler and SDL3 port | Serve over HTTPS/localhost; test browser input and reload |

Record what you did and what remains untested. An emulator, simulator, or Wine
is useful, but label those results clearly instead of reporting them as native
device testing.

Test in layers: pure application/model functions without SDL, rendering
behavior with known input and output, and then platform-specific startup,
events, lifecycle, and storage. A screenshot or successful compile alone
cannot verify all three. In the portable Make example,
`make -C examples/portable-make test-model` compiles and runs the color-cycle
model test without linking SDL or opening a window. Its
rules check that a color starts at the first entry, advances, and wraps back
to the beginning. This is a concrete first example of testing application
logic separately from platform code; the test source itself is not needed to
understand the idea.

## Make the build repeatable

- Put every generated object, dependency file, executable, and package under a
  build directory.
- Use separate build directories for operating system, architecture, and
  simulator/device variants.
- Keep third-party SDL3 runtime files with the package or document the runtime
  dependency precisely.
- Static linking does not remove operating-system frameworks, graphics drivers,
  or the target's C runtime requirements.
- Give every platform a clear `make` target that calls the correct SDK tools.
- Make `clean` remove only generated build output. Do not put signing keys,
  personal files, or source assets inside a folder that the clean target removes.
- Test a clean rebuild after changing compilers or platform flags.

## Troubleshoot from the first failure

| Symptom | First thing to check |
| --- | --- |
| `SDL3/SDL.h` not found | SDL3 development headers and the compiler's include flags |
| Undefined SDL3 symbols at link time | Linker flags, library order, target-specific SDL3 package |
| Program builds but SDL3 cannot load | Runtime library or DLL beside the app and matching architecture |
| Android package installs but closes | `adb logcat`, ABI match, manifest/activity setup, native library packaging |
| Browser page is blank | Serve over HTTP(S), inspect browser console and network requests, publish `.js` and `.wasm` with the HTML |
| App draws at the wrong size | Window points versus renderer pixels, resize events, display scale |
| Text appears twice or accents fail | Separate key events from committed and composing text events |

Change one cause at a time and rebuild the affected target. Avoid copying a
desktop build directory into a mobile or browser build; the object files are
not interchangeable.

## Capstone lab

Extend the starter into a tiny color-and-counter application:

1. Add a counter that changes when the user clicks or presses a key.
2. Keep the layout useful when the window is resized.
3. Save one user setting under `SDL_GetPrefPath()`.
4. Build it natively, then choose a second platform from this guide.
5. Record the compiler, Make target, runtime files, and device/browser checks
   you actually used.

You now have a repeatable path from a C source file to a platform-specific SDL3
application. Keep the shared code simple, let each platform's official SDK do
its part, and verify the experience where people will use it.

</details>
