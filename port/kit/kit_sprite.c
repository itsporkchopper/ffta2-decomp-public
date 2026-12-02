/* Unit sprite sets (kit_sprite.h; docs/formats/sprites.md "Unit sprite
 * sets"). Every multi-byte field is read bytewise and every offset is
 * checked in 64 bits against the buffer it points into. */
#include "kit_sprite.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

/* V clamped to int (a texel placed past the int range is off the canvas). */
static int sat(long long v)
{
    return v < INT_MIN ? INT_MIN : v > INT_MAX ? INT_MAX : (int)v;
}

#define SST_IDX "char/rom/rom_idx/UnitSst.rom_idx"
#define SST_PAK "char/rom/pak/UnitSst.pak"
#define CG_IDX "char/rom/rom_idx/UnitCg.rom_idx"
#define CG_PAK "char/rom/pak/UnitCg.pak"
#define ANIM_TABLE "char/NaUnitAnimTable.bin"        /* gNaUnitAnimTablePath */
#define SYSDATA_IDX "system/rom/sysdata_rom.idx"     /* gSystemDataRomIndexPath */
#define SYSDATA_PAK "system/rom/sysdata.pak"         /* gSystemDataPakPath */

enum {
    KEY_PALETTE = 0xf0,   /* SpriteResource_UpdateLoads.c:157 */
    KEY_FRAMES = 0xff,    /* SpriteResource_UpdateLoads.c:168 */
    NO_CHILD = 0xffff,    /* PackedResource_FindNode.c:38-46 */
    OP_FRAME = 1, OP_PALETTE = 5, OP_HIDE = 6,
    MAX_PIECE = 1024,     /* piece side and image side bound for bad data */
    ARM9_BASE = 0x02000000,
};

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static int rs16(const unsigned char *p) { return (int)(short)(p[0] | p[1] << 8); }
static unsigned int rd32(const unsigned char *p)
{
    return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
}

/* ------------------------------------------------------------- set data */

typedef struct {
    const unsigned char *cmd;   /* command 0 (16 bytes each) */
    int count, alpha, format, length;
    int end_frame, end_palette; /* state after every command: -1 none */
} Layer;

typedef struct Image {
    struct Image *next;
    int frame, palette, ax, ay;
    KitBitmap bmp;
} Image;

typedef struct {
    int id;
    unsigned long use;
    int owns;
    const unsigned char *sst, *cg;
    unsigned int sst_size, cg_size;
    unsigned char *pal, *ft;            /* decoded 0xf0, 0xff */
    unsigned int pal_size, ft_size;
    int frames, format, slots, layer_count;
    Layer *layers;                      /* slots x 2 banks x 4 layers */
    unsigned char **entries;            /* decoded animation entries, same index */
    unsigned char **tex;                /* per frame, lazily */
    unsigned int *tex_size;
    short *frame_pal;                   /* first op-1 palette per frame, -1 none */
    signed char *frame_fmt;
    Image *images;
} Set;

static int layer_index(int anim, int bank, int layer) { return anim * 8 + bank * 4 + layer; }

/* PackedResource_FindNode (PackedResource_FindNode.c:31-52): from node 0,
 * equal returns, a key below the wanted one goes to the greater child
 * (+4), else to the lesser (+6). The entry sits at entry index x 16
 * (PackedResource_GetEntry.c:29). At most size / 8 steps, so a cyclic tree
 * ends. Returns the entry's offset or -1. */
static long long find_entry(const unsigned char *d, unsigned int size, unsigned int key)
{
    unsigned long long i = 0;
    for (unsigned int steps = 0; steps <= size / 8; steps++) {
        if (8 * i + 8 > size)
            return -1;
        const unsigned char *n = d + 8 * i;
        unsigned int k = rd16(n);
        if (k == key)
            return (long long)rd16(n + 2) * 16;
        unsigned int next = k < key ? rd16(n + 4) : rd16(n + 6);
        if (next == NO_CHILD)
            return -1;
        i = next;
    }
    return -1;
}

/* SpriteResource_DecodeArchiveEntry: u16 decoded size (:14, :16), u16 not
 * read, LZ8 from +4 (:15). The stream must give exactly the header's size,
 * as ffta2sprite.SstFile checks. */
static unsigned char *decode_entry(const unsigned char *d, unsigned int size, unsigned int key, unsigned int *out_size)
{
    *out_size = 0;
    long long off = find_entry(d, size, key);
    if (off < 0 || (unsigned long long)off + 8 > size)
        return NULL;
    unsigned int want = rd16(d + off), n = 0;
    unsigned char *out = romfs_lz8(d + off + 4, size - (unsigned int)off - 4, &n);
    if (!out || n != want || n == 0) {
        free(out);
        return NULL;
    }
    *out_size = n;
    return out;
}

/* Palette bytes and colours per texture format code (SpriteAnim_GetPaletteSize.c:5-14;
 * an 8-bit texel's index range). A code past 2 has no case in the game's
 * switch (SpriteAnimLayer_Draw.c:111-123); like ffta2sprite it is read as 0. */
static int fmt_code(int code) { return code >= 0 && code <= 2 ? code : 0; }
static int fmt_bytes(int code) { static const int b[3] = {0x40, 0x10, 0x100}; return b[fmt_code(code)]; }
static int fmt_colors(int code) { static const int n[3] = {32, 8, 128}; return n[fmt_code(code)]; }

static void free_images(Set *s)
{
    while (s->images) {
        Image *n = s->images->next;
        kit_bitmap_free(&s->images->bmp);
        free(s->images);
        s->images = n;
    }
}

static void set_free(Set *s)
{
    if (!s)
        return;
    free_images(s);
    if (s->entries)
        for (int i = 0; i < s->slots * 8; i++)
            free(s->entries[i]);
    if (s->tex)
        for (int g = 0; g < s->frames; g++)
            free(s->tex[g]);
    if (s->owns) {
        free((void *)s->sst);
        free((void *)s->cg);
    }
    free(s->entries);
    free(s->layers);
    free(s->tex);
    free(s->tex_size);
    free(s->frame_pal);
    free(s->frame_fmt);
    free(s->pal);
    free(s->ft);
    free(s);
}

/* Frame table (key 0xff): 8-byte records, u16 piece-table offset, u16
 * texel byte count, u32 UnitCg offset (SpriteAnimLayer_Update.c:163,
 * SpriteResource_UpdateLoads.c:222-234); a piece table is s32 count and
 * s16 x, y, w, h per piece (SpriteAnimLayer_Draw.c:136, :145-218). The
 * record count is the first piece-table offset / 8 (sprites.md). */
static int frame_table(Set *s)
{
    if (s->ft_size < 8)
        return -1;
    unsigned int first = rd16(s->ft);
    if (first == 0 || first % 8 || first > s->ft_size)
        return -1;
    s->frames = (int)(first / 8);
    for (int g = 0; g < s->frames; g++) {
        const unsigned char *r = s->ft + 8 * g;
        unsigned long long po = rd16(r);
        if (po + 4 > s->ft_size)
            return -1;
        int n = (int)rd32(s->ft + po);
        if (n < 0 || po + 4 + 8ull * (unsigned int)n > s->ft_size)
            return -1;
        for (int j = 0; j < n; j++) {
            const unsigned char *p = s->ft + po + 4 + 8 * j;
            int w = rs16(p + 4), h = rs16(p + 6);
            if (w <= 0 || h <= 0 || w > MAX_PIECE || h > MAX_PIECE)
                return -1;
        }
    }
    return 0;
}

/* Animation layer (decoded key A << 8 | B << 4 | L): s16 command count
 * (SpriteResource_UpdateLoads.c:201), byte 2 alpha reduction
 * (SpriteAnimLayer_Draw.c:56), byte 3 format (:111), 16-byte commands
 * from +4 (SpriteAnimLayer_Update.c:73). */
static int layer_parse(Layer *l, const unsigned char *d, unsigned int size)
{
    if (size < 4)
        return -1;
    int count = rs16(d);
    if (count < 0 || 4 + 16ull * (unsigned int)count > size)
        return -1;
    l->cmd = d + 4;
    l->count = count;
    l->alpha = d[2];
    l->format = d[3];
    l->length = 0;
    l->end_frame = l->end_palette = -1;
    for (int i = 0; i < count; i++) {
        const unsigned char *c = l->cmd + 16 * i;
        l->length += (int)rd16(c + 2);
        if (c[0] == OP_FRAME)
            l->end_frame = c[7];
        if (c[0] == OP_FRAME || c[0] == OP_PALETTE)
            l->end_palette = c[1];
    }
    return 0;
}

/* Parse SST (and keep CG) as set ID; MASKS: SLOTS anim-table bytes. The
 * set takes the buffers when OWNS. NULL on any bad read. */
static Set *set_parse(int id, const unsigned char *sst, unsigned int sst_size, const unsigned char *cg,
                      unsigned int cg_size, const unsigned char *masks, int slots, int owns)
{
    Set *s = calloc(1, sizeof *s);
    if (!s) {
        if (owns) {
            free((void *)sst);
            free((void *)cg);
        }
        return NULL;
    }
    s->id = id;
    s->owns = owns;
    s->sst = sst, s->sst_size = sst_size;
    s->cg = cg, s->cg_size = cg_size;
    s->slots = slots;
    s->format = -1;
    if (!sst || !cg || !masks || slots <= 0)
        goto bad;
    s->pal = decode_entry(sst, sst_size, KEY_PALETTE, &s->pal_size);
    s->ft = decode_entry(sst, sst_size, KEY_FRAMES, &s->ft_size);
    s->layers = calloc((size_t)slots * 8, sizeof *s->layers);
    s->entries = calloc((size_t)slots * 8, sizeof *s->entries);
    if (!s->pal || !s->ft || !s->layers || !s->entries || frame_table(s) != 0)
        goto bad;
    s->tex = calloc((size_t)s->frames, sizeof *s->tex);
    s->tex_size = calloc((size_t)s->frames, sizeof *s->tex_size);
    s->frame_pal = malloc((size_t)s->frames * sizeof *s->frame_pal);
    s->frame_fmt = malloc((size_t)s->frames * sizeof *s->frame_fmt);
    if (!s->tex || !s->tex_size || !s->frame_pal || !s->frame_fmt)
        goto bad;
    for (int g = 0; g < s->frames; g++)
        s->frame_pal[g] = -1, s->frame_fmt[g] = 0;
    /* Keys in ascending order: anim, then bank, then layer. Each mask bit
     * is a key the game decodes (SpriteResource_UpdateLoads.c:139-149). */
    for (int a = 0; a < slots; a++) {
        for (int b = 0; b < 2; b++) {
            for (int l = 0; l < 4; l++) {
                if (!(masks[a] & 1 << (l + 4 * b)))
                    continue;
                int k = layer_index(a, b, l);
                unsigned int n;
                s->entries[k] = decode_entry(sst, sst_size, (unsigned int)(a << 8 | b << 4 | l), &n);
                if (!s->entries[k] || layer_parse(&s->layers[k], s->entries[k], n) != 0)
                    goto bad;
                s->layer_count++;
                if (s->format < 0)
                    s->format = s->layers[k].format;
                /* ffta2sprite.SpriteSet.frame_palette: the first op-1
                 * command showing a frame gives its palette and format. */
                for (int i = 0; i < s->layers[k].count; i++) {
                    const unsigned char *c = s->layers[k].cmd + 16 * i;
                    if (c[0] == OP_FRAME && c[7] < s->frames && s->frame_pal[c[7]] < 0) {
                        s->frame_pal[c[7]] = c[1];
                        s->frame_fmt[c[7]] = (signed char)fmt_code(s->layers[k].format);
                    }
                }
            }
        }
    }
    if (s->format < 0)
        s->format = 0;
    for (int g = 0; g < s->frames; g++)
        if (s->frame_pal[g] < 0)
            s->frame_pal[g] = 0, s->frame_fmt[g] = (signed char)fmt_code(s->format);
    return s;
bad:
    set_free(s);
    return NULL;
}

/* Frame G's texels: one LZ8 stream at the record's UnitCg offset
 * (SpriteResource_UpdateLoads.c:224, :234). */
static const unsigned char *texels(Set *s, int g, unsigned int *size)
{
    if (!s->tex[g]) {
        unsigned long long off = rd32(s->ft + 8 * g + 4);
        if (off >= s->cg_size)
            return NULL;
        unsigned int n = 0;
        unsigned char *t = romfs_lz8(s->cg + off, s->cg_size - (unsigned int)off, &n);
        if (!t)
            return NULL;
        s->tex[g] = t, s->tex_size[g] = n;
    }
    *size = s->tex_size[g];
    return s->tex[g];
}

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

/* The 256 texel values as premultiplied colours: the palette window at
 * byte OFF of the 0xf0 blob (SpriteAnimLayer_Update.c:203), index and alpha
 * per format (A3I5: bits 0-4 / 5-7; A5I3: 0-2 / 3-7; 256-colour: the byte,
 * 0 transparent; DS hardware, GBATEK, as ffta2sprite.texel_rgba). Colours
 * past the blob are black and an index past the window magenta, as in
 * ffta2sprite.palette_rgb and texel_rgba. */
static void colour_lut(const Set *s, unsigned long long off, int code, unsigned int lut[256])
{
    int ncol = fmt_colors(code);
    for (unsigned int t = 0; t < 256; t++) {
        unsigned int i, a;
        switch (fmt_code(code)) {
        case 0: i = t & 31, a = (t >> 5) * 255 / 7; break;
        case 1: i = t & 7, a = (t >> 3) * 255 / 31; break;
        default: i = t, a = t ? 255 : 0; break;
        }
        unsigned int rgb;
        if (i >= (unsigned int)ncol)
            rgb = UI_RGBA(255, 0, 255, 0);
        else if (off + 2 * i + 2 <= s->pal_size)
            rgb = ui_rgb555(rd16(s->pal + off + 2 * i));
        else
            rgb = ui_rgb555(0);
        lut[t] = premultiply(rgb, a);
    }
}

/* ---------------------------------------------------------------- cache */

static struct {
    const unsigned char *token;   /* ROM identity: kit_static's pointer */
    int tried, rows, slots;
    unsigned char *table;         /* decoded anim table */
    unsigned int table_size;
    Set *sets[KIT_SPRITE_CACHE_SETS];
    unsigned long clock;
    unsigned char *sys[2];
    unsigned int sys_size[2];
} G;

static void drop(void)
{
    for (int i = 0; i < KIT_SPRITE_CACHE_SETS; i++) {
        set_free(G.sets[i]);
        G.sets[i] = NULL;
    }
    free(G.table);
    free(G.sys[0]);
    free(G.sys[1]);
    memset(&G, 0, sizeof G);
}

void kit_sprite_reset(void) { drop(); }

/* NaUnitAnimTable.bin: u16 decoded size, u16 not read, LZ8 from +4
 * (SpriteResource_DecodeAnimationTable.c:6-7); decoded, s16 at +2 is the
 * stride - 1 (SpriteResource_GetAnimationTableStride.c:4) and rows of
 * stride bytes start at +4, byte 1 + A of row R the mask of animation A
 * (SpriteResource_HasAnimationLayer.c:6-10). Rows = the resource count. */
static int parse_table(const unsigned char *d, unsigned int n, unsigned char **out, unsigned int *out_size, int *rows,
                       int *slots)
{
    *out = NULL, *out_size = 0, *rows = *slots = 0;
    if (!d || n < 8)
        return -1;
    unsigned int want = rd16(d), m = 0;
    unsigned char *t = romfs_lz8(d + 4, n - 4, &m);
    if (!t || m != want || m < 4) {
        free(t);
        return -1;
    }
    int stride = rs16(t + 2) + 1;
    if (stride <= 1 || (m - 4) % (unsigned int)stride) {
        free(t);
        return -1;
    }
    *out = t, *out_size = m;
    *rows = (int)((m - 4) / (unsigned int)stride);
    *slots = stride - 1;
    return 0;
}

/* The cache for the open ROM, reset when kit_open opened another. */
static int ready(void)
{
    const unsigned char *token = kit_ready() ? kit_static(ARM9_BASE, 4) : NULL;
    if (token != G.token)
        drop(), G.token = token;
    if (!token)
        return 0;
    if (!G.tried) {
        G.tried = 1;
        unsigned int n = 0;
        unsigned char *raw = romfs_read(ANIM_TABLE, &n);
        parse_table(raw, n, &G.table, &G.table_size, &G.rows, &G.slots);
        free(raw);
    }
    return G.table != NULL;
}

static const unsigned char *row_masks(int set)
{
    return G.table + 4 + (size_t)set * (size_t)(G.slots + 1) + 1;
}

/* Set SET, decoded on first use; the least recently used set makes room. */
static Set *get(int set)
{
    if (!ready() || set < 0 || set >= G.rows)
        return NULL;
    int free_slot = -1, oldest = 0;
    for (int i = 0; i < KIT_SPRITE_CACHE_SETS; i++) {
        if (G.sets[i] && G.sets[i]->id == set) {
            G.sets[i]->use = ++G.clock;
            return G.sets[i];
        }
        if (!G.sets[i] && free_slot < 0)
            free_slot = i;
        if (G.sets[i] && G.sets[oldest] && G.sets[i]->use < G.sets[oldest]->use)
            oldest = i;
    }
    unsigned int sn = 0, cn = 0;
    unsigned char *sst = romfs_pak_entry(SST_IDX, SST_PAK, set, &sn);
    unsigned char *cg = romfs_pak_entry(CG_IDX, CG_PAK, set, &cn);
    Set *s = set_parse(set, sst, sn, cg, cn, row_masks(set), G.slots, 1);
    if (!s)
        return NULL;
    if (free_slot < 0) {
        free_slot = oldest;
        set_free(G.sets[free_slot]);
    }
    s->use = ++G.clock;
    G.sets[free_slot] = s;
    return s;
}

/* --------------------------------------------------------- public: sets */

int kit_sprite_set_count(void)
{
    return ready() ? G.rows : -1;
}

int kit_sprite_animation_slots(void)
{
    return ready() ? G.slots : -1;
}

int kit_sprite_format(int set)
{
    Set *s = get(set);
    return s ? s->format : -1;
}

int kit_sprite_palette_bytes(int set)
{
    Set *s = get(set);
    return s ? fmt_bytes(s->format) : -1;
}

int kit_sprite_palette_colors(int set)
{
    Set *s = get(set);
    return s ? fmt_colors(s->format) : -1;
}

int kit_sprite_palette_count(int set)
{
    Set *s = get(set);
    if (!s)
        return -1;
    int n = (int)(s->pal_size / (unsigned int)fmt_bytes(s->format));
    return n > 0 ? n : 1;
}

int kit_sprite_palette(int set, int palette, unsigned int *rgba, int max)
{
    Set *s = get(set);
    if (rgba && max > 0)
        memset(rgba, 0, (size_t)max * sizeof *rgba);
    if (!s || !rgba || max <= 0 || palette < 0 || palette >= kit_sprite_palette_count(set))
        return -1;
    int n = fmt_colors(s->format);
    if (n > max)
        n = max;
    unsigned long long off = (unsigned long long)palette * (unsigned int)fmt_bytes(s->format);
    for (int i = 0; i < n; i++)
        rgba[i] = off + 2 * i + 2 <= s->pal_size ? ui_rgb555(rd16(s->pal + off + 2 * i)) : ui_rgb555(0);
    return n;
}

int kit_sprite_frame_count(int set)
{
    Set *s = get(set);
    return s ? s->frames : -1;
}

static const unsigned char *piece_table(const Set *s, int g, int *count)
{
    const unsigned char *p = s->ft + rd16(s->ft + 8 * g);
    *count = (int)rd32(p);
    return p + 4;
}

int kit_sprite_frame_pieces(int set, int frame, UiRect *pieces, int max)
{
    Set *s = get(set);
    if (pieces && max > 0)
        memset(pieces, 0, (size_t)max * sizeof *pieces);
    if (!s || frame < 0 || frame >= s->frames)
        return -1;
    int n;
    const unsigned char *p = piece_table(s, frame, &n);
    for (int j = 0; j < n && pieces && j < max; j++)
        pieces[j] = (UiRect){rs16(p + 8 * j), rs16(p + 8 * j + 2), rs16(p + 8 * j + 4), rs16(p + 8 * j + 6)};
    return n;
}

/* The pieces' bounding box in frame coordinates. */
static UiRect frame_box(const Set *s, int g)
{
    int n;
    const unsigned char *p = piece_table(s, g, &n);
    if (n <= 0)
        return (UiRect){0, 0, 0, 0};
    int x0 = 1 << 20, y0 = 1 << 20, x1 = -(1 << 20), y1 = -(1 << 20);
    for (int j = 0; j < n; j++) {
        int x = rs16(p + 8 * j), y = rs16(p + 8 * j + 2), w = rs16(p + 8 * j + 4), h = rs16(p + 8 * j + 6);
        x0 = x < x0 ? x : x0, y0 = y < y0 ? y : y0;
        x1 = x + w > x1 ? x + w : x1, y1 = y + h > y1 ? y + h : y1;
    }
    return (UiRect){x0, y0, x1 - x0, y1 - y0};
}

int kit_sprite_frame_image(int set, int frame, int palette, UiImage *out, int *ax, int *ay)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    if (ax)
        *ax = 0;
    if (ay)
        *ay = 0;
    Set *s = get(set);
    if (!s || !out || frame < 0 || frame >= s->frames || palette < 0 || palette >= kit_sprite_palette_count(set))
        return -1;
    for (Image *im = s->images; im; im = im->next) {
        if (im->frame == frame && im->palette == palette) {
            *out = im->bmp.img;
            if (ax)
                *ax = im->ax;
            if (ay)
                *ay = im->ay;
            return 0;
        }
    }
    unsigned int tn = 0;
    const unsigned char *tex = texels(s, frame, &tn);
    if (!tex)
        return -1;
    Image *im = calloc(1, sizeof *im);
    UiRect box = frame_box(s, frame);
    int empty = box.w <= 0 || box.h <= 0;
    if (!empty && (box.w > MAX_PIECE || box.h > MAX_PIECE)) {
        free(im);
        return -1;
    }
    if (!im || kit_bitmap_new(&im->bmp, empty ? 1 : box.w, empty ? 1 : box.h) != 0) {
        free(im);
        return -1;
    }
    im->frame = frame, im->palette = palette;
    im->ax = empty ? 0 : -box.x, im->ay = empty ? 0 : -box.y;
    if (!empty) {
        unsigned int lut[256];
        int code = s->frame_fmt[frame];
        colour_lut(s, (unsigned long long)s->frame_pal[frame] * 16 + (unsigned long long)palette * fmt_bytes(code), code,
                   lut);
        int n;
        const unsigned char *p = piece_table(s, frame, &n);
        unsigned int o = 0;
        /* ffta2sprite.frame_image: pieces in order, each row-major from
         * the running texel offset (SpriteAnimLayer_Draw.c:218); a later
         * piece overwrites (no ROM frame has overlapping pieces). */
        for (int j = 0; j < n; j++) {
            int x = rs16(p + 8 * j) - box.x, y = rs16(p + 8 * j + 2) - box.y;
            int w = rs16(p + 8 * j + 4), h = rs16(p + 8 * j + 6);
            for (int yy = 0; yy < h; yy++)
                for (int xx = 0; xx < w; xx++, o++)
                    im->bmp.px[(size_t)(y + yy) * box.w + x + xx] = lut[o < tn ? tex[o] : 0];
        }
    }
    im->next = s->images;
    s->images = im;
    *out = im->bmp.img;
    if (ax)
        *ax = im->ax;
    if (ay)
        *ay = im->ay;
    return 0;
}

/* --------------------------------------------------- public: animations */

int kit_sprite_layer_mask(int set, int anim)
{
    if (!get(set) || anim < 0 || anim >= G.slots)
        return -1;
    return row_masks(set)[anim];
}

int kit_sprite_animation_count(int set)
{
    if (!get(set))
        return -1;
    int n = 0;
    for (int a = 0; a < G.slots; a++)
        n += row_masks(set)[a] != 0;
    return n;
}

int kit_sprite_animation_id(int set, int n)
{
    if (!get(set) || n < 0)
        return -1;
    for (int a = 0; a < G.slots; a++)
        if (row_masks(set)[a] && n-- == 0)
            return a;
    return -1;
}

static const Layer *find_layer(int set, int anim, int bank, int layer)
{
    Set *s = get(set);
    if (!s || anim < 0 || anim >= s->slots || bank < 0 || bank > 1 || layer < 0 || layer > 3)
        return NULL;
    int k = layer_index(anim, bank, layer);
    return s->entries[k] ? &s->layers[k] : NULL;
}

int kit_sprite_layer(int set, int anim, int bank, int layer, KitSpriteLayer *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    const Layer *l = find_layer(set, anim, bank, layer);
    if (!l || !out)
        return -1;
    *out = (KitSpriteLayer){l->count, l->alpha, l->format, l->length};
    return 0;
}

static void command(const Layer *l, int i, KitSpriteCommand *out)
{
    const unsigned char *c = l->cmd + 16 * i;
    *out = (KitSpriteCommand){c[0], c[1], (int)rd16(c + 2), rs16(c + 4), c[6], c[7], rs16(c + 8), rs16(c + 10),
                              rs16(c + 12)};
}

int kit_sprite_command(int set, int anim, int bank, int layer, int index, KitSpriteCommand *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    const Layer *l = find_layer(set, anim, bank, layer);
    if (!l || !out || index < 0 || index >= l->count)
        return -1;
    command(l, index, out);
    return 0;
}

/* SpriteAnimLayer_Update in closed form (kit_sprite.h, KitSpriteStep). */
static void step(const Layer *l, unsigned int tick, int loop, int frames, KitSpriteStep *s)
{
    memset(s, 0, sizeof *s);
    s->frame = -1;
    if (l->count <= 0) {
        s->finished = 1;
        return;
    }
    int carry_frame = -1, carry_palette = 0;
    unsigned int pos = tick;
    if (!loop || l->length == 0) {
        if (tick >= (unsigned int)l->length) {
            /* Every command has run; the last one stays (:89-90, :104). */
            s->command = l->count - 1;
            s->start = l->length - (int)rd16(l->cmd + 16 * (l->count - 1) + 2);
            s->frame = l->end_frame;
            s->palette = l->end_palette >= 0 ? l->end_palette : 0;
            s->finished = 1;
            goto shown;
        }
    } else {
        pos = tick % (unsigned int)l->length;
        if (tick >= (unsigned int)l->length) {
            carry_frame = l->end_frame;
            carry_palette = l->end_palette >= 0 ? l->end_palette : 0;
        }
    }
    s->frame = carry_frame;
    s->palette = carry_palette;
    unsigned int start = 0;
    for (int i = 0; i < l->count; i++) {
        const unsigned char *c = l->cmd + 16 * i;
        unsigned int d = rd16(c + 2);
        if (c[0] == OP_FRAME)
            s->frame = c[7];
        if (c[0] == OP_FRAME || c[0] == OP_PALETTE)
            s->palette = c[1];
        if (pos < start + d) {
            s->command = i;
            s->start = (int)start;
            break;
        }
        start += d;
    }
shown:;
    const unsigned char *c = l->cmd + 16 * s->command;
    /* A frame id past the table has no pieces to draw (bad data only). */
    s->shown = s->frame >= 0 && s->frame < frames && c[0] != OP_HIDE && (c[6] & 1) && 31 - l->alpha > 1;
}

int kit_sprite_step(int set, int anim, int bank, int layer, unsigned int tick, int loop, KitSpriteStep *out)
{
    if (out) {
        memset(out, 0, sizeof *out);
        out->frame = -1;
    }
    const Layer *l = find_layer(set, anim, bank, layer);
    if (!l || !out)
        return -1;
    step(l, tick, loop, get(set)->frames, out);
    return 0;
}

/* SpriteAnim_ResolveDirectionBank: the requested bank when it has a layer,
 * else bank 0. -1 when the animation has no layer at all. */
static int resolve_bank(int set, int anim, int bank)
{
    int mask = kit_sprite_layer_mask(set, anim);
    if (mask <= 0)
        return -1;
    return bank && (mask >> 4 & 15) ? 1 : 0;
}

int kit_sprite_length(int set, int anim, int bank)
{
    int b = resolve_bank(set, anim, bank ? 1 : 0), best = 0;
    if (b < 0)
        return -1;
    for (int l = 0; l < 4; l++) {
        const Layer *ly = find_layer(set, anim, b, l);
        if (ly && ly->length > best)
            best = ly->length;
    }
    return best;
}

/* ------------------------------------------------------- public: drawing */

typedef struct {
    const Layer *l;
    KitSpriteStep st;
    int z, first;
} Shown;

/* SpriteAnim_ResourceDisablesDirectionFlips.c. */
static int ignores_flips(int set)
{
    return set == 0x8f || (set >= 0x91 && set <= 0x98);
}

/* The bank's layers at TICK in drawing order; returns how many. */
static int pose(int set, int anim, unsigned int tick, int flags, Shown out[4], KitSpriteStep *first)
{
    Set *s = get(set);
    int bank = resolve_bank(set, anim, flags & KIT_SPRITE_BANK1);
    int n = 0, have_first = 0;
    memset(first, 0, sizeof *first);
    if (!s || bank < 0)
        return -1;
    for (int l = 0; l < 4; l++) {
        const Layer *ly = find_layer(set, anim, bank, l);
        if (!ly)
            continue;
        KitSpriteStep st;
        step(ly, tick, !(flags & KIT_SPRITE_ONCE), s->frames, &st);
        int is_first = !have_first;
        if (is_first)
            *first = st, have_first = 1;   /* the game's layers[0] (SpriteAnim_SetDirection.c compacts) */
        if (!st.shown)
            continue;
        int z = rs16(ly->cmd + 16 * st.command + 4);
        int at = n++;
        while (at > 0 && out[at - 1].z > z) {   /* stable: lower z first */
            out[at] = out[at - 1];
            at--;
        }
        out[at] = (Shown){ly, st, z, is_first};
    }
    return n;
}

/* canvas.c's source-over (as kit_draw.c). */
static unsigned int over(unsigned int dst, unsigned int src)
{
    unsigned int a = src >> 24;
    if (a == 255)
        return src;
    if (src == 0)
        return dst;
    unsigned int inv = 255 - a, out = 0;
    for (int shift = 0; shift < 32; shift += 8) {
        unsigned int v = ((src >> shift) & 255) + (((dst >> shift) & 255) * inv + 127) / 255;
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

/* Walk the pieces of layer V placed for X, Y and FLAGS: calls PUT for every
 * texel (or once per piece with texel -1 when TEX is NULL). */
typedef void (*PutFn)(void *ctx, int px, int py, int texel);

static void place(const Set *s, const Shown *v, int x, int y, int flags, const unsigned char *tex, unsigned int tn,
                  PutFn put, void *ctx)
{
    const unsigned char *c = v->l->cmd + 16 * v->st.command;
    int cf = ignores_flips(s->id) ? 0 : flags & 3;
    int dx = rs16(c + 10), dy = rs16(c + 12);
    if (cf & 1)
        dx = -dx;
    if (cf & 2)
        dy = -dy;
    int ex = (cf & 1) ^ (c[6] >> 1 & 1), ey = (cf >> 1 & 1) ^ (c[6] >> 2 & 1), n;
    /* in long long, clamped at PUT: X and Y may be any int */
    long long ox = (long long)x + dx, oy = (long long)y + KIT_SPRITE_ORIGIN_Y + dy;
    const unsigned char *p = piece_table(s, v->st.frame, &n);
    unsigned int o = 0;
    for (int j = 0; j < n; j++) {
        int px = rs16(p + 8 * j), py = rs16(p + 8 * j + 2), w = rs16(p + 8 * j + 4), h = rs16(p + 8 * j + 6);
        if (!tex) {
            /* the piece's box, as two corners */
            put(ctx, sat(ex ? ox - px - w + 1 : ox + px), sat(ey ? oy - py - h + 1 : oy + py), -1);
            put(ctx, sat(ex ? ox - px : ox + px + w - 1), sat(ey ? oy - py : oy + py + h - 1), -1);
            continue;
        }
        for (int yy = 0; yy < h; yy++)
            for (int xx = 0; xx < w; xx++, o++)
                put(ctx, sat(ex ? ox - px - xx : ox + px + xx), sat(ey ? oy - py - yy : oy + py + yy),
                    o < tn ? tex[o] : 0);
    }
}

typedef struct {
    Canvas *c;
    UiRect clip;
    unsigned int lut[256];
    unsigned int tint;
    int alpha;
} DrawCtx;

static void put_pixel(void *ctx, int px, int py, int texel)
{
    DrawCtx *d = ctx;
    if (px < d->clip.x || py < d->clip.y || px >= d->clip.x + d->clip.w || py >= d->clip.y + d->clip.h)
        return;
    unsigned int v = d->lut[texel];
    if (!v)
        return;
    v = kit_fade(kit_tint(v, d->tint), d->alpha);
    d->c->px[py][px] = over(d->c->px[py][px], v);
}

typedef struct {
    int x0, y0, x1, y1, any;
} BoxCtx;

static void put_box(void *ctx, int px, int py, int texel)
{
    BoxCtx *b = ctx;
    (void)texel;
    if (!b->any || px < b->x0)
        b->x0 = px;
    if (!b->any || py < b->y0)
        b->y0 = py;
    if (!b->any || px > b->x1)
        b->x1 = px;
    if (!b->any || py > b->y1)
        b->y1 = py;
    b->any = 1;
}

int kit_sprite_draw(Canvas *c, UiRect clip, int x, int y, int set, int anim, unsigned int tick, int palette,
                    int flags, KitPaint paint)
{
    Set *s = get(set);
    if (!s || !c || palette < 0 || palette >= kit_sprite_palette_count(set))
        return -1;
    Shown v[4];
    KitSpriteStep first;
    int n = pose(set, anim, tick, flags ^ (paint.flip & 3), v, &first);
    if (n < 0)
        return -1;
    /* Instance alpha as a 5-bit polygon alpha; per layer
     * (31 - reduction) x alpha / 31, dropped at 1 or less
     * (SpriteAnimLayer_Draw.c:56-59, GraphicsCommandPrimitiveQueueRuntime.c:744). */
    int a5 = paint.alpha <= 0 ? 0 : paint.alpha >= 255 ? 31 : (paint.alpha * 31 + 127) / 255;
    DrawCtx d;
    d.c = c;
    d.clip = ui_rect_intersect(clip, KIT_ALL);
    d.tint = paint.tint;
    for (int i = 0; i < n; i++) {
        int eff = (31 - v[i].l->alpha) * a5 / 31;
        if (eff > 31)
            eff = 31;
        if (eff <= 1)
            continue;
        unsigned int tn = 0;
        const unsigned char *tex = texels(s, v[i].st.frame, &tn);
        if (!tex)
            continue;
        /* Layer 0's palette for every layer (SpriteAnim_Draw.c:58-63) unless
         * the animation has layer palettes; layers above 0 then have
         * palette offset 0 (SpriteAnim_Create.c:52). */
        unsigned long long off;
        int code = v[i].l->format;
        if ((flags & KIT_SPRITE_LAYER_PALETTES) && !v[i].first)
            off = (unsigned long long)v[i].st.palette * 16;
        else
            off = (unsigned long long)first.palette * 16 + (unsigned long long)palette * fmt_bytes(code);
        colour_lut(s, off, code, d.lut);
        d.alpha = (eff * 255 + 15) / 31;
        place(s, &v[i], x, y, flags ^ (paint.flip & 3), tex, tn, put_pixel, &d);
    }
    return 0;
}

int kit_sprite_bounds(int set, int anim, unsigned int tick, int flags, UiRect *out)
{
    if (out)
        *out = (UiRect){0, 0, 0, 0};
    Set *s = get(set);
    if (!s || !out)
        return -1;
    Shown v[4];
    KitSpriteStep first;
    int n = pose(set, anim, tick, flags, v, &first);
    if (n < 0)
        return -1;
    BoxCtx b = {0, 0, 0, 0, 0};
    for (int i = 0; i < n; i++)
        if (31 - v[i].l->alpha > 1)
            place(s, &v[i], 0, 0, flags, NULL, 0, put_box, &b);
    if (b.any)
        *out = (UiRect){b.x0, b.y0, b.x1 - b.x0 + 1, b.y1 - b.y0 + 1};
    return 0;
}

/* ------------------------------------------------------- unit -> sprite */

int kit_sprite_unit(int template_id, int unit_type, int enemy, int *set, int *palette)
{
    if (set)
        *set = 0;
    if (palette)
        *palette = 0;
    if (!ready() || !set || !palette)
        return -1;
    /* SystemData tables 0 and 1 (SystemData_LoadInitialTables,
     * SystemDataTableLoads.c:96-97); uncompressed records. */
    int t = template_id != 0 ? 0 : 1;
    if (!G.sys[t]) {
        G.sys[t] = romfs_pak_entry(SYSDATA_IDX, SYSDATA_PAK, t, &G.sys_size[t]);
        if (!G.sys[t])
            return -1;
    }
    int idx = t == 0 ? template_id : unit_type;
    int last = t == 0 ? 113 : 162;   /* UnitTemplate_GetData.c, UnitType_GetData.c clamps */
    idx = idx < 0 ? 0 : idx > last ? last : idx;
    unsigned int stride = t == 0 ? 28 : 72;
    unsigned int sprite = t == 0 ? 6 : 4, pal = t == 0 ? 0xe : 0xc;   /* properties 0x53 and 0x57 */
    if (enemy)
        sprite += 4, pal += 1;                                       /* 0x55 and 0x58 */
    unsigned long long at = (unsigned long long)idx * stride;
    if (at + stride > G.sys_size[t])
        return -1;
    *set = (int)rd16(G.sys[t] + at + sprite);
    *palette = G.sys[t][at + pal];
    return 0;
}

int kit_sprite_unit_art(int template_id, int unit_type, int enemy, int *face, int *menu_entry)
{
    if (face)
        *face = 0;
    if (menu_entry)
        *menu_entry = 0;
    if (!ready())
        return -1;
    int t = template_id != 0 ? 0 : 1;
    if (!G.sys[t]) {
        G.sys[t] = romfs_pak_entry(SYSDATA_IDX, SYSDATA_PAK, t, &G.sys_size[t]);
        if (!G.sys[t])
            return -1;
    }
    int idx = t == 0 ? template_id : unit_type;
    int last = t == 0 ? 113 : 162;
    idx = idx < 0 ? 0 : idx > last ? last : idx;
    unsigned int stride = t == 0 ? 28 : 72;
    unsigned int portrait = (t == 0 ? 2 : 0) + (enemy ? 2 : 0);        /* properties 0x4f, 0x50 */
    unsigned int top = (t == 0 ? 0x18 : 0x3f) + (enemy ? 1 : 0);       /* properties 0xb3, 0xb4 */
    unsigned long long at = (unsigned long long)idx * stride;
    if (at + stride > G.sys_size[t])
        return -1;
    if (face)
        *face = (int)rd16(G.sys[t] + at + portrait);
    if (menu_entry) {
        int n = G.sys[t][at + top];
        *menu_entry = n != 0 ? n - 1 : 0;
    }
    return 0;
}

/* ---------------------------------------------------------- validation */

int kit_sprite_parse(const unsigned char *sst, unsigned int sst_size, const unsigned char *cg, unsigned int cg_size,
                     const unsigned char *masks, int mask_count, int *frames, int *layers)
{
    if (frames)
        *frames = 0;
    if (layers)
        *layers = 0;
    Set *s = set_parse(-1, sst, sst_size, cg, cg_size, masks, mask_count, 0);
    if (!s)
        return -1;
    int ok = 0;
    for (int g = 0; g < s->frames; g++) {
        unsigned int n;
        if (!texels(s, g, &n))
            ok = -1;
    }
    for (int k = 0; k < s->slots * 8; k++)
        if (s->entries[k])
            for (int i = 0; i < s->layers[k].count; i++)
                if (s->layers[k].cmd[16 * i] == OP_FRAME && s->layers[k].cmd[16 * i + 7] >= s->frames)
                    ok = -1;
    if (ok == 0) {
        if (frames)
            *frames = s->frames;
        if (layers)
            *layers = s->layer_count;
    }
    set_free(s);
    return ok;
}
