/* The sub screen's menu graphics (kit_nc.h). Readers follow the game's
 * loaders line by line (cited below); the formats of the DS hardware they
 * feed (text BG entries, OBJ attributes, 4/8bpp tiles) are GBATEK's. */
#include "kit_nc.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

static unsigned int rd16(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}

static unsigned int rd32(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
}

/* ------------------------------------------------------------ language */

static const char *const LANG_CODE[KIT_NC_LANGS] = {"us", "de", "es", "fr"};
static int lang;

int kit_nc_set_language(int l)
{
    if (l < 0 || l >= KIT_NC_LANGS)
        return -1;
    lang = l;
    return 0;
}

int kit_nc_language(void)
{
    return lang;
}

/* ------------------------------------------------------------ kinds */

#define P KIT_NC_PALETTE
#define C KIT_NC_CHARACTER
#define M KIT_NC_TILEMAP
#define S KIT_NC_SPRITE
/* The reader per entry. Every row is the loader that opens the entry with
 * MenuGraphics_BeginResourceLoad and finishes it:
 *   0x00-0x0a unit strip: MenuGraphicsUnitStripDisplayRuntime.c (KIT_NC_SCENE table)
 *   0x0b-0x10 sub-screen menu: MenuGraphicsSubScreenMenuRuntime.c:155-169
 *   0x11-0x24 sub tilemap scene: MenuGraphicsSubTilemapSceneRuntime.c:261-282;
 *             0x20 is opened by no code (the BG1 variant 0x16 + v, v <= 9,
 *             :270-276) and has a tilemap's shape
 *   0x25-0x44 item info: ItemInfoDetailView.c, ItemInfoEquipmentPermissionView.c
 *   0x45-0x49 shop preview: ov008/ShopSubDisplayPreview.c
 *   0x4a-0x4e title: ov010/TitleOverlayRuntime.c
 *   0x4f-0x57 auction (ov004, ov005) and mini world map (ov006)
 * (scene table below for the exact lines). Each kind is also the one
 * layout whose sizes add up to the entry (ffta2sprite.NcEntry; the oracle
 * checks it). */
static const unsigned char KIND[KIT_NC_ENTRIES] = {
    /* 0x00 */ P, C, M, M, P, S, M, P, S, M, P,
    /* 0x0b */ P, C, M, M, P, S,
    /* 0x11 */ P, P, C, C,
    /* 0x15 */ M, M, M, M, M, M, M, M, M, M, M, M, M, M,
    /* 0x23 */ P, S,
    /* 0x25 */ P, C, M, M, M, P, S,
    /* 0x2c */ M, M, M, M, M, M, M, M, M, M, M, M, M, M, M, M, M, M, M, M,
    /* 0x40 */ C, P, C, M, M,
    /* 0x45 */ P, C, M, P, S,
    /* 0x4a */ P, C, C, M, M,
    /* 0x4f */ C, P, P, S, M, M, M, M, P,
};
#undef P
#undef C
#undef M
#undef S

int kit_nc_kind(int entry)
{
    return entry >= 0 && entry < KIT_NC_ENTRIES ? KIND[entry] : KIT_NC_NONE;
}

/* ------------------------------------------------------------ layout */

int kit_nc_layout(const unsigned char *d, unsigned int size, int kind, KitNcLayout *out)
{
    KitNcLayout l;
    memset(&l, 0, sizeof l);
    if (out)
        memset(out, 0, sizeof *out);
    if (!d || !out)
        return -1;
    l.kind = kind;
    switch (kind) {
    case KIT_NC_PALETTE:
        /* MenuGraphics_FinishResourceLoad.c:20-24 */
        if (size < 12)
            return -1;
        l.words[0] = rd32(d), l.words[1] = rd32(d + 4);
        l.data_offset = 12, l.data_size = rd32(d + 8);
        break;
    case KIT_NC_CHARACTER:
    case KIT_NC_TILEMAP:
        /* MenuGraphics_FinishCharacterLoad.c:17-28, FinishTilemapLoad.c:22-33 */
        if (size < 16)
            return -1;
        l.words[0] = rd32(d), l.words[1] = rd32(d + 4), l.words[2] = rd32(d + 8);
        l.data_offset = 16, l.data_size = rd32(d + 12);
        break;
    case KIT_NC_SPRITE: {
        /* MenuGraphics_FinishSpriteLoad.c:29-60: list count; per list 4
         * bytes (byte 0 the sprite count, :37-39) and 20 bytes a sprite
         * (:49); then a word and the texel byte count (:57-58) */
        if (size < 4)
            return -1;
        unsigned long long q = 4, lists = rd32(d);
        if (lists > (size - 4) / 4)
            return -1;
        for (unsigned long long i = 0; i < lists; i++) {
            if (q + 4 > size)
                return -1;
            q += 4 + 20ull * d[q];
        }
        if (q + 8 > size)
            return -1;
        l.list_count = (unsigned int)lists, l.lists_offset = 4;
        l.words[0] = rd32(d + q);
        l.data_offset = (unsigned int)q + 8, l.data_size = rd32(d + q + 4);
        break;
    }
    default:
        return -1;
    }
    if ((unsigned long long)l.data_offset + l.data_size > size)
        return -1;
    if (kind == KIT_NC_PALETTE && (l.data_size & 1))
        return -1;
    if (kind == KIT_NC_TILEMAP && (l.data_size & 1))
        return -1;
    *out = l;
    return 0;
}

/* ------------------------------------------------------------ entry cache */

typedef struct {
    int tried, ok;
    unsigned char *d;
    unsigned int n;
    KitNcLayout layout;
    unsigned int *list_off;    /* sprite: offset of each list header */
    unsigned int *rgba;        /* palette: colours */
    unsigned short *bgr;       /* palette: stored colours, aligned */
    unsigned short *map;       /* tilemap: entries, aligned */
} Entry;

static Entry entries[KIT_NC_LANGS][KIT_NC_ENTRIES];

static const Entry *entry_get(int entry)
{
    if (entry < 0 || entry >= KIT_NC_ENTRIES)
        return NULL;
    Entry *e = &entries[lang][entry];
    if (e->tried)
        return e->ok ? e : NULL;
    e->tried = 1;
    char idx[48], pak[48];
    snprintf(idx, sizeof idx, "menu/nc_rom/%s/nc_rom.idx", LANG_CODE[lang]);
    snprintf(pak, sizeof pak, "menu/nc_rom/%s/nc.pak", LANG_CODE[lang]);
    e->d = romfs_pak_entry(idx, pak, entry, &e->n);
    if (!e->d || kit_nc_layout(e->d, e->n, KIND[entry], &e->layout) != 0)
        return NULL;
    const unsigned char *p = e->d + e->layout.data_offset;
    if (KIND[entry] == KIT_NC_PALETTE) {
        unsigned int n = e->layout.data_size / 2;
        e->rgba = malloc((n ? n : 1) * sizeof *e->rgba);
        e->bgr = malloc((n ? n : 1) * sizeof *e->bgr);
        if (!e->rgba || !e->bgr)
            return NULL;
        for (unsigned int i = 0; i < n; i++)
            e->bgr[i] = (unsigned short)rd16(p + 2 * i), e->rgba[i] = ui_rgb555(e->bgr[i]);
    } else if (KIND[entry] == KIT_NC_TILEMAP) {
        unsigned int n = e->layout.data_size / 2;
        e->map = malloc((n ? n : 1) * sizeof *e->map);
        if (!e->map)
            return NULL;
        for (unsigned int i = 0; i < n; i++)
            e->map[i] = (unsigned short)rd16(p + 2 * i);
    } else if (KIND[entry] == KIT_NC_SPRITE) {
        unsigned int n = e->layout.list_count;
        e->list_off = malloc((n ? n : 1) * sizeof *e->list_off);
        if (!e->list_off)
            return NULL;
        unsigned int q = e->layout.lists_offset;
        for (unsigned int i = 0; i < n; i++)
            e->list_off[i] = q, q += 4 + 20 * e->d[q];
    }
    e->ok = 1;
    return e;
}

int kit_nc_entry_layout(int entry, KitNcLayout *out)
{
    const Entry *e = entry_get(entry);
    if (out)
        memset(out, 0, sizeof *out);
    if (!e || !out)
        return -1;
    *out = e->layout;
    return 0;
}

static const Entry *entry_of(int entry, int kind)
{
    return kit_nc_kind(entry) == kind ? entry_get(entry) : NULL;
}

int kit_nc_palette(int entry, const unsigned int **colors, const unsigned short **bgr555, int *count)
{
    const Entry *e = entry_of(entry, KIT_NC_PALETTE);
    if (colors)
        *colors = NULL;
    if (bgr555)
        *bgr555 = NULL;
    if (count)
        *count = 0;
    if (!e)
        return -1;
    if (colors)
        *colors = e->rgba;
    if (bgr555)
        *bgr555 = e->bgr;
    if (count)
        *count = (int)(e->layout.data_size / 2);
    return 0;
}

int kit_nc_character(int entry, const unsigned char **data, unsigned int *size)
{
    const Entry *e = entry_of(entry, KIT_NC_CHARACTER);
    if (data)
        *data = NULL;
    if (size)
        *size = 0;
    if (!e)
        return -1;
    if (data)
        *data = e->d + e->layout.data_offset;
    if (size)
        *size = e->layout.data_size;
    return 0;
}

int kit_nc_tilemap(int entry, const unsigned short **map, int *count)
{
    const Entry *e = entry_of(entry, KIT_NC_TILEMAP);
    if (map)
        *map = NULL;
    if (count)
        *count = 0;
    if (!e)
        return -1;
    if (map)
        *map = e->map;
    if (count)
        *count = (int)(e->layout.data_size / 2);
    return 0;
}

/* ------------------------------------------------------------ image cache */

typedef struct {
    int key[8];
    UiImage img;
    int ox, oy;
} Image;

static Image *images;
static int image_count, image_cap;

static const Image *image_find(const int key[8])
{
    for (int i = 0; i < image_count; i++)
        if (memcmp(images[i].key, key, sizeof images[i].key) == 0)
            return &images[i];
    return NULL;
}

/* Takes ownership of PX (freed on failure). */
static const Image *image_add(const int key[8], unsigned int *px, int w, int h, int ox, int oy)
{
    if (image_count == image_cap) {
        int cap = image_cap ? 2 * image_cap : 64;
        Image *grown = realloc(images, (size_t)cap * sizeof *grown);
        if (!grown) {
            free(px);
            return NULL;
        }
        images = grown, image_cap = cap;
    }
    Image *m = &images[image_count++];
    memcpy(m->key, key, sizeof m->key);
    m->img = (UiImage){w, h, px};
    m->ox = ox, m->oy = oy;
    return m;
}

/* ------------------------------------------------------------ sprites */

/* DS OBJ sizes by shape (square, wide, tall) and size (GBATEK). */
static const unsigned char OBJ_W[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};
static const unsigned char OBJ_H[3][4] = {{8, 16, 32, 64}, {8, 8, 16, 32}, {16, 32, 32, 64}};

int kit_nc_sprite_lists(int entry)
{
    const Entry *e = entry_of(entry, KIT_NC_SPRITE);
    return e ? (int)e->layout.list_count : 0;
}

int kit_nc_sprite_parts(int entry, int list)
{
    const Entry *e = entry_of(entry, KIT_NC_SPRITE);
    if (!e || list < 0 || (unsigned int)list >= e->layout.list_count)
        return 0;
    return e->d[e->list_off[list]];
}

/* The record as MenuGraphics_FinishSpriteLoad.c:44-48 copies it: packed
 * bytes 0-9 to OamSpritePart 0-9, 11-13 to 10-12, 15-17 to 13-15. */
static void part_decode(const unsigned char *r, KitNcSpritePart *p)
{
    memset(p, 0, sizeof *p);
    p->x = (short)rd16(r), p->y = (short)rd16(r + 2);
    p->affine = r[4], p->unk05 = r[5], p->hflip = r[6], p->vflip = r[7], p->double_size = r[8], p->unk09 = r[9];
    p->color_mode = r[11], p->shape = r[12], p->size = r[13];
    p->palette = r[15], p->tile = (int)rd16(r + 16);
    if (p->shape < 3 && p->size < 4)
        p->w = OBJ_W[p->shape][p->size], p->h = OBJ_H[p->shape][p->size];
    p->unread[0] = r[10], p->unread[1] = r[14], p->unread[2] = r[18], p->unread[3] = r[19];
}

int kit_nc_sprite_part(int entry, int list, int part, KitNcSpritePart *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    const Entry *e = entry_of(entry, KIT_NC_SPRITE);
    if (!out || !e || list < 0 || (unsigned int)list >= e->layout.list_count)
        return -1;
    unsigned int q = e->list_off[list];
    if (part < 0 || part >= e->d[q])
        return -1;
    part_decode(e->d + q + 4 + 20 * part, out);
    return 0;
}

int kit_nc_sprite_texels(int entry, const unsigned char **texels, unsigned int *size)
{
    const Entry *e = entry_of(entry, KIT_NC_SPRITE);
    if (texels)
        *texels = NULL;
    if (size)
        *size = 0;
    if (!e)
        return -1;
    if (texels)
        *texels = e->d + e->layout.data_offset;
    if (size)
        *size = e->layout.data_size;
    return 0;
}

/* The pixel (colour index) at X, Y of the 8 x 8 tile at 32-byte unit UNIT
 * of TEX; -1 outside it. 4bpp: 4 bytes a row, low nibble left; 8bpp: 8
 * bytes a row. */
static int tile_texel(const unsigned char *tex, unsigned int size, unsigned int unit, int bpp, int x, int y)
{
    unsigned long long o = 32ull * unit + (bpp == 4 ? (unsigned int)(y * 4 + x / 2) : (unsigned int)(y * 8 + x));
    if (o >= size)
        return -1;
    return bpp == 4 ? (tex[o] >> (4 * (x & 1))) & 15 : tex[o];
}

/* Bits per pixel and OBJ palette per sprite entry. The bpp is the colorMode
 * the draw calls pass (OAM attr0 bit 13, SubOamBuffer.c:72, :118); the
 * drawers without that argument (DrawSubSpriteGroup.c:29-41,
 * DrawSubSpritesWith*YScale, DrawFourCornerSprites.c:26-56) never set it.
 * The record's own colorMode byte agrees for every part in the ROM, and
 * every entry's tiles end exactly at its texel count at that bpp. The
 * palette is the OBJ palette entry loaded and uploaded with it, at OBJ
 * palette offset 0 (MenuGraphics_UploadSubObjPalette.c:10-12).
 *   0x05 4bpp, 0x04 (0x0a with mirrored previews): unit strip, drawn by
 *        DrawSubSpriteGroup and the Y-scale drawers
 *        (MenuGraphicsUnitStripDisplayRuntime.c:444-820); loaded together
 *        :1422-1430, uploaded :1657-1669
 *   0x08 4bpp, 0x07: MenuGraphics_DrawAndAdvanceSubDisplayTransitions.c:71-203;
 *        MenuGraphicsUnitStripDisplayRuntime.c:1427-1432, :1653-1665
 *   0x10 4bpp, 0x0f: MenuGraphicsSubScreenMenuRuntime.c:305-369 (colorMode 0);
 *        loaded :159-160
 *   0x24 8bpp, 0x23: MenuGraphicsSubTilemapSceneRuntime.c:131, :328 (colorMode 1);
 *        loaded :280-281
 *   0x2b 4bpp, 0x2a: ItemInfoUnitLabelSprites.c:142-226,
 *        ItemInfo_DrawItemStats.c:97-101 (colorMode 0); loaded
 *        ItemInfoDetailView.c:344, :354
 *   0x49 4bpp, 0x48: ov008/ShopSubDisplayPreview.c:628-782 (colorMode 0);
 *        loaded :897-898
 *   0x52 4bpp, 0x51: ov004/Auction_UpdateBlinkSprites.c:22-23,
 *        ov005/AuctionSub_DrawSpriteEntries.c:22, ov006/WorldMapMini_DrawSprites.c:38
 *        (colorMode 0); loaded ov004/Auction_BeginAuxGraphicsLoad.c:17-22 */
static int sprite_format(int entry, int *bpp, int *palette_entry)
{
    static const struct { unsigned char entry, bpp, palette; } FORMAT[] = {
        {0x05, 4, 0x04}, {0x08, 4, 0x07}, {0x10, 4, 0x0f}, {0x24, 8, 0x23},
        {0x2b, 4, 0x2a}, {0x49, 4, 0x48}, {0x52, 4, 0x51},
    };
    for (size_t i = 0; i < sizeof FORMAT / sizeof *FORMAT; i++)
        if (FORMAT[i].entry == entry) {
            *bpp = FORMAT[i].bpp, *palette_entry = FORMAT[i].palette;
            return 0;
        }
    return -1;
}

int kit_nc_sprite_format(int entry, int *bpp, int *palette_entry)
{
    if (bpp)
        *bpp = 0;
    if (palette_entry)
        *palette_entry = 0;
    int b, p;
    if (kit_nc_kind(entry) != KIT_NC_SPRITE || sprite_format(entry, &b, &p) != 0)
        return -1;
    if (bpp)
        *bpp = b;
    if (palette_entry)
        *palette_entry = p;
    return 0;
}

int kit_nc_sprite_ex(int entry, int list, int palette_entry, int palette_override, UiImage *out, int *origin_x,
                     int *origin_y)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    if (origin_x)
        *origin_x = 0;
    if (origin_y)
        *origin_y = 0;
    int bpp, own;
    const Entry *e = entry_of(entry, KIT_NC_SPRITE);
    if (!out || !e || sprite_format(entry, &bpp, &own) != 0 || palette_override < -1 || palette_override > 15)
        return -1;
    if (palette_entry < 0)
        palette_entry = own;
    if (list < 0 || (unsigned int)list >= e->layout.list_count)
        return -1;
    int key[8] = {1, lang, entry, list, palette_entry, palette_override, 0, 0};
    const Image *hit = image_find(key);
    if (hit) {
        *out = hit->img;
        if (origin_x)
            *origin_x = hit->ox;
        if (origin_y)
            *origin_y = hit->oy;
        return 0;
    }
    const unsigned int *cols;
    int ncols;
    if (kit_nc_palette(palette_entry, &cols, NULL, &ncols) != 0)
        return -1;
    const unsigned char *rec = e->d + e->list_off[list];
    int n = rec[0];
    if (n == 0)
        return -1;
    rec += 4;
    KitNcSpritePart parts[256];
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    for (int i = 0; i < n; i++) {
        part_decode(rec + 20 * i, &parts[i]);
        const KitNcSpritePart *p = &parts[i];
        if (!p->w)
            return -1;
        if (i == 0 || p->x < x0)
            x0 = p->x;
        if (i == 0 || p->y < y0)
            y0 = p->y;
        if (i == 0 || p->x + p->w > x1)
            x1 = p->x + p->w;
        if (i == 0 || p->y + p->h > y1)
            y1 = p->y + p->h;
    }
    int w = x1 - x0, h = y1 - y0;
    unsigned int *px = calloc((size_t)w * h, sizeof *px);
    if (!px)
        return -1;
    const unsigned char *tex = e->d + e->layout.data_offset;
    unsigned int tex_size = e->layout.data_size;
    /* OAM entry 0 is drawn in front (DS OBJ priority by index): paint the
     * last part first. */
    for (int i = n - 1; i >= 0; i--) {
        const KitNcSpritePart *p = &parts[i];
        int bank = palette_override >= 0 ? palette_override : p->palette;
        for (int y = 0; y < p->h; y++)
            for (int x = 0; x < p->w; x++) {
                /* flips are attr1 bits 12-13 only without affine; with it
                 * they are part of the matrix index (Oam_PackTransformFlags.c:5) */
                int u = !p->affine && p->hflip ? p->w - 1 - x : x;
                int v = !p->affine && p->vflip ? p->h - 1 - y : y;
                /* 1D mapping: the part's tiles follow each other row by row,
                 * an 8bpp tile two 32-byte units */
                unsigned int t = (unsigned int)((v / 8) * (p->w / 8) + u / 8);
                int c = tile_texel(tex, tex_size, (unsigned int)p->tile + t * (bpp == 8 ? 2u : 1u), bpp, u & 7, v & 7);
                if (c < 0) {
                    free(px);
                    return -1;
                }
                if (c == 0)
                    continue;
                int ci = bpp == 4 ? c + 16 * bank : c;
                if (ci >= ncols) {
                    free(px);
                    return -1;
                }
                px[(size_t)(p->y - y0 + y) * w + (p->x - x0 + x)] = cols[ci];
            }
    }
    const Image *m = image_add(key, px, w, h, -x0, -y0);
    if (!m)
        return -1;
    *out = m->img;
    if (origin_x)
        *origin_x = m->ox;
    if (origin_y)
        *origin_y = m->oy;
    return 0;
}

int kit_nc_sprite(int entry, int list, int palette_entry, UiImage *out, int *origin_x, int *origin_y)
{
    return kit_nc_sprite_ex(entry, list, palette_entry, -1, out, origin_x, origin_y);
}

/* ------------------------------------------------------------ backgrounds */

int kit_nc_background_ex(int character_entry, int tilemap_entry, int palette_entry, int bpp, int tile_base,
                         UiImage *out)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    if (!out || (bpp != 4 && bpp != 8) || tile_base < 0 || tile_base > 1023)
        return -1;
    int key[8] = {2, lang, character_entry, tilemap_entry, palette_entry, bpp, tile_base, 0};
    const Image *hit = image_find(key);
    if (hit) {
        *out = hit->img;
        return 0;
    }
    const unsigned char *chars;
    unsigned int chars_size;
    const unsigned short *map;
    int count, ncols;
    const unsigned int *cols;
    if (kit_nc_character(character_entry, &chars, &chars_size) != 0 || kit_nc_tilemap(tilemap_entry, &map, &count) != 0 ||
        kit_nc_palette(palette_entry, &cols, NULL, &ncols) != 0 || count < 1024 || ncols < 256)
        return -1;
    unsigned int *px = calloc(256 * 256, sizeof *px);
    if (!px)
        return -1;
    unsigned int tile_bytes = bpp == 4 ? 32 : 64;
    for (int i = 0; i < 1024; i++) {
        /* DS text BG entry: tile 0-9, flip X 10, flip Y 11, bank 12-15 (4bpp) */
        unsigned int e = map[i], t = e & 0x3ff, bank = e >> 12;
        int hf = (e >> 10) & 1, vf = (e >> 11) & 1;
        if (t < (unsigned int)tile_base || (unsigned long long)(t - tile_base + 1) * tile_bytes > chars_size)
            continue;
        const unsigned char *tile = chars + (t - tile_base) * tile_bytes;
        int tx = (i & 31) * 8, ty = (i >> 5) * 8;
        for (int y = 0; y < 8; y++)
            for (int x = 0; x < 8; x++) {
                int u = hf ? 7 - x : x, v = vf ? 7 - y : y;
                unsigned int c = bpp == 4 ? (tile[v * 4 + u / 2] >> (4 * (u & 1))) & 15 : tile[v * 8 + u];
                if (c)
                    px[(ty + y) * 256 + tx + x] = cols[bpp == 4 ? c + 16 * bank : c];
            }
    }
    const Image *m = image_add(key, px, 256, 256, 0, 0);
    if (!m)
        return -1;
    *out = m->img;
    return 0;
}

/* ------------------------------------------------------------ scenes */

/* The sub engine's BG control per Bg_ConfigureSubLayout mode
 * (GraphicsHeapSubBgCharacterRuntime.c:241-260; SETUP :228-240 keeps
 * priority, writes char base bits 2-5 in 16 KiB, 8bpp bit 7, screen base
 * bits 8-12, size bits 14-15, turns BG0-3 and OBJ on and sets 1D OBJ
 * mapping). Sub BG palettes are the standard 256 colours: the extended
 * palette bit (DISPCNT 30) is only set by GX_SetBankForSubBGExtPltt
 * (GX_SetBankForSubBGExtPltt.c:9-11), called only by GXS_EndLoadBGExtPltt
 * with the bank GXS_BeginLoadBGExtPltt saved (GXS_EndLoadBGExtPltt.c:10,
 * GXS_BeginLoadBGExtPltt.c:5).
 *
 *   mode  BG0              BG1              BG2               BG3
 *   0     p3 cb1 4bpp      p0 cb3 4bpp      p2 cb5 4bpp 64x64 p0 cb7 4bpp 32x64
 *   1     p3 cb1 8bpp      p2 cb1 8bpp      p1 cb5 4bpp       p0 cb5 4bpp
 *   2     p2 cb1 4bpp      p0 cb3 4bpp      p3 cb1 4bpp       p1 cb7 4bpp
 *   3     p3 cb1 4bpp      p2 cb3 4bpp      p1 cb1 4bpp       p0 cb7 4bpp
 *   4     p3 cb1 4bpp      p0 cb3 4bpp      p2 cb1 4bpp       p1 cb5 4bpp 64x32
 *   5     p3 cb1 8bpp      p2 cb3 4bpp      p1 cb5 8bpp       p0 cb7 4bpp
 *
 * Tile bases. A character entry uploaded with MenuGraphics_Upload/
 * QueueSubBgCharacters lands at SubBgChar_AllocBytes of its BG's heap
 * (MenuGraphics_UploadSubBgCharacters.c:16-20,
 * MenuGraphics_QueueSubBgCharacters.c:9-10): first fit from the head
 * (Heap_AllocHead.c:12-31). Every such entry here is 0x8000 bytes on BG0,
 * whose heap is 0x8000 bytes at 0 (GraphicsHeap_Init.c:84-89, :141-146,
 * :234-236): offset 0 is the only place it fits, so tile base 0. The sub
 * tilemap scene loads at 0 directly (MenuGraphicsSubTilemapSceneRuntime.c:305, :309);
 * the title's BG2 heap has no blank tile in mode 9 (GraphicsHeap_Init.c:167-186)
 * and nothing allocates from it before (ov010/TitleOverlayRuntime.c:649-696).
 *
 * Images are the stored data; runtime patches are not applied (listed
 * per scene). */
typedef struct {
    const char *name;
    int count;
    KitNcLayer layer[4];   /* bg, character, tilemap, palette, bpp, tile_base, priority, x, y */
} Scene;

/* x, y 0: every map is 32 x 32 on a 256 x 256 BG, no scroll applied */
#define L4(bg, c, m, p, prio) {bg, c, m, p, 4, 0, prio, 0, 0}
#define L8(bg, c, m, p, prio) {bg, c, m, p, 8, 0, prio, 0, 0}
static const Scene SCENES[] = {
    /* Unit strip, mode 0 (MenuGraphicsUnitStripDisplayRuntime.c:1504): palette
     * 0 (:1410, uploaded :1621), character 1 on BG0 (:1411, :1623). Map 6
     * shows first (:1419, :1626), then 2, or 9 with mirrored unit previews
     * (archiveVariant, :1412-1416, :1544-1545; :1706-1713). Runtime: BG0
     * screen rows from map 3 (below), font colours and preview palettes
     * written into palette 0 (Text_QueueFontPaletteEntryUpload.c:6-7,
     * MenuGraphics_FinishMirroredUnitBg2Images.c:53). */
    {"unit strip: opening", 1, {L4(0, 0x01, 0x06, 0x00, 3)}},
    {"unit strip", 1, {L4(0, 0x01, 0x02, 0x00, 3)}},
    {"unit strip: mirrored previews", 1, {L4(0, 0x01, 0x09, 0x00, 3)}},
    /* Map 3 is never shown whole, so it is not a scene (draw it with
     * kit_nc_background_ex(1, 3, 0, 4, 0)): bytes 0-0x17f and 0x1c0-0x2bf
     * are copied into the BG0 screen at +0x80 and +0x140 as the text rows
     * (MenuGraphicsUnitStripDisplayRuntime.c:1634-1636,
     * MenuGraphics_UploadUpperSubDisplayTextTilemap.c:10,
     * MenuGraphics_UploadLowerSubDisplayTextTilemap.c:10). */
    /* Sub tilemap scene, mode 1 (MenuGraphicsSubTilemapSceneRuntime.c:233):
     * palette 0x11 (:261, :300), 8bpp character 0x13 at BG0 0 (:263, :305)
     * shared by BG0 and BG1 (char base 1), 4bpp 0x14 at BG2 0 (:264, :309)
     * shared by BG2 and BG3. Saved variant 0 (save byte 2,
     * MenuGraphics_GetSavedSubTilemapVariant.c:7) maps 0x15 and shows BG0
     * only (:265-267); otherwise 0x16 and every layer (:268-270), BG1 0x16
     * + v for v = 1..9 from the flagged entry count (:271-278), BG2 0x21,
     * BG3 0x22 (:279-280, :312-315). Runtime: sections of 0x21/0x22
     * cleared or recoloured per saved variant
     * (MenuGraphics_UpdateSubTilemapSectionMasks, :141-206), palette colours
     * 0xd1-0xdf cycled (:74-78, :298). */
    {"sub tilemap scene: saved variant 0", 1, {L8(0, 0x13, 0x15, 0x11, 3)}},
    {"sub tilemap scene", 3, {L8(0, 0x13, 0x16, 0x11, 3), L4(2, 0x14, 0x21, 0x11, 1), L4(3, 0x14, 0x22, 0x11, 0)}},
#define TIER(v) {"sub tilemap scene: tier " #v, 4, {L8(0, 0x13, 0x16, 0x11, 3), L8(1, 0x13, 0x16 + (v), 0x11, 2), \
                                                    L4(2, 0x14, 0x21, 0x11, 1), L4(3, 0x14, 0x22, 0x11, 0)}}
    TIER(1), TIER(2), TIER(3), TIER(4), TIER(5), TIER(6), TIER(7), TIER(8), TIER(9),
#undef TIER
    /* Shop preview, mode 4 on every way in (MenuTransition.c:129, :155;
     * ItemInfoDetailView.c:282): palette 0x45, character 0x46 and map 0x47
     * on BG0 (ov008/ShopSubDisplayPreview.c:894-896, :912-914). Runtime:
     * ingredient icons on BG1 (:266-342). */
    {"shop preview", 1, {L4(0, 0x46, 0x47, 0x45, 3)}},
    /* Title, mode 5 (ov010/TitleOverlayRuntime.c:647-648), heap mode 9
     * (:649): palette 0x4a, 8bpp 0x4b with map 0x4d on BG0, 8bpp 0x4c with
     * map 0x4e on BG2 (:688-698). */
    {"title", 2, {L8(0, 0x4b, 0x4d, 0x4a, 3), L8(2, 0x4c, 0x4e, 0x4a, 1)}},
    /* Auction, mode 3 (Graphics_ConfigureDisplayLayout(7),
     * ov004/AuctionBidderRuntime.c:616; Graphics_ConfigureDisplayLayout.c:147-148):
     * palette 0x50, character 0x4f and map 0x53 on BG0
     * (ov004/Auction_BeginMainGraphicsLoad.c:33-35,
     * Auction_UploadMainGraphicsAndCreateText.c:15-17). BG2's copy of 0x53
     * (:36) is cleared and rebuilt at run time (Auction_FinishMainGraphicsLoads.c:17).
     * Runtime: item icon tiles written at tile 0x300 of 0x4f
     * (Auction_LoadItemIconTileGraphics.c:30, :54). */
    {"auction", 1, {L4(0, 0x4f, 0x53, 0x50, 3)}},
    /* Mini world map, mode 3 (ov006/WorldMapMiniRuntime.c:1189): palette
     * 0x50, character 0x4f on BG0 (char base 1, which BG2 shares), map 0x54
     * on BG0, 0x55 on BG2, or 0x56 in the value view (:378-383, :394-397,
     * :825-829, :996-1005). The auction's sub task loads the same maps the
     * same way (ov005/AuctionSub_BeginBgResourceLoads.c:52-58,
     * AuctionSub_RebuildDetailDisplay.c:57-61, :204-213). Runtime: as the
     * auction (:1054, :1075); 0x57 rows copied into palette row 11 in the
     * auction (ov005/AuctionSub_CopyIndexedTransferBlock.c:10-11). */
    {"mini world map", 2, {L4(0, 0x4f, 0x54, 0x50, 3), L4(2, 0x4f, 0x55, 0x50, 1)}},
    {"mini world map: values", 2, {L4(0, 0x4f, 0x54, 0x50, 3), L4(2, 0x4f, 0x56, 0x50, 1)}},
    /* Sub screen menu (scene task descriptor 3, MenuGraphicsSceneTasks.c:28-32,
     * :50-58): palette 0xb, character 0xc on BG0 (char base 1, which BG2
     * shares), map 0xd on BG0, 0xe on BG2 (MenuGraphicsSubScreenMenuRuntime.c:155-158,
     * :201-204). Mode 2 on the world map (ov003/WorldMap_Init.c:117,
     * Graphics_ConfigureDisplayLayout.c:143-144) and whenever the task resets
     * the layout (:250-253): BG2 behind BG0. (The mini world map sets mode 3
     * when returnSceneSubmode is 2, ov006/WorldMapMiniRuntime.c:1188-1189,
     * which would put BG2 in front; that the menu is shown in that mode is
     * not established, so it is not a scene here.) Runtime: map 0xd rows
     * 22-23, columns 4-25 rewritten to tiles +0x3f / +0x7f in palette 2
     * (:116-129, :173-199, :472). */
    {"sub screen menu", 2, {L4(0, 0x0c, 0x0d, 0x0b, 2), L4(2, 0x0c, 0x0e, 0x0b, 3)}},
    /* Item info, mode 4 (ItemInfoDetailView.c:282): palette 0x25, character
     * 0x26 on BG0 (char base 1, shared by BG2), map 0x27 on BG0, 0x28 (unit
     * view, ItemInfoUnitViewRuntime.c:203) or 0x29 (item view,
     * ItemInfo_RunItemViewTask.c:16) on BG2 (:304-325, :336-339). Runtime:
     * BG2 rows 9-21, columns 12-15 replaced from maps 0x2c-0x3f by unit
     * property 0x10 (:379-407, ItemInfoUnitLabelSprites.c:263-274). */
    {"item info: unit", 2, {L4(0, 0x26, 0x27, 0x25, 3), L4(2, 0x26, 0x28, 0x25, 2)}},
    {"item info: item", 2, {L4(0, 0x26, 0x27, 0x25, 3), L4(2, 0x26, 0x29, 0x25, 2)}},
    /* Equipment permissions, mode 4 (ItemInfoEquipmentPermissionView.c:170):
     * palette 0x41, character 0x42, map 0x43 on BG0 and 0x44 on BG2
     * (:186-189, :204-207). Runtime: per job, an 8 x 2 cell's palette set to
     * 3 - permission, or its tiles replaced by 0x3c0+ / 0x3e0+ (:62-158). */
    {"equipment permissions", 2, {L4(0, 0x42, 0x43, 0x41, 3), L4(2, 0x42, 0x44, 0x41, 2)}},
};
#undef L4
#undef L8

enum { SCENE_COUNT = (int)(sizeof SCENES / sizeof *SCENES) };

int kit_nc_scene_count(void)
{
    return SCENE_COUNT;
}

int kit_nc_scene_layers(int i)
{
    return i >= 0 && i < SCENE_COUNT ? SCENES[i].count : 0;
}

int kit_nc_scene_layer(int i, int layer, KitNcLayer *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || i < 0 || i >= SCENE_COUNT || layer < 0 || layer >= SCENES[i].count)
        return -1;
    *out = SCENES[i].layer[layer];
    return 0;
}

int kit_nc_background(int character_entry, int tilemap_entry, int palette_entry, UiImage *out)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    for (int i = 0; i < SCENE_COUNT; i++)
        for (int k = 0; k < SCENES[i].count; k++) {
            const KitNcLayer *y = &SCENES[i].layer[k];
            if (y->character == character_entry && y->tilemap == tilemap_entry && y->palette == palette_entry)
                return kit_nc_background_ex(character_entry, tilemap_entry, palette_entry, y->bpp, y->tile_base, out);
        }
    return -1;
}

/* Scene S's layer images, its backdrop (BG palette colour 0) and its layers
 * back to front: higher priority value first, then higher BG. */
static int scene_inputs(const Scene *s, UiImage layer[4], unsigned int *backdrop, int order[4])
{
    const unsigned int *cols;
    int ncols;
    if (kit_nc_palette(s->layer[0].palette, &cols, NULL, &ncols) != 0 || ncols < 1)
        return -1;
    *backdrop = cols[0];
    for (int k = 0; k < s->count; k++) {
        const KitNcLayer *y = &s->layer[k];
        if (kit_nc_background_ex(y->character, y->tilemap, y->palette, y->bpp, y->tile_base, &layer[k]) != 0)
            return -1;
        order[k] = k;
    }
    for (int a = 0; a < s->count; a++)
        for (int b = a + 1; b < s->count; b++) {
            const KitNcLayer *x = &s->layer[order[a]], *y = &s->layer[order[b]];
            if (y->priority > x->priority || (y->priority == x->priority && y->bg > x->bg)) {
                int t = order[a];
                order[a] = order[b], order[b] = t;
            }
        }
    return 0;
}

int kit_nc_scene_draw(Canvas *c, UiRect clip, int i, int x, int y)
{
    if (!c || i < 0 || i >= SCENE_COUNT)
        return -1;
    const Scene *s = &SCENES[i];
    UiImage layer[4];
    unsigned int backdrop;
    int order[4];
    if (scene_inputs(s, layer, &backdrop, order) != 0)
        return -1;
    int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
    for (int k = 0; k < s->count; k++) {
        const KitNcLayer *l = &s->layer[k];
        if (l->x < x0) x0 = l->x;
        if (l->y < y0) y0 = l->y;
        if (l->x + layer[k].w > x1) x1 = l->x + layer[k].w;
        if (l->y + layer[k].h > y1) y1 = l->y + layer[k].h;
    }
    canvas_fill(c, ui_rect_intersect(clip, (UiRect){x + x0, y + y0, x1 - x0, y1 - y0}), backdrop);
    for (int k = 0; k < s->count; k++) {
        const UiImage *img = &layer[order[k]];
        const KitNcLayer *l = &s->layer[order[k]];
        canvas_blit(c, clip, x + l->x, y + l->y, img, (UiRect){0, 0, img->w, img->h});
    }
    return 0;
}

int kit_nc_scene(int i, UiImage *out, const char **name)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    if (name)
        *name = NULL;
    if (!out || i < 0 || i >= SCENE_COUNT)
        return -1;
    const Scene *s = &SCENES[i];
    int key[8] = {3, lang, i, 0, 0, 0, 0, 0};
    const Image *hit = image_find(key);
    if (!hit) {
        UiImage layer[4];
        unsigned int backdrop;
        int order[4];
        if (scene_inputs(s, layer, &backdrop, order) != 0)
            return -1;
        /* every layer is 256 x 256 at 0, 0 (KitNcLayer.x, y) */
        unsigned int *px = malloc(256 * 256 * sizeof *px);
        if (!px)
            return -1;
        for (int p = 0; p < 256 * 256; p++)
            px[p] = backdrop;
        for (int k = 0; k < s->count; k++) {
            const unsigned int *src = layer[order[k]].px;
            for (int p = 0; p < 256 * 256; p++)
                if (src[p] >> 24)
                    px[p] = src[p];
        }
        hit = image_add(key, px, 256, 256, 0, 0);
        if (!hit)
            return -1;
    }
    *out = hit->img;
    if (name)
        *name = s->name;
    return 0;
}

/* ------------------------------------------------------------ job labels */

/* Job label JOB as JobLabel_CopyTexture (JobLabel_CopyTexture.c:15-40) and
 * ItemInfo_UploadJobLabel (ItemInfoDetailView.c:206-226) lay it out: the
 * atlas index is JOB's position in the zero-terminated
 * gJobLabelIdsByAtlasIndexStorage (0 when absent,
 * JobLabel_GetAtlasIndex.c:7-16); the label is 8 x 2 4bpp tiles at tile
 * (index / 4) * 64 + (index % 4) * 8 of a 32-tile-wide sheet, nc 0x40
 * (gItemInfoState.sharedGraphicsData, ItemInfoDetailView.c:349, :366).
 * Colours: OBJ palette 0x2a (:354), bank 7, the palette of the two 32 x 16
 * parts that show the label's OBJ tiles 0x158, 0x178, 0x190 (texture
 * +0x2b00, +0x2f00, +0x3200, :215-217) in item info lists 0x26-0x28 and
 * 0x37-0x39 (drawn with palette -1, ItemInfoUnitLabelSprites.c:224,
 * ItemInfo_DrawItemStats.c:97). Colour 0 transparent.
 * The texture path (JobLabel_CopyTexture, for the 3D job label cache)
 * takes 16 colours from palette 0x2a's data + 0xe bytes, or from 0x050006e0
 * (sub OBJ palette bank 7) when that data is absent
 * (ItemInfo_GetSharedTexturePaletteSource.c:7-10). +0xe bytes is colour 7
 * of bank 0, not bank 7; which colours that path shows is not established
 * and is not rendered here. */
int kit_nc_job_label(int job, UiImage *out)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    if (!out || job < 0 || job > 255)
        return -1;
    const unsigned char *ids = kit_static(0x0211e894, 57);   /* gJobLabelIdsByAtlasIndexStorage, byte[57] */
    if (!ids)
        return -1;
    int atlas = 0;
    for (int i = 0; i < 57 && ids[i]; i++)
        if (ids[i] == job) {
            atlas = i;
            break;
        }
    int key[8] = {4, lang, atlas, 0, 0, 0, 0, 0};
    const Image *hit = image_find(key);
    if (!hit) {
        const unsigned char *chars;
        unsigned int size;
        const unsigned int *cols;
        int ncols;
        if (kit_nc_character(KIT_NC_JOB_LABELS, &chars, &size) != 0 || kit_nc_palette(0x2a, &cols, NULL, &ncols) != 0 ||
            ncols < 128)
            return -1;
        unsigned int first = (unsigned int)(atlas / 4) * 64 + (unsigned int)(atlas % 4) * 8;
        if ((first + 32 + 8) * 32 > size)
            return -1;
        unsigned int *px = calloc(64 * 16, sizeof *px);
        if (!px)
            return -1;
        for (int y = 0; y < 16; y++)
            for (int x = 0; x < 64; x++) {
                const unsigned char *tile = chars + (first + (unsigned int)(y / 8) * 32 + (unsigned int)(x / 8)) * 32;
                unsigned int c = (tile[(y & 7) * 4 + (x & 7) / 2] >> (4 * (x & 1))) & 15;
                if (c)
                    px[y * 64 + x] = cols[7 * 16 + c];
            }
        hit = image_add(key, px, 64, 16, 0, 0);
        if (!hit)
            return -1;
    }
    *out = hit->img;
    return 0;
}

/* ------------------------------------------------------------ SubResPos.bin */

static struct {
    int tried, ok;
    unsigned char *d;
    unsigned int n;
    unsigned int offset[4], length[4];
} subres[KIT_NC_LANGS];

/* MenuGraphics_LoadSubResourcePositions.c:24-56: the whole file, four u32
 * section lengths, section K at 0x10 plus the lengths before it; the
 * unit strip's reader (MenuGraphicsUnitStripDisplayRuntime.c:1354-1361)
 * takes section 3 the same way. */
static int subres_load(void)
{
    if (subres[lang].tried)
        return subres[lang].ok ? 0 : -1;
    subres[lang].tried = 1;
    char path[48];
    snprintf(path, sizeof path, "menu/nc_rom/%s/SubResPos.bin", LANG_CODE[lang]);
    unsigned int n;
    unsigned char *d = romfs_read(path, &n);
    if (!d || n < 16) {
        free(d);
        return -1;
    }
    unsigned long long at = 16;
    for (int k = 0; k < 4; k++) {
        unsigned int len = rd32(d + 4 * k);
        if (at + len > n) {
            free(d);
            return -1;
        }
        subres[lang].offset[k] = (unsigned int)at, subres[lang].length[k] = len;
        at += len;
    }
    subres[lang].d = d, subres[lang].n = n, subres[lang].ok = 1;
    return 0;
}

int kit_nc_subres_count(int section)
{
    if (section < 0 || section > 3 || subres_load() != 0)
        return -1;
    return (int)(subres[lang].length[section] / 2);
}

int kit_nc_subres_value(int section, int i, int *value)
{
    if (value)
        *value = 0;
    int n = kit_nc_subres_count(section);
    if (!value || n < 0 || i < 0 || i >= n)
        return -1;
    *value = (short)rd16(subres[lang].d + subres[lang].offset[section] + 2 * (unsigned int)i);
    return 0;
}

/* ------------------------------------------------------------ curves */

typedef struct {
    int count;
    int tick[256], value[256];
} Curve;

static struct {
    int tried, ok;
    Curve curve[3];
} curves[KIT_CURVE_ENTRIES];

/* MenuGraphics_ReadKeyedVisualCurve (UnitActorStatusIconKeyedVisualRuntime.c:644-669):
 * u8 keyframe count, three bytes skipped, then per keyframe s32 tick
 * stored >> 12 and s32 value; MenuGraphics_ReadKeyedVisualPhaseCurves
 * (:673-678) reads three in a row: scale, X offset, Y offset. */
static int curves_load(int entry)
{
    if (entry < 0 || entry >= KIT_CURVE_ENTRIES)
        return -1;
    if (curves[entry].tried)
        return curves[entry].ok ? 0 : -1;
    curves[entry].tried = 1;
    unsigned int n;
    unsigned char *d = romfs_pak_entry("menu/icon_rom/icon_anim_rom.idx", "menu/icon_rom/icon_anim.pak", entry, &n);
    if (!d)
        return -1;
    unsigned long long q = 0;
    for (int ch = 0; ch < 3; ch++) {
        if (q + 4 > n) {
            free(d);
            return -1;
        }
        int count = d[q];
        q += 4;
        if (q + 8ull * count > n) {
            free(d);
            return -1;
        }
        Curve *c = &curves[entry].curve[ch];
        c->count = count;
        for (int k = 0; k < count; k++, q += 8) {
            int t = (int)rd32(d + q);
            c->tick[k] = t >= 0 ? t >> 12 : -(int)((0u - (unsigned int)t + 4095u) >> 12);   /* arithmetic >> 12 */
            c->value[k] = (int)rd32(d + q + 4);
        }
    }
    free(d);
    curves[entry].ok = 1;
    return 0;
}

static const Curve *curve_get(int entry, int channel)
{
    if (channel < 0 || channel > 2 || curves_load(entry) != 0)
        return NULL;
    return &curves[entry].curve[channel];
}

int kit_curve_keys(int entry, int channel)
{
    const Curve *c = curve_get(entry, channel);
    return c ? c->count : -1;
}

int kit_curve_key(int entry, int channel, int k, int *tick, int *value)
{
    if (tick)
        *tick = 0;
    if (value)
        *value = 0;
    const Curve *c = curve_get(entry, channel);
    if (!c || k < 0 || k >= c->count)
        return -1;
    if (tick)
        *tick = c->tick[k];
    if (value)
        *value = c->value[k];
    return 0;
}

/* Curve_EvaluateChannel (ov000/Curve_EvaluateChannel.c:10-16) and
 * Curve_EvaluateTrack (ov000/Curve_EvaluateTrack.c:17-33): s32
 * arithmetic, FX_DivS32 truncating. */
int kit_curve_eval(int entry, int channel, int tick)
{
    const Curve *c = curve_get(entry, channel);
    if (!c || c->count == 0)
        return 0;
    if (c->count == 1 || tick < c->tick[0])
        return c->value[0];
    int px = 0, py = 0, cy = 0;
    for (int k = 0; k < c->count; k++) {
        int cx = c->tick[k];
        cy = c->value[k];
        if (cx == tick)
            return cy;
        if (cx > tick) {   /* px < tick < cx: the first key is handled above */
            int num = (int)(((unsigned int)cy - (unsigned int)py) * ((unsigned int)tick - (unsigned int)px));
            return (int)((unsigned int)py + (unsigned int)(num / (cx - px)));
        }
        px = cx, py = cy;
    }
    return cy;
}
