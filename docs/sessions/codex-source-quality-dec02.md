# Source quality, December 2

Worktree `../ffta2-decomp-codex-source-quality-dec02` on `agent/codex-source-quality-dec02`.

- Menu widgets and Clan Pub reuse shared types. Menu graphics shares its
  resource pointer and forwards slot references and the selected unit key.
- ARM9 sound and alarm structures are shared. The 0x2c alarm uses
  four-byte-aligned ticks and a callback taking the record pointer.
- Scene3D shares script records and uses variadic `OS_SPrintf` in four
  formatters. The environment check covers 75 streams and 1,623 commands.
- Terrain queries share typed coordinates and signed depths. Native tests
  cover slopes, cursor and camera, icons, splash and actor shadows.
- Bow and card curves share typed points and result records. Native
  spline paths initialize the fourth coordinates they evaluate.
- Cleanup, graphics, file-size, font and list calls pass their original
  arguments. Retired 17 ABI repairs and one manual override.
- Thirteen effect wrappers now pass their node and fixed-point input
  explicitly through shared declarations. All 29 affected functions match.
- Sound calls pass player, archive, callback, sequence and heap section inputs.
- Effect consumers share timed-event, texture descriptor and UV mapping
  records. Archive player addresses, flags and volume use original widths.
- Effect and UI wrappers pass the original matrix, handle, map and command
  arguments and return initialized handles and requests.
- Event and battle scripts pass IDs, buffers, unit handles and choices.
  Scene, map and battle wrappers forward queue, image and dispatch results.
- UI wrappers return requests, IDs and widgets. Callbacks pass receivers,
  tasks, text segments, mode flags and image attributes.
- Results use their real types, including clan evaluation floats, packed colors,
  typed attachment outputs, and a shared evaluator for all 77 vector calls.
- Effect calls share tables, playback records and full-word key and context
  operands. Native tests cover lookup keys and ARM9 shift counts.
- Movement searches use flexible grids. Battle and event paths share four-byte
  command records and pass the original storage into actor playback.
- Map tables, materials and render state share typed layouts. Native tests
  cover fog overrides, stack protection, cursor materials and UV playback.

Ninja records each C object's actual MWCC dependencies. The object cache
uses the selected input contents and emits a fresh depfile on hits.
Configure tracks include shadows, including case variants. Probes covered
three MWCC versions, multiline directives, BUGFIX, and cache-disabled builds.
