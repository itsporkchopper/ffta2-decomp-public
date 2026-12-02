# master/effect_file.bin

A 54-byte NitroFS file (not in pc.bin) that the game loads at boot and
never reads. Tool: `python3 tools/ffta2map.py effect` (also printed by
`ffta2map.py check`, line `effect_file.bin:`).

## Loader

`FileEntry_LoadIndicesAndResetSlots` (src/main/FileEntry.c:138-173) gets
the size of `master/effect_file.bin` (`gFileEntryEffectTableSizePath`,
FileEntry.c:151), allocates that many bytes from heap 0 (:127) and reads
the whole file into `gFileEntryEffectTableBuffer` (:128). The buffer is
never freed.

## No reader

Evidence that nothing reads the buffer after the load:

| check | result |
|---|---|
| relocations to `gFileEntryEffectTableBuffer` (0x02126e2c) in config/usa/arm9/**/relocs.txt | one: `from:0x0201f7c4` in `FileEntry_LoadIndicesAndResetSlots`, the literal pool word of the store at FileEntry.c:155 |
| the word 0x02126e2c anywhere in the ROM's ARM9 binary (ITCM and DTCM are inside it) and all 18 overlays, independent of relocs.txt | one occurrence, at 0x0201f7c4 |
| words 0x02126e20-0x02126e2f (a base + offset into the symbol) in the same images | the same single word |
| `gFileEntries` (0x0212622c, 0x60 slots of 0x20 bytes, ending at 0x02126e2c), the only symbol below it | its six referencing functions use no offset of 0xc00 or more (`match.py asm`, no `#0xc..` immediates) |
| `gFileEntryEffectTableBuffer` in src/ | FileEntry.c:97 (definition), :127, :128 only |
| the path strings | `gFileEntryEffectTableSizePath` and `gFileEntryEffectTableReadPath` each have one relocation, at 0x0201f7c0 and 0x0201f7c8 (the load) |
| emulator (2026-11-28): a read and write watch (`play.py watch ... --rw`) on the 54 loaded bytes (at 0x02160040 in that run, first word 399) from frame 240 through `tools/movies/quest.jsonl` (boot, New Game, two battles, pub; frame 60136) | no access by the ARM9 (CPU or its DMA); the ARM7's accesses are not watched |

Reproduce the word scan:

    python3 -c "import sys,struct; sys.path.insert(0,'tools'); import ffta2fs; r=ffta2fs.open_rom().rom; \
    w=struct.pack('<I',0x02126e2c); print([(n,b.count(w)) for n,b in [('arm9',r.arm9())]+r.overlays() if b.count(w)])"

## Structure: statistics only (unproven)

No code reads the contents, so nothing below is a field definition.

- Size 54 bytes; 21 distinct byte values; 0xff is 29 of them.
- The first u32 is 399 (0x18f). The size equals 4 + ceil(399 / 8), which
  fits a u32 count followed by a 399-bit array; that reading is unproven.
  Under it, 329 of the 400 bits after the word are set, and the one bit
  past bit 398 is set.
