# Compression

Reader: `tools/ffta2fs.py` (`decompress`, `uncompress_lz8`,
`uncompress_rl8`). Statistics: `python3 tools/ffta2fs.py check`.

## Where the loaders decompress

`FileEntry_ReadThreadMain` (src/main/FileEntry.c:245-277)
decompresses after the read when the slot type is not 0. A compressed read
lands in the buffer at `packedReadScratchAddress` (FileEntry.c:217-221)
and is decoded into the buffer at `readDestinationAddress`.

| type | call | set by |
|---|---|---|
| 0 | none, read straight into the destination | FileEntry.c:427-431, 450-453 |
| 1 | `MI_UncompressLZ8` (FileEntry.c:249-251) | pak record type (FileEntry.c:479) |
| 2 | `MI_UncompressRL8` (FileEntry.c:252-254) | pak record type |
| 3, 4 | `MI_UncompressHuffman` (FileEntry.c:255-258) | pak record type |
| 5, 6, 7 | none (FileEntry.c:259-262): data stays in scratch | pak record type |
| 8 | by `header & 0xf0`: 0x10 LZ8, 0x20 Huffman, 0x30 RL8, else none (FileEntry.c:263-275) | FileEntry.c:423-426 (pc.idx third word != 0) |

In the USA ROM no read takes a compressed path: every pc.idx third word is
0 (no type 8), and every pak record is type 0 or 7
(`check`: "files with nonzero third word: 0", "[(0, 11820), (7, 393)]").
Files are compressed inside their own formats instead; for example
`SpriteResource_UpdateLoads.c:234`, `SpriteResource_DecodeArchiveEntry.c:15`
and `SpriteResource_DecodeAnimationTable.c:7` call `MI_UncompressLZ8` on
data they loaded raw. The ROM also has the SDK's `LZ77UnComp*` and
`MIi_UncompressBackward` (src/main/*.s); `MIi_UncompressBackward` is the
SDK's ARM9 module decompressor, and the ROM's ARM9 and overlays are stored
uncompressed (archive.md), so it has no data to act on here.

## LZ8 (MI_UncompressLZ8)

Standard Nitro LZ77 type 0x10, from src/main/MI_UncompressLZ8.s:

| part | layout | evidence |
|---|---|---|
| header | u32: output size in bits 8-31; bits 0-7 not checked | .s:8-9 |
| flag byte | 8 tokens, bit 7 first | .s:13-18, .s:47 |
| literal (bit 0) | one byte copied | .s:20-23 |
| copy (bit 1) | b0, b1: length (b0 >> 4) + 3, distance ((b0 & 0xf) << 8 \| b1) + 1 | .s:26-41 |
| end | when the remaining count is <= 0 after a token | .s:43-50 |

A final copy can write up to 17 bytes past the size, because the count is
only tested after the copy (.s:35-41). `uncompress_lz8` returns those as
`overrun` and cuts the output at the size. Writes are one byte at a time
through `swpb` (.s:21, .s:38).

The game does not check the header's type nibble.

## RL8 (MI_UncompressRL8)

src/main/MI_UncompressRL8.s: header u32 size in bits 8-31 (.s:8-9); flag
byte, bit 7 set: run of `(flag & 0x7f) + 3` copies of the next byte
(.s:27-34), clear: `(flag & 0x7f) + 1` literal bytes (.s:14-21). Unused
by any ROM file at the container level.

## Huffman

`MI_UncompressHuffman` (src/main/MI_UncompressHuffman.s) is the SDK
routine. No container-level read uses it, and `ffta2fs.py` raises instead
of decoding it.
