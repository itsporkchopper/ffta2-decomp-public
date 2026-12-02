# File formats

Specifications of the game's data files, derived from the matched loaders.
Every field row cites the src file:line that reads it; statistics name the
command that reproduces them. No game content is committed: extracted
files go under `build/`.

| doc | covers | tool |
|---|---|---|
| [archive.md](archive.md) | NitroFS, path hash, pc.idx/pc.bin buckets and sub-entry lists, idx + pak | `tools/ffta2fs.py` |
| [compression.md](compression.md) | read-thread decompression types, LZ8, RL8 | `tools/ffta2fs.py` |
| [text.md](text.md) | message ids, message tables, glyph and control-code encoding | `tools/ffta2text.py` |
| [audio.md](audio.md) | strm IMA-ADPCM streams, SDAT note | `tools/ffta2audio.py` |
| [system-data.md](system-data.md) | SystemData tables: loader, catalog, record layouts | `include/system_data.h` and record headers |
| [scriptvm.md](scriptvm.md) | ScriptVm programs (.sbn): header, function tree, opcodes, the nine clients and their natives | `tools/scriptvm.py` |
| [eventscript.md](eventscript.md) | event scripts (ev_all.pak): command encoding and the 185 opcodes | `tools/eventscript.py` |
| [scene3d-environment.md](scene3d-environment.md) | weather and backdrop command streams | `tools/scene3denv.py` |
| [sprites.md](sprites.md) | unit sprite sets (UnitSst/UnitCg, NaUnitAnimTable), menu unit images (atl), unit faces and dst UI textures, nc.pak menu resources, icon_anim curves | `tools/ffta2sprite.py` |
| [font.md](font.md) | glyph images, width table, font palettes, character list | `tools/ffta2font.py` |
| [efx.md](efx.md) | effect resources (.efx): chunks, VM record bounds, texture, sprite, sprite-sequence, OAM, BG3, mesh and colour payloads | `tools/ffta2efx.py` |
| [map.md](map.md) | battle maps: MapCtrl.bin, MapData sections (PRTS PANL TEX PLTT ANIM BACK CLIP), TexData, PlttData | `tools/ffta2map.py` |
| [effect-file.md](effect-file.md) | master/effect_file.bin: loader, no reader, statistics | `tools/ffta2map.py effect` |
| [dsl.md](dsl.md) | UI layout files (menu/dsl_bin): layout table, texture names, group/number, image, text and list element records, drawing; shop_menu layouts 2, 3, 5, 0x17, 0x19 | `tools/ffta2dsl.py` |
| [ebn-obn.md](ebn-obn.md) | display resources: .ebn record trees (nodes and keyframes) and .obn texel, palette and image-entry tables (PNG per entry); the three loaders | `tools/ffta2obn.py` |

Extract everything from your own ROM (USA, SHA-1 7ec7646c...; others are
refused):

    python3 tools/extract_assets.py baserom.nds [build/assets]

It writes the NitroFS files, every pc.bin file (`pc/<id>.bin`), every
pak entry (`pak/<pak path>/<NNNN>.bin`), LZ8 content decoded (`lz8/`),
message tables as UTF-8 (`text/`), streams as WAV (`audio/`), battle
maps as JSON and PNG (`maps/`), display images (`obn/`) and
`manifest.json`. A second run rewrites nothing.

Checks: `python3 tools/ffta2fs.py check` (archive layer), `python3 tools/ffta2text.py stats` (unknown
codes), `python3 tools/ffta2audio.py crosscheck` (Python decoder vs the
matched C, needs clang), `python3 tools/ffta2map.py check` (maps), `python3 tools/ffta2obn.py check`
(display resources).
