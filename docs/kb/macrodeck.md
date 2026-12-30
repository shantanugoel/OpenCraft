# The macrodeck

Last update: 2026-12-30

The macrodeck is a pad that a contributor made. It is not a product. Its
firmware obeys the StreamDock commands of
[streamdock-protocol.md](streamdock-protocol.md), but the pad is not a HID
device: the computer reaches it on a stream of bytes. The decision is
[0048](../decisions/0048-device-model-on-a-stream-of-bytes.md).

All facts with the label **Source** are from the firmware and the simulator
of the pad, as the descriptor and the transport of OpenCraft have them. The
facts with the real pad are from one day, 2026-12-30. See
[Not known](#not-known).

## Identity

| Fact | Confidence | Source |
|---|---|---|
| The pad is a serial device over USB. Its port has a name that starts with `cu.usbmodem` and that has the text `MACRODECK`. | Source | Firmware |
| OpenCraft opens the serial port in the raw mode, at 115 200 baud | Measured | `pkg/stream/src/stream_macos.c` |
| The version text starts with `macrodeck 1`. The pad gives it as the answer to the frame type `0x02`. | Measured | Simulator, 2026-12-30 |
| A pad that can hold more than 4096 bytes gives its send window at the end of the version text: `macrodeck 1 w=32768` is a send window of 32 768 bytes. An older firmware gives `macrodeck 1` only. | Source | Firmware |
| The simulator of the pad listens on a TCP port. It obeys the same frames. | Measured | Simulator, 2026-12-30 |
| The model identifier in OpenCraft is `macrodeck`. The model has no USB identity of a HID device. | Measured | `pkg/core/device.blood` |
| OpenCraft found the real pad with the default address, got its version text, and sent the images of the 6 keys. The log had `connected`, `full draw done: 6 surfaces`, and `Firmware macrodeck 1.`, and no error. Nobody used a key or a knob in that run. | Measured | One run of 14 seconds, 2026-12-30, with the code of decision 0048 |
| OpenCraft as a bundle in the Applications folder, started with `open` and with no variable `OPENCRAFT_MACRODECK` in its environment, opened the serial port of the real pad. The address was the default address of the descriptor. | Measured | One run, 2026-12-30, with this transport on an earlier commit of `main`: the environment of the process from `ps`, its open files from `lsof` |
| A start at login gives OpenCraft no variable of a shell: launchd starts the program with the arguments of the agent. See [macos-start-at-login.md](macos-start-at-login.md). Nobody started OpenCraft with the pad at login. | Inference | The facts of the agent in that file |

## Physical layout

| Fact | Confidence | Source |
|---|---|---|
| 6 keys in 2 rows of 3. Each key has its own display. | Source | Firmware |
| Keys 1 to 3 are the front row, from left to right. Keys 4 to 6 are the rear row. | Source | Firmware |
| 3 knobs in one column at the right of the keys, with knob 1 at the front. The user can turn and push each knob. The descriptor gives the knobs as one row, with knob 1 at the left. | Source | Firmware, `pkg/core/device.blood` |
| One touch display, at the rear of the keys. The pad draws it by itself. OpenCraft does not operate it. | Source | Firmware |
| The pad has no knob lights and no haptic feedback. The commands for them do nothing. | Source | Firmware |
| While no host operates the pad, it shows pages of its own. With no frame for 30 seconds, the pad goes back to them. The keep-alive of the protocol prevents that. | Source | Firmware |

## Surfaces

| Fact | Confidence | Source |
|---|---|---|
| Key face N is in slot N, for N from 1 to 6 | Source | Firmware |
| A key face is 128 × 128 pixels. The format is JPEG. The image is not turned. | Source | Firmware |
| The pad has no background surface and no bar panel | Source | Firmware |
| The pad shows a slot image when the image has arrived. The commit command `STP` does nothing. | Source | Firmware |
| The positions of the key faces in the descriptor (160 pixels from one key to the next) are only the places in a picture of the pad. Each key has its own display. | Inference | `pkg/core/device.blood` |
| The lowest brightness value that the descriptor permits is 5 | Source | Firmware |
| The firmware also has 3 panels on the touch display, in slots 7 to 9, one for each knob. The descriptor does not use them. | Source | Firmware |
| A slot image has 128 KiB at most. The pad drops an image that stops in the middle for 2 seconds. | Source | Firmware |

## Controls and input codes

The input report has the format of the StreamDock protocol: the code at
byte 9 and the state at byte 10.

| Control | Codes | Confidence | Source |
|---|---|---|---|
| Key N (1 to 6) | N | Source | Firmware |
| Knob N (1 to 3): turn left, turn right, push | `0x10` + N, `0x20` + N, `0x30` + N | Source | Firmware |

- A knob sends one report for a push, and no report for the release.
- A knob has no feedback surface.
- The pad also sends reports for a touch on the touch display (code
  `0x50`), and for a tap on one of 3 panels of it (codes `0x41` to `0x43`).
  The descriptor has no control for these codes.

## The frame

One frame is `COBS(type, body…, CRC high, CRC low)`, and then one `0x00`
byte.

| Fact | Confidence | Source |
|---|---|---|
| Consistent overhead byte stuffing (COBS) removes each `0x00` from the frame. Thus `0x00` is always the end of a frame. | Source | Firmware |
| The CRC is CRC-16/CCITT-FALSE of the type and the body: polynomial `0x1021`, start value `0xFFFF`. The high byte is first. | Source | Firmware |
| A frame with a wrong CRC is not valid. OpenCraft drops it, and reads the next frame. | Measured | `pkg/core/stream_tests.blood` |
| The pad has a receive buffer. OpenCraft sends one send window of bytes at most, and then waits for the answer to a frame of the type `0x02`. The pad answers when it has read all bytes before that frame. The send window is 4096 bytes, or the number that the pad gives in its version text. | Source | Firmware |
| With the older firmware, a test program that had 6191 bytes on the way with no answer stopped the serial port of the pad. With 5160 bytes on the way, the port was correct. | Measured | Real pad, 2 runs, 2026-12-30 |

These are the frame types that OpenCraft reads or writes:

| Type | Direction | Body |
|---|---|---|
| `0x01` | To the pad | One output report, with no report ID and no zero bytes at its end |
| `0x02` | To the pad | Empty. The pad answers with its version text. |
| `0x81` | From the pad | One input report, with no zero bytes at its end |
| `0x82` | From the pad | The version text |
| `0x8F` | From the pad | A note for a log, as text |

The firmware has more types: `0x03` and `0x83` for the text of its touch
display, and `0x04` for the setup of the hardware. OpenCraft does not send
them. The pad sends frames of the type `0x83` by itself, for example when a
host starts to operate it. OpenCraft drops a frame with a type that is not
in the table.

## The animation command

The StreamDock protocol has no command for an animation that the device
keeps. The pad has one. OpenCraft uses it for an animated image file: see
[decision 0049](../decisions/0049-animation-on-a-surface.md).

| Fact | Confidence | Source |
|---|---|---|
| The command is `ANI`. After the command name: the length of the data (4 bytes, high byte first), the slot (1 byte), the number of frames (1 byte), and the time of one frame in milliseconds (2 bytes, high byte first). | Source | Firmware |
| The data is, for each frame: the length of the image (4 bytes, high byte first), and the image. It goes in parts of 1024 bytes, as the data of an image transfer. | Source | Firmware |
| The pad shows the frames one after the other, again and again, with no command from the computer, until the slot gets a different image or animation | Source | Firmware |
| The pad shows the first frame when the data of the animation is there. It decodes the other frames on its second processor, one animation after the other, while it reads the keys and the bytes from the computer. An animation starts when its last frame is decoded. An older firmware decodes all frames first, and reads no key during that time. | Source | Firmware |
| The pad keeps 24 frames for one slot at most, and one transfer has 1 MiB of data at most. The pad keeps each frame with no compression: 32 KiB for one key face. It has 5 MiB for all frames. | Source | Firmware |
| OpenCraft sends the header and the data of the command as reports in frames of the type `0x01`, as it sends an image | Measured | `pkg/core/animation_tests.blood`, with a fake stream |
| A change to a page with an animation of 4 to 24 frames on each of the 6 keys, 1.13 MB of data together: each key showed its still image 0.4 s to 0.5 s after the change. The pad had all data 3.1 s to 3.3 s after the change, and all 6 animations ran 4.5 s to 4.6 s after it. The longest time in which the pad read no key was 0.19 s. The time for the animations is from the frame rate that the pad gives for each key: the pad gives the first value 1 s after the animation starts. | Measured | Real pad with a send window of 32 768 bytes, 3 runs, 2026-12-30, with an earlier build of OpenCraft |
| The same change with the older firmware (a send window of 4096 bytes, and all frames of an animation decoded before the next read) and with no still images first: all 6 animations ran 9.4 s after the change, and the last key was empty until then. The longest time in which the pad read no key was 0.85 s. | Measured | Real pad, 2 runs, 2026-12-30, with an earlier build of OpenCraft |

## Not known

- Nobody did a check of each key and each knob of the real pad that is
  equal to `opencraft-probe test` for a HID device. The probe does not open
  a device on a stream.
- Nobody used a key or a knob of the real pad with the code of decision
  0048, and nobody operated the pad while macOS ran a loop of its own, for
  a menu or a move of the window. The runs with input from the real pad
  were with this transport on an earlier commit of `main`.
- Nobody showed an animation on the real pad with the code of decision
  0049. The runs with an animation on the real pad were with an earlier
  build of OpenCraft.
- Why the serial port of a pad with the older firmware stops when 6191
  bytes are on the way with no answer. A fault in the USB part of that
  firmware is a possible cause. Nobody did that test again with the newer
  firmware.

## Sources

- The firmware and the simulator of the macrodeck, in the repository of its
  maker. The repository has no public address.
- `pkg/core/device.blood` and `pkg/core/stream.blood`.
