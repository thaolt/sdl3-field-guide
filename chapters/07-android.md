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

## Android is an app package, not a desktop executable

Android uses a native C library for the application code, but users install an
APK or an app bundle rather than launching that library directly. The package
also needs Android app metadata, an activity that starts SDL, and the SDL3
runtime libraries for each CPU architecture you support.

Install a JDK, Android SDK, Android NDK, GNU Make, and the platform/build tools
required by your selected SDL3 version. Make should orchestrate these tools;
it should not compile Android code with the host's ordinary `gcc`.

## Build in separate steps

A maintainable Make-based Android build has targets with clear jobs, for
example:

```text
make android-native   # compile the C application and SDL3 for Android ABIs
make android-package  # create the APK or app bundle
make android-run      # install on a connected device and launch it
```

The exact recipe depends on whether the project uses SDL's Android project,
`ndk-build`, or Gradle. Use the Android build files that match the SDL3 version
you ship. The Make targets can call `ndk-build` or `gradlew`; do not maintain a
second undocumented build path that silently uses different flags.

Choose the Android ABIs you intend to support, such as `arm64-v8a` and
`x86_64`. The app's native library and `libSDL3.so` must be built for the same
ABI and packaged together. A library for one ABI cannot be loaded by a device
using another.

After building, connect a device with USB or wireless debugging enabled:

```sh
adb devices
adb install -r path/to/your-debug.apk
```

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

## Verify a package, not just a compile

Run the APK on at least one real device if possible. Check touch, rotation,
keyboard composition, app pause/resume, and the ABI used by the device. An
emulator is useful, but it may not behave like a phone's GPU or input method.

See the official
[SDL Android build notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-android.md)
for the current SDL3 project template and SDK requirements.
