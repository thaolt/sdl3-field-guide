---
layout: chapter
title: Take the application to Android
overline: Mobile
lede: Reuse the C application while letting the Android SDK and NDK build and package a real app.
nav_label: Android
nav_group: Mobile
nav_order: 7
permalink: /chapters/07-android/
---

## Build the workshop APK

Use a desktop host with Python 3, JDK 17, Android SDK platform 35,
NDK 28.2.13676358 and the Android build tools. Configure `ANDROID_HOME` and
accept the SDK licenses. Install Gradle's required dependencies with network
access. The workshop uses the SDL 3.4.22 Android template.

Get the matching SDL source in a separate directory.

```sh
git clone --depth 1 --branch release-3.4.22 https://github.com/libsdl-org/SDL.git ../SDL-3.4.22
make -C examples/workshop android-package SDL_SOURCE="$(pwd)/../SDL-3.4.22"
```

The Make target generates a disposable project under
`examples/workshop/build/android-generated/org.example.colorcounter/` and
runs its Gradle wrapper. The generated project uses the final stage's C
sources. Its debug APK is under `app/build/outputs/apk/debug/`. Regenerating
replaces the generated directory, so keep edits in the workshop sources.

Connect a device with USB debugging enabled, authorize it and run
`adb devices`. To install the app, run

```sh
make -C examples/workshop android-install SDL_SOURCE="$(pwd)/../SDL-3.4.22"
```

Open Color Counter, tap the button, rotate the device and reopen the app.
The color should be retained. The template defaults to arm64-v8a. For an
x86_64 emulator, change the ABI filter in the template-derived project
configuration in the preparation script before generating, or edit and
build the generated project directly. Use `adb logcat -s SDL AndroidRuntime`
if it closes.

The project generation was checked on Linux. An Android SDK build and device
run still need verification on your machine. The reference below explains
the pieces of the package.

<details markdown="1">
<summary>Platform reference</summary>

## Android is an app package, not a desktop executable

Android uses a native C library for the application code, but users install an
APK (the installable app package) or an AAB (Android App Bundle, the package
usually uploaded to Google Play) rather than launching that library directly.
The package also needs Android app metadata, an **activity** (an Android screen
that starts SDL), and the SDL3 runtime libraries for each CPU architecture you
support.

Install a Java Development Kit (JDK), the Android Software Development Kit
(SDK), the Android Native Development Kit (NDK), GNU Make, and the
platform/build tools required by your selected SDL3 version. The NDK contains
the C compiler for Android; Gradle is the Android project's build and
packaging tool. Make should orchestrate these tools; it should not compile
Android code with the host's ordinary `gcc`.

An APK contains more than the C executable. A typical package has an Android
manifest, SDL's Java activity, and matching native libraries for each ABI. An
**ABI** (Application Binary Interface) is the compatibility contract between
compiled code and a CPU/platform; `arm64-v8a` and `x86_64` are two Android ABI
names:

```text
app.apk
  AndroidManifest.xml
  classes.dex                 SDL activity and app Java glue
  lib/arm64-v8a/libSDL3.so
  lib/arm64-v8a/libmain.so
  lib/x86_64/libSDL3.so       optional emulator ABI
  lib/x86_64/libmain.so
  assets/                     read-only app resources
```

The activity and **JNI** (Java Native Interface) glue connect Android's Java
activity to native C code. The glue and SDL native library must come from
compatible SDL3 revisions. Start from SDL's current Android project rather
than writing a custom activity and JNI bridge from scratch.

## Build in separate steps

A maintainable Make-based Android build has targets with clear jobs. These
names are examples only; the repository's `examples/portable-make/` does not
define Android targets or contain an Android project:

```text
make android-package  # build the APK using the Android project
make android-install  # install it on a connected device
```

For a real starting point, copy `android-project/` from the same SDL3 source
release you use, then follow the official SDL Android notes to put your C
sources in its `app/jni/src/` project and configure the matching SDL source or
Android archive. The template's `Android.mk` lists the C files that become the
`main` shared library. In the existing `Android.mk`, the source-list part
looks like this; these names are relative to `app/jni/src/Android.mk`:

```make
LOCAL_MODULE := main
LOCAL_SRC_FILES := \
    main.c \
    app.c \
    palette_model.c
```

The Gradle project packages that shared library with SDL and the Java
activity. A successful `assembleDebug` normally writes
`app/build/outputs/apk/debug/app-debug.apk` under the project.

For example, after preparing `platform/android-project/`, add a wrapper like
this to your own top-level Makefile:

```make
ANDROID_PROJECT ?= platform/android-project

.PHONY: android-package android-install
android-package:
	cd "$(ANDROID_PROJECT)" && ./gradlew assembleDebug

android-install:
	cd "$(ANDROID_PROJECT)" && ./gradlew installDebug
```

The supplied Gradle project calls its configured NDK build as part of
`assembleDebug`. Its `gradlew` script is a project wrapper that selects the
Gradle version expected by that project. These recipes become usable only
after you create and configure the Android project; they are not targets in
the handbook example. Keep one documented build path so the native libraries
and Java glue do not silently use different SDL versions.

Choose the Android ABIs you intend to support, such as `arm64-v8a` and
`x86_64`. The app's native library and `libSDL3.so` must be built for the same
ABI and packaged together. A library for one ABI cannot be loaded by a device
using another.

With an `ndk-build` project, `Android.mk` describes native modules and
`Application.mk` selects the ABI list and minimum Android API. GNU Make can
invoke `ndk-build` for those libraries, then invoke the SDL Android host
project's Gradle wrapper to assemble the APK. Keep one documented path so the
native libraries and Java glue do not silently use different SDL versions.

After building, connect a device with USB or wireless debugging enabled.
`adb` (Android Debug Bridge) is the command-line tool that talks to the device:

```sh
adb devices
adb install -r path/to/your-debug.apk
adb shell monkey -p com.example.app 1
adb logcat -s SDL AndroidRuntime
```

Replace `com.example.app` with your application's actual package identifier.

If more than one device is listed, select the intended one with `adb -s
DEVICE_ID ...` or the corresponding Make variable. Use `adb logcat` to inspect
startup failures and SDL log output.

## Design for the phone

- Handle touch as a first-class input. Small buttons that work with a mouse
  can be difficult to tap.
- Check the drawable size and display density after rotation or window changes.
- Let Android show its on-screen keyboard for text fields, and use SDL text
  events instead of trying to derive text from key presses.
- Save important state before the app is suspended or closed. Mobile apps can
  lose the foreground without receiving a desktop-style quit gesture.
- Ask for permissions only when the app needs the protected feature, and
  explain why before requesting them.
- Use the app's private data directory for private files rather than assuming
  the process can write to an arbitrary shared path.
- Verify every packaged ABI and the current Android **memory page-size**
  requirements for native libraries before release. This is about how the
  operating system maps memory, not the phone's screen size. Request runtime
  permissions only when a feature needs them; do not copy broad permissions
  from a template.

## Verify a package, not just a compile

Run the APK on at least one real device if possible. Check touch, rotation,
keyboard composition, app pause/resume, and the ABI used by the device. An
emulator is useful, but it may not behave like a phone's GPU or input method.
Try both an ARM64 device and an x86_64 emulator when you ship both ABIs. Test
the real on-screen keyboard and at least one non-English input method; a
simulator's hardware keyboard does not test IME composition.

See the official
[SDL Android build notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-android.md)
for the current SDL3 project template and SDK requirements.

</details>
