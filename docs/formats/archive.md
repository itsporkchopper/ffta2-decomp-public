# Archive: pc.idx / pc.bin and idx + pak

How the game names, finds and reads its files, from the matched loaders.
Reader: `tools/ffta2fs.py` (library and CLI). Statistics come from
`python3 tools/ffta2fs.py check` on the USA ROM (SHA-1 7ec7646c...).

## NitroFS

The ROM's NitroFS has 19 files: `master/pc.idx`, `master/pc.bin`,
`master/effect_file.bin` and 16 `strm/bgmNN.bin` streams
(`ffta2fs.py check`, line `rom:`). Every other game file is inside
`pc.bin`. The FNT/FAT are the standard Nitro layout and `ffta2fs.NitroRom`
reads them from the .nds image. The ARM9 overlays are stored uncompressed
(y9 flag byte 0 in all 18 rows), which is why the path scan in
`GameFS.code_strings` can read them as they are.

`FileEntry_LoadIndicesAndResetSlots` (src/main/FileEntry.c:138-173)
runs at boot from `FileEntry_Initialize` (src/main/FileEntry.c:105):

| line | read |
|---|---|
| FileEntry.c:145-150 | size of and whole of `master/pc.idx` (`gFileEntryPcIndexSizePath`, `gFileEntryPcIndexReadPath`) into `gFileEntryPackedPathIndexBuffer` |
| FileEntry.c:151-156 | `master/effect_file.bin` into `gFileEntryEffectTableBuffer`; nothing reads it after the load ([effect-file.md](effect-file.md)) |
| FileEntry.c:157 | word 0 of pc.idx stored as the hash table size |
| FileEntry.c:158 | `master/pc.bin` kept open in `gFileEntryArchiveFile` for every later read |
| FileEntry.c:159-173 | 0x60 file slots cleared, 0x60 queue bytes set to 0xff |

## Path hash

`FileEntry_HashPath(s, mask)` (src/main/FileEntry_HashPath.c:3-12):
`h = s[0]; for each later char c: h = 37*h + c; return h & (mask - 1)`.
`h` is s32 and the chars are signed (`ldrsb` in the ROM's code,
`python3 tools/match.py asm FileEntry_HashPath`). The mask passed is
pc.idx word 0 (FileEntry.c:345), 0x400 in the USA ROM.

## pc.idx

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 4 | bucket count N (power of two; 1024) | FileEntry.c:157, 317 |
| 4 | 4 | not read by any loader found; 0 in the ROM | `check`: "header word 1 = 0" |
| 8 + 9*i | 9 | bucket i | FileEntry.c:346 |
| 8 + 9*N | .. | sub-entry lists of list buckets | FileEntry.c:356 |

The loader zeroes the word at offset 8, then copies the bucket's 9 bytes
into `PackedPathBucketView` (FileEntry.c:343, 318). Its bitfields are
little-endian, low bit first (FileEntry.c:310-319).

| bits | field | meaning |
|---|---|---|
| 0 | usesSubEntryList | 0 = one file, 1 = list (FileEntry.c:347) |
| 1-25 | archiveOrListOffset | one file: pc.bin offset in words (`<< 2`, FileEntry.c:348). List: byte offset of the list in pc.idx (FileEntry.c:356, 330) |
| 26-31 | sizeLowBits | low 6 bits of the size in words |
| 32-48 | sizeHighBits | high 17 bits of the size in words: `((sizeHighBits << 6) + sizeLowBits) << 2` bytes (FileEntry.c:349-351) |
| 49-63 | pad1 | not read; 27 (0x1b) in all 738 used buckets |
| 64-71 | thirdValueWords | third output, `<< 2` (FileEntry.c:352). 0 in every bucket |

An all-zero bucket is empty (286 of 1024). Its flag is 0, so the game takes
the one-file branch and returns offset 0, size 0 (FileEntry.c:347-353).
Callers see a zero-size file (`BattleUnitAiRuntime.c:91-96` retries on size
0). A list bucket with no matching sub-entry leaves the outputs unwritten
(FileEntry.c:399-402). `PcArchive.resolve` returns None for both.

### Sub-entry list

The sub-entry list starts at byte `archiveOrListOffset` of pc.idx
(FileEntry.c:356-402).

| field | size | read at |
|---|---|---|
| count | 1 | FileEntry.c:358 |
| sub-entry 0: offset in words | 4 | FileEntry.c:387 (`LE32(entryCursor)`) |
| sub-entry 0: (char, pos) pairs, then 0 | 2*k+1 | FileEntry.c:372-385 |
| sub-entry j>0: offset, size, third value (words) | 12 | FileEntry.c:387-392 |
| sub-entry j>0: (char, pos) pairs, then 0 | 2*k+1 | FileEntry.c:372-385 |

Sub-entry 0 takes its size and third value from the bucket (FileEntry.c:357-361).
A sub-entry matches the path when every pair has `pos < strlen(path)` and
`path[pos] == char` (FileEntry.c:373-380); the first match wins and returns offset,
size and third value, each `<< 2` (FileEntry.c:394-396). In the ROM: 374 list
buckets with 921 sub-entries, each with exactly one pair; every third value
is 0; the lists end at 0x4fc5 of the 0x4fc8-byte file (3 bytes of padding).

### The read

`FileEntry_Alloc` (src/main/FileEntry.c:411-441) takes a free one of
0x60 slots and resolves the path. Third value 0: type 0, read size = size
(FileEntry.c:427-431). A nonzero third value sets type 8 and supplies the
read size. The size from the index goes into `packedReadScratchSize`
(FileEntry.c:423-426). The read thread then decompresses by header
(compression.md).
No file in the ROM takes the type-8 path. `FileEntry_ReadThreadMain`
(src/main/FileEntry.c:224) seeks pc.bin to `archiveOffset + readOffset`
(offset + range start) and reads `readSize` bytes in `gFileEntryReadChunkSize`
pieces (FileEntry.c:222-244).

### pc.bin

1285 files (364 one-file buckets + 921 sub-entries) tile pc.bin
(86510888 bytes) exactly: no gaps, no overlaps, every file 4-byte aligned
(`check`, line `pc.bin:`). pc.bin is not in global path order (checked
against the literal path names; `GameFS.names` gives candidates).

## Names

pc.idx stores no names. The code holds the paths it opens (pak paths,
format strings like `system/rom/JD_message_%d.pak`, `gMsgPakPathFmt`).
`GameFS.names()` scans ARM9 and the overlays for path strings, expands the
printf patterns, and keeps those that resolve. These are candidates only:
with a 10-bit hash, a one-file bucket answers any path that hashes to it,
and a sub-entry checks one character. 1138 of 1285 files get a candidate
(85 from a literal string). `GameFS.paks()` confirms idx/pak names
structurally (below).

## idx + pak

A pak is a pc.bin file read in pieces through a second pc.bin file, its
idx. The caller loads the idx whole, then calls
`FileEntry_OpenPacked(packedIndex, archivePathAddress, entryIndex, queuePartition)`
(src/main/FileEntry.c:454-497):

| offset | size | field | evidence |
|---|---|---|---|
| 0 | 4 | scratch buffer size for compressed entries | FileEntry.c:642-645, QueuePackedAllocatedRead.c:34-38 |
| 4 + 6*c | 6 | record c | FileEntry.c:467-468 (records c and c+1 copied) |

`PackedFileIndexRecordView` reads a word followed by two bytes
(FileEntry.c:444-450).

| bits | field | meaning |
|---|---|---|
| 0-2 | compressionType | 0 stored; 1 LZ8, 2 RL8, 3/4 Huffman; 5-7 read but not decoded (FileEntry.c:245-277) |
| 3-26 | archiveOffsetWords | entry offset in the pak, words (FileEntry.c:486) |
| 27-31 | sizeLowBits | low 5 bits of the exact size in words (see below) |
| 32-47 | sizeHighBits | high 16 bits of the exact size in words |

For type 0, `FileEntry_GetSize` returns the difference between the two
records' `archiveOffsetWords`, shifted left by two (FileEntry.c:479-481).
For other types, it returns `(nextIndexRecord.sizeLowBits + indexRecord.sizeHighBits) << 7`
(FileEntry.c:483). The original ARM adds the next record's first word
shifted right by 27 to the current record's second halfword, then shifts
the sum left by seven. The pc.bin position is the pak's own offset plus
`archiveOffsetWords << 2` (FileEntry.c:486). For type != 0,
`packedReadScratchSize` holds the pak's whole size (FileEntry.c:484).

`((sizeHighBits << 5) + sizeLowBits) << 2` is not read by OpenPacked. For all 11820 type-0
entries in the ROM it equals the read size less 0-31 bytes of padding, so
it is the unpadded file size; whether any code reads it is unproven.

Callers (each passes the idx buffer and the pak path; path strings read
from the ROM at the named symbols):

| idx / pak | evidence |
|---|---|
| `system/rom/sysdata_rom.idx` / `sysdata.pak` | SystemDataTableLoads.c:48 (`gSystemDataPakPath`, entry = table number, at most 0x2d) |
| `system/rom/JD_message_rom_%d.idx` / `JD_message_%d.pak` | MsgGroupEventMessageRuntime.c:120, MsgGroupEventMessageRuntime.c:211-212 (entry = message group) |
| `char/rom/rom_idx/UnitSst.rom_idx`, `UnitCg.rom_idx` / `char/rom/pak/UnitSst.pak`, `UnitCg.pak` | SpriteResource_UpdateLoads.c:83, :223 |
| `event/rom/ev_all_rom.idx` / `ev_all.pak`; `btscr_all` | EventScriptArchiveResources.c:162, :173 |
| `event/rom/ev_msg%d_rom.idx` / `ev_msg%d.pak` | EventScriptArchiveResources.c:111-112 (`gEventMessagePakPathFmt`) |
| `map/rom/{MapData,TexData,PlttData}.idx` / `.dat` | src/main/MapResourceLoad.c:146, :165-167, :189 ([map.md](map.md)) |
| `menu/atl_rom/atl_rom.idx` / `atl.pak` | MenuGraphics_BeginUnitResourceRead.c:57 |
| `menu/nc_rom/%s/nc_rom.idx` / `nc.pak`, %s = Language_GetResourceCode (us/de/es/fr) | MenuGraphics_BeginResourceLoad.c:17-18 (`gMenuNcPakPathFmt`) |
| `menu/face_rom/face_rom.idx` / `face.pak` | UiTexture_RequestFaceById.c:17-18 via UiResourceLoadRequestRuntime.c:117 (`gFacePakPath`) |
| `menu/icon_rom/icon_anim_rom.idx` / `icon_anim.pak` | UnitActorStatusIconKeyedVisualRuntime.c:716-746 (`gMenuGraphicsKeyedVisualArchivePathStorage`) |
| `sound/event/event_midi.pak`, `event_se.pak` | src/main/SndPlayer.c:184 from EventAudio_LoadMidi.c:13 (`gEventMidiPakPath`), EventScript_OpLoadSoundEffects.c:16 (`gEventSePakPath`) |
| `system/rom/entrydata_rom.idx` / `entrydata.pak` | ResourceLoadEntryDataPair.c:21-27 (`gEntryDataRomIndexPath`, `gEntryDataPakPath`) |
| `system/rom/JH_*_rom_%d.idx` / `JH_*_%d.pak` | UiWindowResourceLoadRuntime.c:744-790 (`gResourceLoadLocalizedTextPathFormats`) |

`GameFS.paks()` pairs names by these patterns and keeps a pair only when the
idx records run in offset order and the last record's offset is the pak's
size. A name-free sweep (`check`: every pc.bin file whose records start at
0, run in order, and end at the size of another file) finds the same 38
layouts and no others, so every idx/pak pair in the ROM is named. The 38 pairs are (language index 0-3 for the `%d` families;
`nc_rom` directories `de`, `es`, `fr`, `us`), 12213 entries: 11820 type 0,
393 type 7, none of types 1-6. Every idx has scratch size 0. Type-7
records mark missing entries (zero length, or the end record); the game
would read them into the scratch buffer and leave the destination
untouched (FileEntry.c:217-221, 231-234), so the reader raises for them.
