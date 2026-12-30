---
layout: chapter
title: Build for iOS and Apple devices
overline: Mobile
lede: Use Xcode's Apple toolchain from GNU Make, then distinguish a simulator build from an installable device app.
nav_label: iOS
nav_group: Mobile
nav_order: 8
permalink: /chapters/08-apple-platforms/
---

## The Apple toolchain runs on macOS

An iOS build needs macOS and Xcode. Xcode provides `xcrun`, the Apple C
compiler, simulator runtimes, signing tools, and bundle utilities. GNU Make
can coordinate them, but it cannot provide the iOS SDK on Linux or Windows.

Use the SDL3 iOS project or framework integration that matches the SDL3
version. A platform Makefile can select the SDK, call `xcrun --sdk ... clang`
or `xcodebuild`, and assemble the compiled program with the SDL framework and
an `Info.plist` into an `.app` bundle.

List and boot a simulator with Xcode's tools:

```sh
xcrun simctl list devices available
xcrun simctl boot <simulator-udid>
open -a Simulator
```

The Make target names are project choices, not universal SDL commands. A
project might expose targets such as:

```text
make ios-simulator
make ios-run IOS_DEVICE=booted
make ios-device IOS_IDENTITY="Apple Development: ..."
```

Use the names and settings actually defined by your Makefile. Keep simulator
and device outputs in separate directories: their CPU targets and SDKs differ,
even if both builds use the same C source.

An SDL framework built for `iphonesimulator` cannot be linked into an
`iphoneos` build, and the reverse is also true. Select the matching SDK and
architecture as a pair; do not infer that a simulator success proves the
physical-device build works.

## Simulator and device are different checks

A simulator build is a convenient way to check layout and basic interactions.
A device build usually needs an Apple signing identity and a provisioning
profile that allows that app ID to run on that device. A successful compile
without signing proves that the C code compiled; it does not prove that the
app can be installed or distributed.

Check the safe area around the status bar, notches, and home indicator. Test
rotation, touch gestures, the on-screen keyboard, text composition, and
accessibility text sizes. A Mac hardware keyboard connected to the simulator
is not a substitute for testing the on-screen keyboard and input method.

For a connected device, check the signing identity and device list with
`security find-identity -v -p codesigning` and `xcrun devicectl list devices`.
Device installation requires a compatible team, bundle identifier,
provisioning profile, and entitlements. Simulator ad-hoc signing is not a
replacement for a distribution archive.

## Keep the shared C code boring

The app can share its SDL event and rendering logic with desktop builds. Keep
bundle metadata, signing, orientation choices, and any iOS-specific lifecycle
behavior in the iOS project files or narrow platform-specific C code.

The SDL3 iOS documentation describes the current supported setup:
[SDL iOS build notes](https://github.com/libsdl-org/SDL/blob/main/docs/README-ios.md).
Do not copy an old SDL2 Xcode project without checking how it starts `main`,
links SDL3, and packages its framework.
