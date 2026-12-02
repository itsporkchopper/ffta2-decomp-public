# fmt-maps

Branch agent/fmt-maps, worktree ffta2-decomp-worktrees.noindex/fmt-maps.
Task from the integrator: format specs and decoders for battle maps and
master/effect_file.bin.

## State

- docs/formats/map.md: MapCtrl.bin, MapData header and the seven sections
  (PRTS PANL TEX PLTT ANIM BACK CLIP), TexData/PlttData, load sequence,
  tile flags.
- docs/formats/effect-file.md: loader, evidence of no reader, statistics
  (unproven structure).
- tools/ffta2map.py (list, info, fields, dump, effect, check),
  tools/ffta2png.py (PNG writer), tools/tests/test_ffta2map.py,
  extract_assets.py writes maps/ (JSON + PNG).
- `python3 tools/ffta2map.py check`: 0 failing; MapData bytes fully
  accounted (read / unread / overwritten).

## Open

- Tile flag bits 13 and 16-19: in the getter mask, testers outside the
  Map code not traced.
- Cell byte +1 (nonzero in 11676 cells), quad +0x30 (nonzero in all) and
  flag bit 30 (11022 cells) have no reader in the Map code.
- effect_file.bin: no reader; the count + bit-array reading is unproven.

## Next

- Trace the battle callers of Map_GetTileInfo/Map_GetMaskedTileFlags to
  name bits 13 and 16-19.
