# One-instruction ARM9 shift test

The Pass 11 baseline (`968095383`) produced a byte-identical default ROM
and a playable ROM with one ARM `nop` added at the entry to `_dfix`.
The new instruction moves `_ffix` from `0x020194e8` to `0x020194ec`.
The test crosses the ARM9
constructor startup and scheduler return, reaches the first battle,
writes a cartridge save, and loads it on a fresh boot.

## Build the shifted ROM

Start at the worktree root after a successful default matching build.
The scratch link replaces one object in the existing response file.
The linker writes its modules beside the scratch ELF under `build/`.
The copy of the DSD configuration points at those scratch modules.
Run both blocks from the same shell.

```sh
set -eu
cmp baserom.nds build/ffta2_usa.nds
scratch=$(mktemp -d build/source-shift.XXXXXX)
mkdir "$scratch/build"
awk '{print} /^_dfix:$/ {print "    nop"}' src/main/_dfix.s > "$scratch/_dfix.s"
tools/bin/wibo tools/bin/mwccarm/2.0/sp1p5/mwasmarm.exe \
    -proc arm5te "$scratch/_dfix.s" -o "$scratch/_dfix.o"
sed "s|\"build/usa/src/main/_dfix.o\"|\"$scratch/_dfix.o\"|" \
    build/usa/objects.txt > "$scratch/objects.txt"
tools/bin/wibo tools/bin/mwccarm/2.0/sp1p5/mwldarm.exe \
    -proc arm946e -nostdlib -interworking -nodead -msgstyle gcc -m Entry \
    @"$scratch/objects.txt" build/usa/arm9.lcf -o "$scratch/arm9.o" > "$scratch/link.log" 2>&1
mkdir "$scratch/arm9"
cp -R config/usa/arm9/. "$scratch/arm9/"
sed -e 's|^build_path: .*|build_path: ..|' \
    -e 's|object: ../../../build/usa/build/|object: ../build/|' \
    config/usa/arm9/config.yaml > "$scratch/arm9/config.yaml"
tools/bin/dsd rom config --elf "$scratch/arm9.o" --config "$scratch/arm9/config.yaml"
tools/bin/dsd rom build --config "$scratch/build/rom_config.yaml" --rom "$scratch/shifted.nds"
python3 tools/fix_header.py "$scratch/shifted.nds"
cmp baserom.nds build/ffta2_usa.nds
shasum "$scratch/shifted.nds"
```

The shifted ROM measured `785741fa4625755e2643f6e5d4954afa5b851307`.
The default ROM measured `7ec7646c527be6af87e3c7ab0ed454f952842001`.

## Replay from power-on and reopen the save

The original fixed-frame controls can arrive before menus are ready.
Insert waits of 1, 16, 100, and 44 frames before original movie lines
463, 1076, 1121, and 1136. The script below uses the existing headless
smoke runner and keeps the adjusted movie, captures, and cartridge
files in the scratch directory. Build `build/headless/ffta2-play` first
using the Playing instructions in [the handoff](../HANDOFF.md).

```sh
python3 - "$scratch" <<'PY'
from pathlib import Path
import json
import shutil
import sys

sys.path.insert(0, "tools")
import ram_map
import smoke

scratch = Path(sys.argv[1])
rom = scratch / "shifted.nds"
waits = {463: 1, 1076: 16, 1121: 100, 1136: 44}
movie = []
for number, line in enumerate((smoke.MOVIES / "smoke.jsonl").read_text().splitlines(), 1):
    if number in waits:
        assert json.loads(line)["cmd"] == "press", number
        movie.append(json.dumps({"cmd": "step", "frames": waits[number]}))
    movie.append(line)
(scratch / "shifted.jsonl").write_text("\n".join(movie) + "\n")
smoke.MOVIES = scratch
smoke.OUTDIR = scratch / "replay"
result = smoke.replay("shifted", rom)
expected = {
    "title": (1070, "b41f007a244efceeb4ef91b362ee6253b756e22c"),
    "battle_won": (34793, "eff4f791104809ca9301c309c76bf93862157ebf"),
    "area_map": (37229, "0c73c899d1fedf0f42fce17c629950798c370ff1"),
    "save_done": (37721, "47f48de1ecd0e99ab063f8fcd7fb4b052afd4399"),
}
for name, (frame, pixels) in expected.items():
    checkpoint = result["checkpoints"][name]
    assert (checkpoint["frame"], checkpoint["screens"]) == (frame, pixels), name
assert result["save"] == "4e765dccf092ecbcc08059ecc5544ae5b01ac6b0"

save = scratch / "reopen.sav"
shutil.copyfile(smoke.OUTDIR / "shifted/run.sav", save)
scene = ram_map.build()["gCurrentSceneId"]
player = smoke.Player(rom, save)
try:
    player.send({"cmd": "step", "frames": 1070})
    for pad in ("A", "A", "UP", "A", "A"):
        player.send({"cmd": "press", "pad": pad, "frames": 2, "release": 180})
    assert player.send({"cmd": "info"})["frame"] == 1980
    assert player.send({"cmd": "read", "addr": scene["addr"], "len": scene["len"]})["hex"] == "0400"
finally:
    player.close()
print("Shifted ROM won the first battle, saved, and loaded back to the area map.")
PY
```
