# Scene3D environment command streams (Weather_NN.bin, Backdrop_NN.bin)

Battle maps draw a weather layer (textured elements with motion) and a
backdrop (colour gradient behind the map). Both are built at map load by
running a small command language. It is the third interpreter in the code
besides ScriptVm and the event VM (docs/formats/scriptvm.md, "Other
interpreters"); unlike them it has no jumps, loops or calls.

Tool: `tools/scene3denv.py` (`opcodes`, `list`, `dis`, `dump`, `check`).
The opcode lengths and handler lines are parsed from the C on every run.
Listings go to `build/scripts/scene3denv/`, never to git.

## How streams are located and loaded

1. The map file (MapData.dat entry, `map/rom/MapData.idx` + `.dat`) has
   sections: header byte +0x10 is the offset of the first, +0x11 the count,
   each section starts with a 4-byte tag and its u32 size
   (Map_InitializeResourceSectionsAndAnimations.c, `sectionCursor += *(u32 *)(sectionCursor + 4)`).
   The tag is matched against gMapResourceSectionTags (Map_FindResourceSectionType.c);
   index 5, `BACK`, lands in resource section slot 5, which is the
   `environmentSection` word at map context +0x104 (MapResourceLoad.c:37).
2. Map load state 13 passes it to `Scene3D_InitializeEnvironmentContext`
   (MapResourceLoad.c:241). The BACK section is a selection table: u8
   count at +8, 8-byte records from +0xc (include/scene3d_environment_selection.h:17-24, Scene3D_InitializeEnvironmentContext.c:82-84).
   A record matches the map's palette variant (+0) and request byte (+1),
   and +6 matches the third key or is 0xff (:87-89); its index goes to
   context +0x45 (:90).
3. `Scene3D_UpdateWeatherAndBackdropState` state 1 reads record +2 (weather
   stream id) and +4 (backdrop stream id); 0xffff means none
   (include/scene3d_environment_selection.h:7-14, Scene3D_UpdateWeatherAndBackdropState.c:51-76). It prints the id with
   gWeatherBinFileNameFmt `Weather_%02d.bin` or gBackdropBinFileNameFmt
   `Backdrop_%02d.bin` using the selected id as the third OS_SPrintf argument
   (Scene3D_UpdateWeatherAndBackdropState.c:55,67) and queues
   `map/background/%s` (Map_QueueBackgroundReadByName.c, gMapBackgroundPathFmt).
   The buffers land at context +0x80 and +0x84.
4. State 3 calls `Scene3D_PollWeatherAndBackdropLoads`
   (Scene3D_PollWeatherAndBackdropLoads.c:26-63), which runs each stream
   through `Scene3D_ProcessEnvironmentCommandStream`
   (Scene3D_ProcessEnvironmentCommandStream.c:8-16): commands run one after
   another until the stream ends (return 1) or a command sets the weather
   texture read pending (context flag bit 0), which suspends the stream
   until the next poll. After both streams finish the element groups are
   sorted (Scene3D_UpdateWeatherAndBackdropState.c:91).

## Stream layout

| offset | size | field | evidence |
|---|---|---|---|
| 0 | u32 | start offset of the first command | Scene3D_InitEnvironmentCommandReader.c (reader position = word 0) |
| 4 | u32 | end offset; reading stops when the position equals it | Scene3D_ReadEnvironmentCommand.c:9-11 |
| start | | commands | Scene3D_ReadEnvironmentCommand.c:12-33 |

The reader copies the command (its length from the opcode) into a 16-byte
carrier: u8 opcode, u8 operand byte, then halfwords from byte 2
(include/scene3d_environment_command.h:13-20, Scene3D_ReadEnvironmentCommand.c:32-33).
The position only ever advances by the command length (:33): there are no
branch targets. An opcode outside 0-17 leaves the length unset in the C
(:12-31), so it is undefined behaviour; the tool treats it as an error.
Opcodes 5-13 first look up the element whose id is the operand byte and
skip the command when there is none (Scene3D_ExecuteEnvironmentCommand.c:78-85).

## Opcodes

Positions and sizes are in screen units with the map view centre at
(0x200, 0x100); operands at byte offsets within the command. Generated
with `python3 tools/scene3denv.py opcodes` (read line =
Scene3D_ReadEnvironmentCommand.c, handler line = Scene3D_ExecuteEnvironmentCommand.c).

| op | len | read | handler | name (tool) | operands | effect |
|---|---|---|---|---|---|---|
| 0 | 12 | :13 | :87 | set_view_bounds | [1] u8 position mode, [2],[4],[6],[8] s16 min x, min y, max x, max y | default bounds = value + (0x200, 0x100); copied to the backdrop bounds unless op 15 set them; the mode selects how op 5 positions elements |
| 1 | 4 | :14 | :100 | load_weather_texture | [1] u8 id | once per context (id 0xff = none yet): queue `Weather_%02d_dst.bin` (gWeatherDstFileNameFmt) and set the read-pending flag, which suspends the stream |
| 2 | 4 | :15 | :111 | set_byte39 | [1] u8 | context +0x39 = value (no reader found) |
| 3 | 4 | :16 | :114 | allocate | [1] u8 elements, [2] u8 motion states, [3] u8 bounds groups | allocate 0x2c / 0x4c / 0xc bytes each; every bounds group gets the default bounds |
| 4 | 4 | :17 | :142 | add_element | [1] u8 element id, [2] u8 texture rect, [3] u8 bounds group | new element (if capacity left and the id is new) sized from the weather texture rect; white vertex colours, alpha 0x1f, scale 1.0 |
| 5 | 8 | :18 | :201 | set_position | [1] element, [2],[4] s16 x, y | position = default minimum + value (mode 0) or value + (0x200, 0x100) |
| 6 | 4 | :19 | :210 | set_color | [1] element, [2] u16 BGR555 | all four vertex colours |
| 7 | 12 | :20 | :219 | set_vertex_colors | [1] element, [2]-[8] four u16 BGR555 | per-vertex colours |
| 8 | 4 | :21 | :228 | set_alpha | [1] element, [2] u8 | element alpha |
| 9 | 4 | :22 | :231 | set_scale | [1] element, [2] s16 fx12 | x and y scale |
| 10 | 8 | :23 | :235 | set_scale_xy | [1] element, [2],[4] s16 fx12 | x scale, y scale |
| 11 | 8 | :24 | :239 | set_motion | [1] element, [2],[4] s16 dx, dy, [6] u16 steps | wrapping motion: line steppers from the position over `steps` (LineStepper_Init), motion flag bit 0 |
| 12 | 8 | :25 | :253 | set_scale_oscillation | [1] element, [2],[4] s16 endpoints, [6] u16 period | x and y scale oscillate between the endpoints; flag bit 1 |
| 13 | 16 | :26 | :272 | set_scale_oscillation_xy | [1] element, [2],[4],[6] x endpoints and period, [8],[10],[12] y | separate x and y oscillation |
| 14 | 4 | :27 | :290 | set_group_depth | [1] u8 bounds group, [2] s16 depth percent | group bounds = default bounds widened by (100 - depth) percent (parallax) |
| 15 | 12 | :28 | :318 | set_backdrop_bounds | [2]-[8] s16 min x, min y, max x, max y | backdrop bounds = value + (0x200, 0x100); context flag bit 2 |
| 16 | 8 | :29 | :325 | add_gradient_stop | [2] u16 position fx12, [4] u16 BGR555 | replace the colour of a stop at that position or insert a stop in order (at most 8); drawn by Scene3D_DrawBackdropGradient.c:138-160 |
| 17 | 4 | :30 | :363 | set_vertex_origin_mode | [1] u8 | origin used by later op 4 (0 = centre, else top left, :171-180) |

Bytes no handler reads are 0xff fill in every ROM command (byte 1 of ops
15 and 16 is 0).

## Acceptance

`python3 tools/scene3denv.py check` (exit 0):

- Streams: 75. 48 are named by a BACK record of some map (every id the
  87 BACK sections of the 89 MapData entries select resolves to a stream);
  27 more `Weather_%02d` / `Backdrop_%02d` paths (ids 0-99) resolve to
  other pc.idx entries that pass the stream checks. Those 27 names are
  hash-bucket candidates only (10-bit hash), the same caveat as
  docs/formats/scriptvm.md; no map selects them.
- Bytes: 11300 = header 600 + commands 10652 + 48 bytes after the end
  offset (Backdrop_30.bin stores 116 bytes but its end offset is 0x44; the
  tail is never read).
- Commands: 1623, 0 unknown opcodes, every stream ends exactly at its end
  offset. Per opcode: 0:29 1:29 2:2 3:29 4:265 5:265 6:44 7:36 8:78 9:96
  10:136 11:198 14:145 15:46 16:219 17:6; opcodes 12 and 13 are never used.
- Unread command bytes: 1879, all fill.
- Jump or loop targets: none exist in the language.

## Open questions

- Context +0x39 (op 2) has no reader in the Scene3D or Map code found.
- The meaning of the BACK record bytes +1, +6, +7 beyond the matching
  above, and which game situations select which record.
