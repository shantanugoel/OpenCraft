# 0046: The drawn controller of the window follows the layout

- Status: Proposed
- Date: 2026-12-30

## Context

The window of the Blood version paints the controller: the body, the pocket
of the keys, the glass of the touch bar, the groove, and the shadows of the
knobs ([decision 0044](0044-blood-replaces-rust.md)). The painter is
`pkg/app/hardware_tex.blood`. The places of the parts are in `DeckRig` in
`pkg/app/deck_rig.blood`.

The facts:

- The painter had the numbers of the N4 Pro as constants: 5 columns, 2 rows,
  4 bar panels, and 4 knobs. It always painted the glass of the touch bar
  and the groove. The two drawn rigs, one for each appearance, have the
  sizes for those numbers.
- The shell gets the surfaces and the controls of the model in the layout
  event. The canvas puts the artwork and the click target of each key, each
  bar panel, and each knob at a place that it counts from that event.
- Thus a layout with different numbers got the painted body of the N4 Pro,
  and its controls were not on the painted parts. Example: a layout with 6
  keys in 2 rows and 3 knobs showed 10 painted keys, the glass of a touch
  bar, the groove, and the shadows of 4 knobs. Its 3 knobs were between
  those shadows.
- Each model of the descriptor table has the numbers of the N4 Pro. Thus
  nobody saw this.
- Section 7 of [DESIGN.md](../DESIGN.md#7-parts-from-data) says that the
  device drawing comes from the layout event, with no check for a model
  (rule 4 of [ARCHITECTURE.md](../ARCHITECTURE.md#5-rules)).
  [Decision 0029](0029-window-layout.md) says that a second device model
  with a different layout must show correctly with no change to the shell.

## Decision

### 1. The shape comes from the layout

`rig_shape` counts the parts of the layout event. The result is `RigShape`.

| Field | Source in the layout |
|---|---|
| `columns`, `rows` | The key faces: the rows by their position from top to bottom, and the largest number of key faces in one row. 1 at least. |
| `panels` | The number of bar panels |
| `knobs` | The number of knobs |
| `strip` | True if the model has a touch bar |

The shell has no table of models and no check for a model name.

### 2. The rig is fitted to the shape

`deck_rig(mode, shape)` gives the drawn rig of the appearance, with its
parts placed for the shape.

- The size of a key, of a bar panel, and of a knob stays. The body becomes
  narrower or wider, and shorter or longer, around them.
- A model with no bar panel has no glass of a touch bar. A model with no
  touch bar has no groove. A model with no knob has no band for the knobs.
- The knobs stay in one row below the display. When the body is narrow, the
  distance between two knobs becomes smaller.
- The body stays in the middle of the picture.
- `RIG_REFERENCE` is the shape that the two drawn rigs were made for: 5
  columns, 2 rows, 4 bar panels, 4 knobs, and a touch bar. For this shape
  the rig comes back with no change. Thus the picture of the N4 Pro is the
  same as before, bit for bit.

### 3. The painter and the textures use the shape

- The painter reads the numbers from `rig.shape`. The three constants are
  gone.
- The texture of the deck is painted again when the shape of the layout
  changes, for example when a device of a different model connects. The
  textures of the knob, of the preview tile, and of the backdrop do not
  depend on the shape.
- The click targets and the painted parts use the same rig. The window
  tests use layouts that no model of the descriptor table has. For each
  one, they click each control at the place where the painter put it.

## Rejected alternatives

- **One drawn rig for each model.** A new model would be new code in the
  shell. The procedure in
  [ADDING-A-DEVICE-MODEL.md](../ADDING-A-DEVICE-MODEL.md) says that the
  shell does not change.
- **A scale of the whole picture.** The parts of a model with few keys
  would become very large, and a key would have a different size in the
  window for each model.
- **The place of each part in the descriptor, for each model.** The
  descriptor has the place of a surface on the display, not the place of a
  knob on the body. A model whose knobs are not below the display needs
  that data. That is a decision for the first such model.

## Results

- A new model with keys in rows, with or without bar panels, a touch bar,
  and knobs, gets a correct picture with no change to the shell.
- The window tests operate layouts with different numbers of parts. Before,
  they had only the layout of the N4 Pro.
- The picture of the deck has room for the body of the N4 Pro, and for each
  smaller body. A shape that needs a larger body does not fit: for example
  6 columns of keys, or 3 rows of keys together with bar panels, knobs, and
  a touch bar. No model of the table has such a shape.
- The arrangement stays that of the N4 Pro: rows of keys of the same
  length, the bar panels in one row below them, and the knobs in one row
  below the display. The limits for a new model are in
  [ADDING-A-DEVICE-MODEL.md](../ADDING-A-DEVICE-MODEL.md#limits).
- Look at this decision again when a model has a shape or an arrangement
  that does not fit.
