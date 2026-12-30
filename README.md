# OpenCraft

OpenCraft is a small, native, open-source application for StreamDock
controllers. It replaces **VSD Craft**, the vendor software of VSD and
Mirabox. It is written in
[Blood](https://github.com/anomalyco/blood). It has no Electron and no
embedded web browser.

> **Status.** Version 0.8.1 is the first release in Blood, with a new window.
> [Where to find a function](docs/user/README.md#where-to-find-a-function)
> gives the place of each function.
>
> OpenCraft operates the VSD StreamDock N4 Pro
> on macOS: keys (with short, long, double press, hold, and two-state faces),
> knobs (including multi-function knobs), the touch bar, pages, profiles, and
> device settings. A key face can use an image, an installed font, an
> emoji, or a clock. The window has a light and a dark
> theme. A profile can follow the front application, and a key can open a
> folder of keys. Another program can configure OpenCraft through a socket,
> when you permit it. It has no plug-ins yet. The
> [roadmap](docs/ROADMAP.md#status) gives the state of each phase. The
> [changelog](CHANGELOG.md) lists the changes in this version.

This is an independent project. It is not affiliated with VSDinside or
Mirabox.

## The window

![The main window with the dark theme. Page Apps of Everyday Mac is open, and Key 1 is selected.](docs/images/main-window.jpg)

![The main window with the light theme](docs/images/main-window-light.jpg)

![The first start, with Everyday Mac selected](docs/images/welcome.jpg)

![The library of actions](docs/images/library.jpg)

## Supported device and platform

| | |
|---|---|
| Device | VSD StreamDock N4 Pro. The Mirabox N4 Pro and N4 Pro E have the same layout, but nobody tested them. |
| Platform | macOS, on a Mac with Apple silicon. See [What you need](docs/user/install.md#what-you-need). |

The limits are in the [user guide](docs/user/faults.md#limits).

## Install

With Homebrew:

```sh
brew install --cask shantanugoel/tap/opencraft
```

Or download `OpenCraft-<version>-arm64.dmg` from the
[releases page](https://github.com/shantanugoel/OpenCraft/releases), open it,
and drag OpenCraft onto the shortcut Applications.

Quit VSD Craft before you start OpenCraft. Two applications must not operate
one device at the same time. The full procedure is in
[Install and first start](docs/user/install.md).

## Your first key

1. Connect the device, and open OpenCraft. At the first start, select a
   starter profile, and click **Start**.
2. In the window, click a key face.
3. On the card **Appearance**, type a title, and click a fill colour.
4. On the card **Action**, click **Choose an action…**, and select an action,
   for example **Open a URL**. Type a URL.
5. Push the key on the device.

The [user guide](docs/user/README.md) gives all procedures: the icons, the
actions, the library, undo, the command palette, the knobs, the touch bar,
pages and their backgrounds, profiles, the device settings, the menu bar
item, the settings, the start at login, and the faults.

## For developers

You need a Mac with Apple silicon, macOS 15 or later, the Xcode Command Line
Tools, and the [Blood toolchain](https://github.com/anomalyco/blood#get-started).
`workspace.blood` pins the version of the toolchain.

Build and run the application from the root of the repository:

```sh
blood pkg fetch
mkdir -p target/release
blood build pkg/app --release -o target/release/opencraft
target/release/opencraft
```

The variable `OPENCRAFT_PROFILES_DIR` sets a different profiles directory,
for example for a test. An empty directory gives the first start. With the
variable `OPENCRAFT_NO_DEVICE` set, the engine does not look for a device.

`--headless-render <file.png>` draws one frame of the window to a file. It
uses its own profile, opens no window, and uses no device. `--theme light`
gives the light theme. `--modal <scene>` shows a part of the window, for
example `sequence` or `page`. The scenes are in
`pkg/app/render_scenes.blood`.

CI runs these checks on each pull request. Run them before you push. No
device is necessary.

```sh
blood check pkg/app
blood check pkg/probe
blood test
scripts/notices.sh --check
```

To make a signed application bundle, use
[sign-dev.sh](scripts/README.md#sign-devsh) or
[release.sh](scripts/README.md#releasesh).

```
pkg/core/     device descriptors, protocol, input decoding, connection
pkg/hid/      USB HID transport of macOS
pkg/stream/   serial ports and TCP connections of macOS, for a device on a stream of bytes
pkg/probe/    opencraft-probe, the hardware bring-up tool
pkg/engine/   profile, bindings, handler interface, surface images, device owner
pkg/text/     label text with Core Text
pkg/actions/  built-in action handlers
pkg/sys/      macOS functions: keys, sound, menu bar item, lock
pkg/control/  control socket, opencraft ctl, and the MCP server
pkg/app/      opencraft, the window and the main program
assets/       icons, starter profiles, ready profiles, the application icon
skills/       the skill for agents
scripts/      measurement, signing, release, licence notices, Homebrew cask, icon, and input recording scripts
docs/         architecture, roadmap, decision records, knowledge base, user guide
.github/      CI workflow and issue forms
```

| Document | Contents |
|---|---|
| [docs/README.md](docs/README.md) | Start here: which document holds which fact |
| [pkg/probe/README.md](pkg/probe/README.md) | The probe `opencraft-probe`: its commands, the measurement commands, and the verified hardware |
| [docs/user/README.md](docs/user/README.md) | The user guide |
| [docs/ADDING-A-DEVICE-MODEL.md](docs/ADDING-A-DEVICE-MODEL.md) | The procedure to add a new device model |
| [scripts/README.md](scripts/README.md) | The scripts for measurement, signing, the release, the licence notices, and the Homebrew cask |
| [CHANGELOG.md](CHANGELOG.md) | The changes for each version |
| [SECURITY.md](SECURITY.md) | How to report a vulnerability |
| [AGENTS.md](AGENTS.md) | The rules for agents |
| [THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt) | The licence notices of the dependencies. `scripts/notices.sh` makes it. |

The protocol details came from the MIT-licensed
[Device SDK](https://github.com/MiraboxSpace/StreamDock-Device-SDK) of
Mirabox and the [mirajazz](https://github.com/4ndv/mirajazz) crate (MPL-2.0).

## Licence

MIT. See [LICENSE](LICENSE). The licences of the dependencies are in
[THIRD-PARTY-NOTICES.txt](THIRD-PARTY-NOTICES.txt).
