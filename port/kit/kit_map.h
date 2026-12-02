/* Battle map textures: map/rom/MapCtrl.bin and the MapData, TexData and
 * PlttData idx/pak pairs (docs/formats/map.md, archive.md "idx + pak";
 * tools/ffta2map.py is the reference and the test oracle). Textures only:
 * the quads, tiles, animations, environment and cutouts of a MapData file
 * are not drawn here (the quads are read for one thing, the palette that
 * goes with each texture).
 *
 * Standalone, like the rest of the kit: a ROM in (kit_open), pixels out.
 * Images are owned (KitBitmap, kit_draw.h: the caller frees them), RGBA8
 * 0xAABBGGRR premultiplied, palette colours through ui_rgb555. Every call
 * returns 0 (or a count, or an index) on success and -1 on a bad index or
 * malformed data, with every output zeroed; nothing is read outside the
 * file it comes from. Sources are src/main.
 *
 * How the game loads map record R (Map_StepResourceLoadState,
 * MapResourceLoad.c:69-247; map.md "Loading"):
 *   MapData entry R (:127-130);
 *   TexData entry = the sum of texture_entries over records 0..R-1 (:138-153);
 *   PlttData entry = the sum of palette_entries over records 0..R-1, plus
 *     the palette variant when it is below R's palette_entries (:162-174);
 *   texture_bytes bytes of the TexData entry to texture VRAM offset 0, and
 *   palette_bytes bytes of the PlttData entry to palette VRAM 0x2e00
 *   (:178-211; bases Map_ResetViewAndRenderState.c:37-40).
 * A texture is a TEX descriptor of the MapData file: a view of those
 * texels in one size and DS texture format; every descriptor of a map
 * reads the same bytes (offset 0 in all 268), so one map's textures are
 * the same texels in different formats (map.md:186-196). */
#ifndef PORT_KIT_MAP_H
#define PORT_KIT_MAP_H

#include "kit_draw.h"

/* ---------------------------------------------------------- records */

/* MapCtrl.bin: u8 record count at 0x11 (MapResourceLoad.c:347), records of
 * 0x14 bytes from 0x14 (map.md "MapCtrl.bin"). -1 without a ROM or when
 * the records run past the file. */
int kit_map_count(void);

typedef struct {
    int map_id;                  /* u16 at +0: the id Map_RequestLoad matches (MapResourceLoad.c:341) */
    int texture_entries;         /* u8 at +2: TexData entries (MapResourceLoad.c:142) */
    int palette_entries;         /* u8 at +3: PlttData entries, the palette variants (:166, :170) */
    unsigned int texture_bytes;  /* u32 at +4: texel bytes uploaded (:180, :189) */
    int palette_bytes;           /* u16 at +8: palette bytes uploaded (:191, :201) */
    int texdata_entry;           /* the TexData entry loaded (:138-153) */
    int plttdata_entry;          /* the PlttData entry of variant 0 (:162-174) */
    int variants;                /* palette variants a decode accepts: palette_entries, at least 1
                                  * (with 0 the game loads plttdata_entry, :170) */
    int textures, palettes;      /* TEX and PLTT descriptors of its MapData entry; -1 from
                                  * kit_map_ctrl_record, which has no MapData */
} KitMapRecord;

int kit_map_record(int rec, KitMapRecord *out);
/* The record Map_RequestLoad picks for MAP_ID: the first whose id equals
 * it (MapResourceLoad.c:337-349), or -1. (On no match the game keeps
 * record 0, :337-338; a catalog wants to know there is none.) */
int kit_map_find(int map_id);

/* --------------------------------------------------------- textures */

/* The DS texture formats (TEXIMAGE_PARAM bits 26-28; gMapTextureFormatMap
 * is the identity, MapTextureGeometry.c:77). The battle maps use 1, 4 and
 * 6 only (268 TEX descriptors: 234 of format 4, 19 of 6, 15 of 1; map.md:192-194);
 * those are the formats kit_map_texture decodes. The others are listed
 * for KitMapTexture.format and fail to decode. */
enum {
    KIT_MAP_A3I5 = 1,     /* 8 bits: colour index bits 0-4, alpha bits 5-7 */
    KIT_MAP_PLTT4 = 2,
    KIT_MAP_PLTT16 = 3,
    KIT_MAP_PLTT256 = 4,  /* 8 bits: colour index */
    KIT_MAP_COMP4X4 = 5,
    KIT_MAP_A5I3 = 6,     /* 8 bits: colour index bits 0-2, alpha bits 3-7 */
    KIT_MAP_DIRECT = 7,
};

/* TEX section (map.md "TEX: texture descriptors"): u8 count at +8,
 * 12-byte descriptors from +0x10. */
typedef struct {
    int width, height;    /* texels: 8 << the size code from the lowest set bit of the u16 at
                           * +0 (+2) shifted right 3, 8 when none in 8 tries
                           * (Map_ConfigureTextureImageParameters, MapTextureGeometry.c:17-41) */
    int format;           /* u8 at +4: the DS format (above; :42-53) */
    unsigned int offset;  /* u32 at +8: texel bytes from texture VRAM 0, the base the game passes
                           * (:49, :52); the address register drops its low 3 bits (:53) */
    int rows;             /* rows of the texture the upload fills: (texture bytes - offset) /
                           * (width x bytes a texel), at most HEIGHT; the decoded image's height.
                           * 0 for format 0 and 5. What VRAM holds past the upload is not
                           * established, so those rows are not decoded. */
    int colors;           /* colours a texel can index: 32 (format 1), 4, 16, 256, 8 (format 6);
                           * 0 for formats 0, 5, 7 */
    int transparent0;     /* 1 when colour index 0 is transparent: set exactly when the format
                           * is 4 (MapTextureGeometry.c:43-44, bit 29 at :53) */
    int palette;          /* the PLTT descriptor that goes with it: the +0x33 index of the
                           * first quad (PRTS, file order) whose +0x32 index is this
                           * descriptor; -1 when no quad names it. This is data the quads
                           * carry, not a field of the descriptor. The game binds one
                           * (TEX, PLTT) pair per group, from the group's first sorted quad
                           * (Map_DrawBatchedLayerQuads.c:87-89,
                           * Map_DrawLayerQuadsIndividually.c:105-106), so 9715 quads draw
                           * with descriptors other than their own, whose contents are
                           * equal (map.md:161-167). In the ROM the quads naming a descriptor
                           * all name one PLTT descriptor, every descriptor is named, and
                           * where the game binds a descriptor it binds it with that PLTT
                           * descriptor (kit_map_test, from ffta2map's quads and
                           * drawn_descriptors); the TEX and PLTT formats of every quad agree
                           * (ffta2map.py check, map.md:349). */
} KitMapTexture;

/* PLTT section (map.md "PLTT: palette descriptors"): u8 count at +8,
 * 4-byte descriptors from +0x10. */
typedef struct {
    int format;           /* u8 at +0: selects the base shift (MapTextureGeometry.c:65, :70-71) */
    int offset;           /* u16 at +2: bytes added to palette VRAM 0x2e00 (:66, :72) */
    int start;            /* the first colour's byte in the uploaded palette: the base register
                           * holds (0x2e00 + offset) >> 4, >> 3 for format 2 (:70-72), so the
                           * offset rounded down to 16 (8) bytes */
} KitMapPalette;

/* Texture TEX (0 .. textures - 1) of record REC. */
int kit_map_texture_info(int rec, int tex, KitMapTexture *out);
/* PLTT descriptor PAL (0 .. palettes - 1) of record REC. */
int kit_map_palette_info(int rec, int pal, KitMapPalette *out);

/* Texture TEX of record REC decoded with its palette (KitMapTexture.palette)
 * from palette variant VARIANT (0 .. variants - 1): an owned WIDTH x ROWS
 * image the caller frees with kit_bitmap_free.
 *
 * Texels (one byte each in formats 1, 4, 6), colours and alpha:
 *   format 4: colour = palette[t]; t = 0 transparent (transparent0 above),
 *             else opaque;
 *   format 1 (A3I5): colour = palette[t & 31]; alpha a3 = t >> 5 widened to
 *             5 bits as a3 * 4 + a3 / 2;
 *   format 6 (A5I3): colour = palette[t & 7]; alpha a5 = t >> 3;
 *   a 5-bit alpha is a5 * 255 / 31.
 * The alpha rules are the DS hardware's (GBATEK, as ffta2map.texel_rgba,
 * ffta2map.py:550-565); no game code computes them. port/ui/art.c (UI
 * textures) widens A3I5 alpha as a3 * 255 / 7 instead; for a map texture
 * the kit follows ffta2map, its oracle. Colour 0 of formats 1 and 6 is
 * not transparent (bit 29 is clear for them). The colours come from the
 * palette descriptor's START in the PlttData entry; the descriptor's
 * colours must lie inside the palette bytes uploaded (they do in every
 * map and variant, map.md:209-211), else -1. Fails for a texture with no
 * palette, a format other than 1, 4 and 6, or no rows. */
int kit_map_texture(int rec, int tex, int variant, KitBitmap *out);
/* The same with PLTT descriptor PAL instead of the texture's own. */
int kit_map_texture_with(int rec, int tex, int pal, int variant, KitBitmap *out);

/* ------------------------------------------------ from given bytes */

/* The same reads over bytes the caller holds (a copy, a truncated or
 * edited file), for tests and tools. CTRL is a MapCtrl.bin, MAPDATA one
 * MapData entry. kit_map_ctrl_record leaves textures and palettes -1. */
int kit_map_ctrl_count(const unsigned char *ctrl, unsigned int size);
int kit_map_ctrl_record(const unsigned char *ctrl, unsigned int size, int rec, KitMapRecord *out);
/* MapData's sections are walked as Map_InitializeResourceSectionsAndAnimations
 * does (:30-45): the first at the u8 at 0x10, the u8 at 0x11 of them, each a
 * 4-byte tag and a u32 size that includes those 8 bytes; a later section of
 * a tag replaces an earlier one; tags PRTS PANL "TEX " PLTT ANIM BACK CLIP
 * (gMapResourceSectionTags, map.md:92-97). Any section running past SIZE,
 * or a PRTS, TEX or PLTT table running past its section, fails the file. */
int kit_map_data_textures(const unsigned char *mapdata, unsigned int size);
int kit_map_data_palettes(const unsigned char *mapdata, unsigned int size);
/* TEXTURE_BYTES is the upload the rows are measured against. */
int kit_map_data_texture(const unsigned char *mapdata, unsigned int size, int tex, unsigned int texture_bytes,
                         KitMapTexture *out);
int kit_map_data_palette(const unsigned char *mapdata, unsigned int size, int pal, KitMapPalette *out);
/* Decode T over TEXELS (TEXEL_BYTES uploaded) with the colours of P in
 * PALETTE (PALETTE_BYTES uploaded), by the rules of kit_map_texture. The
 * rows are measured again against TEXEL_BYTES. */
int kit_map_decode(const KitMapTexture *t, const KitMapPalette *p, const unsigned char *texels,
                   unsigned int texel_bytes, const unsigned char *palette, unsigned int palette_bytes,
                   KitBitmap *out);

#endif
