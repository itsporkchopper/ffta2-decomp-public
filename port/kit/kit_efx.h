/* The pictures inside the game's effect resources (.efx): textures, sprite
 * frames, OAM sprites and BG3 screens (docs/formats/efx.md; tools/ffta2efx.py
 * is the reference and, with the decodes kit_efx_test.sh adds, the test
 * oracle). Pictures only: no effect VM. Node, element, transform and
 * sequence chunks are walked over, never run; the one VM field read is the
 * pairing of an OAM sprite with its colour transfer in an element record.
 *
 * Standalone, like the rest of the kit: a ROM in (kit_open), pixels out.
 * Images are owned (KitBitmap, kit_draw.h: the caller frees them with
 * kit_bitmap_free), RGBA8 0xAABBGGRR premultiplied, colours through
 * ui_rgb555, as kit_map.h. Every call returns 0 (or a count, or an index)
 * on success and -1 on a bad index, a bad argument or malformed data, with
 * every output zeroed; nothing is read outside the bytes given. Sources
 * are src/main unless an overlay is named.
 *
 * Two layers: functions over bytes the caller holds (kit_efx_data_*; a
 * copy, a truncated or edited file) and the same over the EFX files of the
 * open ROM (kit_efx_*), which pass kit_efx_bytes to the first layer. */
#ifndef PORT_KIT_EFX_H
#define PORT_KIT_EFX_H

#include "kit_draw.h"

/* ------------------------------------------------------------ files */

/* The loader kinds of Efx_GetResourceFileSize (Efx_GetResourceFileSize.c:23-57)
 * and Efx_ReadCommonResource (Efx_ReadCommonResource.c:12-29); the strings
 * are at the named symbols (config/usa/arm9/symbols.txt):
 *   0 effect/common/c_all.efx              gEfxCommonAllResourceFilePath 0x0211c140
 *   1 effect/event/e%03u.efx               gEfxEventResourcePathPrefix 0x0211c158 + gEfxEventResourceFilenameFormat
 *   2 effect/map_common/a%03u.efx          gEfxMapCommonResourcePathPrefix 0x0211c174 + ...FilenameFormat
 *   3, 5 effect/magic/m%03u.efx            gEfxMagicResourcePathPrefix 0x0211c194 + ...FilenameFormat
 *   4 effect/common/%s/c_all_worldmap.efx  gEfxWorldMapCommonResourcePathFormat 0x0211c1b0
 *   6 effect/common/%s/c_all_auction.efx   gEfxAuctionCommonResourcePathFormat 0x0211c1d4
 *   7 effect/common/c_all_title.efx        gEfxTitleCommonResourceFilePath 0x0211c1f8
 *   8 effect/titleloop/%s/t%03u.efx        gEfxLocalizedTitleLoopDirectoryFormat 0x0211c218 +
 *                                          gEfxTitleLoopSizeQueryFileNameFormatStorage 0x0211c230
 * %s is Language_GetResourceCode: "us", "de", "es", "fr" (KIT_LANG_*, kit_assets.h). */
enum {
    KIT_EFX_COMMON = 0, KIT_EFX_EVENT = 1, KIT_EFX_MAP_COMMON = 2, KIT_EFX_MAGIC = 3, KIT_EFX_WORLDMAP = 4,
    KIT_EFX_MAGIC_5 = 5, KIT_EFX_AUCTION = 6, KIT_EFX_TITLE = 7, KIT_EFX_TITLELOOP = 8, KIT_EFX_KINDS = 9
};

/* The path loader kind KIND builds for NUMBER (kinds 1, 2, 3, 5, 8; ignored
 * otherwise) in language LANG (0-3; kinds 4, 6, 8; ignored otherwise), in
 * BUF (SIZE bytes, NUL-terminated). Returns the length, or -1 (BUF holds ""
 * when SIZE > 0). Which numbers the game asks for is not established here. */
int kit_efx_path(int kind, unsigned int number, int lang, char *buf, int size);

/* Every file in master/pc.bin that starts with "EFX" (421 in the USA ROM),
 * in pc.idx order (bucket, then sub-entry), as ffta2efx.efx_refs. A file is
 * an index 0 .. kit_efx_count() - 1. pc.idx is walked as
 * FileEntry_ResolvePackedPathInfo (FileEntry.c:310-402; ffta2fs.PcArchive);
 * the bytes are read from the image (romfs_file "master/pc.idx", "master/pc.bin").
 * An entry stored compressed (a nonzero third pc.idx word, FileEntry.c:423-431)
 * is not looked at: there is none in the USA ROM (ffta2fs.py check). */
int kit_efx_count(void);

/* The file the game reads for PATH: FileEntry_HashPath into pc.idx (a
 * one-file bucket takes any path, a list sub-entry checks its (char, pos)
 * pairs; FileEntry.c:347-385), as romfs_read resolves it; -1 when PATH
 * resolves to no file or to one that is not an EFX file. */
int kit_efx_find(const char *path);
/* The file at pc.idx bucket SLOT, sub-entry SUB (-1 for a one-file bucket), or -1. */
int kit_efx_at(int slot, int sub);

/* Candidate names: the paths of kit_efx_path for every kind, language and
 * number 0-999 that resolve to FILE, in ffta2efx.candidate_names order
 * (c_all, c_all_title, worldmap and auction by language, event, map_common
 * and magic by number, titleloop by language and number). Because pc.idx
 * hashes paths into 1024 buckets (docs/formats/archive.md), these are
 * candidates, not proof: 420 of the 421 files have at least one; pc.bin
 * file 590.0 has none and is reached only through kit_efx_at / its index. */
int kit_efx_name_count(int file);
const char *kit_efx_name(int file, int i);

/* The file's bytes inside the ROM image (not a copy; valid until the next
 * kit_open), or NULL. */
const unsigned char *kit_efx_bytes(int file, unsigned int *size);

/* -------------------------------------------------------- container */

/* Payload kinds of the 0xb00 resource chunk (Efx_ReadOrCreateResourcePayload.c:50-93). */
enum {
    KIT_EFX_SPRITE = 0x50, KIT_EFX_SEQUENCE = 0x51, KIT_EFX_TEXTURE = 0x52, KIT_EFX_MESH = 0x54,
    KIT_EFX_COLOR = 0x5b, KIT_EFX_OAM = 0x5c, KIT_EFX_BG3 = 0x5d
};

/* The container: magic "EFX0010\0" (version 10; "EFX0009\0", "EFX0008\0" are
 * also accepted, Efx_ParseResource.c:39-48), 8 header bytes with no reader,
 * then chunks from offset 16 to the end of the file (:49-52, :249-252):
 * s32 length (header included, at least 16 here, ffta2efx.EfxFile), u16
 * class (only 0x100 is parsed, Efx_ParseResourceChunk.c:9-17), u16 type, u32
 * offset word, body. A chunk running past the file, or a last chunk not
 * ending exactly at the end, fails the file. Payloads are the class 0x100,
 * type 0xb00 chunks: body s16 key id, u8 kind, u8 number, payload
 * (Efx_ReadOrCreateResourcePayload.c:44-50). Counts by kind. */
typedef struct {
    int slot, sub;             /* pc.idx place (kit_efx_info); -1, -1 from kit_efx_data_info */
    unsigned int size;         /* file bytes */
    int version;               /* 10, 9 or 8 */
    int chunks;                /* every chunk, any class and type */
    int textures, sprites, sequences, meshes, colors, oams, bg3s;
    int names;                 /* kit_efx_name_count (kit_efx_info); 0 from kit_efx_data_info */
} KitEfxInfo;

int kit_efx_data_info(const unsigned char *d, unsigned int size, KitEfxInfo *out);
int kit_efx_info(int file, KitEfxInfo *out);

/* Payload I (0 ..) of KIND in file order. */
typedef struct {
    int id;                    /* s16 key id (0 in every ROM payload) */
    int kind, number;          /* key kind and resource number */
    unsigned int chunk;        /* chunk offset in the file */
    unsigned int payload;      /* payload offset: chunk + 16 */
    unsigned int end;          /* chunk end: payload reads stop here */
} KitEfxPayload;

int kit_efx_data_payload(const unsigned char *d, unsigned int size, int kind, int i, KitEfxPayload *out);
/* The payload of KIND whose key is (0, KIND, NUMBER), as
 * Efx_FindResourceNodeByKeyParts looks it up; a later chunk of the same key
 * refills the node (Efx_ReadOrCreateResourcePayload.c:46), so the last one
 * in the file. -1 when the file has none. */
int kit_efx_data_find(const unsigned char *d, unsigned int size, int kind, int number);

/* --------------------------------------------------------- textures */

/* 0x52 texture (Efx_ReadTextureResourcePayload.c): u8 format code (:34;
 * 0xff = no texture, :37), u8 unread, u8 palette code (:38), u8 unread, u16
 * width, u16 height (:39-40), 8 bytes stored with no reader (:41-42), then
 * from +16 the palette (if the code is not 0: code << 6 bytes for formats
 * 0, 0x80; << 10 for 1, 0x81; code * 2 for 6, 7, 8; another format with a
 * palette code fails, :46-52) and the texels (width * height / 2 for 0, x1
 * for 1, 6, 7, /4 for 8, x2 for 2, x3 for 3, x4 for 4, 0x80, 0x81, :62-70;
 * any other format reads no texels). Both must lie inside the chunk. */
typedef struct {
    int number;                /* key number */
    int format;                /* the file's format code */
    int gx;                    /* GX format: 6 (A5I3) for 6, 1 (A3I5) for 7, 5 (4x4) for 8, else 0 (:83-88) */
    int width, height;
    int palette_code;
    unsigned int palette_offset, palette_bytes;   /* in the file */
    unsigned int texel_offset, texel_bytes;
} KitEfxTexture;

int kit_efx_data_texture(const unsigned char *d, unsigned int size, int i, KitEfxTexture *out);
/* Texture I as an owned WIDTH x HEIGHT image, texels row-major one byte
 * each. Formats 6 and 7 (the two in the ROM: 1534 and 486 of 2020,
 * efx.md "0x52 texture"): colour = palette[index], index and alpha by the
 * DS texture format (GBATEK): A5I3 index bits 0-2, alpha a5 = bits 3-7,
 * a5 * 255 / 31; A3I5 index bits 0-4, alpha a3 = bits 5-7, a3 * 255 / 7
 * (ffta2sprite.texel_rgba, the oracle's rule; kit_map widens a3 to 5 bits
 * first, GBATEK's 3D rule, which gives slightly different middle alphas).
 * Colour 0 is not transparent: the sprite draw sets transparentPaletteZero
 * 0 (Efx_DrawSpriteResourceFrame.c:131, :218). Fails for any other format,
 * a size outside 1..1024, or a palette with fewer colours than the format
 * indexes (8, 32; the ROM's have exactly that). */
int kit_efx_data_texture_image(const unsigned char *d, unsigned int size, int i, KitBitmap *out);

/* ---------------------------------------------------------- sprites */

/* 0x50 sprite (Efx_ReadSpriteResourcePayload.c): u16 record count (:13),
 * u8 texture count (:14), u8 with no reader (:15), u32 logical frame count
 * (:16), 0x70-byte frame records (:18-32), then one texture number per
 * texture (:33-34): texture k is the 0x52 payload with key (0, 0x52,
 * number) (:40). */
typedef struct {
    int number;
    int records, textures, logical_frames;
    int byte3;
} KitEfxSprite;

int kit_efx_data_sprite(const unsigned char *d, unsigned int size, int i, KitEfxSprite *out);
/* Texture number K of sprite I. */
int kit_efx_data_sprite_texture_number(const unsigned char *d, unsigned int size, int i, int k);

/* Frame record R of sprite I (efx.md "Frame record"). */
typedef struct {
    int x[4], y[4], z[4];      /* quad vertex s32 x, y, z at +0x00, +0x10, +0x20, +0x30
                                * (Efx_DrawSpriteResourceFrame.c:99-102) */
    int u[4], v[4];            /* s32 u, v per vertex at +0x40, fx12 of the texture size (below) */
    unsigned int rgba;         /* +0x60 modulation bytes R, G, B, A; alpha <= 1 skips it (:112-113) */
    int flags;                 /* +0x6c: bit 0 starts a logical frame, bit 1 ends a multi-record
                                * frame (Efx_GetSpriteFrameByIndex.c:24-27; Efx_DrawSpriteResourceFrame.c:311-313) */
    int texture_index;         /* +0x6d into the sprite's texture list (Efx_GetSpriteFrameTextureInfo.c:6) */
    int texture;               /* the texture payload index (kit_efx_data_find), -1 when not in the file */
    UiRect src;                /* the uv box in texels (below); zero when TEXTURE is -1 */
} KitEfxSpriteRecord;

int kit_efx_data_sprite_record(const unsigned char *d, unsigned int size, int i, int r, KitEfxSpriteRecord *out);
/* Logical frame F of sprite I: its first record (the F-th with flag bit 0,
 * Efx_GetSpriteFrameByIndex.c:22-27) in *FIRST and its records in *COUNT
 * (the draw goes on to the next record while the current one lacks bit 1
 * and the next one lacks bit 0, Efx_DrawSpriteResourceFrame.c:310-314).
 * Returns *FIRST. */
int kit_efx_data_sprite_frame(const unsigned char *d, unsigned int size, int i, int f, int *first, int *count);
/* The picture of record R: its uv box of its texture. Texture coordinates
 * are u << widthExponent (and v << heightExponent; Efx_DrawSpriteResourceFrame.c:192-202,
 * :291-299), the exponent the least e with size <= 2^e
 * (Efx_GetTextureDimensionExponent.c:6-17, EfxTextureResourceHeapId.c:141-142),
 * and the queue writes them >> 8 into TEXCOORD
 * (ov000/GraphicsCommandPrimitiveQueueRuntime.c:667-672, :1155-1164), which
 * holds 1/16 texels (GBATEK): a texel is (u << e) >> 12, so 0x1000 is the
 * texture's full size. SRC is the box from the least to the greatest of
 * the four vertices, rounded out to whole texels. Texels outside the
 * texture repeat mirrored: the material sets repeat 3 and flip 3
 * (Efx_DrawSpriteResourceFrame.c:129-130, :216-217; GBATEK: repeat S and
 * T with flip). The image is the texture's decode (kit_efx_data_texture_image)
 * cropped to SRC; how the quad's vertices, the record colour and the
 * element's draw flags (the doubled shifts of :67-94) change it is not
 * applied. Fails when the texture is not in the file, its size is not a
 * power of two, or the box is empty or wider than 2048 texels. */
int kit_efx_data_sprite_image(const unsigned char *d, unsigned int size, int i, int r, KitBitmap *out);

/* ---------------------------------------------------- colour transfer */

/* 0x5b colour transfer (Color_ReadTransferResourcePayload.c): u16 at +0,
 * u8 at +2 (stored, :21-22), u32 byte count (:23), the bytes (:26). */
typedef struct {
    int number;
    int word0, byte2;
    unsigned int data_offset, data_bytes;
} KitEfxColor;

int kit_efx_data_color(const unsigned char *d, unsigned int size, int i, KitEfxColor *out);

/* ------------------------------------------------------ OAM sprites */

/* 0x5c OAM sprite (Efx_ReadOamSpriteResourcePayload.c): u8 frame count
 * (:42); per frame a u8 part count (:53) and 20-byte parts (:64-68); then
 * a u32 graphics byte count and the graphics (:77-80). */
typedef struct {
    int number;
    int frames, parts;         /* parts: over every frame */
    unsigned int graphics_offset, graphics_bytes;
} KitEfxOam;

/* One 20-byte part as the reader copies it into OamSpritePart
 * (include/oam_sprite.h:8-23): bytes 0-9, 11-13, 15-17 (:65-67). */
typedef struct {
    int x, y;                  /* s16 at 0, 2 (EfxElementOamSprites.c:116-117) */
    int affine, unk05, hflip, vflip, double_size, unk09;   /* bytes 4-9 (:92, Oam_PackTransformFlags) */
    int color_mode;            /* byte 11: attribute 0 bit 13, 1 = 256 colours (:155, :159) */
    int shape, size;           /* bytes 12, 13 (:91, Oam_PackShapeAndSize) */
    int palette;               /* byte 15: attribute 2 bits 12-15 (:153, :165) */
    int tile;                  /* u16 at 16: attribute 2 base (:154, :165) */
    int w, h;                  /* pixels from shape and size (DS OBJ table, GBATEK); 0 for shape 3 */
} KitEfxOamPart;

int kit_efx_data_oam(const unsigned char *d, unsigned int size, int i, KitEfxOam *out);
/* Parts of frame F of OAM sprite I. */
int kit_efx_data_oam_frame_parts(const unsigned char *d, unsigned int size, int i, int f);
int kit_efx_data_oam_part(const unsigned char *d, unsigned int size, int i, int f, int p, KitEfxOamPart *out);
/* The colour transfer payload an element record pairs with OAM sprite I:
 * the first element chunk (class 0x100, type 0xa00) of kind 0xd whose
 * record names this sprite's number at +0x151 names the colour transfer
 * number at +0x150 (EfxElementResource_RelocateOamSpriteChannels.c:19-20;
 * efx.md "Element record", kind 0xd); its payload index, or -1. */
int kit_efx_data_oam_color(const unsigned char *d, unsigned int size, int i);
/* Frame F of OAM sprite I composed from its parts with the colours of
 * colour transfer payload COLOR (-1: kit_efx_data_oam_color), as the main
 * engine draws the OAM entries EfxElement_DrawOamSprites writes:
 *   tiles: attribute 2 = baseAttribute2 | bank << 12, nothing added
 *     (EfxElementOamSprites.c:153-165; OamEffectStaging.c:101-113); 1D OBJ
 *     mapping with 32-byte steps (DISPCNT bit 4 set, bits 20-21 clear in
 *     every layout, Graphics_ConfigureDisplayLayout.c:84, :142), so tile N
 *     is OBJ VRAM byte 32 N; the graphics go to OBJ VRAM at the heap 4
 *     offset (Efx_ReadOamSpriteResourcePayload.c:82-84; transfer 0x13 =
 *     GX_LoadOBJ, GraphicsTransferOperations.c:62). The kit takes the
 *     graphics at offset 0: heap 4 starts at 0 (GraphicsHeap_Init.c:203-204),
 *     allocates first fit from the head (GraphicsHeapSubBgCharacterRuntime.c:112-127,
 *     Heap_FindFreeRegion.c:8-16, Heap_AllocHead.c:17-29) and has no other
 *     user, so the first OAM sprite loaded lands there; whether two are ever
 *     loaded at once is not established (no ROM file has two);
 *   colours: the colour transfer bytes go to OBJ palette offset 0 the same
 *     way (heap 5, ColorTransfer.c:26, :39, transfer 14 = GX_LoadOBJPltt);
 *     colour mode 1 indexes all 256 colours (extended OBJ palettes unused),
 *     mode 0 takes 16 from bank PALETTE; colour 0 transparent (GBATEK); the
 *     element's colour modulation (ColorTransfer.c:61-73) is not applied;
 *   shape and size give the part size (GBATEK OBJ table); flips without
 *     affine; an affine part is drawn untransformed (its matrix is the
 *     element's rotation and scale), centred in its doubled box when double
 *     size is set; double size without affine hides the part (GBATEK); the
 *     4-part scale nudge (EfxElementOamSprites.c:95-115), blending and the
 *     semi-transparent mode (0x400, :159) are not applied;
 *   part 0 is in front (OAM order).
 * The image is the drawn parts' bounding box; *ORIGIN_X, *ORIGIN_Y is the
 * sprite's position (part offset 0, 0) inside it. Fails for a tile past
 * the graphics or a colour past the transfer. Frame F is what an element
 * with frame number F + 1 draws (EfxElement_UpdateOamSpriteCurves.c:81). */
int kit_efx_data_oam_image(const unsigned char *d, unsigned int size, int i, int f, int color, KitBitmap *out,
                           int *origin_x, int *origin_y);

/* -------------------------------------------------------------- BG3 */

/* 0x5d BG3 (Efx_ReadBg3ResourcePayload.c): u32 width, u32 height, u16
 * screen format, u32 data byte count (:12-15); format 8 adds a 0x200-byte
 * palette before the data (:17-24). */
typedef struct {
    int number;
    unsigned int width, height;
    int format;
    unsigned int palette_offset, palette_bytes;   /* 0, 0 unless format 8 */
    unsigned int data_offset, data_bytes;
} KitEfxBg3;

int kit_efx_data_bg3(const unsigned char *d, unsigned int size, int i, KitEfxBg3 *out);
/* BG3 I as the main engine shows it: format 8 at 128 x 128 or 256 x 256 is
 * a 256-colour affine bitmap BG (BG3CNT bit 7 set, bit 2 clear, size 0 or
 * 0x4000, EfxElement_InitializeBg3.c:20-25; BG mode 5,
 * Graphics_ConfigureDisplayLayout.c:53), the data copied unchanged to BG
 * VRAM offset 0 (EfxElement_QueueBg3ResourceUploads.c:14; GX_LoadBG3Scr.c:8-13;
 * G2_GetBG3ScrPtr.c:15-19) and the palette to BG palette 0
 * (EfxElement_QueueBg3ResourceUploads.c:11; GX_LoadBGPltt.c:10-13). Pixel
 * (x, y) is data byte y * width + x, colour palette[byte], byte 0
 * transparent (GBATEK, bitmap BG). The palette as stored: the element's
 * colour modulation (EfxElement_ModulateAndQueueBgPalette.c:22-31) leaves it
 * unchanged at full colour and is not applied. Fails for another format or
 * size, or data shorter than width * height. */
int kit_efx_data_bg3_image(const unsigned char *d, unsigned int size, int i, KitBitmap *out);

/* ----------------------------------------------------- from the ROM */

/* The kit_efx_data_* calls over file FILE (kit_efx_bytes). */
int kit_efx_payload(int file, int kind, int i, KitEfxPayload *out);
int kit_efx_texture(int file, int i, KitEfxTexture *out);
int kit_efx_texture_image(int file, int i, KitBitmap *out);
int kit_efx_sprite(int file, int i, KitEfxSprite *out);
int kit_efx_sprite_record(int file, int i, int r, KitEfxSpriteRecord *out);
int kit_efx_sprite_frame(int file, int i, int f, int *first, int *count);
int kit_efx_sprite_image(int file, int i, int r, KitBitmap *out);
int kit_efx_color(int file, int i, KitEfxColor *out);
int kit_efx_oam(int file, int i, KitEfxOam *out);
int kit_efx_oam_part(int file, int i, int f, int p, KitEfxOamPart *out);
int kit_efx_oam_image(int file, int i, int f, int color, KitBitmap *out, int *origin_x, int *origin_y);
int kit_efx_bg3(int file, int i, KitEfxBg3 *out);
int kit_efx_bg3_image(int file, int i, KitBitmap *out);

#endif
