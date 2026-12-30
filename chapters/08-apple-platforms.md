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

## Run the workshop in the iOS simulator

On a Mac with Xcode and an installed iOS simulator runtime, obtain
`SDL3.xcframework` from the matching SDL 3.4.22 release or build the
`SDL3.xcframework` target in SDL's `Xcode/SDL/SDL.xcodeproj`. Place the
framework at `examples/workshop/platform/ios/SDL3.xcframework`. It must
contain an iOS simulator slice for your Mac's architecture.

```sh
xcrun simctl list devices available
make -C examples/workshop ios-simulator
```

Choose a device identifier from the list and replace `DEVICE_UDID` below.
Boot it if it is not already running.

```sh
xcrun simctl boot DEVICE_UDID
open -a Simulator
xcrun simctl install DEVICE_UDID examples/workshop/build/ios-simulator/Debug-iphonesimulator/ColorCounter.app
xcrun simctl launch DEVICE_UDID org.example.colorcounter
```

Tap the button, rotate the simulator and relaunch the app. For a physical
device, open `platform/ios/ColorCounter.xcodeproj` in Xcode, select your
team and a unique bundle identifier in Signing & Capabilities. Then select
your device and run. If you change the bundle identifier, update the launch
command accordingly. The `ios-device` Make target builds with signing
settings supplied by the project or command line.

The Xcode project and commands require verification on macOS. The reference
below explains simulator and signing concepts.

<details markdown="1">
<summary>Platform reference</summary>

## The Apple toolchain runs on macOS

An iOS build needs macOS and Xcode. Xcode provides `xcrun`, the Apple C
compiler, simulator runtimes, signing tools, and bundle utilities. An **SDK**
is the platform's headers and libraries. GNU Make can coordinate these tools,
but it cannot provide the iOS SDK on Linux or Windows.

Use the SDL3 iOS project or framework integration that matches the SDL3
version. An `.app` bundle is a folder containing the executable, resources,
and metadata. SDL's `SDL3.xcframework` is a package that can contain separate
SDL builds for simulator and device; use the matching slice for each build.
Follow the official SDL iOS project instructions to create the app target
that includes your C source and this SDL package.

List and boot a simulator with Xcode's tools:

```sh
xcrun simctl list devices available
xcrun simctl boot DEVICE_UDID
open -a Simulator
```

Replace `DEVICE_UDID` with the identifier shown by the first command. Do not
type the placeholder literally. A simulator is iOS running on the Mac; it is
useful for layout checks but is not a physical iPhone or iPad.

The separate portable-make example does not include an Xcode app project, so the following is a
Makefile pattern, not a target you can run here. Replace the project and
scheme names with ones from your Xcode project:

```make
IOS_PROJECT ?= platform/ios/YourApp.xcodeproj
IOS_SCHEME ?= YourApp

.PHONY: ios-simulator
ios-simulator:
	xcodebuild -project "$(IOS_PROJECT)" -scheme "$(IOS_SCHEME)" \
		-sdk iphonesimulator -destination 'generic/platform=iOS Simulator' \
		-derivedDataPath build/ios-simulator -configuration Debug build
```

An Xcode **scheme** is the named set of project targets and settings to build.
You can list the schemes in your own project with
`xcodebuild -list -project platform/ios/YourApp.xcodeproj`. Add a separate
device target that selects `-sdk iphoneos` only after the app project and
signing settings are ready. Keep simulator and device outputs separate.

An SDL build made only for `iphonesimulator` cannot be linked into an
`iphoneos` build, and the reverse is also true. An `xcframework` can hold both
slices, but Xcode still selects the matching SDK and architecture. Do not
infer that a simulator success proves the physical-device build works.

## Simulator and device are different checks

A simulator build is a convenient way to check layout and basic interactions.
A device build usually needs an Apple signing identity and a **provisioning
profile**: an Apple-issued file that allows a team, app ID, and (for
development builds) selected devices to work together. A successful compile
without signing proves that the C code compiled; it does not prove that the
app can be installed or distributed.

Check the safe area around the status bar, notches, and home indicator. Test
rotation, touch gestures, the on-screen keyboard, text composition, and
accessibility text sizes. A Mac hardware keyboard connected to the simulator
is not a substitute for testing the on-screen keyboard and input method.

For a connected device, check the signing identity and device list with
`security find-identity -v -p codesigning` and `xcrun devicectl list devices`.
A **signing identity** is the developer certificate and private key used to
identify who built the app.
**Entitlements** declare protected features an app asks the operating system
to allow. The **bundle identifier** is the app's unique reverse-domain name
(for example, `org.example.mygame`); an Apple Developer **team** is the
account that signs and registers it. Device installation requires a compatible
team, bundle identifier, provisioning profile, and entitlements. An Xcode
distribution archive is the signed package used for release; a successful
simulator build is not one.

## Keep the shared C code boring

The app can share its SDL event and rendering logic with desktop builds. Keep
bundle metadata, signing, orientation choices, and any iOS-specific lifecycle
behavior in the iOS project files or narrow platform-specific C code.

The [SDL iOS build notes](https://wiki.libsdl.org/SDL3/README-ios) describe the
current SDL package, and the
[SDL Xcode introduction](https://wiki.libsdl.org/SDL3/INTRO-xcode) walks through
adding SDL to a small app project. Do not copy an old SDL2 Xcode project
without checking how it starts `main`, links SDL3, and packages its framework.

</details>
