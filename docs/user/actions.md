# Actions

An action is the work that OpenCraft does when you operate a control. This
chapter gives each action kind and its settings. The procedure to set an
action is in [Configure a key](first-key.md#4-set-an-action).

The action kinds are in five groups. The [library](#the-library) and the
menu of the action kinds show the groups and the kinds in this order:

| Group | Action kind | Needs the Accessibility permission |
|---|---|---|
| System | [Open an application](#open-an-application) | No |
| System | [Quit an application](#quit-an-application) | No |
| System | [Open a URL](#open-a-url) | No |
| System | [Run a shell command](#run-a-shell-command) | No |
| System | [Send a hotkey](#send-a-hotkey) | Yes |
| System | [Hold a hotkey](#hold-a-hotkey) | Yes |
| System | [Type text](#type-text) | Yes |
| System | [Mouse event](#mouse-event) | Yes |
| System | [Mac system function](#mac-system-function) | Only for Launchpad, Screenshot, Lock and Show desktop |
| System | [Key from a program](#key-from-a-program) | No |
| Media | [Media key](#media-key) | Yes |
| Media | [Sound volume](#sound-volume) | No |
| Media | [Microphone mute](#microphone-mute) | No |
| Media | [Sound output](#sound-output) | No |
| Media | [Play a sound](#play-a-sound) | No |
| Media | [Stop all sound](#stop-all-sound) | No |
| Device | [Screen off](#screen-off) | No |
| Device | [Device brightness](#device-brightness) | No |
| Navigation | [Change the page](#change-the-page) | No |
| Navigation | [Select a profile](#select-a-profile) | No |
| Navigation | [Open a folder](#open-a-folder) | No |
| Navigation | [Back](#back) | No |
| Logic | [Toggle](#toggle) | Only for the actions that it contains |
| Logic | [Sequence of actions](#sequence-of-actions) | Only for the actions that it contains |
| Logic | [Action cycle](#action-cycle) | Only for the actions that it contains |
| Logic | [Multi-function knob](#multi-function-knob) | Only for the actions that it contains |
| Logic | [Timer](#timer) | No |
| Logic | [Clock and date](#clock-and-date) | No |

The permission is in
[Install and first start](install.md#give-the-accessibility-permission).

For the times at which key actions run, see [Key gestures](controls.md#key-gestures).

## The library

The library shows all action kinds in their groups. To open it, select a
control, and then do one of these:

- Click **⋯** on the card **Quick Actions**.
- Click **Choose an action…** on the card of the action.
- Click **Change action…** in the form of an action.

Each row shows the icon of the kind, its name, and for some kinds a short
help text: "Accessibility" for a kind that needs the Accessibility
permission, and "Knob" for **Sound volume**, which is best on a knob.

![The library of actions](images/library.jpg)

To set an action with the library:

1. In the device picture, click a key face, a bar panel, or a knob.
2. On the card of the action, click the gesture.
3. Open the library, and click an action kind.

The gesture gets the action with the default settings of the kind, and the
form of the action opens. If the gesture has an action already, the new
action replaces it. To get the old action back, push Command-Z. The status
line shows the change for 4 seconds, for example "Key 7 gets “Open a URL”
for Press".

**Multi-function knob** is for a knob only.

To find a kind, type a part of its name in the search field at the top of
the library, for example `text`. The library then shows only the kinds with
that text in their names. If no kind agrees, it shows "No action matches"
and your text. To see all kinds again, delete the text.

### Drag an action onto a control

You can also drag an action kind from the library onto a control. You do
not have to select that control first.

![A drag of "Open an application" onto a key face](images/drag-action.jpg)

1. Click **⋯** on the card **Quick Actions**.
2. Push and hold the mouse button on an action kind, and move the pointer.
   The library goes away, and a small picture of the kind moves with the
   pointer.
3. Move the pointer onto a key face, a bar panel, or a knob. Only the
   control below the pointer gets a dashed border and the text "Drop here".
4. Release the mouse button.

The action goes on the first gesture of the control, with the default
settings of the kind: **Press** for a key, **Tap** for a bar panel, and
**Turn** for a knob. The drop selects the control. The status line shows the
change, for example "Key 9 gets “Open a URL” for Press".

- If the gesture has an action already, the new action replaces it. One
  Command-Z (**Undo Drop Action**) gets the old action back.
- If you release the mouse button outside a control, nothing changes.
- During the drag, the line of help tells where you can drop the action.

## The settings of an action

The form of an action shows its settings. To open it, click the action on
the card, or **⋯** of that card. The gestures are at the top of the form.

![The form of the action "Open an application" on Press](images/action-form.jpg)

The control of a setting agrees with its type:

| Type of setting | Control |
|---|---|
| Text | A text field. Some text fields have three lines or more. |
| Number | A small text field for digits. A number out of the range changes to the nearest permitted number. |
| Selection | One button for each value |
| Profile | The names of your profiles. A saved value that is not a profile stays, with the text "(not found)". |
| Current selection | A list that the action fills when the form opens. A saved value that is not available stays in the profile. Open the form again to refresh the list. |
| Colour | A button that opens the colours, with a field for `#RRGGBB`. An incomplete value changes nothing. |
| On or off | A switch |
| Hotkey | A field that records a hotkey. See [Send a hotkey](#send-a-hotkey). |
| File | A text field and **Choose…**. **Choose…** opens the file dialog. |
| Application | A text field, **Application…**, and **Choose…**. **Application…** opens the list of installed applications. **Choose…** opens the file dialog. |
| Action | A button that opens the form of a different action. See [Toggle](#toggle). |
| List of actions | A list of steps. See [Sequence of actions](#sequence-of-actions). |

## Test an action

You can run the action of a gesture with no push on the device.

1. Select the control, and click the gesture on the card of the action.
2. Click **Test** on the card, or **Test the action** in the form.

OpenCraft runs the action in the same way as when you do the gesture on the
device. The status line shows, for 4 seconds, which action OpenCraft tests, for
example "Testing “Open a URL” of Key 8 for Press".

- If the action fails, the window shows a message above the cards. See
  [Messages in the window](faults.md#messages-in-the-window).
- If the action needs the Accessibility permission and OpenCraft does not
  have it, you get the same message as from the device. See
  [Give the Accessibility permission](install.md#give-the-accessibility-permission).
- The test uses the settings that the form shows now.
- A test does not change the profile. **Undo** does not undo a test.
- You cannot test an action that is not available.

## An action that is not available

A profile can contain an action that this version of OpenCraft does not
have, for example from a newer version. Then the card shows **Not
available**. The form shows the identifier of the action kind, and the
text "This version of OpenCraft does not have this action. The binding
stays in the profile."

- OpenCraft keeps the action and its settings in the profile.
- To use a different action, click **Change action…** in the form, and click
  an action kind. To remove the action, click **Remove the action**.

## How OpenCraft checks a setting

OpenCraft saves each change immediately, as in
[Configure a key](first-key.md#how-opencraft-saves-your-changes).

- OpenCraft does not check a setting when you type it. It checks the
  setting when you operate the control. If OpenCraft cannot use a setting,
  the window shows a message above the cards. See
  [Messages in the window](faults.md#messages-in-the-window).

## Open an application

| Setting | What to give |
|---|---|
| Application, file or folder | The name of an application, for example `Safari`, or the path of an application, a file, or a folder |
| Arguments | Optional. Words that macOS gives to the application when it starts the application |

1. Type the name of the application, or type a path. A path can start with
   `~/` for your home folder.
2. Or click **Application…**. OpenCraft shows the installed applications.
   Type in the search field to shorten the list. Click an application.
3. To use an application that is not in the list, a file, or a folder, click
   **Choose…** and select it in the file dialog. The list of applications
   has **Choose a different application…** for the same dialog.
4. If the application needs arguments, type them in the field
   **Arguments**.

![The list of installed applications](images/application-picker.jpg)

You can also drag the application from Finder onto a key face. The key
then gets this action with the icon and the name of the application. See
[Drag an application from Finder onto a key face](first-key.md#drag-an-application-from-finder-onto-a-key-face).

- When you choose an application that has a bundle identifier, OpenCraft
  stores the bundle identifier and the path. The profile keeps the path as
  you gave it.
- OpenCraft opens the registered application with that bundle identifier.
  If only one copy is registered, OpenCraft opens that copy. This still
  works after you move the application.
- If two copies have the same bundle identifier, OpenCraft opens the copy
  at the stored path.
- If you type a name or a path, OpenCraft uses that text. It removes the
  bundle identifier.
- A name with no `/` is the name of an application. A path that ends with
  `.app` is an application. Each other path is a file or a folder. macOS
  opens a file in its default application, and a folder in Finder.
- If the application runs, macOS brings it to the front. It does not start
  the application again.
- Separate the arguments with spaces. Use `"` or `'` around an argument that
  has spaces, for example `--profile "Work Profile"`. A `\` before a `"`,
  `'`, `\` or space gives that character.
- macOS gives the arguments to an application only when it starts the
  application. If the application already runs, it does not get them.
- Arguments work only with an application. If you give arguments for a file
  or a folder, the window shows a message and OpenCraft opens nothing.
- Old profiles load with no change. They have no arguments.
- When you export the profile, OpenCraft writes `~` in place of your home
  folder in each path. See
  [Export and import a profile](controls.md#export-and-import-a-profile).

## Quit an application

| Setting | What to give |
|---|---|
| Application | The name of an application, for example `Calculator`, its bundle identifier, or the path of an application |
| Force quit | On to end the application at once. Off to ask it to quit. |

1. Type the name of the application. Or click **Application…** and select it
   in the list.
2. Keep **Force quit** Off, unless the application does not answer.

- With **Force quit** Off, OpenCraft asks the application to quit, as the
  Quit menu item does. The application can ask you to save your work, and it
  can refuse. Then it keeps running.
- With **Force quit** On, macOS ends the application at once. The application
  loses its unsaved work.
- If the application does not run, the window shows a message.
- OpenCraft quits each application that matches the name, and never itself.
  It does not stop system processes.
- This action asks for no new permission.

## Open a URL

| Setting | What to give |
|---|---|
| URL | A full URL, for example `https://example.com` |
| Browser | Optional. The name of an application, for example `Firefox`, or the path of an application |

1. Type the URL.
2. To use a browser that is not the default browser, type its name in the
   field **Browser**. Or click **Application…** and select the application.

If the field **Browser** is empty, macOS opens the URL in the default
application for that type of URL. If you name an application, macOS opens
the URL in that application, and brings it to the front. Old profiles have
no browser, so they use the default application.

## Run a shell command

| Setting | What to give |
|---|---|
| Command | One or more lines for the shell `/bin/sh` |

- OpenCraft does not show the output of the command.
- OpenCraft does not wait for the command. You can operate a different
  control while the command runs.
- If the command ends with an error code, the window shows the message
  "The shell command ends with code N."
- OpenCraft can have a short search path for programs, for example after a
  start from the Finder or at login. Thus give the full path of a program
  that is not in `/usr/bin` or `/bin`.

## Send a hotkey

| Setting | What to give |
|---|---|
| Hotkey | A key with modifiers, or modifiers only. Left and right Control, Option, Shift and Command, and Fn are available. |

1. Click the field **Record a hotkey…**. The field shows "Push the keys now.
   Esc stops."
2. Push the key combination on the keyboard of the computer, for example
   Shift-Command-4.
3. The field shows the hotkey with symbols, in the order of macOS, for
   example "⇧⌘4". The order is Control (⌃), Option (⌥), Shift (⇧), and
   Command (⌘), and then the key.

For modifiers only, push the modifiers and release them all. The record
completes on release. A right-side modifier has `R` before its symbol, for
example `R⌃` for right Control. Fn shows as `Fn`.

To cancel the record, push Esc. To remove the hotkey, click **Clear**.

OpenCraft sends the hotkey to the application in front.

These keys are possible: the letters, the digits, F1 to F20, Return, Tab,
Space, Delete, Forward Delete, Esc, the arrow keys, Home, End, Page Up,
Page Down, and the punctuation keys. You cannot record Esc with no modifier
key, because Esc cancels the record. A hotkey sends a complete push and
release, not a hold. Old profiles keep their behaviour. Some applications
do not accept a synthetic Fn event.

## Hold a hotkey

| Setting | What to give |
|---|---|
| Hotkey | Record a key combination as for [Send a hotkey](#send-a-hotkey). |

On macOS, give OpenCraft the Accessibility permission. Set the action on
**Press** for a key that you use for push-to-talk. Use
[Appearance for each state](#toggle) to set the **On** face for when you
hold the key and the **Off** face for when you do not hold it.

OpenCraft holds the hotkey while you hold the key on the device. It releases
the hotkey when you release that key. It also releases the hotkey if the page,
folder or profile changes, or if the device goes dark or disconnects.

**Long press** and **Double press** on the same key do not run while this
action is set on **Press**. On a different gesture or in a test, the action
pushes and releases the hotkey at once.

## Mouse event

| Setting | What to give |
|---|---|
| Operation | Click, double click, move to position, move by offset, scroll in one of four directions or drag to position |
| Button | Left, right or middle. The form shows Button for click, double click and drag only. |
| X, Y | Position or offset in screen points. The form shows X and Y for move and drag only. |
| Scroll step | 1 to 1000 lines for each input. The form shows Scroll step for scroll only. The default is 3. |

A change to an operation that does not use a field removes that field. The
field then starts at its default.

Click and double click operate at the pointer. Drag starts at the pointer,
moves to X, Y and releases the button. An absolute position uses the top
left of the main screen as 0, 0. X increases to the right; Y increases down.
Other screens can have negative positions. A relative move adds X, Y to
the current pointer position.

For a knob, the joined **Turn** action scrolls down for a right turn and up
for a left turn. **Scroll step** sets the number of lines for each turn.
To choose another operation for each direction, click **Set left and right
apart**. To scroll horizontally, set the two directions apart and select
**Scroll left** and **Scroll right**.

Mouse events operate in the application under the pointer. Put the pointer
at the target before you operate the device. **Test the action** uses the
pointer position at that button, not a target in another application. A
test click cannot invoke its own test command again.

This action uses only the Accessibility permission.

## Mac system function

| Setting | What to give |
|---|---|
| Function | Mission Control, Launchpad, Screenshot, Screen saver, Sleep, Lock or Show desktop |

- **Mission Control** shows the open windows. Push Esc to close it.
- **Launchpad** opens Launchpad on earlier macOS, or Apps on macOS 26 and
  later. Push Esc to close it.
- **Screenshot** opens the system screenshot controls. Choose the area and
  capture option there, or push Esc to cancel. OpenCraft saves no picture.
- **Screen saver** starts the screen saver. Move the pointer or push a key
  to return. macOS can ask for the login password.
- **Sleep** requests computer sleep, not only display sleep. Push a key or
  use the power button to wake the computer. If a setting turns off all
  sleep, for example `pmset disablesleep 1` from an application that keeps
  the Mac awake, macOS does not allow the sleep, and OpenCraft shows a
  message. The Apple menu then cannot put the Mac to sleep either.
- **Lock** locks the screen. Sign in again to return.
- **Show desktop** moves the windows aside. Invoke it again to restore them.

Save your work before you test Sleep, Lock or Screen saver. These choices
take effect at once; there is no confirmation in OpenCraft. Do not test
them while another person or process needs this session.

Launchpad, Screenshot, Lock and Show desktop send a key. They need the
Accessibility permission. Mission Control, Screen saver and Sleep do not
send a key. They need no permission. The form shows the permission
text only when the selected function sends a key.

This kind asks for no Automation or Screen Recording permission. Some
choices use the default system shortcuts. If you changed those shortcuts,
use **Send a hotkey** with your own combination instead. Do Not Disturb is
not available. The calls and their verification limits are in the
[knowledge base](../kb/macos-system-functions.md).

## Type text

| Setting | What to give |
|---|---|
| Text | One or more lines of text |
| Paste with clipboard | On to paste long text with Command-V. Off to type it. |
| Push Return after | On to push Return after the text. |

OpenCraft types the text into the application in front. The text can have
letters with accents, currency signs, and emoji. Both switches are Off in
old profiles. Paste mode keeps the clipboard formats that it can read and puts them
back 300 ms after the paste. A format that its application gives only on
request can be lost. If another application changes the clipboard in
that time, OpenCraft keeps that new content. An application that reads the
clipboard later can miss the paste. Use typing mode for that application.

## Key from a program

A different program on this Mac gives the text and the colour of the key,
and OpenCraft tells that program when you use the key. An example is a
script that shows the state of a build on a key, and starts the build again
when you push the key. You need such a program: OpenCraft does not supply
one.

| Setting | What to give |
|---|---|
| Name | The name that the program uses for this key, for example `build`. The name cannot contain a tab or a line break. |

- While the program gives a text, a fill colour, or a level bar for the
  name, the key shows them in place of its own title and fill. The image
  and the icon of the key stay. When the program stops, the key shows its
  own look again.
- The action works on each gesture of each control. Two controls with the
  same name show the same and send the same. The action of a knob shows on
  the bar panel above the knob.
- On the **Press** gesture of a key, the action runs when you release the
  key. If you hold the key for half a second, the program gets a "hold" in
  place of the "press". An action on the gesture **Long press** of the same
  key runs in place of the "hold".
- If no program is connected, the key shows its own look, and a push shows
  the message "No program is connected for the key".

The program connects to a socket file on this Mac. Its path is the value of
the environment variable `OPENCRAFT_LIVE_KEYS` at the start of OpenCraft. If
the variable is not set, the file is `opencraft-live-keys.sock` in the
folder for temporary files of your user (the folder that `echo $TMPDIR`
shows in Terminal). Only programs of your user can open the file.

The program and OpenCraft send lines of text. A tab is between two parts of
a line, and `NAME` is the name of the key.

| The program sends | Result |
|---|---|
| `face<TAB>NAME<TAB>label=Build\nfailed<TAB>fill=C81E1E<TAB>level=40` | The keys with that name show the text "Build" above "failed", the fill colour `C81E1E`, and a level bar at 40 %. Each part after the name is optional. A part that the line does not have goes away. |
| `clear<TAB>NAME` | The keys with that name show their own look again |

| OpenCraft sends | When |
|---|---|
| `shown<TAB>NAME` | A key with that name is on the page that the device shows. A program gets this line for each such name when it connects. |
| `hidden<TAB>NAME` | No key with that name is on the page now |
| `press<TAB>NAME` | You used a control with that name |
| `hold<TAB>NAME` | You held a key with that name for half a second |

To try the socket from Terminal, give a key the name `build`, and then run
this command. The key becomes red and shows "Hello". Terminal shows the
line `shown` with the name `build`, and the line `press` with that name for
each push of the key. Control-C stops the command, and the key shows its
own look again.

```sh
(printf 'face\tbuild\tlabel=Hello\tfill=C81E1E\n'; cat) | nc -U "${OPENCRAFT_LIVE_KEYS:-${TMPDIR%/}/opencraft-live-keys.sock}"
```

The full rules of the lines are in
[decision 0047](../decisions/0047-live-key-and-its-socket.md).

## Media key

| Setting | What to give |
|---|---|
| Key | Play or pause, Next, Previous, Fast forward, Rewind, Volume up, Volume down, or Mute |

OpenCraft sends the media key, as the media keys of a keyboard do.

- Fast forward and Rewind are the keys F9 and F7 of a Mac keyboard. The
  media application decides what they do. Some applications skip a track.
  Other applications move in the track while the key is down. OpenCraft
  sends one short press.
- There is no Stop key. macOS has no system key for Stop, so OpenCraft
  cannot send it. Use Play or pause to stop a player.
- A profile that you made before these keys existed does not change.

## Sound volume

| Setting | What to give |
|---|---|
| Operation | Up, Down, or Mute. The default is Up. |
| Step | The change for Up or Down, from 1 to 25 percent. The default is 5. The form shows Step only for Up and Down. |

- This action changes the volume of the default sound output directly. It
  does not need the Accessibility permission.
- Mute changes between muted and not muted. Up and Down also stop the mute.
- Mute does not keep a step. Up or Down then uses 5 until you set a step.
- The key face or the bar panel of the binding shows the volume as a bar
  at the bottom. When the sound is muted, it shows "Muted". OpenCraft reads
  the volume again each 2 seconds, thus the bar also shows a change that you
  make with a different method.
- The control shows **Not available** while the Mac has no sound output with
  a volume control, for example while AirPods change to an iPhone. A
  message shows only when you operate the control at that time.
- A good use is a knob: set **Sound volume** on "Turn", and Mute on "Push".
  "Turn" sets Up for a turn to the right and Down for a turn to the
  left. See [Turn](controls.md#turn). The bar shows on the
  bar panel above the knob.

## Device brightness

This action changes the displays of the controller, not the computer display.
It is in the **Device** group. No Accessibility permission is necessary.

- **Up** or **Down** changes the brightness by **Step** percentage points.
  The default step is 5. The value stops at the limits of the device.
- **Set value** uses **Brightness**. Values below the lowest brightness of
  the model use that lowest brightness. On the N4 Pro it is 15 %. Brightness
  0 does not switch off the display: use **Screen off** for that.
- The form shows **Step** only for Up and Down. It shows **Brightness** only
  for Set value. A change to an operation that does not use a field removes
  that field. The field then starts at its default.
- On a knob, assign this kind to **Turn**. Right goes up and left goes down.
  On a key, select Up, Down or Set value.

The new value shows on the cards of the [device
settings](controls.md#device-settings) and in the menu bar brightness slider. OpenCraft saves it for the next start. The
knob lights do not change. The action does not wake a dark or locked device.

## Screen off

This kind is in the **Device** group of the library. It has no settings. It
does not change the saved brightness. The library shows the help text
"Computer wake".

**Screen off** makes the displays and the knob lights dark. OpenCraft keeps
the connection and the keep-alive in operation.

A key of the device wakes it. The first press starts no action. The release
of that key also starts no action. **Wake Device** in the menu bar item and
the OpenCraft window also wake the device. The full profile and the stored
settings return. While the screen is locked, a wake cannot override the
lock. See [Sleep and screen lock](background.md#sleep-and-screen-lock).

## Sound output

Group: **Media**. A push changes the default sound output of the Mac. The
key shows the name of the current sound output. The action does not change
the output for the sound effects of the system. A program that uses its own
output can keep that output.

The field **Operation** has two values:

- **Set device**: the action sets the output of the field **Device**.
  Select one output in the field.
- **Next device**: the action sets the next output of the field **Cycle
  list**. In the field, click an output to add it at the end of
  the list. Click it again to remove it. After the last output of the list,
  the action sets the first output. If the current output is not in the
  list, the action sets the first available output of the list. If the list
  is empty, the action uses all current outputs.

The form shows the field **Device** only for **Set device**, and the field
**Cycle list** only for **Next device**. If you change the operation,
OpenCraft removes the value of the other field. For example, a change from
**Next device** to **Set device** removes the cycle list. Use Undo to get it
back.

An output that is not connected stays in the settings and shows "not
available". **Next device** skips it. If no output of the list is
available, or if the output of **Set device** is not available, the action
shows a message and changes nothing. The form shows the outputs at the time
when it opens. To see a new output, close the form and open it again.

When another program changes the output, the key shows the new name. The
action asks for no new permission.

## Play a sound

Group: **Media**. A push plays a sound file, and the push does not wait for
the end of the sound. Sounds can play at the same time.

- **File**: the sound file. Click **Choose…** to select it. macOS reads
  the usual types, for example WAV, AIFF, MP3, and M4A.
- **Volume**: from 0 to 100. It is a percent of the system volume. The
  default is 100.
- **Output**: **Default output** plays the sound on the current default
  output of the Mac. Select a different output to always play the sound
  there. If that output is not connected, the action shows a message and
  plays nothing.

If macOS cannot read the file, the action shows a message with a code. Not
more than 16 sounds play at the same time. A new sound above that number
stops the oldest sound.

## Stop all sound

Group: **Media**. This action has no settings. A push stops each sound that
**Play a sound** started. It does not stop the sound of other programs. To
stop music in a player, use **Media key** with **Play or pause**.

The two actions ask for no permission.

## Microphone mute

Group: **Media**. This action has no settings. A push switches the mute of
the default sound input of the Mac. The control shows **Microphone muted**
or **Microphone on**. A change from another program also changes the
control. The action follows a change of the default input.

Set the action on **Press** of a key or **Tap** of a bar panel to show
[Appearance for each state](#toggle). **On** is the muted state. It shows
a frame until you change the **On** face. The action supplies the title
in both states.

A device with no writable master mute shows **Not supported**. OpenCraft
does not set its input volume to zero as a substitute. It opens no input
stream, records no sound and asks for no microphone permission.

Use **Test the action** to switch mute without a push on the device. Test
again to put the previous mute state back.

## Change the page

| Setting | What to give |
|---|---|
| Page | Next page, Previous page, or Page number. The default is Next page. |
| Page number | The number of the page, from 1. The form shows this field only when Page is Page number. |
| Show the page number | On to show the number of the active page on the key. Off, the default, keeps the title of the key. |

- After the last page, "Next page" goes to the first page. Before the first
  page, "Previous page" goes to the last page.
- A different choice removes the page number. Page number then starts at 1.
- If the profile has no page with that number, the window shows a message.
- With **Show the page number** On, the key shows the number of the page that
  it is on, for example `2`, in place of its title. A knob shows it on its
  bar panel. The number changes when the active page changes, and when you
  move or remove a page. The number is the same for each choice in **Page**.
  Old profiles have the switch Off, so their keys keep their titles.
- OpenCraft does not show the count of pages.

Pages are in [Knobs, touch bar, pages, and profiles](controls.md#pages).

## Select a profile

The action selects a profile. The device then shows that profile.

| Setting | What to give |
|---|---|
| Select | A profile, Next profile, or Previous profile. The default is A profile. |
| Profile | The profile. OpenCraft shows your profiles. It keeps the profile, so a new name does not break the key. OpenCraft shows this setting only when Select is A profile. |
| Page | 0, the default, shows the first page of the profile. A number from 1 shows that page. Page 1 is the first page in the list. |

- Next profile selects the next profile in the list. After the last profile,
  it selects the first profile.
- Previous profile selects the previous profile. Before the first profile,
  it selects the last profile.
- The first page is the page in Profile Settings. See
  [Profile settings](controls.md#profile-settings).
- If the profile has no page with that number, the device shows the first
  page of the profile. The window shows a message.
- If the profile is already active and Page is 0, the device does not change.
- If the profile is already active and Page is 1 or more, the device shows
  that page.
- The key stores the identity of the profile, and not its name. A new name
  of the profile does not break the key.
- If no profile has the stored identity, for example after you remove the
  profile, the form shows the identity with "(not found)", and the window
  shows a message. Select a profile again in the form.

Profiles are in
[Knobs, touch bar, pages, and profiles](controls.md#profiles).

## Open a folder

| Setting | What to give |
|---|---|
| Folder | A folder of the active profile. **New Folder** adds a folder and selects it. |

- The device shows the keys of that folder. The knobs, the touch bar, and
  the background stay those of the page.
- If the folder does not exist, the window shows a message, and the device
  does not change.
- **Next page** and **Previous page** do not open a folder. They close every
  open folder and change the page.

Folders are in
[Knobs, touch bar, pages, and profiles](controls.md#folders).

## Back

**Back** has no settings. It closes the last open folder. The device shows
the keys of the folder under it, or the keys of the page when no folder
stays open. With no open folder, **Back** changes nothing.

A new folder gets a **Back** key on key 1. You can move that key or remove
it. If a folder has no **Back** key, **Next page** or a different profile
closes it.

## Toggle

A toggle has two states, on and off. Each operation of the control changes
the state, and does the action for the new state.

| Setting | What to give |
|---|---|
| From Off to On | The action to do when the state changes to on |
| From On to Off | The action to do when the state changes to off |
| Label for on | Optional. The label that the surface shows in the state on. |

![A toggle on key 7. No action is set yet.](images/toggle.jpg)

1. Below "From Off to On", click **Choose an action…**. The library opens.
   Select an action kind. The form of the new action opens.
2. Set the settings of that action. Click **Back** to go to the toggle again.
3. Do the same steps below "From On to Off".

- The button of an action shows its kind. Click it to open the form of the
  action again.
- To change the action kind, open the form, and click **Change action…**. To
  remove the action, click **Remove** beside it.

**Appearance for each state.** When the action of **Press** of a key, or
of **Tap** of a bar panel, is a toggle, the sheet **Appearance** of the
control has the buttons **Off** and **On** at the top.

![The sheet Appearance of a toggle, with the buttons Off and On](images/toggle-appearance.jpg)

- Each button is one face of the control. The button of the state now has a
  mark.
- Click **Off** or **On** to change that face. Both faces have the same
  tools: the title and its style, the fill, and the icon or the image.
- Until you change the **On** face, it shows the **Off** face with a frame.
  The first change starts with a copy of the **Off** face. The **On** face
  then replaces the **Off** face and the frame when the state is on.
- If a toggle has an old label for the on state, the title of **On** shows
  that label. When you edit it, OpenCraft stores the new title on the **On**
  face and removes the old setting.

Notes:

- A toggle starts in the state off. Thus the first operation does the
  action for on.
- OpenCraft keeps the state while it runs. When OpenCraft starts again, each
  toggle is off.
- If you change the settings of a toggle, its state becomes off.
- A toggle does not read the state of the computer. If you change the same
  thing with a different method, the state of the toggle can be incorrect.
  Then operate the control again.

## Sequence of actions

A sequence does a list of actions, one after the other. Each action is a
step.

| Setting | What to give |
|---|---|
| The steps | The list of actions, in their order |
| Delay before, in milliseconds (in each open step) | From 0 to 10000. The wait before this step starts. |
| Delay between two actions, in milliseconds | The default for a step with no delay of its own. The default is 100. |

![A sequence of three steps](images/sequence.jpg)

The form of the sequence shows one row for each step: a handle, the number,
the action kind, a short value, and three buttons.

1. Click **Add a step**. Select an action kind in the library. The form of
   the new step opens.
2. Set **Delay before, in milliseconds** and the settings of the action.
   Click **Back** to go to the list again.
3. Do steps 1 and 2 again for each action.

- Click a step to open its form.
- To move a step, drag its handle to a different row, or click the arrows at
  the right of the row. You can also right-click the step, and click **Move
  Up** or **Move Down**.
- To remove a step, click **✕** at the right of the row. You can also
  right-click it, and click **Remove**.
- The delay of a step is **before** the step. There is no wait after the
  last step.
- A new step gets the value of **Delay between two actions** as its delay.
  A new first step gets 0.
- Each step keeps its delay when you move it or change its action kind.
  Copy and paste of the control, and undo, keep all step delays.
- A sequence from an older version of OpenCraft keeps its timing: the first
  step starts at once, and each later step waits for **Delay between two
  actions**. You can change the delay of each step.

![The form of step 2 of a sequence, with its delay](images/sequence-step.jpg)

- Each change is one step of the undo history, for example "Undo Move Step".
  Push Command-Z to undo it.

Notes:

- The sequence does not wait until an action is complete. The delay is the
  only wait. For an action that needs time, for example the start of an
  application, set a longer delay before the next step.
- A sequence and a toggle can contain a different toggle or sequence. They
  cannot contain a Multi-function knob. For example, the action "From Off to
  On" of a toggle can be a sequence.

## Action cycle

An action cycle has a list of actions. Each action is one step. Each time
you operate the control, it does one step. After the last step, the cycle
goes back to the first step. Two identical steps stay separate.

| Setting | What to give |
|---|---|
| Actions | The list of actions, in their order |

1. Click **Add a step**. Select an action kind.
2. Set the settings of the action. Click **Back**.
3. Do steps 1 and 2 again for each action.

You open, move, and remove a step as in a
[sequence of actions](#sequence-of-actions).

The form of the cycle shows **Next** on the step that the control will do next.
OpenCraft keeps the position in memory while it runs, also when you change
pages or folders. The cycle starts at the first step when OpenCraft starts.
It goes back to the first step when you change the settings of the cycle.

## Multi-function knob

Assign **Multi-function knob** to a knob. Turn the knob to use the active
function. Push the knob to select the next function and show its title on
the bar panel. After the last function, Push selects the first function.

1. In the form **Functions**, click **Add a function**. Select an action kind.
2. In the title field of the function, type the title to show on the bar
   panel. If the field is empty, the panel shows the function number.
3. Click **Turn: …** to open the action of the turn. To use different actions
   for the two directions, click **Set left and right apart** in that form,
   and then set **Left…** and **Right…**.
4. Do these steps again for each function. The **Active** mark shows which
   function the knob uses.

![The form of a multi-function knob with one function](images/knob-functions.jpg)

## Timer

Set **Timer** on the **Press** gesture of a key. Push and release the key
to start or pause the timer. Hold the key for 0.5 seconds to reset the timer.
If you set a separate **Long press** action on the key, that action runs
instead of the reset.

| Setting | What to give |
|---|---|
| Mode | **Countdown** counts down to zero. **Stopwatch** counts up from zero. |
| Duration (s) | The countdown time in seconds, from 1 to 86,400. The default is 300. |
| Bell | At zero, play the **System bell**, play a **Sound file**, or select **None** for no sound. |
| Sound file | The file to play. If the field is empty, OpenCraft plays the system bell. |
| Volume (%) | The sound file volume, from 0 to 100 %. The default is 100 %. |

The surface shows the time as minutes and seconds, for example `05:00`.
For one hour or more, it also shows hours, for example `1:00:00`.
The surface uses the **On** face while the timer runs.

A timer continues to run when you change pages or folders. A countdown
sounds its bell at zero, also when its key is not visible. Push and release
the key again to start a new countdown. A change to the timer settings
resets the timer. OpenCraft does no work each second for a timer that no
key shows.

A timer needs a key to show its time. A Timer inside a Sequence, a Toggle,
an action cycle, or a knob function has no key of its own: its countdown
sounds the bell at zero one time, and its stopwatch does nothing.

## Clock and date

Set **Clock and date** on the **Press** gesture of a key. The key shows the
time, the date, or both. The text changes at the next minute.

| Setting | What to give |
|---|---|
| Format | **Time, 24-hour** for `14:05`, **Time, 12-hour** for `2:05 PM`, **Date** for `Nov 22`, **Weekday and date** for `Sat` above `Nov 22`, or **Time and date** for `14:05` above `Nov 22`. The default is **Time, 24-hour**. |

The month and weekday names are English. The key shows the local time of the
computer. It changes when you change the time zone, and it is correct again
10 seconds after the computer wakes. Push and release the key to show the
time again at once.

The clock uses the title style of its key: the position, the size, the
colour, and the bold button in the sheet **Appearance**. For large digits,
type a size of 48 or more, up to 80. Give the key no image and no
icon, so that the digits use the full face.

A clock key sends no work to the computer when you push it. The time is on
the key that the device shows, and the window shows the same time.
