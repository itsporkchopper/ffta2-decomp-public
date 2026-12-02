/* Read-only access to the game's files in the user's ROM image: NitroFS,
 * master/pc.idx + master/pc.bin, idx/pak pairs and LZ8/RL8
 * (docs/formats/archive.md, docs/formats/compression.md; tools/ffta2fs.py
 * is the reference and the test oracle).
 *
 * Every offset read from the image is checked against its container (ROM,
 * FNT/FAT, pc.idx, pc.bin, pak); a bad or truncated image makes a call
 * return NULL, never read outside the image. Buffers come from malloc on
 * the host; nothing here touches game memory. */
#ifndef PORT_UI_ROMFS_H
#define PORT_UI_ROMFS_H

/* Use ROM (SIZE bytes; for example card_rom()) for every later call. The
 * image must stay valid while it is in use. 0 on success; -1 when the image
 * has no readable NitroFS, pc.idx or pc.bin, after which every read returns
 * NULL until a successful romfs_open. */
int romfs_open(const unsigned char *rom, unsigned int size);

/* A NitroFS file's bytes inside the ROM image (not a copy), or NULL. */
const unsigned char *romfs_file(const char *path, unsigned int *size);

/* A game file by path: NitroFS first, then pc.idx/pc.bin by path hash
 * (FileEntry_HashPath). A pc.idx entry with a nonzero third word is decoded
 * by its header (LZ8 or RL8; FileEntry.c:263-275), as PcArchive.entry_bytes
 * does; otherwise the stored bytes. Returns a malloc'ed buffer the caller
 * frees (an empty file gives a non-NULL buffer and size 0), or NULL. */
unsigned char *romfs_read(const char *path, unsigned int *size);

/* Entry INDEX of the pak PAK_PATH indexed by IDX_PATH (FileEntry_OpenPacked):
 * type 0 stored, type 1 LZ8, type 2 RL8; Huffman (3, 4) and the no-file
 * types 5-7 give NULL. Same ownership as romfs_read. */
unsigned char *romfs_pak_entry(const char *idx_path, const char *pak_path, int index, unsigned int *size);

/* MI_UncompressLZ8 on SRC (SIZE bytes): a malloc'ed buffer of the header's
 * output size, or NULL when the stream runs past SRC or copies from before
 * the start of the output. A last copy past the output size is cut, as
 * ffta2fs.uncompress_lz8 does. */
unsigned char *romfs_lz8(const unsigned char *src, unsigned int size, unsigned int *out_size);

#endif
