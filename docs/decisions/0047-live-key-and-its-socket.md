# 0047: A different program gives the look of a key through a socket of a handler

- Status: Proposed
- Date: 2026-12-30

## Context

A user wants a key that shows the state of a different program on the same
computer, and that tells that program when the user pushes it. An example is
a script that shows the state of a build: the key is red when the build
fails, and a push of the key starts the build again. OpenCraft must know
nothing about the build. The next program of this type must need no change
to OpenCraft.

The facts:

- A handler can send feedback for a binding at any time
  ([decision 0013](0013-action-feedback-on-a-surface.md)). The feedback had a
  label, a level, a state, and a step. It had no colour.
- The control socket ([decision 0040](0040-control-socket.md)) changes the
  profile. A change of the profile is a write of the profile file and a step
  of the history. A status that changes each second must not do that. The
  control socket also carries no gestures, by the choice of the owner.
- "Run a shell command" starts a new process for each gesture. It cannot
  show a state.

## Decision

### 1. The kind

`opencraft.live-key` in `pkg/actions/kinds_live.blood`. The name for the
user is "Key from a program". We call a binding of this kind a live key.

- One setting: `name`, a line of text. It is the name that the programs use
  for the key. The read removes the spaces at its start and its end. A name
  with no character is a problem. A name with a tab or a line break is a
  problem too, because the protocol uses them.
- OpenCraft gives no meaning to a name. Two bindings with the same name show
  the same face and send the same line.
- The library group is "System". The kind is the last one of its group. The
  icon is `plug` of the built-in set.
- The kind has `handles_long_press`
  ([decision 0042](0042-gesture-timers.md)). Thus a long press of a key is a
  different line for the programs. The cost is the rule of that decision: on
  the Press binding of a key, the short press runs at the Release, not at the
  Press. A binding of the user on the gesture Long press wins, as for each
  kind.
- The kind can be on each gesture of each control, and inside a Toggle, a
  Sequence, an action cycle, or the multi-function knob. Only a binding that
  the engine sent `Appear` for shows a face.

### 2. The handler and its socket

The handler is `LiveKeys` in `pkg/programs/live_keys.blood`. It has its own
handler port, and it uses only the handler interface (rule 8 of
[ARCHITECTURE.md](../ARCHITECTURE.md#5-rules)). The engine has no code for
the kind and no code for the socket. The dispatcher of the other built-in
kinds, `ActionDispatcher`, does not operate this kind.

The socket is `LineServer` in `pkg/programs/line_server.blood`. It is the
socket code of this handler.

**The location.** The socket is a Unix domain stream socket. Its path is the
value of the environment variable `OPENCRAFT_LIVE_KEYS`. With no value, it is
`opencraft-live-keys.sock` in the directory for temporary files of the user.
Its mode is `0600`. The handler also reads the user of each program that
connects, and it closes the connection of a different user, as the control
socket does.

**The start and the stop.** The application makes the socket at its start.
It removes a socket file that an earlier process left. A file at the path
that is not a socket stays, and it is an error. If the handler cannot make
the socket, it sends one Problem and operates with no socket: the keys then
show the look of the profile. The handler removes the socket file when it
stops, but only if the file is still the file that it made.

**Always on.** The socket has no switch. A program at the socket can only
give the look of the live keys and get their gestures. It cannot read or
change a profile, and it cannot do work on the computer. This is less than
the control socket permits, thus the switch of decision 0040 is not
necessary here. A user with no live key in a profile has a socket that does
nothing.

**No thread.** The handler has no thread, and it does not wait. The
application calls it in `LiveApp.tick`, as it calls the dispatcher: one time
for each request of the engine, and one time to take what the programs sent.
A read and a write take what the system has. Thus a program cannot stop
OpenCraft, and the handler needs no lock.

**No wait for the next turn.** The loop of the window sleeps while it has no
work. `LiveKeys.readables` gives the descriptor of the socket and the
descriptor of each program. The application watches them, as it watches the
control socket, and the loop starts its next turn when one of them is
readable. A handler with no socket has no descriptor.

**The tests.** The path is a value that the caller gives. Only the
application uses the path of the user. Thus no test makes or removes the
socket of the user.

### 3. The protocol

The text is UTF-8. Each line ends with a line feed, and it has 4096 bytes at
most before the line feed. A tab is between two fields. `NAME` is the `name`
setting of a binding.

From a program to OpenCraft:

| Line | Meaning |
|---|---|
| `face<TAB>NAME<TAB>field=value<TAB>field=value…` | What the bindings with that name show |
| `clear<TAB>NAME` | The bindings with that name show the look of the profile again |

The fields of a `face` line. Each field is optional:

| Field | Value | Empty value |
|---|---|---|
| `label` | The text. The two characters `\n` are a line break. | No text |
| `fill` | The fill colour: 6 hexadecimal digits `RRGGBB` | No fill |
| `level` | A number from 0 to 100, for the level bar | No bar |

- A `face` line replaces the whole face of the name. A field that the line
  does not have is not in the face.
- A field with a different name is ignored. Thus a later field does not
  break an older OpenCraft.
- A value that is not correct, for example a level of 101, makes that one
  field absent. The other fields of the line apply.
- A line of a different form is ignored.

From OpenCraft to each program:

| Line | When |
|---|---|
| `shown<TAB>NAME` | The first binding with that name is visible. A program that connects gets this line for each name that is visible then. |
| `hidden<TAB>NAME` | The last binding with that name is not visible |
| `press<TAB>NAME` | The user did the gesture of a binding with that name |
| `hold<TAB>NAME` | The user held a key with that name for the time of a long press. The key then sends no `press`. |

The gesture can be a press of a key, a turn of a knob, or a touch. The line
is the same: the program gives the meaning to the name. A user who wants two
lines from one knob gives the two turn directions two names.

**The limits.**

- The handler drops a program that sends a line of more than 4096 bytes, or
  bytes that are not UTF-8.
- The handler drops a program that does not read its lines: when the system
  can hold no more lines for a program, that program goes. Thus one program
  cannot stop the keys of the others.
- 32 programs can be connected at one time.
- The handler keeps the faces of 256 names at most, and 512 bytes of each
  label. A name with a visible binding always has room for its face.

**No version and no reply.** The protocol has no first line with a version,
and a line gets no answer. A program learns the names from `shown`. The
ignored fields and the ignored lines give room for a later change.

### 4. The faces

- The face of a name is the last `face` line of any program.
- When the program that set a face goes away, the handler removes that
  face. Thus a program that stopped leaves no old status on a key.
- The handler keeps the face of a name with no visible binding, and shows it
  when a binding with that name appears, for example after a page change.
- A face is not in the profile, and it makes no step of the history.
- For each visible binding, the handler sends a Feedback with the label,
  the level, and the fill of the face of its name. With no face, it sends
  the message that removes the feedback. It sends a message only when the
  face is different from the feedback that the engine has.
- A gesture with no program at the socket is a Problem for the user: "No
  program is connected for the key". The settings are a problem at the
  gesture and not at the Appear, because the user types the name after the
  action is on the control.

### 5. The new part of the feedback

A status needs a colour.
[Decision 0013](0013-action-feedback-on-a-surface.md) has a note for the new
optional part, Fill. Each handler can use it.

## Rejected alternatives

- **The control socket.** It changes the profile for each status, it is off
  by default, and it has no gestures.
- **A shell command that prints the face.** It needs a process for each
  change or a poll, and it cannot tell the program about a gesture.
- **Pixels from the program.** Decision 0013 gives the reasons: each program
  would need code for text and for the size of each surface.
- **A thread that sleeps in `poll` on the socket.** The Blood application
  has no thread for its handlers, and a thread needs a lock around the
  faces. The watch of the descriptors gives a new face with no delay and
  with no thread.

## Results

- A new program that shows a state on a key needs no change to OpenCraft:
  it connects, and it uses names.
- The engine did not change for the kind (rule 8). It changed for the part
  Fill of the feedback, which each handler can use.
- A program that crashes leaves no old status: its faces go away with its
  connection.
- A program must connect again after a new start of OpenCraft, and it must
  send its faces again. It gets the names again.
- Each program of the user can write on each live key and gets each gesture
  of them. A program that the user does not trust must not run as the user.
  The names and the labels are not secret from such a program.
- The protocol has no promise of stability, as the control socket has none.
- Look at this decision again when the plug-in protocol is designed: a
  plug-in is a better home for a program that needs more than a face.
