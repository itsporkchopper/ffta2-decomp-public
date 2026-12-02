# fmt-sprites (agent/fmt-sprites)

Format specs and decoders for sprite-like graphics and the font.

## Done (on the branch, not landed)

- tools/ffta2sprite.py: UnitSst/UnitCg/NaUnitAnimTable, atl.pak,
  face.pak and menu/dst_bin UI textures, nc.pak menu resources,
  icon_anim.pak curves; `check` 0 failures, 0 unaccounted bytes.
- tools/ffta2efx.py: EFX container, record bounds and all resource
  payloads; `check` 0 failures over 421 files.
- tools/ffta2font.py: font files; `check` 0 failures.
- PNG writing goes through tools/ffta2png.py (fmt-maps).
- extract_assets.py writes sprites/, font/, efx/ previews.
- Docs: docs/formats/sprites.md, font.md, efx.md; README rows.

## Evidence

- `python3 tools/ffta2sprite.py check`, `ffta2efx.py check`,
  `ffta2font.py check`, `ffta2font.py crosscheck`

## Open

- Unit animation opcodes 0, 2, 3: no reader found.
- EFX node/element/transform/sequence-entry record internals (effect VM).
- 82 pc.bin UI textures without a code-given name; nc sprite fields.
- EFX bound-path 0x600 fill count (0x7c - 0xb0): unproven.
- Obj_/UiObj_ sprite paths not opened.

## Next

- Effect VM record layouts if wanted; dst names from layout data.
