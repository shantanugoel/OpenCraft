# 0048: A device model can be on a stream of bytes

- Status: Proposed
- Date: 2026-12-30

## Context

A contributor has a pad that obeys the StreamDock commands, and that is not a
HID device: the macrodeck. Its facts are in
[kb/macrodeck.md](../kb/macrodeck.md). The computer reaches the pad on a
serial port over USB. The simulator of the pad listens on a TCP port.

The facts:

- All code above the transport uses the service `HidTransport` (rule 7 of
  [ARCHITECTURE.md](../ARCHITECTURE.md#5-rules)). A report goes in, and a
  report comes out.
- The engine selects a descriptor with the USB identity of a HID interface.
  A serial port and a TCP port have no such identity.
- A serial port over USB has no flow control that the pad can use. The pad
  drops the bytes that do not fit in its buffer.
- A stream has no limit between two reports. A report must have a start and
  an end that each side can find again after an error.
- When a device of a different model connects, the engine already changes
  its descriptor, its layout, and its profiles to those of that model, and
  the application starts the engine with the model of the last device.
  These are decisions [0018](0018-many-profiles.md) and
  [0039](0039-start-with-the-last-connected-model.md). The descriptor table
  had one layout, thus no test operated this with two layouts.
- The application operates the engine in two places: in the loop of the
  window, and in a function that macOS calls while it runs a loop of its
  own, for a menu or a move of the window (`live_tick` in
  `pkg/app/live.blood`). Each place provides its own transport.

## Decision

### 1. The descriptor says that the model is on a stream

The descriptor has one more field, `stream`. It is data (rule 4).

| Field | Meaning | The macrodeck |
|---|---|---|
| `stream.address_variable` | The environment variable with the address of the device | `OPENCRAFT_MACRODECK` |
| `stream.default_address` | The address when the environment variable has no value. An empty text: the model has an address only from the variable. | `serial` |
| `stream.version_start` | The version text of a device of the model starts with this text | `macrodeck` |
| `stream.port_text` | For the address `serial`: the name of the serial port has this text | `macrodeck` |

A model with `stream` has no USB identity of a HID device: `vid` and `pid`
are 0, and `find_descriptor` does not give its descriptor to a HID
interface. Each model of the StreamDock protocol has no `stream`.

### 2. The address

The value of the environment variable is the address. With no value, the
address is `stream.default_address`. These are the forms of an address:

| Value | Device |
|---|---|
| `127.0.0.1:7421` or `tcp:127.0.0.1:7421` | A TCP port, for a simulator |
| `serial:/dev/cu.usbmodem1` | That serial port |
| `serial` | The first serial port that has `port_text` in its name |

The value `off` of the environment variable is not an address. With it,
OpenCraft does not look for a device of the model. A model with an empty
`default_address` and no value of its variable has no address, and OpenCraft
does not look for its device.

The default address of the macrodeck is `serial`. The reason is the start
of the application. A program that starts from the Finder, from the Dock,
or at login gets no variable from a shell. With a default address, the pad
operates after a start with no variable. The facts are in
[kb/macrodeck.md](../kb/macrodeck.md#identity).

A user with no such device gets no new behaviour. For the address `serial`,
OpenCraft reads the names of the serial ports, one time each second while it
has no device. It opens a port only if the name of the port has `port_text`.
Thus OpenCraft opens no port on a computer with no pad.

A stream has no bus that shows its devices. To find a device is to connect
to it. `list_devices` connects to each address that has no open device. A
device on a serial port must give a version text that starts with
`version_start`. A device with a different version text is an error, and it
gets no command. This is the same care as rule 6: OpenCraft sends commands
only to a device that it knows.

### 3. The frame

Each report is in one frame. The format and the frame types are in
[kb/macrodeck.md](../kb/macrodeck.md#the-frame). The code is
`FramedStream` in `pkg/core/stream.blood`.

- Consistent overhead byte stuffing (COBS) removes each `0x00` from a frame.
  Thus `0x00` is always the end of a frame, and each side finds the next
  frame after an error.
- A CRC of 16 bits finds a frame with a wrong byte. The receiver drops it.
- An output report goes with no report ID and with no zero bytes at its end.
  An input report gets its zero bytes again, to 512 bytes. Thus the code
  above the transport sees the reports of a HID device.
- A stream has no feature reports. A read of a feature report gives the
  version text.
- The transport drops a frame from the device with a type that it does not
  know. Thus a device can send more frame types than this decision has.

**The send window.** The transport sends one send window of bytes at most.
Then it asks for the version text, and it waits for the answer before it
sends more. The device answers when it has read all bytes before the
request, also in the middle of an image. This is the flow control.

The send window is 4096 bytes. A device that can hold more gives its send
window at the end of its version text, as ` w=` and a decimal number:
`macrodeck 1 w=32768`. The transport uses that number from the next frame
on, if it is from 256 to 1 048 576. That part of the text is not the
version: the caller of the transport does not get it. A device with a small
buffer stays correct with no change, and a device with a large buffer gets
an image in fewer waits.

### 4. The layers

| Part | Package | Job |
|---|---|---|
| `ByteStream` | `pkg/core` | The interface of a stream: open, read, write, close. `ByteStream.Fake` is the implementation for the tests (rule 7). |
| `FramedStream`, `StreamDevices` | `pkg/core` | The frames, the send window, and the models that have an address |
| `StreamBox` | `pkg/core` | The `StreamDevices` in a box of `std.hot`. The value is the handle of the box, and a copy of the value is the same box. |
| `HidTransport.WithStreams` | `pkg/core` | A `HidTransport` layer above a `HidTransport` layer. A call for a HID interface goes to the layer below with no change. Its state is a `StreamBox`. |
| `ByteStream.Live` | `pkg/stream` | Serial ports and TCP connections of macOS, with a C file |

- The engine, `Device`, and the handlers did not change. They use
  `HidTransport` as before. The engine takes the model of a device on a
  stream as it takes the model of each device that connects (decisions 0018
  and 0039). An engine test operates this with a device on a fake stream.
- The path of a device on a stream starts with `stream:`. No path of a HID
  interface starts with that text. `Found.stream_model` holds the model.
- A device on a stream is first in the list of `list_devices`. Thus the
  engine selects it when a HID device is connected at the same time. One
  engine still owns one device (rule 1).
- The application provides the layer in the two places that operate the
  engine: `run_cli_or_app`, and `live_tick`. The two places have the same
  `StreamBox`, thus a device that one place opened operates in the other
  place. With `--no-device`, the application provides the layer in no
  place.
- The probe uses only `HidTransport.Live`. It does not open a device on a
  stream.

### 5. No wait in the window loop

The application calls the engine from the loop of the window. The transport
obeys that:

- A read takes what the system has. It does not wait.
- A TCP connection waits 300 ms at most.
- A write waits when the device does not read, and the send window waits
  for the answer of the device. Each of the two waits has a limit of 5
  seconds. After the limit the device counts as gone, and the engine sees a
  disconnection.

A device can send a note for a log (frame type `0x8F`). The application
writes each note to its log.

## Rejected alternatives

- **A second interface in the engine for a stream.** The engine would have
  two paths for each read and each write. One layer below `HidTransport`
  keeps the engine as it is.
- **A separate process that makes a HID device from the stream.** It is one
  more program to install, to start, and to keep in step with OpenCraft.
- **A check of the model name in the transport.** Rule 4 forbids it. The
  four texts of `stream` are data.
- **No flow control.** The pad drops bytes, and an image arrives with an
  error.
- **The state of the layer behind a lock in the start function.** The other
  layers with a state have it behind a `std.sync.Mutex` of the function that
  provides them. `live_tick` cannot get a lock of a different function, and
  a device on a stream would then get its reports through the HID transport
  during a menu.

## Results

- A model on a stream is new data. Its address is data too, or the user
  gives one.
- The tests operate the device layer and the engine with a fake stream,
  with no device and no simulator. The descriptor table now has a second
  layout for such tests: 6 keys in 2 rows, 3 knobs, and no touch bar.
- The user does no step for the macrodeck on USB: its default address is in
  the descriptor. The environment variable gives a different address, for
  example that of a simulator, and its value `off` stops the search. The
  user must give the variable to the process, for example with a start of
  the program from Terminal. A setting in the window is a later decision.
- The window paints the body of the N4 Pro for each model. The macrodeck
  gets that picture, with its 6 keys and its 3 knobs at places in it. See
  the limits in
  [ADDING-A-DEVICE-MODEL.md](../ADDING-A-DEVICE-MODEL.md#limits).
- No test operates the layer in `live_tick`: that function provides the
  live transports. A test of the device layer operates one device from two
  places that have the same box.
- A device that stops in the middle of a write holds the window until the
  limit of the wait. Look at this decision again when device I/O moves to
  its own thread (rule 5).
- Only macOS has a `ByteStream.Live`.
