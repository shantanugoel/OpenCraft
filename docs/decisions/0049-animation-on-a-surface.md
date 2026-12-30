# 0049: A device that keeps frames shows an animation on a surface

- Status: Proposed
- Date: 2026-12-30

## Context

A user wants an animated picture on a key.
[ARCHITECTURE.md](../ARCHITECTURE.md#7-deferred-decisions) had "Animation on
surfaces" as a deferred decision.

The facts:

- The vendor SDK shows a GIF with one image transfer for each frame. See
  [kb/streamdock-protocol.md](../kb/streamdock-protocol.md#background-image).
  The computer then works all the time, and each frame uses the connection
  to the device. Quality goal 2 of
  [ARCHITECTURE.md](../ARCHITECTURE.md#2-quality-goals) is against that.
- The macrodeck
  ([decision 0048](0048-device-model-on-a-stream-of-bytes.md)) keeps the
  frames of an animation, and it shows them again and again by itself. See
  [kb/macrodeck.md](../kb/macrodeck.md#the-animation-command).
- The pinned image package of the Blood toolchain reads the frames of a GIF.
  It does not read the frames of an animated PNG or of an animated WebP.
- The file window for the image of a key already accepts a GIF. OpenCraft
  showed its first frame.

## Decision

### 1. Only a model that keeps the frames shows an animation

The descriptor has one more field, `animation`. It is data (rule 4).

| Field | Meaning | The macrodeck |
|---|---|---|
| `animation.max_frames` | The largest number of frames for one surface | 24 |
| `animation.max_bytes` | The largest size of the data of one animation transfer | 1 048 576 |

A model with no `animation` shows the still image, as before. Each model of
the StreamDock protocol has none. The engine sends no series of images to
such a model. The decision for such a model stays deferred: see "Results".

`Device.send_animation` sends the frames of one surface in one transfer,
with the time of one frame. The device repeats them. Thus an animation uses
no processor time of the computer after the engine sent it.

### 2. An animated file is a GIF

`read_animation` in `pkg/core/animation.blood` reads the frames.

- A GIF with two frames or more is an animation. Each other file is a still
  image. An animated PNG and an animated WebP show their first frame.
- If the file has more frames than the model keeps, the function takes
  frames at equal intervals of time. The time of one turn of the animation
  stays the same.
- A frame time of 10 ms or less becomes 100 ms. A file with such a value
  gives no real time for its frames.
- The function reads 2000 frames of a file at most.
- A frame is not larger than two times the longer side of the surface.

### 3. The profile keeps the animated file next to the image copy

A profile names an image copy in its `images` directory
([decision 0009](0009-profile-file-format.md)). This stays.

| File | Contents |
|---|---|
| `<name>.png` | The image copy: the first frame. Each model and the shell use it. |
| `<name>.anim` | The bytes of the animated file, with no change. Only an image copy of an animated file has it. |
| `<name>.<frames>x<side>.film` | The frames after the read, for one frame limit and one size. The engine makes it again when it is not there. |

- The name of the image copy of an animated file comes from the bytes of
  the animated file. Thus two files with the same first frame have two
  image copies.
- A file of more than 16 MiB gets no `.anim` file. It is a still image.
- The profile file did not change. Schema version 8 stays.
- The engine reads the `.film` file at a start. Thus a start does not
  decode each GIF again.
- The `.anim` file goes with its image copy: into the copy of a profile,
  and into a different profile with the paste of a control.
- When the engine removes an image copy that the profile does not use, it
  removes the `.anim` file and the `.film` files of that image copy too.

### 4. The engine keeps one film for each surface

A film is the frames of one surface and the time of one frame. Each frame is
a full image of the surface: the picture, the title, the icon, and the
feedback, as on the still image.

- The engine sends a film when it is new or different. It sends the still
  image when a surface has no film now.
- A film is a large transfer. When the engine sends more than one surface,
  it sends the still images first, also the still image of each surface
  with a film. The films follow. Thus each surface shows its picture after
  a short time, and no surface stays empty during the transfer of a film
  of a different surface. One film alone goes with no still image before
  it. The times on the macrodeck are in
  [kb/macrodeck.md](../kb/macrodeck.md#the-animation-command).
- The shell gets the still image of each surface, with no film (rule 11).
  For an animated picture, that is the first frame.
- If the film is larger than `max_bytes`, the engine sends the still image
  and one message: "The animation of … is too large for the device". It
  sends the message one time for one film.
- A device of a different model at a connection removes each film.

## Rejected alternatives

- **One image transfer for each frame, for each model.** The engine would
  need a timer for each animated surface, and the computer would encode and
  send images all the time (quality goal 2). The decision for a model that
  keeps no frames stays deferred.
- **Decoders for animated PNG and animated WebP in OpenCraft.** Each one is
  a decoder that OpenCraft would have to keep. The image package is the
  correct place for them.
- **The animated file as the image of the profile.** Each model and the
  shell would need a GIF reader for a still image, and an older OpenCraft
  could not show the profile.
- **The frames in the profile file.** The profile file is text.

## Results

- A GIF on a key of the macrodeck moves.
- The N4 Pro does not change: it shows the first frame of a GIF, as before.
- An animation on a model that keeps no frames stays a deferred decision in
  [ARCHITECTURE.md](../ARCHITECTURE.md#7-deferred-decisions). That decision
  can use three parts of this one: the reader with its frame limit, the
  animated file next to the image copy, and the film of a surface in the
  engine. It then adds the timer and the limit for the processor time.
- A profile file from an export has the image copy and not the animated
  file. The profile from an import shows the first frame.
- The window shows a still image for an animated key.
- The engine keeps the frames of each film, and the frames of 32 animated
  files at most, in the memory. Only a model with `animation` uses this
  memory.
- Look at this decision again when the image package reads animated PNG or
  animated WebP, and when a StreamDock model shows that it keeps frames.
