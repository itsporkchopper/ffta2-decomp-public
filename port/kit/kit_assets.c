/* The asset catalog (kit_assets.h). The UI texture layout and decoding
 * follow port/ui/art.c (tex_parse, tex_decode: one rule set, so a texture
 * decodes to the same pixels here and there); pc.idx is walked as
 * tools/ffta2fs.py PcArchive._bucket / resolve and port/ui/romfs.c
 * pc_resolve do. Sources are src/main unless an overlay is named. */
#include "kit_assets.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static int s16(const unsigned char *p) { return (short)rd16(p); }
static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

static int fail_img(UiImage *out)
{
    if (out)
        *out = (UiImage){0, 0, NULL};
    return -1;
}

/* UiTexture_ResolveHardwareFormat (UiTextureCacheStorage.c:200-209). */
static int gx_of(int format)
{
    static const int gx[6] = {2, 3, 4, 0, 1, 6};
    return format >= 0 && format <= 5 ? gx[format] : 0;
}

/* Texel bytes of W x H in GX format HW (UiTexture_GetPixelDataSize,
 * UiTextureCacheStorage.c:264-275), or -1 when the pixels do not fill
 * whole bytes. */
static long texel_bytes(int hw, int w, int h)
{
    long n = (long)w * h;
    if (hw == 2)
        return n & 3 ? -1 : n >> 2;
    if (hw == 3)
        return n & 1 ? -1 : n >> 1;
    return n;
}

/* Index and alpha of pixel I (DS hardware, GBATEK; ffta2sprite.texel_rgba;
 * art.c tex_decode): 2/3/4 = 2/4/8-bit index, colour 0 transparent, lowest
 * bits leftmost; 1 = A3I5; 6 = A5I3. */
static unsigned int texel(const unsigned char *tx, int hw, long i, unsigned int *a)
{
    unsigned int v;
    switch (hw) {
    case 2: v = (tx[i >> 2] >> ((i & 3) * 2)) & 3, *a = v ? 255 : 0; break;
    case 3: v = (tx[i >> 1] >> ((i & 1) * 4)) & 15, *a = v ? 255 : 0; break;
    case 1: v = tx[i] & 31, *a = (tx[i] >> 5) * 255 / 7; break;
    case 6: v = tx[i] & 7, *a = (tx[i] >> 3) * 255 / 31; break;
    default: v = tx[i], *a = v ? 255 : 0; break;
    }
    return v;
}

/* W x H pixels of TX (GX format HW) with palette PAL (PAL_BYTES): an index
 * whose colour is past the palette is transparent (port/ui/view_travel.c
 * area_picture). The caller has checked TX holds the texels. */
static unsigned int *decode(const unsigned char *tx, int hw, int w, int h, const unsigned char *pal, long pal_bytes)
{
    unsigned int *px = malloc((size_t)w * h * sizeof *px);
    if (!px)
        return NULL;
    for (long i = 0; i < (long)w * h; i++) {
        unsigned int a, v = texel(tx, hw, i, &a);
        px[i] = 2 * (long)v + 2 <= pal_bytes ? premultiply(ui_rgb555(rd16(pal + 2 * v)), a) : 0;
    }
    return px;
}

/* ------------------------------------------------------------ cache */

/* Images (and a rect of side data) by key, for the life of the process. */
typedef struct {
    char key[72];
    UiImage img;
    int v[6];
} Entry;

static Entry *cache;
static int cache_count, cache_cap;

static const Entry *cache_find(const char *key)
{
    for (int i = 0; i < cache_count; i++)
        if (strcmp(cache[i].key, key) == 0)
            return &cache[i];
    return NULL;
}

/* Takes ownership of IMG's pixels (freed on failure); 0 on success. */
static int cache_add(const char *key, UiImage img, const int *v)
{
    if (cache_count == cache_cap) {
        int cap = cache_cap ? 2 * cache_cap : 64;
        Entry *grown = realloc(cache, (size_t)cap * sizeof *grown);
        if (!grown) {
            free((void *)img.px);
            return -1;
        }
        cache = grown, cache_cap = cap;
    }
    Entry *e = &cache[cache_count++];
    snprintf(e->key, sizeof e->key, "%s", key);
    e->img = img;
    memset(e->v, 0, sizeof e->v);
    if (v)
        memcpy(e->v, v, sizeof e->v);
    return 0;
}

/* A file read whole and kept (romfs_read), or NULL. */
typedef struct {
    char path[64];
    unsigned char *d;
    unsigned int size;
} File;

/* Each File is its own allocation, so a pointer stays valid while more
 * files load. A failed read is not kept (a call before the ROM is open
 * does not hide the file later). */
static File **files;
static int file_count, file_cap;

static const File *file_get(const char *path)
{
    if (!path || strlen(path) >= sizeof files[0]->path)
        return NULL;
    for (int i = 0; i < file_count; i++)
        if (strcmp(files[i]->path, path) == 0)
            return files[i];
    if (file_count == file_cap) {
        int cap = file_cap ? 2 * file_cap : 32;
        File **grown = realloc(files, (size_t)cap * sizeof *grown);
        if (!grown)
            return NULL;
        files = grown, file_cap = cap;
    }
    File *f = calloc(1, sizeof *f);
    if (!f)
        return NULL;
    snprintf(f->path, sizeof f->path, "%s", path);
    f->d = romfs_read(path, &f->size);
    if (!f->d) {
        free(f);
        return NULL;
    }
    files[file_count++] = f;
    return f;
}

/* -------------------------------------------------------- languages */

static const char *const langs[KIT_LANG_COUNT] = {"us", "de", "es", "fr"};

const char *kit_lang_code(int lang)
{
    return lang >= 0 && lang < KIT_LANG_COUNT ? langs[lang] : NULL;
}

/* ------------------------------------------------------------ pc.idx */

typedef struct {
    int slot, sub;
    uint64_t offset, size, extra;   /* bytes in pc.bin */
    uint64_t keys;                  /* list sub-entry: its (char, pos) pairs in pc.idx; 0 none */
} Ref;

static struct {
    int loaded, ok;
    const unsigned char *idx, *bin;
    uint64_t idx_n, bin_n;
    uint32_t buckets;
    Ref *refs;
    int count;
    int *first, *nrefs;   /* per slot */
} pc;

static void forget_old_image(void);

static int idx_has(uint64_t off, uint64_t len) { return off <= pc.idx_n && len <= pc.idx_n - off; }

static int ref_push(int *cap, Ref r)
{
    if (pc.count == *cap) {
        int c = *cap ? 2 * *cap : 2048;
        Ref *grown = realloc(pc.refs, (size_t)c * sizeof *grown);
        if (!grown)
            return -1;
        pc.refs = grown, *cap = c;
    }
    pc.refs[pc.count++] = r;
    return 0;
}

/* Every bucket of master/pc.idx (FileEntry_ResolvePackedPathInfo,
 * FileEntry.c:310-402; ffta2fs.PcArchive._bucket). */
static int pc_load(void)
{
    forget_old_image();
    if (pc.loaded)
        return pc.ok ? 0 : -1;
    unsigned int n = 0, m = 0;
    pc.idx = romfs_file("master/pc.idx", &n);
    pc.bin = romfs_file("master/pc.bin", &m);
    pc.idx_n = n, pc.bin_n = m;
    /* no ROM open yet: try again on the next call */
    if (!pc.idx || !pc.bin)
        return -1;
    pc.loaded = 1;
    if (n < 8)
        return -1;
    pc.buckets = rd32(pc.idx);
    if (!pc.buckets || (pc.buckets & (pc.buckets - 1)) || !idx_has(8, (uint64_t)pc.buckets * 9))
        return -1;
    pc.first = calloc(pc.buckets, sizeof *pc.first);
    pc.nrefs = calloc(pc.buckets, sizeof *pc.nrefs);
    if (!pc.first || !pc.nrefs)
        return -1;
    int cap = 0;
    static const unsigned char zero[9];
    for (uint32_t s = 0; s < pc.buckets; s++) {
        const unsigned char *b = pc.idx + 8 + 9 * (uint64_t)s;
        pc.first[s] = pc.count;
        if (!memcmp(b, zero, 9))
            continue;
        uint32_t a = rd32(b), w1 = rd32(b + 4);
        uint32_t flag = a & 1, off = (a >> 1) & 0x1ffffff, lo = a >> 26;
        uint64_t words = ((uint64_t)(w1 & 0x1ffff) << 6) + lo;
        if (flag == 0) {
            if (ref_push(&cap, (Ref){(int)s, -1, (uint64_t)off << 2, words << 2, (uint64_t)b[8] << 2, 0}) != 0)
                return -1;
            pc.nrefs[s] = 1;
            continue;
        }
        if (!idx_has(off, 1))
            return -1;
        unsigned int cnt = pc.idx[off];
        uint64_t q = (uint64_t)off + 1;
        for (unsigned int j = 0; j < cnt; j++) {
            uint64_t v0, v, extra;
            if (j == 0) {
                if (!idx_has(q, 4))
                    return -1;
                v0 = rd32(pc.idx + q), v = words, extra = b[8];
                q += 4;
            } else {
                if (!idx_has(q, 12))
                    return -1;
                v0 = rd32(pc.idx + q), v = rd32(pc.idx + q + 4), extra = rd32(pc.idx + q + 8);
                q += 12;
            }
            uint64_t keys = q;
            for (;;) {
                if (!idx_has(q, 1))
                    return -1;
                if (pc.idx[q] == 0)
                    break;
                if (!idx_has(q + 1, 1))
                    return -1;
                q += 2;
            }
            q++;
            if (ref_push(&cap, (Ref){(int)s, (int)j, v0 << 2, v << 2, extra << 2, keys}) != 0)
                return -1;
        }
        pc.nrefs[s] = (int)cnt;
    }
    pc.ok = 1;
    return 0;
}

/* FileEntry_HashPath (FileEntry_HashPath.c:3-12). */
static uint32_t hash_path(const char *s, uint32_t mask)
{
    uint32_t h = (uint32_t)(int32_t)(signed char)s[0];
    for (s++; *s; s++)
        h = 37u * h + (uint32_t)(int32_t)(signed char)*s;
    return h & (mask - 1);
}

/* The Ref the game reads for PATH (romfs.c pc_resolve; a one-file bucket
 * takes any path, FileEntry.c:347-353; a list sub-entry matches when every
 * (char, pos) pair holds, :370-385), or -1. */
static int pc_find(const char *path)
{
    if (pc_load() != 0 || !path || !path[0])
        return -1;
    uint32_t s = hash_path(path, pc.buckets);
    size_t plen = strlen(path);
    for (int k = 0; k < pc.nrefs[s]; k++) {
        const Ref *r = &pc.refs[pc.first[s] + k];
        if (r->sub < 0)
            return pc.first[s] + k;
        int match = 1;
        for (uint64_t q = r->keys; pc.idx[q]; q += 2) {
            unsigned int ch = pc.idx[q], pos = pc.idx[q + 1];
            if (!(pos < plen && (unsigned char)path[pos] == ch))
                match = 0;
        }
        if (match)
            return pc.first[s] + k;
    }
    return -1;
}

/* ----------------------------------------------------- UI textures */

/* gUiTextureLocalizedResourceNames (0x0211d03c, 20 pointers;
 * UiTexture_UsesLocalizedPath.c:12-17), as art.c. */
static const char *const localized[20] = {
    "auc_foundation_4bit", "battle_clear", "bt_battle_status", "bt_win_gauge", "cha_make_4bit",
    "cha_make_8bit", "com_key", "com_signal", "Hensei_4bit", "mini_world_back",
    "name", "pub_pubmenu", "pub_pubmenu_2", "quest", "report_4bit",
    "report_8bit", "Save_Load", "shop_menu", "title_2", "win_title",
};

/* The shared names (menu/dst_bin/<name>_dst.bin). By where the name is:
 * g*TextureName strings (ARM9 and overlays: ov003 world map, ov009 save,
 * ov015 staff roll, ...; ffta2sprite.code_texture_names); the texture
 * tables of the DSL files (ffta2dsl.DslFile.texture_names); the
 * *NameStorage / *KeyStorage strings (gSceneStatusIconTextureNameStorage
 * 0x0211cb14, gAuctionIconTextureNameStorage, ...). sroll_back is
 * gStaffRollBackTextureName (ov015 StaffRollWindowRuntime.c:270-273). */
static const char *const shared[] = {
    /* g*TextureName */
    "Eria_Weather", "Map_under", "Weather_win", "World_gra", "World_win", "auc_foundation", "com_figure",
    "com_swordcursor", "mini_world_gra", "win_event", "win_misk", "win_sys_1", "win_sys_2", "win_sys_3",
    /* DSL texture tables */
    "Hensei", "Hensei_Item_Tab", "Wireless", "cha_make_win", "pub_win", "quest_report", "s_win_sys_2",
    "shop_win", "title",
    /* *NameStorage / *KeyStorage */
    "auc_icon", "event_signal", "status_icon", "win_sys_2_1",
    /* staff roll */
    "sroll_back",
};
enum { SHARED = sizeof shared / sizeof shared[0] };

/* sroll_001 .. sroll_052: gStaffRollTextureNameFormat "sroll_%03d" with
 * sequenceIndex + 1 (ov015 StaffRollWindowRuntime.c:204-206) up to
 * sequenceLimit, the first i with threshold[i] >= threshold[i + 1] in
 * gStaffRollFirstPageFadeInUpdateThreshold (:124-131, :163-170): 52. */
enum { STAFF_ROLL_PAGES = 52 };

int kit_texture_name_count(void) { return 20 + SHARED + STAFF_ROLL_PAGES; }

const char *kit_texture_name(int i)
{
    static char sroll[STAFF_ROLL_PAGES][10];
    if (i < 0 || i >= kit_texture_name_count())
        return NULL;
    if (i < 20)
        return localized[i];
    if (i < 20 + (int)SHARED)
        return shared[i - 20];
    i -= 20 + SHARED;
    if (!sroll[i][0])
        snprintf(sroll[i], sizeof sroll[i], "sroll_%03d", i + 1);
    return sroll[i];
}

int kit_texture_name_localized(const char *name)
{
    for (int i = 0; name && i < 20; i++)
        if (strcmp(localized[i], name) == 0)
            return 1;
    return 0;
}

typedef struct {
    int ref;
    const unsigned char *d;
    unsigned int size;
    int pal_bytes, w, h, hw, format, rects;
    unsigned int texel_off, pal_off;
    unsigned int **bank;   /* decoded images per palette bank, lazily */
    int banks;
    const char *label;
    int label_lang;
} Tex;

static struct {
    int loaded, ok;
    Tex *t;
    int count;
    int *of_ref;   /* texture of pc ref, or -1 */
    int labelled;
} tx;

/* pc.idx, pc.bin and every texture's data point into the image: another
 * open (kit_open frees the image it read before) drops them, to load again
 * from the new one. Decoded pixels are kept, not freed: images already
 * handed out may still show them. */
static void forget_old_image(void)
{
    static unsigned int opened;
    if (opened == kit_open_count())
        return;
    opened = kit_open_count();
    if (pc.loaded) {
        free(pc.refs), free(pc.first), free(pc.nrefs);
        memset(&pc, 0, sizeof pc);
    }
    if (tx.loaded) {
        free(tx.t), free(tx.of_ref);
        memset(&tx, 0, sizeof tx);
    }
}

/* UiTexture_PrepareDataAndQueueUploads (UiTextureCacheStorage.c:341-370)
 * as art.c tex_parse with STRICT (ffta2sprite.ui_texture_fit): u16
 * palette bytes, u16 w, u16 h, u8 format, u8 rect count; rects at 8;
 * texels after them; the palette after the texels; a power-of-two width
 * 8..1024 and at most 3 bytes after the palette. */
static int tex_parse(Tex *t, const unsigned char *d, unsigned int size)
{
    if (!d || size < 8 || !gx_of(d[6]))
        return -1;
    t->d = d, t->size = size;
    t->pal_bytes = (int)rd16(d), t->w = (int)rd16(d + 2), t->h = (int)rd16(d + 4);
    t->format = d[6], t->hw = gx_of(d[6]), t->rects = d[7];
    if (t->w <= 0 || t->h <= 0 || t->w > 1024 || t->h > 1024)
        return -1;
    long tb = texel_bytes(t->hw, t->w, t->h);
    if (tb < 0)
        return -1;
    t->texel_off = 8 + 8u * (unsigned int)t->rects;
    t->pal_off = t->texel_off + (unsigned int)tb;
    unsigned int end = t->pal_off + (unsigned int)t->pal_bytes;
    if (end > size || (t->w & (t->w - 1)) || t->w < 8 || size - end >= 4)
        return -1;
    return 0;
}

/* UiTexture_GetPaletteBankByteSize (UiTextureCacheStorage.c:277-289). */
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

static int tex_load(void)
{
    forget_old_image();
    if (tx.loaded)
        return tx.ok ? 0 : -1;
    if (pc_load() != 0)
        return -1;   /* again later if no ROM is open yet */
    tx.loaded = 1;
    if (!(tx.of_ref = malloc((size_t)(pc.count ? pc.count : 1) * sizeof *tx.of_ref)))
        return -1;
    int cap = 0;
    for (int i = 0; i < pc.count; i++) {
        const Ref *r = &pc.refs[i];
        tx.of_ref[i] = -1;
        /* a nonzero third value selects the compressed read (FileEntry.c:423-431);
         * no pc.bin entry of the USA ROM has one (ffta2fs.py check) */
        if (r->extra || r->offset > pc.bin_n || r->size > pc.bin_n - r->offset)
            continue;
        Tex t;
        memset(&t, 0, sizeof t);
        if (tex_parse(&t, pc.bin + r->offset, (unsigned int)r->size) != 0)
            continue;
        if (tx.count == cap) {
            int c = cap ? 2 * cap : 256;
            Tex *grown = realloc(tx.t, (size_t)c * sizeof *grown);
            if (!grown)
                return -1;
            tx.t = grown, cap = c;
        }
        t.ref = i;
        int bb = bank_bytes(t.hw);
        t.banks = t.pal_bytes / bb > 0 ? t.pal_bytes / bb : 1;
        t.label_lang = -1;
        tx.of_ref[i] = tx.count;
        tx.t[tx.count++] = t;
    }
    tx.ok = 1;
    return 0;
}

int kit_texture_count(void) { return tex_load() == 0 ? tx.count : 0; }

static const Tex *tex_get(int tex)
{
    return tex_load() == 0 && tex >= 0 && tex < tx.count ? &tx.t[tex] : NULL;
}

int kit_texture_info(int tex, KitTextureInfo *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    const Tex *t = tex_get(tex);
    if (!t)
        return -1;
    const Ref *r = &pc.refs[t->ref];
    *out = (KitTextureInfo){t->w, t->h, t->format, t->hw, t->rects, t->pal_bytes, t->banks, t->size, r->slot, r->sub};
    return 0;
}

int kit_texture_find(const char *name, int lang)
{
    size_t n = name ? strlen(name) : 0;
    /* the cache entry's 0x18-byte name field (include/ui_texture_cache.h) */
    if (n == 0 || n >= 0x18 || lang < 0 || lang >= KIT_LANG_COUNT || tex_load() != 0)
        return -1;
    for (size_t i = 0; i < n; i++) {
        char c = name[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_'))
            return -1;
    }
    char path[64];
    /* gUiTextureLoadLocalizedPathFmt / gUiTextureLoadSharedPathFmt (UiTexture_GetOrLoad.c:24-29) */
    if (kit_texture_name_localized(name))
        snprintf(path, sizeof path, "menu/dst_bin/%s/%s_dst.bin", langs[lang], name);
    else
        snprintf(path, sizeof path, "menu/dst_bin/%s_dst.bin", name);
    int r = pc_find(path);
    return r < 0 ? -1 : tx.of_ref[r];
}

int kit_texture_at(int slot, int sub)
{
    if (tex_load() != 0 || slot < 0 || (uint32_t)slot >= pc.buckets)
        return -1;
    for (int k = 0; k < pc.nrefs[slot]; k++) {
        const Ref *r = &pc.refs[pc.first[slot] + k];
        if (r->sub == sub)
            return tx.of_ref[pc.first[slot] + k];
    }
    return -1;
}

const char *kit_texture_label(int tex, int *lang)
{
    if (lang)
        *lang = -1;
    if (!tex_get(tex))
        return NULL;
    if (!tx.labelled) {
        tx.labelled = 1;
        for (int i = 0; i < kit_texture_name_count(); i++) {
            const char *name = kit_texture_name(i);
            int local = kit_texture_name_localized(name);
            for (int l = 0; l < (local ? KIT_LANG_COUNT : 1); l++) {
                int t = kit_texture_find(name, l);
                if (t >= 0 && !tx.t[t].label)
                    tx.t[t].label = name, tx.t[t].label_lang = local ? l : -1;
            }
        }
    }
    if (lang)
        *lang = tx.t[tex].label_lang;
    return tx.t[tex].label;
}

int kit_texture_rect(int tex, int i, UiRect *out)
{
    if (!out)
        return -1;
    *out = (UiRect){0, 0, 0, 0};
    const Tex *t = tex_get(tex);
    if (!t || i < 0 || i >= t->rects)
        return -1;
    /* inside: tex_parse put the texels after the rects */
    const unsigned char *p = t->d + 8 + 8 * i;
    *out = (UiRect){(int)rd16(p), (int)rd16(p + 2), (int)rd16(p + 4), (int)rd16(p + 6)};
    return 0;
}

/* art.c tex_decode with SHIFT bytes into the palette: index past the
 * palette's colour count magenta (opaque for an index format), colours
 * past its end in a bank read as colour 0x0000. */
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
    const unsigned char *d = t->d + t->texel_off;
    for (long i = 0; i < (long)t->w * t->h; i++) {
        unsigned int a, v = texel(d, t->hw, i, &a);
        px[i] = premultiply(v < ncol ? pal[v] : UI_RGBA(255, 0, 255, 0), a);
    }
    return px;
}

int kit_texture_image(int tex, int bank, UiImage *out)
{
    if (!out)
        return -1;
    const Tex *c = tex_get(tex);
    if (!c || bank < 0 || bank >= c->banks)
        return fail_img(out);
    Tex *t = &tx.t[tex];
    if (!t->bank && !(t->bank = calloc((size_t)t->banks, sizeof *t->bank)))
        return fail_img(out);
    /* bank 0 always (art_ui_texture); a later bank inside the palette
     * (art_ui_texture_palette) */
    if (!t->bank[bank] && (bank == 0 || (bank + 1) * bank_bytes(t->hw) <= t->pal_bytes))
        t->bank[bank] = tex_decode(t, bank * bank_bytes(t->hw));
    if (!t->bank[bank])
        return fail_img(out);
    *out = (UiImage){t->w, t->h, t->bank[bank]};
    return 0;
}

int kit_texture_lang(const char *name, int lang, int bank, UiImage *out)
{
    int t = kit_texture_find(name, lang);
    if (t < 0)
        return fail_img(out);
    return kit_texture_image(t, bank, out);
}

/* ------------------------------------------------------ menu colours */

int kit_menu_color_count(void)
{
    const File *f = file_get("menu/dst_bin/menu_color.bin");   /* gMenuColorPath */
    return f ? (int)(f->size / 2) : 0;
}

int kit_menu_color(int i, unsigned int *rgba)
{
    if (!rgba)
        return -1;
    *rgba = 0;
    const File *f = file_get("menu/dst_bin/menu_color.bin");
    if (!f || i < 0 || (unsigned int)i >= f->size / 2)
        return -1;
    *rgba = ui_rgb555(rd16(f->d + 2 * i));
    return 0;
}

/* ---------------------------------------------------- memory textures */

/* .tex header (WorldMap_LoadAreaMap.c:7-16): 0 on success with *INFO
 * filled and the texels and palette inside F. */
static int memtex_parse(const File *f, KitMemTexInfo *info)
{
    memset(info, 0, sizeof *info);
    if (!f || f->size < 0x10)
        return -1;
    const unsigned char *d = f->d;
    int w = s16(d), h = s16(d + 2), format = (signed char)d[4], pal_bytes = s16(d + 6);
    long pal_off = (int)rd32(d + 8);
    int hw = gx_of(format);
    if (!hw || w <= 0 || h <= 0 || w > 1024 || h > 1024 || pal_bytes < 0 || pal_off < 0)
        return -1;
    long tb = texel_bytes(hw, w, h);
    if (tb < 0 || 0x10 + tb > (long)f->size || 0x10 + pal_off + pal_bytes > (long)f->size)
        return -1;
    *info = (KitMemTexInfo){w, h, format, hw, pal_bytes, (unsigned int)pal_off, f->size};
    return 0;
}

int kit_memtex_info(const char *path, KitMemTexInfo *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    return memtex_parse(file_get(path), out);
}

int kit_memtex(const char *path, UiImage *out)
{
    if (!out)
        return -1;
    char key[72];
    if (!path || snprintf(key, sizeof key, "m:%s", path) >= (int)sizeof key)
        return fail_img(out);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    const File *f = file_get(path);
    KitMemTexInfo m;
    if (memtex_parse(f, &m) != 0)
        return fail_img(out);
    /* UiTexture_CreateFromPixelBuffer on the texels at 0x10, then
     * UiTexture_AddPaletteFromMemory(texels + palette offset, bytes)
     * (WorldMap_LoadAreaMap.c:150-159; AuctionBidderRuntime.c:446-451) */
    unsigned int *px = decode(f->d + 0x10, m.gx, m.w, m.h, f->d + 0x10 + m.palette_offset, m.palette_bytes);
    UiImage img = {m.w, m.h, px};
    if (!px || cache_add(key, img, NULL) != 0)
        return fail_img(out);
    *out = img;
    return 0;
}

/* gAuctionResourceFileNames (ov004 AuctionBidderRuntime.c:954-963):
 * resources 6 and 7 are localized (:418-419), the others shared (:421). */
static const char *const auction_shared[] = {
    "Auc_Tip.tex", "Auc_Tip_2.tex", "Auc_pointsign.tex", "Auc_figure.tex", "Auc_bet_timingGauge_bar.tex",
};
static const char *const auction_local[] = {"Auc_nextpoint_indication.tex", "Auc_nextpoint_indication_2.tex"};

enum { MEMTEX_PATHS = 20 + 2 + 5 + 2 * KIT_LANG_COUNT };

int kit_memtex_path_count(void) { return MEMTEX_PATHS; }

const char *kit_memtex_path(int i)
{
    static char paths[MEMTEX_PATHS][48];
    if (i < 0 || i >= MEMTEX_PATHS)
        return NULL;
    if (!paths[i][0]) {
        if (i < 20)
            snprintf(paths[i], sizeof paths[i], "worldmap/%02d.tex", i + 1);   /* gWorldMapTexturePathFmt */
        else if (i < 22)
            /* gWorldMapAirLine1TexturePath / 2 (ov003 WorldMap_Init.c:176-178) */
            snprintf(paths[i], sizeof paths[i], "worldmap/Air_Line_%d.tex", i - 19);
        else if (i < 27)
            snprintf(paths[i], sizeof paths[i], "auction/%s", auction_shared[i - 22]);
        else
            snprintf(paths[i], sizeof paths[i], "auction/%s/%s", langs[(i - 27) / 2], auction_local[(i - 27) % 2]);
    }
    return paths[i];
}

/* --------------------------------------------------------- world map */

enum { NODE_RECORD = 0x810, NODE_W = 32, NODE_H = 48, NODE_PALETTE = 0x200 };

int kit_node_gra_count(void)
{
    const File *f = file_get("worldmap/node_gra.bin");   /* gWorldMapNodeGraPath */
    return f ? (int)(f->size / NODE_RECORD) : 0;
}

int kit_node_gra(int node, UiImage *out)
{
    if (!out)
        return -1;
    if (node < 0 || node >= kit_node_gra_count())
        return fail_img(out);
    char key[72];
    snprintf(key, sizeof key, "n:%d", node);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    const File *f = file_get("worldmap/node_gra.bin");
    /* record NODE (WorldMap_LoadAreaMap.c:136-140 reads the area's run of
     * records); 32 x 0x30, format byte at 4, palette offset at 8 from the
     * data at 0x10, 0x200 palette bytes (WorldMap_LoadNodeGraTexture.c:42-66) */
    const unsigned char *rec = f->d + (size_t)node * NODE_RECORD;
    int hw = gx_of((signed char)rec[4]);
    long pal = (int)rd32(rec + 8), tb = hw ? texel_bytes(hw, NODE_W, NODE_H) : -1;
    unsigned int *px = NULL;
    if (hw && tb >= 0 && tb <= NODE_RECORD - 0x10 && pal >= 0 && pal + NODE_PALETTE <= NODE_RECORD - 0x10)
        px = decode(rec + 0x10, hw, NODE_W, NODE_H, rec + 0x10 + pal, NODE_PALETTE);
    UiImage img = {NODE_W, NODE_H, px};
    if (!px || cache_add(key, img, NULL) != 0)
        return fail_img(out);
    *out = img;
    return 0;
}

/* SystemData tables 8 (area node ranges, 8 bytes) and 9 (nodes, 0x18
 * bytes): files 8 and 9 of system/rom/sysdata.pak (include/system_data.h;
 * include/world_map_data.h:9-48). */
static const File *sysdata(int table)
{
    static File t[2];
    int k = table == 8 ? 0 : 1;
    if (!t[k].d)   /* a failed read is retried */
        t[k].d = romfs_pak_entry("system/rom/sysdata_rom.idx", "system/rom/sysdata.pak", table, &t[k].size);
    return t[k].d ? &t[k] : NULL;
}

int kit_worldmap_node_area(int node)
{
    const File *r = sysdata(8);
    for (int a = 0; r && a < KIT_WORLDMAP_AREAS && (unsigned int)(a + 1) * 8 <= r->size; a++)
        if (node >= r->d[8 * a + 1] && node <= r->d[8 * a + 2])
            return a;
    return -1;
}

static int hidden(int node)
{
    const File *n = sysdata(9);
    return n && node >= 0 && (unsigned int)(node + 1) * 0x18 <= n->size && n->d[0x18 * node + 0x12];
}

int kit_worldmap_patch_count(void)
{
    const File *n = sysdata(9);
    int k = 0;
    for (int i = 0; n && (unsigned int)(i + 1) * 0x18 <= n->size; i++)
        k += hidden(i);
    return k;
}

int kit_worldmap_patch_node(int i)
{
    const File *n = sysdata(9);
    for (int node = 0; n && i >= 0 && (unsigned int)(node + 1) * 0x18 <= n->size; node++)
        if (hidden(node) && i-- == 0)
            return node;
    return -1;
}

/* NODE's kakusi file, checked (WorldMap_BlitNodeImages.c:3, :32-58). */
static const File *patch_file(int node, int *x, int *y, int *w, int *h)
{
    char path[48];
    if (!hidden(node))
        return NULL;
    snprintf(path, sizeof path, "worldmap/kakusi/node%03d.bin", node);   /* gWorldMapKakusiNodePathFmt */
    const File *f = file_get(path);
    if (!f || f->size < 8)
        return NULL;
    *x = s16(f->d), *y = s16(f->d + 2), *w = s16(f->d + 4), *h = s16(f->d + 6);
    if (*w < 0 || *h < 0 || 8 + (long)*w * *h > (long)f->size)
        return NULL;
    return f;
}

/* The area's .tex, which must be 4-bit: the patch rows are texel bytes,
 * two pixels each (rowStride = width / 2, WorldMap_BlitNodeImages.c:40). */
static const File *area_file(int area, KitMemTexInfo *m)
{
    char path[48];
    if (area < 1 || area >= KIT_WORLDMAP_AREAS)
        return NULL;
    snprintf(path, sizeof path, "worldmap/%02d.tex", area);
    const File *f = file_get(path);
    return memtex_parse(f, m) == 0 && m->gx == 3 ? f : NULL;
}

int kit_worldmap_patch(int node, KitMapPatch *info, UiImage *out)
{
    if (info)
        memset(info, 0, sizeof *info);
    if (!out || !info)
        return fail_img(out);
    int x, y, w, h, area = kit_worldmap_node_area(node);
    KitMemTexInfo m;
    const File *f = patch_file(node, &x, &y, &w, &h), *a = area_file(area, &m);
    if (!f || !a || w == 0 || h == 0)
        return fail_img(out);
    char key[72];
    snprintf(key, sizeof key, "k:%d", node);
    const Entry *e = cache_find(key);
    if (!e) {
        unsigned int *px = decode(f->d + 8, 3, 2 * w, h, a->d + 0x10 + m.palette_offset, m.palette_bytes);
        if (!px || cache_add(key, (UiImage){2 * w, h, px}, NULL) != 0)
            return fail_img(out);
        e = cache_find(key);
    }
    *info = (KitMapPatch){node, area, {2 * x, y, 2 * w, h}};
    *out = e->img;
    return 0;
}

int kit_worldmap_area(int area, unsigned int revealed, UiImage *out)
{
    if (!out)
        return -1;
    KitMemTexInfo m;
    const File *a = area_file(area, &m);
    const File *r = sysdata(8);
    if (!a || !r || (unsigned int)(area + 1) * 8 > r->size)
        return fail_img(out);
    /* the area's node range (WorldMap_LoadAreaMap.c:133-135) */
    int first = r->d[8 * area + 1], last = r->d[8 * area + 2];
    unsigned int mask = 0;
    for (int n = first; n <= last && n - first < 32; n++)
        if (revealed >> (n - first) & 1 && hidden(n))
            mask |= 1u << (n - first);
    char key[72];
    snprintf(key, sizeof key, "a:%d:%x", area, mask);
    const Entry *e = cache_find(key);
    if (e) {
        *out = e->img;
        return 0;
    }
    long tb = texel_bytes(3, m.w, m.h);
    unsigned char *t = malloc((size_t)tb);
    if (!t)
        return fail_img(out);
    memcpy(t, a->d + 0x10, (size_t)tb);
    /* WorldMap_BlitNodeImages.c:21-63: each revealed hidden node's rows
     * at rowStride * (y + node y) + node x */
    for (int n = first; n <= last && n - first < 32; n++) {
        int x, y, w, h;
        const File *f = mask >> (n - first) & 1 ? patch_file(n, &x, &y, &w, &h) : NULL;
        for (int j = 0; f && j < h; j++)
            for (int i = 0; i < w; i++) {
                long at = (long)(m.w / 2) * (j + y) + x + i;
                if (at >= 0 && at < tb)
                    t[at] = f->d[8 + (long)j * w + i];
            }
    }
    unsigned int *px = decode(t, 3, m.w, m.h, a->d + 0x10 + m.palette_offset, m.palette_bytes);
    free(t);
    UiImage img = {m.w, m.h, px};
    if (!px || cache_add(key, img, NULL) != 0)
        return fail_img(out);
    *out = img;
    return 0;
}

/* ---------------------------------------------------- palette files */

int kit_palette_file(const char *path, unsigned int *rgba, int max, int *count)
{
    if (count)
        *count = 0;
    if (rgba && max > 0)
        memset(rgba, 0, (size_t)max * sizeof *rgba);
    const File *f = file_get(path);
    if (!f || !count || max < 0 || (max > 0 && !rgba))
        return -1;
    int n = (int)(f->size / 2);
    for (int i = 0; i < n && i < max; i++)
        rgba[i] = ui_rgb555(rd16(f->d + 2 * i));
    *count = n;
    return 0;
}

/* gWorldMapSSelectPalettePath, gWorldMapS01PalettePath,
 * gWorldMapSLocaPalettePath, gWorldMapWolrdBackPalettePath,
 * gWorldMapWolrdBack2PalettePath (ov003 WorldMap_Init.c:166-170);
 * gAuctionSsNotRulePalettePath .. gAuctionGaugePalettePath (ov004
 * AuctionBidderRuntime.c:724-728); gItemIconPalettePath
 * (UiMenuColorAndItemIconPaths.c). */
static const char *const palettes[] = {
    "worldmap/s_select.plt", "worldmap/s_01.plt", "worldmap/s_loca.plt", "worldmap/Wolrd_back.plt",
    "worldmap/Wolrd_back_2.plt", "auction/ss_not_rule.plt", "auction/ss_not_rule_sel.plt", "auction/ss_rule.plt",
    "auction/ss_rule_sel.plt", "auction/gauge_pal.plt", "menu/icon_rom/itemicon.plt",
};

int kit_palette_path_count(void) { return (int)(sizeof palettes / sizeof palettes[0]); }

const char *kit_palette_path(int i)
{
    return i >= 0 && i < kit_palette_path_count() ? palettes[i] : NULL;
}

/* ---------------------------------------------------- SpriteFrame files */

/* gBattleNaDirCursorPath, gBattleArrowCardPath, gBattleArrowPathFmt with
 * direction + 1 = 1..8 (BattleVisual_LoadArrowFrame.c:34-37),
 * gBattleNaBinDropItemPath, gBattleNaSplashPath. */
static const char *const sprites[] = {
    "battle/nadircursor.bin", "battle/arrow_card/card.bin", "battle/arrow_card/arrow01.bin",
    "battle/arrow_card/arrow02.bin", "battle/arrow_card/arrow03.bin", "battle/arrow_card/arrow04.bin",
    "battle/arrow_card/arrow05.bin", "battle/arrow_card/arrow06.bin", "battle/arrow_card/arrow07.bin",
    "battle/arrow_card/arrow08.bin", "battle/na_bin_dropitem.bin", "char/NaSplash.bin",
    /* the unit shadows (gNaShadowPath, gNaXLShadowPath; UnitActorManager_LoadShadowTexture.c:12) */
    "char/NaShadow.bin", "char/NaXLShadow.bin",
};

int kit_cel_path_count(void) { return (int)(sizeof sprites / sizeof sprites[0]); }

const char *kit_cel_path(int i)
{
    return i >= 0 && i < kit_cel_path_count() ? sprites[i] : NULL;
}

typedef struct {
    const File *f;
    unsigned int tex, tex_size, pal, pal_size, layout;
    int count, kind;
} Sprite;

/* The header (SpriteFrame_QueueTextureUpload.c:7-9,
 * SpriteFrame_QueuePaletteUpload.c:7-9, SpriteFrame_GetLayoutData.c,
 * SpriteFrame_InitRuntime.c:10-11), every region inside the file. */
static int sprite_parse(const char *path, Sprite *s)
{
    memset(s, 0, sizeof *s);
    const File *f = file_get(path);
    if (!f || f->size < 0x10)
        return -1;
    const unsigned char *d = f->d;
    s->f = f;
    s->tex = rd16(d) * 16, s->tex_size = rd16(d + 2) * 16;
    s->pal = rd16(d + 4) * 16, s->pal_size = rd16(d + 6) * 16;
    s->layout = rd16(d + 8) * 16;
    s->count = s16(d + 0xc), s->kind = s16(d + 0xe);
    if (s->count < 0 || s->kind < 0 || s->kind > 2)
        return -1;
    if (s->tex + s->tex_size > f->size || s->pal + s->pal_size > f->size)
        return -1;
    if (s->layout + 4ul * (unsigned int)s->count > f->size)
        return -1;
    return 0;
}

int kit_cel_count(const char *path)
{
    Sprite s;
    return sprite_parse(path, &s) == 0 ? s.count : 0;
}

int kit_cel(const char *path, int index, const char *palette_path, KitCel *info, UiImage *out)
{
    if (info)
        memset(info, 0, sizeof *info);
    if (!out || !info)
        return fail_img(out);
    Sprite s, p;
    if (!path || sprite_parse(path, &s) != 0 || index < 0 || index >= s.count)
        return fail_img(out);
    if (sprite_parse(palette_path ? palette_path : path, &p) != 0 || p.pal == 0)
        return fail_img(out);
    char key[72];
    if (snprintf(key, sizeof key, "s:%s:%d:%s", path, index, palette_path ? palette_path : "") >= (int)sizeof key)
        return fail_img(out);
    const Entry *e = cache_find(key);
    if (e) {
        *info = (KitCel){e->v[0], e->v[1], e->v[2], e->v[3], e->v[4]};
        *out = e->img;
        return 0;
    }
    const unsigned char *d = s.f->d;
    unsigned int size = s.f->size;
    /* the frame table {u16 id, u16 record offset from the table}
     * (SpriteFrame_DrawTransformed.c:5, :49-55, :88) */
    const unsigned char *row = d + s.layout + 4 * index;
    int id = (int)rd16(row);
    unsigned long rec = s.layout + rd16(row + 2);
    if (rec + 8 > size)
        return fail_img(out);
    /* {s32 quad count, u16 texel offset in blocks, u16 unread, quads}
     * (:3-4, :89-96); quad texels one byte each, packed (:95-96) */
    long quads = (int)rd32(d + rec);
    unsigned long base = s.tex + 16ul * rd16(d + rec + 4), at = base;
    if (quads < 1 || quads > 256 || rec + 8 + 8 * (unsigned long)quads > size)
        return fail_img(out);
    int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
    for (long q = 0; q < quads; q++) {
        const unsigned char *r = d + rec + 8 + 8 * q;
        int x = s16(r), y = s16(r + 2), w = s16(r + 4), h = s16(r + 6);
        if (w <= 0 || h <= 0 || w > 1024 || h > 1024)
            return fail_img(out);
        at += (unsigned long)w * (unsigned long)h;
        if (q == 0 || x < x0) x0 = x;
        if (q == 0 || y < y0) y0 = y;
        if (q == 0 || x + w > x1) x1 = x + w;
        if (q == 0 || y + h > y1) y1 = y + h;
    }
    /* the texels the upload copies (SpriteFrame_QueueTextureUpload.c:8-9) */
    if (at > s.tex + s.tex_size || x1 - x0 > 1024 || y1 - y0 > 1024)
        return fail_img(out);
    static const int kind_hw[3] = {1, 6, 4};   /* SpriteFrame_DrawTransformed.c:63-76 */
    int hw = kind_hw[s.kind];
    unsigned int *px = calloc((size_t)(x1 - x0) * (y1 - y0), sizeof *px);
    if (!px)
        return fail_img(out);
    at = base;
    for (long q = 0; q < quads; q++) {
        const unsigned char *r = d + rec + 8 + 8 * q;
        int x = s16(r), y = s16(r + 2), w = s16(r + 4), h = s16(r + 6);
        /* drawn at (x, y) .. (x + w, y + h) from the draw point, texture
         * 0..w, 0..h (:109-128): row-major, w texels a row */
        unsigned int *piece = decode(d + at, hw, w, h, p.f->d + p.pal, p.pal_size);
        if (!piece) {
            free(px);
            return fail_img(out);
        }
        for (int j = 0; j < h; j++)
            for (int i = 0; i < w; i++) {
                unsigned int c = piece[j * w + i];
                if (c >> 24)
                    px[(size_t)(y - y0 + j) * (x1 - x0) + (x - x0 + i)] = c;
            }
        free(piece);
        at += (unsigned long)w * (unsigned long)h;
    }
    UiImage img = {x1 - x0, y1 - y0, px};
    int v[6] = {id, (int)quads, x0, y0, s.kind, 0};
    if (cache_add(key, img, v) != 0)
        return fail_img(out);
    *info = (KitCel){id, (int)quads, x0, y0, s.kind};
    *out = img;
    return 0;
}

/* ------------------------------------------- icons inside textures */

/* A texture's image ("us", BANK) and rect I; outputs zeroed on failure. */
static int named(const char *texture, int i, int bank, UiImage *image, UiRect *rect)
{
    if (rect)
        *rect = (UiRect){0, 0, 0, 0};
    if (!image || !rect)
        return fail_img(image);
    int t = kit_texture_find(texture, KIT_LANG_US);
    if (t < 0 || kit_texture_rect(t, i, rect) != 0 || kit_texture_image(t, bank, image) != 0) {
        *rect = (UiRect){0, 0, 0, 0};
        return fail_img(image);
    }
    return 0;
}

static const struct {
    const char *texture;
    int base;
} digits[KIT_DIGITSET_COUNT] = {
    {"com_figure", 0}, {"com_figure", 12}, {"com_figure", 24},
    {"Save_Load", 33}, {"Hensei_4bit", 13}, {"bt_battle_status", 3},
};

const char *kit_digit_texture(int family)
{
    return family >= 0 && family < KIT_DIGITSET_COUNT ? digits[family].texture : NULL;
}

int kit_digit_base(int family)
{
    return family >= 0 && family < KIT_DIGITSET_COUNT ? digits[family].base : -1;
}

int kit_digit_image(int family, int digit, int bank, UiImage *image, UiRect *rect)
{
    if (family < 0 || family >= KIT_DIGITSET_COUNT || digit < 0 || digit > 9) {
        if (rect)
            *rect = (UiRect){0, 0, 0, 0};
        return fail_img(image);
    }
    return named(digits[family].texture, digits[family].base + digit, bank, image, rect);
}

/* Banks as kit_assets.h's KIT_ICON_* comments cite them. */
static const struct {
    const char *texture;
    int rect, bank;
} icons[KIT_ICON_COUNT] = {
    {"com_figure", 0x26, 0},
    {"win_misk", 0, 1}, {"win_misk", 1, 1},
    {"win_event", 0, 0}, {"win_event", 1, 0}, {"win_event", 2, 1},
    {"bt_battle_status", 0x12, 0xe}, {"bt_battle_status", 0x13, 0xe}, {"bt_battle_status", 0x14, 0xe},
    {"bt_battle_status", 0x15, 5}, {"bt_battle_status", 0x16, 5}, {"bt_battle_status", 0x17, 5},
    {"bt_win_gauge", 2, 1}, {"bt_win_gauge", 7, 5},
    {"Hensei_4bit", 3, 3}, {"Hensei_4bit", 4, 3}, {"Hensei_4bit", 5, 4},
    {"Hensei_4bit", 0, 0}, {"Hensei_4bit", 1, 0}, {"Hensei_4bit", 2, 1},
};

int kit_icon(int icon, const char **texture, int *rect, int *bank)
{
    if (texture)
        *texture = NULL;
    if (rect)
        *rect = 0;
    if (bank)
        *bank = 0;
    if (icon < 0 || icon >= KIT_ICON_COUNT || !texture || !rect || !bank)
        return -1;
    *texture = icons[icon].texture, *rect = icons[icon].rect, *bank = icons[icon].bank;
    return 0;
}

int kit_icon_image(int icon, UiImage *image, UiRect *rect)
{
    if (icon < 0 || icon >= KIT_ICON_COUNT) {
        if (rect)
            *rect = (UiRect){0, 0, 0, 0};
        return fail_img(image);
    }
    return named(icons[icon].texture, icons[icon].rect, icons[icon].bank, image, rect);
}

int kit_shop_tab_rect(int category, int selected)
{
    return category >= 1 && category <= 8 ? 0x34 + (category - 1) * 2 + (selected ? 0 : 1) : -1;
}

int kit_bank_tab_rect(int tab, int active)
{
    return tab >= 0 && tab <= 7 ? 2 * tab + (active ? 0 : 1) : -1;
}

enum { STATUS_TABLE = 0x0211e1f8, STATUS_ROWS = 24, STATUS_END = 0x49 };

/* gUnitActorFirstStatusIconFlag rows (at most the 24 the symbol holds) */
int kit_status_icon_count(void)
{
    for (int i = 0; i < STATUS_ROWS; i++) {
        const unsigned char *p = kit_static(STATUS_TABLE + 3u * (unsigned int)i, 3);
        if (!p)
            return 0;
        if (p[0] == STATUS_END)
            return i;
    }
    return 0;
}

int kit_status_icon_row(int i, int *flag, int *rect, int *bank)
{
    if (flag)
        *flag = 0;
    if (rect)
        *rect = 0;
    if (bank)
        *bank = 0;
    if (!flag || !rect || !bank || i < 0 || i >= kit_status_icon_count())
        return -1;
    const unsigned char *p = kit_static(STATUS_TABLE + 3u * (unsigned int)i, 3);
    *flag = p[0], *rect = p[1], *bank = p[2] ? 1 : 0;
    return 0;
}

int kit_status_icon_for_flag(int flag, int counter, int *bank)
{
    if (bank)
        *bank = 0;
    int n = kit_status_icon_count();
    for (int i = 0; i < n; i++) {
        int f, r, b;
        kit_status_icon_row(i, &f, &r, &b);
        if (f != flag)
            continue;
        if (bank)
            *bank = b;
        if (flag == 0x15)
            return (signed char)(counter <= 1 ? r + 2 : counter == 2 ? r + 1 : r);
        return (signed char)r;
    }
    return -1;
}

int kit_status_icon_image(int rect, int bank, UiImage *image, UiRect *r)
{
    /* gSceneStatusIconTextureNameStorage / gUnitActorStatusIconTextureKeyStorage */
    return named("status_icon", rect, bank, image, r);
}

/* ------------------------------------------------- asset counts */

/* An idx file's entry count (records after the scratch word, less one:
 * entry c needs records c and c + 1, FileEntry.c:467-468; romfs.c
 * romfs_pak_entry) and the type of entry C. */
static int pak_entries(const char *idx_path, int c, int *type)
{
    const File *f = file_get(idx_path);
    if (!f || f->size < 16)
        return 0;
    int n = (int)((f->size - 4) / 6) - 1;
    if (type && c >= 0 && c < n)
        *type = f->d[4 + 6 * c] & 7;
    return n;
}

int kit_face_count(void)
{
    /* UiTexture_RequestFaceById.c:15-16; types 5-7 have no file */
    int n = pak_entries("menu/face_rom/face_rom.idx", 0, NULL), k = 0;
    for (int c = 1; c < n; c++) {
        int type = 7;
        pak_entries("menu/face_rom/face_rom.idx", c, &type);
        if (type > 4)
            break;
        k = c;
    }
    return k;
}

int kit_unit_entry_count(void)
{
    return pak_entries("menu/atl_rom/atl_rom.idx", 0, NULL);   /* gAtlPakPath */
}

int kit_unit_image_count(int entry)
{
    static unsigned char *counts;
    static int n;
    if (!counts) {
        /* read once the ROM has the index (before kit_open: 0, retried) */
        n = kit_unit_entry_count();
        counts = n > 0 ? calloc((size_t)n, 1) : NULL;
        for (int i = 0; counts && i < n; i++) {
            unsigned int size = 0;
            unsigned char *d = romfs_pak_entry("menu/atl_rom/atl_rom.idx", "menu/atl_rom/atl.pak", i, &size);
            /* the count byte before the images (art.c art_unit_image) */
            counts[i] = d && size >= 0x21 ? d[0x20] : 0;
            free(d);
        }
    }
    return counts && entry >= 0 && entry < n ? counts[entry] : 0;
}

int kit_item_icon_count(void)
{
    int n = 0;
    for (int bank = 0; bank < 3; bank++) {
        char path[48];
        snprintf(path, sizeof path, "menu/icon_rom/itemicon%02d.pak", bank);   /* gItemIconPakAllocPathFmt */
        const File *f = file_get(path);
        int k = f ? (int)(f->size / 0x80) : 0;
        n += k < 256 ? k : 256;
        if (k < 256)
            break;
    }
    return n;
}
