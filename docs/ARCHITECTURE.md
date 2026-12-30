# OpenCraft architecture

This document gives the stable design of OpenCraft. It contains only the
decisions that are expensive to change. All other decisions wait for the phase
that needs them. See [Deferred decisions](#7-deferred-decisions).

A change to a rule in this document needs a record in
[decisions/](decisions/README.md).

## 1. Purpose

OpenCraft is a native application that operates StreamDock-class controllers
without the vendor software. The first device is the VSD N4 Pro. The first
platform is macOS.

## 2. Quality goals

The goals are in priority order. If two goals conflict, the higher goal wins.

1. **Reliable.** The application does not lose input. It recovers from a
   disconnection and from computer sleep without user action.
2. **Small.** The application uses little memory and almost no processor time
   when idle. This is the primary difference from the vendor software.
3. **Extensible.** A new device model is new data. A new action kind is new code
   in one place. The engine does not change for either.

## 3. Terms

Use these terms in the code and in the documents. Do not use a different word
for the same thing.

| Term | Definition |
|---|---|
| Device | One physical controller that is connected to the computer. |
| Descriptor | The static data that describes one device model. |
| Surface | An area of the device on which the application can draw. Examples: a key face, a bar panel, the background. |
| Control | A part of the device that the user operates. Examples: a key, a knob, a bar panel, the touch bar. |
| Gesture | One thing that the user does to a control. Examples: press, release, turn left, turn right, tap, swipe. `LongPress` and `DoublePress` are gestures that the `gestures` module of the engine makes from press, release, and timers. See [decision 0042](decisions/0042-gesture-timers.md). |
| Input event | One gesture on one control, decoded from a device report. |
| Action | A unit of work, given as data: a kind and its settings. |
| Binding | The link from one gesture on one control to one action. |
| Page | One full set of bindings and surface content for a device. |
| Folder | A set of key faces and key bindings in a profile, outside the cycle of the pages. A key opens it, and "Back" closes it. The knobs and the touch bar stay those of the page under it. The Location module of the engine holds the active page and the open folders, and it gives the page or the folder of a control. The engine sends the Location in the pages event. The shell uses it to name a binding, and it has no copy of the folder rule. See [decision 0036](decisions/0036-folders.md). |
| Profile | A named set of pages and folders for one device model. It can be linked to applications. |
| Front application | The application that macOS shows as active. The shell reports it, and the engine selects the profile that is linked to it, or the default profile. The profile list module of the engine (`profile_list`) holds the rules for the links, the clashes, and the default profile. It gives each profile entry the links that apply and the owner of each link. The front switch module (`front_switch`) is a state machine with no I/O: a front application notice and the power state go in, and a decision comes out (do nothing, change only the cause, or select a profile with a cause). The engine carries out the decision. The shell shows the result and does not do the rules again. See [decision 0035](decisions/0035-front-application-selects-the-profile.md). |
| Engine | The component that owns the device, the profile, and the actions. |
| Shell | A user interface that is a client of the engine. The GUI application is a shell. |

## 4. Layers

```
  +---------------------------+     +---------------------+
  |  GUI application (shell)  |     |  Probe (bring-up)   |
  +-------------+-------------+     +----------+----------+
                | messages                     |
  +-------------v-------------+                |
  |  Engine                   |                |
  |  profile, bindings,       |                |
  |  actions, rendering       |                |
  +-------------+-------------+                |
                |                              |
  +-------------v------------------------------v----------+
  |  Device layer                                         |
  |  descriptors, protocol, transport                     |
  +---------------------------+---------------------------+
                              |
              USB HID, or a stream of bytes
```

A layer can use the layer below it. A layer cannot use a layer above it.

| Layer | Knows about | Does not know about |
|---|---|---|
| Device layer | Device models, reports, surfaces, controls | Profiles, actions, the GUI |
| Engine | Profiles, bindings, actions, images for surfaces | The GUI toolkit |
| Shell | The engine messages, the GUI toolkit | Device reports |

The probe is a bring-up tool. It uses the device layer directly, and it takes
the place of the engine. Do not operate the probe and the engine on one device
at the same time.

### Code map

| Layer | Package |
|---|---|
| Device layer | `pkg/core`, `pkg/hid` (HID transport of macOS), `pkg/stream` (serial ports and TCP connections of macOS) |
| Probe | `pkg/probe` |
| Engine | `pkg/engine`, `pkg/text` (label text) |
| GUI application | `pkg/app`, `pkg/sys` (macOS functions), `pkg/control` (control socket) |
| Built-in action handlers | `pkg/actions` |

The reason for these packages is in decisions
[0044](decisions/0044-blood-replaces-rust.md),
[0008](decisions/0008-crate-boundaries.md) and
[0012](decisions/0012-action-handler-interface.md). The engine and the GUI
application operate in one process, also when no window is open. See
[decision 0019](decisions/0019-engine-in-the-gui-process.md). The code for
the menu bar item and for the start at login is shell code in `pkg/app` and
`pkg/sys`.
See decisions [0020](decisions/0020-menu-bar-item-and-dock-icon.md) and
[0021](decisions/0021-start-at-login.md). A different program can control
OpenCraft through a socket of the shell, when the user permits it. See
[decision 0040](decisions/0040-control-socket.md). A device model can be on a
stream of bytes and not on USB HID. See
[decision 0048](decisions/0048-device-model-on-a-stream-of-bytes.md). The layout of the window is in
[decision 0029](decisions/0029-window-layout.md), and its design language is
in [DESIGN.md](DESIGN.md). The built-in action handlers are not a layer:
they use only the handler interface of the engine (rule 8).

The engine is in these files of `pkg/engine`: `engine.blood` (the device, the
input, and the drawing), `commands.blood` and `profile_commands.blood` (the
commands of a shell), `power.blood` (sleep, lock, and screen off), and
`profile_text.blood` with `toml_text.blood` (the profile file). `live.blood`
of `pkg/app` is the loop that gives the engine, the actions, and the control
socket their turns.

To add a built-in action kind, add it to a `kinds_*.blood` file of
`pkg/actions`, to the registry in `registry.blood`, and to the dispatcher in
`dispatch.blood`. The handler interface is in
[decision 0012](decisions/0012-action-handler-interface.md).

## 5. Rules

These rules stay true in all phases.

### Ownership

1. **One owner.** Only the engine opens a device. One engine owns one device at
   a time.
2. **Messages.** A shell sends commands to the engine and receives events from
   the engine. A shell does not call the device layer.
3. **No window necessary.** The engine can operate when no window is open. This
   rule keeps a background agent possible.

### Device layer

4. **The descriptor is data.** The descriptor contains the surfaces, the
   controls, the input codes, and the capabilities of a device model. Code
   outside the descriptor table does not contain a check for a specific model.
5. **Device I/O does not block the user interface.** Device reads and writes
   occur on threads that are not the user interface thread. The threads of
   the engine are in [decision 0011](decisions/0011-engine-thread-model.md).
6. **Do not open the keyboard interface.** The device has a keyboard-emulation
   interface. OpenCraft opens only the vendor interface. See
   [kb/macos-permissions.md](kb/macos-permissions.md).
7. **Tests without hardware.** The transport is behind an interface that has a
   fake implementation. All code above the transport can run in a test with no
   device. A stream of bytes is behind a second interface with a fake
   implementation.

### Engine

8. **An action is data, and all actions use one handler interface.** See
   [decision 0006](decisions/0006-action-kinds-and-handler-interface.md). The
   interface is in decisions
   [0012](decisions/0012-action-handler-interface.md),
   [0013](decisions/0013-action-feedback-on-a-surface.md),
   [0014](decisions/0014-action-settings-description.md),
   [0016](decisions/0016-pages-and-engine-requests-from-a-handler.md),
   [0017](decisions/0017-toggle-and-sequence-actions.md), and
   [0042](decisions/0042-gesture-timers.md).
   - An action has a kind and settings. The kind is an identifier with a
     namespace, for example `opencraft.hotkey`.
   - The engine sends the settings to the handler for that kind and does not
     read them. The export is the one exception: it replaces the home
     directory in a path setting (decision 0037).
   - If no handler exists for a kind, the engine keeps the binding and its
     settings in the profile. The shell shows that the action is not available.
   - A built-in action uses the same handler interface that a plug-in will
     use. Only messages go through this interface.
   - A handler asks the engine for work with a message, for example for a
     page change. The engine has no code for a specific kind.
   - A handler can send a message to change a surface at any time, not only
     after a gesture.
9. **The profile file is the source of truth.** The shell changes the profile
   through engine commands. The engine writes the file. The file has a schema
   version. The format is in
   [decision 0009](decisions/0009-profile-file-format.md).
   - The saved document module (`saved`) holds the rules for the write of the
     active profile and of the device settings: the delay, the retry, one
     problem message for a series of failed writes, the refusal to write over
     a file that the engine cannot read, and the write at the stop. The engine
     changes a document only through `edit` or `edit_if`. These calls mark the
     change, thus no edit can forget to mark it.
10. **The engine holds the necessary state of each surface.** The engine can
    draw all surfaces again at any time. It does this after a connection, a
    page change, and a wake from sleep. The shell reports system notices,
    and the device layer also finds a wake from the clocks. The engine holds
    the dark state. See decisions
    [0023](decisions/0023-wake-from-the-sleep-time-of-the-clocks.md) and
    [0034](decisions/0034-device-dark-state.md).
11. **One image, two destinations.** The engine makes the image for a surface
    one time. The device and the GUI show that same image. The GUI does not
    make its own copy. A device that keeps frames can show an animation of
    that image: the GUI then shows the still image. See
    [decision 0049](decisions/0049-animation-on-a-surface.md).

### Shell

12. **The shell contains no device logic and no action logic.** It shows the
    state of the engine and sends commands. A different shell can replace it.

## 6. Data flow

**Input.** The device sends a report. The device layer decodes the report into
an input event. The Location module gives the binding for that event. The
engine sends the action to its handler. The engine also sends the input
event to the shell, so that the shell can show it.

**Output.** A command or an action changes the necessary state of a surface. The
engine makes a new image for that surface. The engine sends the image to the
device layer and to the shell.

## 7. Deferred decisions

These decisions are not made. Each one waits for the phase that needs it. When
you make one, write a decision record and remove the row.

| Decision | Phase | Note |
|---|---|---|
| Plug-in protocol, language, package format, and installation | After the first release | Rule 8 keeps this possible. |
| Compatibility with Stream Deck plug-ins | After the first release | This is a different feature from our own plug-ins. See [kb/prior-art.md](kb/prior-art.md#stream-deck-plug-in-model). The main window has no web view: [decision 0029](decisions/0029-window-layout.md#23-no-web-view-in-the-main-window). |
| Async runtime | When a need shows | See [decision 0003](decisions/0003-blocking-device-layer.md). |
| Animation on a surface of a model that keeps no frames | After the first release | [Decision 0049](decisions/0049-animation-on-a-surface.md) is for a model that keeps the frames and shows them by itself. |
| More device models, Windows, Linux | After the first release | Rule 4 keeps new models low in cost. The procedure for a new model is in [ADDING-A-DEVICE-MODEL.md](ADDING-A-DEVICE-MODEL.md). |
