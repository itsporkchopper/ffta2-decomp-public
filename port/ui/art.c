/* Game art from the ROM (art.h). The UI texture layout and its decoding
 * follow docs/formats/sprites.md "Unit faces (face.pak, UI texture)" and
 * tools/ffta2sprite.py UiTexture.image(), with colours through ui_rgb555
 * and premultiplied alpha. */
#include "art.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "romfs.h"

/* ------------------------------------------------------------ cache */

typedef struct {
    char key[40];
    UiImage img;
    UiRect src;
    int border;
    int language;
} Entry;

static Entry *cache;
static int cache_count, cache_cap;

/* Language_GetResourceCode's codes by Language_GetResourceIndex
 * (Language_GetResourceCode.c:10-23). */
static const char *const language_codes[4] = {"us", "de", "es", "fr"};
static int language;

int art_set_language(int index)
{
    if (index < 0 || index > 3)
        return -1;
    language = index;
    return 0;
}

int art_language(void)
{
    return language;
}

static const Entry *cache_find(const char *key)
{
    for (int i = 0; i < cache_count; i++)
        if (cache[i].language == language && strcmp(cache[i].key, key) == 0)
            return &cache[i];
    return NULL;
}

/* Takes ownership of IMG's pixels; 0 on success. */
static int cache_add(const char *key, UiImage img, UiRect src, int border)
{
    if (cache_count == cache_cap) {
        int cap = cache_cap ? 2 * cache_cap : 64;
        Entry *grown = realloc(cache, (size_t)cap * sizeof *grown);
        if (!grown)
            return -1;
        cache = grown, cache_cap = cap;
    }
    Entry *e = &cache[cache_count++];
    snprintf(e->key, sizeof e->key, "%s", key);
    e->img = img, e->src = src, e->border = border;
    e->language = language;
    return 0;
}

/* ------------------------------------------------------- UI texture */

static unsigned int rd16(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}

typedef struct {
    const unsigned char *d;
    unsigned int size;
    int pal_bytes, w, h, hw, rects;
    unsigned int texel_off, pal_off;
} Tex;

/* Header (include/ui_texture_cache.h:6-12): u16 palette bytes, u16 width,
 * u16 height, u8 format, u8 rectangle count, doubled for faces
 * (UiTextureCacheStorage.c:343-345); rectangles at 8; texels after them;
 * the palette after the texels (:361-362). Format byte to GX format:
 * UiTextureCacheStorage.c:200-209. STRICT is ffta2sprite.ui_texture_fit:
 * a power-of-two width and at most 3 bytes after the palette. */
static int tex_parse(Tex *t, const unsigned char *d, unsigned int size, int paired, int strict)
{
    static const int gx[6] = {2, 3, 4, 0, 1, 6};
    if (!d || size < 8 || d[6] > 5 || !gx[d[6]])
        return -1;
    t->d = d, t->size = size;
    t->pal_bytes = (int)rd16(d), t->w = (int)rd16(d + 2), t->h = (int)rd16(d + 4);
    t->hw = gx[d[6]];
    t->rects = d[7] * (paired ? 2 : 1);
    if (t->w <= 0 || t->h <= 0 || t->w > 1024 || t->h > 1024)
        return -1;
    unsigned int n = (unsigned int)(t->w * t->h);
    /* the byte count rounds down (UiTextureCacheStorage.c:264-275); a pixel
     * count that does not fill whole bytes would be decoded past it */
    if ((t->hw == 2 && (n & 3)) || (t->hw == 3 && (n & 1)))
        return -1;
    unsigned int texel_bytes = t->hw == 2 ? n >> 2 : t->hw == 3 ? n >> 1 : n;
    t->texel_off = 8 + 8u * (unsigned int)t->rects;
    t->pal_off = t->texel_off + texel_bytes;
    unsigned int end = t->pal_off + (unsigned int)t->pal_bytes;
    if (end > size)
        return -1;
    if (strict && ((t->w & (t->w - 1)) || t->w < 8 || size - end >= 4))
        return -1;
    return 0;
}

/* Rectangle I (u16 x, y, w, h; UiTextureCacheStorage.c:351-358). */
static UiRect tex_rect(const Tex *t, int i)
{
    const unsigned char *p = t->d + 8 + 8 * i;
    return (UiRect){(int)rd16(p), (int)rd16(p + 2), (int)rd16(p + 4), (int)rd16(p + 6)};
}

static int inside(UiRect r, int w, int h)
{
    return r.x >= 0 && r.y >= 0 && r.w > 0 && r.h > 0 && r.x + r.w <= w && r.y + r.h <= h;
}

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

/* The whole texture as premultiplied RGBA, the palette read from
 * SHIFT bytes into it (a palette bank). Index and alpha per GX format
 * (DS hardware, GBATEK; ffta2sprite.texel_rgba): 1 = A3I5, 6 = A5I3,
 * 2/3/4 = 2/4/8-bit index with index 0 transparent; lowest bits leftmost.
 * An index past the palette is magenta, as in ffta2sprite. */
static unsigned int *tex_decode(const Tex *t, int shift)
{
    unsigned int ncol = (unsigned int)t->pal_bytes / 2, pal[256];
    if (ncol > 256)
        ncol = 256;
    for (unsigned int i = 0; i < ncol; i++) {
        unsigned int o = (unsigned int)shift + 2 * i;
        pal[i] = o + 2 <= (unsigned int)t->pal_bytes ? ui_rgb555(rd16(t->d + t->pal_off + o)) : ui_rgb555(0);
    }
    unsigned int *px = malloc((size_t)t->w * t->h * sizeof *px);
    if (!px)
        return NULL;
    const unsigned char *tx = t->d + t->texel_off;
    for (int i = 0; i < t->w * t->h; i++) {
        unsigned int v, a;
        switch (t->hw) {
        case 2: v = (tx[i >> 2] >> ((i & 3) * 2)) & 3, a = v ? 255 : 0; break;
        case 3: v = (tx[i >> 1] >> ((i & 1) * 4)) & 15, a = v ? 255 : 0; break;
        case 1: v = tx[i] & 31, a = (tx[i] >> 5) * 255 / 7; break;
        case 6: v = tx[i] & 7, a = (tx[i] >> 3) * 255 / 31; break;
        default: v = tx[i], a = v ? 255 : 0; break;
        }
        px[i] = premultiply(v < ncol ? pal[v] : UI_RGBA(255, 0, 255, 0), a);
    }
    return px;
}

static void copy_rect(unsigned int *dst, int dw, int dx, int dy, const unsigned int *src, int sw, UiRect r)
{
    for (int y = 0; y < r.h; y++)
        memcpy(dst + (size_t)(dy + y) * dw + dx, src + (size_t)(r.y + y) * sw + r.x, (size_t)r.w * sizeof *dst);
}

/* gUiTextureLocalizedResourceNames (0x0211d03c, 20 pointers), the names
 * UiTexture_UsesLocalizedPath (UiTexture_UsesLocalizedPath.c:12-17)
 * compares with strcmp. port/tests/art_test.c loads all 20 and checks
 * their sizes against ffta2sprite.dst_local_names' list; for none of them
 * does the shared path give a texture of the same size, so a name missing
 * here fails the test. */
static const char *const localized[20] = {
    "auc_foundation_4bit", "battle_clear", "bt_battle_status", "bt_win_gauge", "cha_make_4bit",
    "cha_make_8bit", "com_key", "com_signal", "Hensei_4bit", "mini_world_back",
    "name", "pub_pubmenu", "pub_pubmenu_2", "quest", "report_4bit",
    "report_8bit", "Save_Load", "shop_menu", "title_2", "win_title",
};

/* The file of texture NAME (malloc'ed, the caller frees) or NULL. Names
 * fit the cache entry's 0x18-byte name field (include/ui_texture_cache.h)
 * and are plain identifiers. */
static unsigned char *dst_file(const char *name, unsigned int *size)
{
    size_t n = name ? strlen(name) : 0;
    if (n == 0 || n >= 0x18)
        return NULL;
    for (size_t i = 0; i < n; i++) {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'))
            return NULL;
    }
    int local = 0;
    for (int i = 0; i < 20; i++)
        local |= strcmp(localized[i], name) == 0;
    char path[64];
    /* gUiTextureLoadLocalizedPathFmt / gUiTextureLoadSharedPathFmt; the
     * port is English (Language_GetResourceCode "us") unless
     * art_set_language says otherwise */
    if (local)
        snprintf(path, sizeof path, "menu/dst_bin/%s/%s_dst.bin", language_codes[language], name);
    else
        snprintf(path, sizeof path, "menu/dst_bin/%s_dst.bin", name);
    return romfs_read(path, size);
}

static int fail(UiImage *out)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    return -1;
}

int art_ui_texture(const char *name, UiImage *out)
{
    if (!out)
        return -1;
    char key[40];
    if (!name || strlen(name) >= 0x18)
        return fail(out);
    snprintf(key, sizeof key, "t:%s", name);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    unsigned int size;
    unsigned char *d = dst_file(name, &size);
    Tex t;
    unsigned int *px = NULL;
    if (d && tex_parse(&t, d, size, 0, 1) == 0)
        px = tex_decode(&t, 0);
    UiImage img = {px ? t.w : 0, px ? t.h : 0, px};
    free(d);
    if (!px || cache_add(key, img, (UiRect){0, 0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}

static int bank_bytes(int hw);

int art_ui_texture_palette(const char *name, int palette, UiImage *out)
{
    if (!out)
        return -1;
    char key[40];
    if (!name || strlen(name) >= 0x18 || palette < 0 || palette > 0xff)
        return fail(out);
    snprintf(key, sizeof key, "p:%s:%d", name, palette);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    unsigned int size;
    unsigned char *d = dst_file(name, &size);
    Tex t;
    unsigned int *px = NULL;
    if (d && tex_parse(&t, d, size, 0, 1) == 0) {
        int bb = bank_bytes(t.hw);
        if (bb > 0 && (palette + 1) * bb <= t.pal_bytes)
            px = tex_decode(&t, palette * bb);
    }
    UiImage img = {px ? t.w : 0, px ? t.h : 0, px};
    free(d);
    if (!px || cache_add(key, img, (UiRect){0, 0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}

int art_ui_texture_palette_file(const char *name, const char *palette_path, UiImage *out)
{
    if (!out)
        return -1;
    char key[40];
    if (!name || !palette_path || strlen(name) >= 0x18 ||
        snprintf(key, sizeof key, "e:%s:%s", name, palette_path) >= (int)sizeof key)
        return fail(out);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    unsigned int size = 0, plt_size = 0;
    unsigned char *d = dst_file(name, &size);
    unsigned char *plt = romfs_read(palette_path, &plt_size);
    unsigned char *copy = d && plt ? malloc(size) : NULL;
    Tex t;
    unsigned int *px = NULL;
    if (copy && tex_parse(&t, d, size, 0, 1) == 0) {
        memcpy(copy, d, size);
        for (int i = 0; i < t.pal_bytes; i++)
            copy[t.pal_off + (unsigned int)i] = (unsigned int)i < plt_size ? plt[i] : 0;
        t.d = copy;
        px = tex_decode(&t, 0);
    }
    UiImage img = {px ? t.w : 0, px ? t.h : 0, px};
    free(copy);
    free(d);
    free(plt);
    if (!px || cache_add(key, img, (UiRect){0, 0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}

/* Rectangle tables by texture name. */
typedef struct {
    char name[0x18];
    UiRect *rects;
    int count;
} RectTable;

static RectTable *rect_tables;
static int rect_table_count, rect_table_cap;

static const RectTable *rect_table(const char *name)
{
    for (int i = 0; i < rect_table_count; i++)
        if (strcmp(rect_tables[i].name, name) == 0)
            return &rect_tables[i];
    unsigned int size;
    unsigned char *d = dst_file(name, &size);
    Tex t;
    UiRect *rects = NULL;
    int ok = d && tex_parse(&t, d, size, 0, 1) == 0 && t.rects > 0 &&
             (rects = malloc((size_t)t.rects * sizeof *rects)) != NULL;
    for (int i = 0; ok && i < t.rects; i++)
        rects[i] = tex_rect(&t, i);   /* inside: tex_parse put the texels after them */
    free(d);
    if (ok && rect_table_count == rect_table_cap) {
        int cap = rect_table_cap ? 2 * rect_table_cap : 16;
        RectTable *grown = realloc(rect_tables, (size_t)cap * sizeof *grown);
        if (grown)
            rect_tables = grown, rect_table_cap = cap;
        else
            ok = 0;
    }
    if (!ok) {
        free(rects);
        return NULL;
    }
    RectTable *r = &rect_tables[rect_table_count++];
    snprintf(r->name, sizeof r->name, "%s", name);
    r->rects = rects, r->count = t.rects;
    return r;
}

int art_ui_texture_rect(const char *name, int index, UiRect *out)
{
    if (!out)
        return -1;
    *out = (UiRect){0, 0, 0, 0};
    if (!name || strlen(name) >= 0x18 || index < 0)
        return -1;
    const RectTable *r = rect_table(name);
    if (!r)
        return -1;
    *out = r->rects[index < r->count ? index : r->count - 1];
    return 0;
}

/* ------------------------------------------------------------- faces */

int art_face(int face_id, UiImage *out)
{
    if (!out)
        return -1;
    if (face_id < 0 || face_id > 0xffff)
        return fail(out);
    char key[40];
    snprintf(key, sizeof key, "f:%d", face_id);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    unsigned int size;
    unsigned char *d = romfs_pak_entry("menu/face_rom/face_rom.idx", "menu/face_rom/face.pak", face_id, &size);
    Tex t;
    unsigned int *sheet = NULL, *px = NULL;
    int n = 0, x0 = 0, x1 = 0, y0 = 0, y1 = 0, ok;
    ok = d && tex_parse(&t, d, size, 1, 0) == 0 && (n = t.rects / 2) > 0;
    /* UiTexture_DrawPairedRectList.c:30-53: source rect i drawn at
     * (x + dst.x, y - dst.y), dst = rect i + n */
    for (int i = 0; ok && i < n; i++) {
        UiRect s = tex_rect(&t, i), p = tex_rect(&t, i + n);
        ok = inside(s, t.w, t.h);
        if (i == 0 || p.x < x0) x0 = p.x;
        if (i == 0 || p.x + s.w > x1) x1 = p.x + s.w;
        if (i == 0 || -p.y < y0) y0 = -p.y;
        if (i == 0 || -p.y + s.h > y1) y1 = -p.y + s.h;
    }
    ok = ok && x1 - x0 <= 1024 && y1 - y0 <= 1024 && (sheet = tex_decode(&t, 0)) != NULL &&
         (px = calloc((size_t)(x1 - x0) * (y1 - y0), sizeof *px)) != NULL;
    for (int i = 0; ok && i < n; i++) {
        UiRect s = tex_rect(&t, i), p = tex_rect(&t, i + n);
        copy_rect(px, x1 - x0, p.x - x0, -p.y - y0, sheet, t.w, s);
    }
    free(sheet);
    free(d);
    UiImage img = {x1 - x0, y1 - y0, px};
    /* the entry's src holds the anchor (the point the game draws the face
     * at) inside the image */
    if (!ok || cache_add(key, img, (UiRect){-x0, -y0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}

int art_face_anchor(int face_id, int *ax, int *ay)
{
    UiImage img;
    if (!ax || !ay || art_face(face_id, &img) != 0)
        return -1;
    char key[40];
    snprintf(key, sizeof key, "f:%d", face_id);
    const Entry *e = cache_find(key);
    if (!e)
        return -1;
    *ax = e->src.x;
    *ay = e->src.y;
    return 0;
}

/* ------------------------------------------------------ window skins */

/* UiTexture_GetPaletteBankByteSize (UiTextureCacheStorage.c:277-289) by
 * GX format; the frame's palette is bank * this into the texture's
 * palette (Obj_CreateFramedWindow.c:265-267, Obj_CreateListWindow.c:275-277). */
static int bank_bytes(int hw)
{
    switch (hw) {
    case 2: return 8;
    case 3: return 0x20;
    case 4: return 0x200;
    case 1: return 0x40;
    case 6: return 0x10;
    }
    return 0;
}

int art_window_skin(int style, UiImage *out, UiRect *src, int *border)
{
    static const char *const names[3] = {"win_sys_1", "win_sys_2", "win_sys_3"};
    if (src)
        *src = (UiRect){0, 0, 0, 0};
    if (border)
        *border = 0;
    if (!out || !src || !border)
        return fail(out);
    int kind = style & ~ART_WINDOW_FIELD;
    if (style < 0 || kind > ART_WINDOW_FULL)
        return fail(out);
    char key[40];
    snprintf(key, sizeof key, "s:%d", style);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img, *src = e->src, *border = e->border;
        return 0;
    }
    unsigned int size;
    unsigned char *d = dst_file(names[kind], &size);
    Tex t;
    unsigned int *sheet = NULL, *px = NULL;
    UiRect r[9];
    int cols[3] = {0}, rows[3] = {0}, w = 0, h = 0, b = 0;
    int ok = d && tex_parse(&t, d, size, 0, 1) == 0 && t.rects >= 9;
    if (ok) {
        int bank = style & ART_WINDOW_FIELD ? 0 : 1, bb = bank_bytes(t.hw);
        if ((bank + 1) * bb > t.pal_bytes)
            bank = 0;
        for (int i = 0; i < 9; i++)
            r[i] = tex_rect(&t, i), ok &= inside(r[i], t.w, t.h);
        /* pieces 0-2 top, 3-5 middle, 6-8 bottom row
         * (Obj_CreateFramedWindow.c:213-238, Obj_DrawWindowFrame.c:118-126) */
        cols[0] = r[0].w, cols[1] = r[4].w, cols[2] = r[2].w;
        rows[0] = r[0].h, rows[1] = r[4].h, rows[2] = r[6].h;
        for (int i = 0; i < 9; i++)
            ok &= r[i].w == cols[i % 3] && r[i].h == rows[i / 3];
        b = cols[0];
        ok &= cols[2] == b && rows[0] == b && rows[2] == b;
        w = cols[0] + cols[1] + cols[2], h = rows[0] + rows[1] + rows[2];
        ok = ok && (sheet = tex_decode(&t, bank * bb)) != NULL && (px = malloc((size_t)w * h * sizeof *px)) != NULL;
    }
    for (int i = 0, y = 0; ok && i < 3; y += rows[i++])
        for (int j = 0, x = 0; j < 3; x += cols[j++])
            copy_rect(px, w, x, y, sheet, t.w, r[3 * i + j]);
    free(sheet);
    free(d);
    UiImage img = {w, h, px};
    UiRect whole = {0, 0, w, h};
    if (!ok || cache_add(key, img, whole, b) != 0) {
        free(px);
        return fail(out);
    }
    *out = img, *src = whole, *border = b;
    return 0;
}

/* -------------------------------------------------------- item icons */

int art_item_icon(int item_id, UiImage *out)
{
    if (!out)
        return -1;
    if (item_id < 0 || item_id > 0xffff)
        return fail(out);
    char key[40];
    snprintf(key, sizeof key, "i:%d", item_id);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    /* ItemIcon_GetBankIndex.c:4-7; the u16 subtract loop of
     * ItemIconBankLoads.c:153-156 leaves id & 0xff */
    int bank = item_id >> 8 > 2 ? 2 : item_id >> 8, icon = item_id & 0xff;
    char path[64];
    unsigned int pak_size = 0, bhd_size = 0, plt_size = 0;
    snprintf(path, sizeof path, "menu/icon_rom/itemicon%02d.pak", bank);   /* gItemIconPakAllocPathFmt */
    unsigned char *pak = romfs_read(path, &pak_size);
    snprintf(path, sizeof path, "menu/icon_rom/itemicon%02d.bhd", bank);   /* gItemIconBhd00Path..02 */
    unsigned char *bhd = romfs_read(path, &bhd_size);
    unsigned char *plt = romfs_read("menu/icon_rom/itemicon.plt", &plt_size);   /* gItemIconPalettePath */
    unsigned int *px = NULL;
    unsigned int at = (unsigned int)icon << 7, hb = 4 + (unsigned int)(icon >> 1);
    if (pak && bhd && plt && at + 0x80 <= pak_size && hb < bhd_size) {
        /* ItemIconBankLoads.c:157-160: the palette number, then 0x80 texel bytes */
        unsigned int nib = (bhd[hb] >> (icon & 1 ? 4 : 0)) & 3, po = nib * 0x20;
        if (po + 0x20 <= plt_size && (px = malloc(256 * sizeof *px)) != NULL)
            for (int i = 0; i < 256; i++) {
                /* 16 x 16, GX format 3 (ItemIcon_CreateTextureStrip.c:29-32) */
                unsigned int v = (pak[at + (i >> 1)] >> ((i & 1) * 4)) & 15;
                px[i] = premultiply(ui_rgb555(rd16(plt + po + 2 * v)), v ? 255 : 0);
            }
    }
    free(pak);
    free(bhd);
    free(plt);
    UiImage img = {16, 16, px};
    if (!px || cache_add(key, img, (UiRect){0, 0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}

/* ------------------------------------------------------ unit images */

int art_unit_image(int entry, int image, UiImage *out)
{
    enum { PALETTE = 0, IMAGES = 0x21, IMAGE_BYTES = 0x280, W = 32, H = 40 };
    if (!out)
        return -1;
    if (entry < 0 || entry > 0xffff || image < 0 || image > 4)
        return fail(out);
    char key[40];
    snprintf(key, sizeof key, "u:%d:%d", entry, image);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    unsigned int size = 0;
    /* gAtlPakPath, MenuGraphics_BeginUnitResourceRead.c:52 */
    unsigned char *d = romfs_pak_entry("menu/atl_rom/atl_rom.idx", "menu/atl_rom/atl.pak", entry, &size);
    unsigned int *px = NULL;
    unsigned int at = IMAGES + (unsigned int)image * IMAGE_BYTES;
    if (d && size >= IMAGES && image < d[IMAGES - 1] && at + IMAGE_BYTES <= size && (px = malloc(W * H * sizeof *px)) != NULL)
        /* 20 4bpp tiles, 4 per row (MenuGraphics_BeginUnitBg2ImageLoad.c:29-48),
         * low nibble left; colour 0 transparent (a BG layer's colour 0) */
        for (int t = 0; t < 20; t++)
            for (int y = 0; y < 8; y++)
                for (int x = 0; x < 8; x++) {
                    unsigned int b = d[at + (unsigned int)t * 32 + (unsigned int)y * 4 + (unsigned int)x / 2];
                    unsigned int v = x & 1 ? b >> 4 : b & 15;
                    px[((t / 4) * 8 + y) * W + (t % 4) * 8 + x] =
                        premultiply(ui_rgb555(rd16(d + PALETTE + 2 * v)), v ? 255 : 0);
                }
    free(d);
    UiImage img = {W, H, px};
    if (!px || cache_add(key, img, (UiRect){0, 0, 0, 0}, 0) != 0) {
        free(px);
        return fail(out);
    }
    *out = img;
    return 0;
}
