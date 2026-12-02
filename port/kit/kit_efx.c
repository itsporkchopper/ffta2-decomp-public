/* Effect resource pictures (kit_efx.h). The reads follow tools/ffta2efx.py
 * (EfxFile, payload) and the C cited in the header; pc.idx is walked as
 * ffta2fs.PcArchive and port/kit/kit_assets.c pc_load do. Sources are
 * src/main unless an overlay is named. */
#include "kit_efx.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static unsigned int rd32(const unsigned char *p) { return p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24; }

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

static void bitmap_zero(KitBitmap *out)
{
    if (out)
        *out = (KitBitmap){{0, 0, NULL}, NULL};
}

/* ------------------------------------------------------------ paths */

static const char *const lang_codes[4] = {"us", "de", "es", "fr"};   /* Language_GetResourceCode */

int kit_efx_path(int kind, unsigned int number, int lang, char *buf, int size)
{
    if (!buf || size <= 0)
        return -1;
    buf[0] = 0;
    int localized = kind == KIT_EFX_WORLDMAP || kind == KIT_EFX_AUCTION || kind == KIT_EFX_TITLELOOP;
    if (localized && (lang < 0 || lang > 3))
        return -1;
    int n;
    switch (kind) {
    case KIT_EFX_COMMON: n = snprintf(buf, (size_t)size, "effect/common/c_all.efx"); break;
    case KIT_EFX_EVENT: n = snprintf(buf, (size_t)size, "effect/event/e%03u.efx", number); break;
    case KIT_EFX_MAP_COMMON: n = snprintf(buf, (size_t)size, "effect/map_common/a%03u.efx", number); break;
    case KIT_EFX_MAGIC:
    case KIT_EFX_MAGIC_5: n = snprintf(buf, (size_t)size, "effect/magic/m%03u.efx", number); break;
    case KIT_EFX_WORLDMAP: n = snprintf(buf, (size_t)size, "effect/common/%s/c_all_worldmap.efx", lang_codes[lang]); break;
    case KIT_EFX_AUCTION: n = snprintf(buf, (size_t)size, "effect/common/%s/c_all_auction.efx", lang_codes[lang]); break;
    case KIT_EFX_TITLE: n = snprintf(buf, (size_t)size, "effect/common/c_all_title.efx"); break;
    case KIT_EFX_TITLELOOP: n = snprintf(buf, (size_t)size, "effect/titleloop/%s/t%03u.efx", lang_codes[lang], number); break;
    default: return -1;
    }
    if (n < 0 || n >= size) {
        buf[0] = 0;
        return -1;
    }
    return n;
}

/* -------------------------------------------------------- container */

enum { HEADER = 16, CHUNK_HEADER = 12, CLASS_PARSED = 0x100, T_ELEMENT = 0xa00, T_RESOURCE = 0xb00 };

/* The magic's version, or 0 (Efx_ParseResource.c:39-48). */
static int version_of(const unsigned char *d, unsigned int size)
{
    if (!d || size < HEADER)
        return 0;
    static const char *const magic[3] = {"EFX0010", "EFX0009", "EFX0008"};
    for (int i = 0; i < 3; i++)
        if (memcmp(d, magic[i], 8) == 0)
            return 10 - i;
    return 0;
}

/* The chunk at *P: length, class, type; advances *P. 0 at the end, 1 for a
 * chunk, -1 for a bad one. */
static int next_chunk(const unsigned char *d, unsigned int size, unsigned int *p, unsigned int *at,
                      unsigned int *end, int *cls, int *type)
{
    if (*p == size)
        return 0;
    if (*p > size || size - *p < CHUNK_HEADER)
        return -1;
    int length = (int)rd32(d + *p);
    if (length < 16 || (unsigned int)length > size - *p)
        return -1;
    *at = *p;
    *end = *p + (unsigned int)length;
    *cls = (int)rd16(d + *p + 4);
    *type = (int)rd16(d + *p + 6);
    *p = *end;
    return 1;
}

/* Every chunk well formed, to the end of the file. */
static int walk_all(const unsigned char *d, unsigned int size, KitEfxInfo *info)
{
    int version = version_of(d, size);
    if (!version)
        return -1;
    if (info) {
        memset(info, 0, sizeof *info);
        info->slot = info->sub = -1;
        info->size = size;
        info->version = version;
    }
    unsigned int p = HEADER, at, end;
    int cls, type, r;
    while ((r = next_chunk(d, size, &p, &at, &end, &cls, &type)) == 1) {
        if (!info)
            continue;
        info->chunks++;
        if (cls != CLASS_PARSED || type != T_RESOURCE)
            continue;
        switch (d[at + CHUNK_HEADER + 2]) {
        case KIT_EFX_TEXTURE: info->textures++; break;
        case KIT_EFX_SPRITE: info->sprites++; break;
        case KIT_EFX_SEQUENCE: info->sequences++; break;
        case KIT_EFX_MESH: info->meshes++; break;
        case KIT_EFX_COLOR: info->colors++; break;
        case KIT_EFX_OAM: info->oams++; break;
        case KIT_EFX_BG3: info->bg3s++; break;
        default: break;
        }
    }
    if (r < 0) {
        if (info)
            memset(info, 0, sizeof *info);
        return -1;
    }
    return 0;
}

int kit_efx_data_info(const unsigned char *d, unsigned int size, KitEfxInfo *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    if (!out)
        return -1;
    return walk_all(d, size, out);
}

int kit_efx_data_payload(const unsigned char *d, unsigned int size, int kind, int i, KitEfxPayload *out)
{
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || i < 0 || kind < 0 || kind > 255 || walk_all(d, size, NULL) != 0)
        return -1;
    unsigned int p = HEADER, at, end;
    int cls, type, n = 0;
    while (next_chunk(d, size, &p, &at, &end, &cls, &type) == 1) {
        const unsigned char *body = d + at + CHUNK_HEADER;
        if (cls != CLASS_PARSED || type != T_RESOURCE || body[2] != kind)
            continue;
        if (n++ == i) {
            out->id = (short)rd16(body);   /* Efx_ReadOrCreateResourcePayload.c:44 */
            out->kind = body[2];
            out->number = body[3];
            out->chunk = at;
            out->payload = at + 16;
            out->end = end;
            return 0;
        }
    }
    return -1;
}

int kit_efx_data_find(const unsigned char *d, unsigned int size, int kind, int number)
{
    if (number < 0 || number > 255 || kind < 0 || kind > 255 || walk_all(d, size, NULL) != 0)
        return -1;
    unsigned int p = HEADER, at, end;
    int cls, type, n = 0, found = -1;
    while (next_chunk(d, size, &p, &at, &end, &cls, &type) == 1) {
        const unsigned char *body = d + at + CHUNK_HEADER;
        if (cls != CLASS_PARSED || type != T_RESOURCE || body[2] != kind)
            continue;
        if (rd16(body) == 0 && body[3] == number)
            found = n;
        n++;
    }
    return found;
}

/* --------------------------------------------------------- textures */

int kit_efx_data_texture(const unsigned char *d, unsigned int size, int i, KitEfxTexture *out)
{
    KitEfxPayload pl;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || kit_efx_data_payload(d, size, KIT_EFX_TEXTURE, i, &pl) != 0)
        return -1;
    unsigned int q = pl.payload;
    if (pl.end - q < 1)
        return -1;
    int format = d[q];
    out->number = pl.number;
    out->format = format;
    if (format == 0xff)   /* Efx_ReadTextureResourcePayload.c:37 */
        return 0;
    if (pl.end - q < 16)
        return -1;
    unsigned long long w = rd16(d + q + 4), h = rd16(d + q + 6), code = d[q + 2], pal = 0, tex;
    if (code) {   /* :46-52 */
        switch (format) {
        case 0: case 0x80: pal = code << 6; break;
        case 1: case 0x81: pal = code << 10; break;
        case 6: case 7: case 8: pal = code << 1; break;
        default: memset(out, 0, sizeof *out); return -1;
        }
    }
    switch (format) {   /* :62-73 */
    case 0: tex = w * h / 2; break;
    case 1: case 6: case 7: tex = w * h; break;
    case 8: tex = w * h / 4; break;
    case 2: tex = w * h * 2; break;
    case 3: tex = w * h * 3; break;
    case 4: case 0x80: case 0x81: tex = w * h * 4; break;
    default: tex = 0; break;
    }
    unsigned long long start = (unsigned long long)q + 16;
    if (start + pal + tex > pl.end) {
        memset(out, 0, sizeof *out);
        return -1;
    }
    out->gx = format == 6 ? 6 : format == 7 ? 1 : format == 8 ? 5 : 0;   /* :83-88 */
    out->width = (int)w, out->height = (int)h;
    out->palette_code = (int)code;
    out->palette_offset = (unsigned int)start, out->palette_bytes = (unsigned int)pal;
    out->texel_offset = (unsigned int)(start + pal), out->texel_bytes = (unsigned int)tex;
    return 0;
}

int kit_efx_data_texture_image(const unsigned char *d, unsigned int size, int i, KitBitmap *out)
{
    KitEfxTexture t;
    bitmap_zero(out);
    if (!out || kit_efx_data_texture(d, size, i, &t) != 0 || (t.format != 6 && t.format != 7))
        return -1;
    int colors = t.format == 6 ? 8 : 32;
    if (t.width < 1 || t.width > 1024 || t.height < 1 || t.height > 1024 || (int)(t.palette_bytes / 2) < colors)
        return -1;
    unsigned int pal[32];
    for (int c = 0; c < colors; c++)
        pal[c] = ui_rgb555(rd16(d + t.palette_offset + 2 * c));
    if (kit_bitmap_new(out, t.width, t.height) != 0)
        return -1;
    const unsigned char *tx = d + t.texel_offset;
    for (long k = 0, n = (long)t.width * t.height; k < n; k++) {
        unsigned int v = tx[k], c, a;
        if (t.format == 6)   /* A5I3 (GBATEK; ffta2sprite.texel_rgba) */
            c = v & 7, a = (v >> 3) * 255 / 31;
        else                 /* A3I5 */
            c = v & 31, a = (v >> 5) * 255 / 7;
        out->px[k] = premultiply(pal[c], a);
    }
    return 0;
}

/* ---------------------------------------------------------- sprites */

enum { SPRITE_RECORD = 0x70 };

typedef struct {
    unsigned int records_at, ids_at;
    int records, textures;
} SpriteLayout;

static int sprite_layout(const unsigned char *d, unsigned int size, int i, KitEfxSprite *info, SpriteLayout *s)
{
    KitEfxPayload pl;
    if (kit_efx_data_payload(d, size, KIT_EFX_SPRITE, i, &pl) != 0)
        return -1;
    unsigned int q = pl.payload;
    if (pl.end - q < 8)
        return -1;
    unsigned int n = rd16(d + q), tc = d[q + 2], logical = rd32(d + q + 4);
    unsigned long long ids = (unsigned long long)q + 8 + (unsigned long long)SPRITE_RECORD * n;
    if (ids + tc > pl.end || logical > 0x7fffffffu)
        return -1;
    if (info) {
        info->number = pl.number;
        info->records = (int)n, info->textures = (int)tc, info->logical_frames = (int)logical;
        info->byte3 = d[q + 3];
    }
    s->records_at = q + 8, s->ids_at = (unsigned int)ids;
    s->records = (int)n, s->textures = (int)tc;
    return 0;
}

int kit_efx_data_sprite(const unsigned char *d, unsigned int size, int i, KitEfxSprite *out)
{
    SpriteLayout s;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || sprite_layout(d, size, i, out, &s) != 0) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return 0;
}

int kit_efx_data_sprite_texture_number(const unsigned char *d, unsigned int size, int i, int k)
{
    SpriteLayout s;
    if (sprite_layout(d, size, i, NULL, &s) != 0 || k < 0 || k >= s.textures)
        return -1;
    return d[s.ids_at + (unsigned int)k];
}

/* Efx_GetTextureDimensionExponent.c:6-17: the least e <= 10 with
 * DIM <= 2^e, else 11. */
static int dim_exponent(int dim)
{
    for (int e = 0; e <= 10; e++)
        if (dim <= 1 << e)
            return e;
    return 11;
}

/* Floor and ceiling of X / 16. */
static long long floor16(long long x) { return x >= 0 ? x / 16 : -((-x + 15) / 16); }
static long long ceil16(long long x) { return -floor16(-x); }

int kit_efx_data_sprite_record(const unsigned char *d, unsigned int size, int i, int r, KitEfxSpriteRecord *out)
{
    SpriteLayout s;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || sprite_layout(d, size, i, NULL, &s) != 0 || r < 0 || r >= s.records)
        return -1;
    const unsigned char *rec = d + s.records_at + (unsigned int)r * SPRITE_RECORD;
    for (int k = 0; k < 4; k++) {
        out->x[k] = (int)rd32(rec + 16 * k);
        out->y[k] = (int)rd32(rec + 16 * k + 4);
        out->z[k] = (int)rd32(rec + 16 * k + 8);
        out->u[k] = (int)rd32(rec + 0x40 + 8 * k);
        out->v[k] = (int)rd32(rec + 0x44 + 8 * k);
    }
    out->rgba = rd32(rec + 0x60);
    out->flags = rec[0x6c];
    out->texture_index = rec[0x6d];
    out->texture = -1;
    if (out->texture_index < s.textures)
        out->texture = kit_efx_data_find(d, size, KIT_EFX_TEXTURE, d[s.ids_at + (unsigned int)out->texture_index]);
    KitEfxTexture t;
    if (out->texture < 0 || kit_efx_data_texture(d, size, out->texture, &t) != 0 || t.format == 0xff) {
        out->texture = -1;
        return 0;
    }
    int ew = dim_exponent(t.width), eh = dim_exponent(t.height);
    long long u0 = 0, u1 = 0, v0 = 0, v1 = 0;
    for (int k = 0; k < 4; k++) {
        /* TEXCOORD in 1/16 texels: (u << e) >> 8, arithmetic */
        long long su = ((long long)out->u[k] * (1ll << ew)) >> 8, sv = ((long long)out->v[k] * (1ll << eh)) >> 8;
        if (k == 0 || su < u0)
            u0 = su;
        if (k == 0 || su > u1)
            u1 = su;
        if (k == 0 || sv < v0)
            v0 = sv;
        if (k == 0 || sv > v1)
            v1 = sv;
    }
    long long x0 = floor16(u0), x1 = ceil16(u1), y0 = floor16(v0), y1 = ceil16(v1);
    if (x0 < -(1ll << 30) || x1 > (1ll << 30) || y0 < -(1ll << 30) || y1 > (1ll << 30))
        return 0;
    out->src = (UiRect){(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
    return 0;
}

int kit_efx_data_sprite_frame(const unsigned char *d, unsigned int size, int i, int f, int *first, int *count)
{
    SpriteLayout s;
    if (first)
        *first = 0;
    if (count)
        *count = 0;
    if (f < 0 || sprite_layout(d, size, i, NULL, &s) != 0)
        return -1;
    const unsigned char *recs = d + s.records_at;
    int seen = 0;
    for (int r = 0; r < s.records; r++) {
        if (!(recs[r * SPRITE_RECORD + 0x6c] & 1))
            continue;
        if (seen++ < f)
            continue;
        int last = r;
        while (!(recs[last * SPRITE_RECORD + 0x6c] & 2) && last + 1 < s.records &&
               !(recs[(last + 1) * SPRITE_RECORD + 0x6c] & 1))
            last++;
        if (first)
            *first = r;
        if (count)
            *count = last - r + 1;
        return r;
    }
    return -1;
}

/* Repeat with flip (GBATEK): C in 0 .. N - 1, mirrored every other period. */
static int mirror(long long c, int n)
{
    long long m = c % (2ll * n);
    if (m < 0)
        m += 2ll * n;
    return (int)(m < n ? m : 2ll * n - 1 - m);
}

int kit_efx_data_sprite_image(const unsigned char *d, unsigned int size, int i, int r, KitBitmap *out)
{
    KitEfxSpriteRecord rec;
    KitBitmap tex;
    bitmap_zero(out);
    if (!out || kit_efx_data_sprite_record(d, size, i, r, &rec) != 0 || rec.texture < 0)
        return -1;
    if (rec.src.w < 1 || rec.src.h < 1 || rec.src.w > 2048 || rec.src.h > 2048)
        return -1;
    if (kit_efx_data_texture_image(d, size, rec.texture, &tex) != 0)
        return -1;
    int w = tex.img.w, h = tex.img.h;
    if ((w & (w - 1)) || (h & (h - 1)) || kit_bitmap_new(out, rec.src.w, rec.src.h) != 0) {
        kit_bitmap_free(&tex);
        bitmap_zero(out);
        return -1;
    }
    for (int y = 0; y < rec.src.h; y++) {
        int ty = mirror((long long)rec.src.y + y, h);
        for (int x = 0; x < rec.src.w; x++)
            out->px[(size_t)y * rec.src.w + x] = tex.px[(size_t)ty * w + mirror((long long)rec.src.x + x, w)];
    }
    kit_bitmap_free(&tex);
    return 0;
}

/* ---------------------------------------------------- colour transfer */

int kit_efx_data_color(const unsigned char *d, unsigned int size, int i, KitEfxColor *out)
{
    KitEfxPayload pl;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || kit_efx_data_payload(d, size, KIT_EFX_COLOR, i, &pl) != 0)
        return -1;
    unsigned int q = pl.payload;
    if (pl.end - q < 7)
        return -1;
    unsigned int n = rd32(d + q + 3);
    if (n > pl.end - q - 7)
        return -1;
    out->number = pl.number;
    out->word0 = (int)rd16(d + q);
    out->byte2 = d[q + 2];
    out->data_offset = q + 7, out->data_bytes = n;
    return 0;
}

/* ------------------------------------------------------ OAM sprites */

enum { OAM_PART = 20 };

/* Frame F's part count offset (F < frames) or the graphics size word
 * (F = frames) of OAM payload I; also the payload info. */
static int oam_layout(const unsigned char *d, unsigned int size, int i, KitEfxOam *info, int f, unsigned int *at)
{
    KitEfxPayload pl;
    if (kit_efx_data_payload(d, size, KIT_EFX_OAM, i, &pl) != 0)
        return -1;
    unsigned int q = pl.payload, end = pl.end;
    if (end - q < 1)
        return -1;
    int frames = d[q], parts = 0;
    unsigned long long cur = (unsigned long long)q + 1;
    if (f < 0 || f > frames)
        return -1;
    for (int k = 0; k < frames; k++) {
        if (cur + 1 > end)
            return -1;
        if (k == f)
            *at = (unsigned int)cur;
        int n = d[cur];
        parts += n;
        cur += 1 + (unsigned long long)OAM_PART * (unsigned int)n;
    }
    if (cur + 4 > end)
        return -1;
    unsigned int g = rd32(d + cur);
    if (g > end - cur - 4)
        return -1;
    if (f == frames)
        *at = (unsigned int)cur;
    if (info) {
        info->number = pl.number;
        info->frames = frames, info->parts = parts;
        info->graphics_offset = (unsigned int)cur + 4, info->graphics_bytes = g;
    }
    return 0;
}

int kit_efx_data_oam(const unsigned char *d, unsigned int size, int i, KitEfxOam *out)
{
    unsigned int at;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || oam_layout(d, size, i, out, 0, &at) != 0) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return 0;
}

int kit_efx_data_oam_frame_parts(const unsigned char *d, unsigned int size, int i, int f)
{
    KitEfxOam o;
    unsigned int at;
    if (oam_layout(d, size, i, &o, f, &at) != 0 || f >= o.frames)
        return -1;
    return d[at];
}

/* DS OBJ sizes by shape (square, wide, tall) and size (GBATEK). */
static const unsigned char OBJ_W[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};
static const unsigned char OBJ_H[3][4] = {{8, 16, 32, 64}, {8, 8, 16, 32}, {16, 32, 32, 64}};

/* Efx_ReadOamSpriteResourcePayload.c:65-67: bytes 0-9, 11-13, 15-17. */
static void part_decode(const unsigned char *r, KitEfxOamPart *p)
{
    memset(p, 0, sizeof *p);
    p->x = (short)rd16(r), p->y = (short)rd16(r + 2);
    p->affine = r[4], p->unk05 = r[5], p->hflip = r[6], p->vflip = r[7], p->double_size = r[8], p->unk09 = r[9];
    p->color_mode = r[11], p->shape = r[12], p->size = r[13];
    p->palette = r[15], p->tile = (int)rd16(r + 16);
    if (p->shape < 3 && p->size < 4)
        p->w = OBJ_W[p->shape][p->size], p->h = OBJ_H[p->shape][p->size];
}

int kit_efx_data_oam_part(const unsigned char *d, unsigned int size, int i, int f, int p, KitEfxOamPart *out)
{
    KitEfxOam o;
    unsigned int at;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || oam_layout(d, size, i, &o, f, &at) != 0 || f >= o.frames || p < 0 || p >= d[at])
        return -1;
    part_decode(d + at + 1 + (unsigned int)p * OAM_PART, out);
    return 0;
}

int kit_efx_data_oam_color(const unsigned char *d, unsigned int size, int i)
{
    KitEfxOam o;
    unsigned int at;
    if (oam_layout(d, size, i, &o, 0, &at) != 0)
        return -1;
    unsigned int p = HEADER, c, end;
    int cls, type;
    while (next_chunk(d, size, &p, &c, &end, &cls, &type) == 1) {
        if (cls != CLASS_PARSED || type != T_ELEMENT)
            continue;
        /* body: u16 id, u8 kind, u8, record (EfxElementResource_Bind.c:12-15) */
        const unsigned char *body = d + c + CHUNK_HEADER, *rec = body + 4;
        if (body[2] != 0xd || end - (c + CHUNK_HEADER + 4) < 0x152)
            continue;
        /* a zero colour transfer number draws nothing (EfxElementOamSprites.c:51) */
        if (rec[0x151] != o.number || rec[0x150] == 0)
            continue;
        return kit_efx_data_find(d, size, KIT_EFX_COLOR, rec[0x150]);
    }
    return -1;
}

int kit_efx_data_oam_image(const unsigned char *d, unsigned int size, int i, int f, int color, KitBitmap *out,
                           int *origin_x, int *origin_y)
{
    bitmap_zero(out);
    if (origin_x)
        *origin_x = 0;
    if (origin_y)
        *origin_y = 0;
    KitEfxOam o;
    KitEfxColor c;
    unsigned int at;
    if (!out || color < -1 || oam_layout(d, size, i, &o, f, &at) != 0 || f >= o.frames)
        return -1;
    if (color < 0)
        color = kit_efx_data_oam_color(d, size, i);
    if (color < 0 || kit_efx_data_color(d, size, color, &c) != 0)
        return -1;
    int n = d[at], ncolors = (int)(c.data_bytes / 2 > 256 ? 256 : c.data_bytes / 2);
    if (n == 0)
        return -1;
    KitEfxOamPart parts[256];
    int dx[256], dy[256], x0 = 0, y0 = 0, x1 = 0, y1 = 0, any = 0;
    for (int k = 0; k < n; k++) {
        KitEfxOamPart *p = &parts[k];
        part_decode(d + at + 1 + (unsigned int)k * OAM_PART, p);
        if (!p->w)
            return -1;
        /* affine with double size: the OBJ box is twice the size and the
         * picture sits in its middle; double size without affine hides the
         * OBJ (attribute 0 bits 8-9, GBATEK) */
        dx[k] = p->affine && p->double_size ? p->w / 2 : 0;
        dy[k] = p->affine && p->double_size ? p->h / 2 : 0;
        if (!p->affine && p->double_size)
            continue;
        int ax = p->x + dx[k], ay = p->y + dy[k];
        if (!any || ax < x0)
            x0 = ax;
        if (!any || ay < y0)
            y0 = ay;
        if (!any || ax + p->w > x1)
            x1 = ax + p->w;
        if (!any || ay + p->h > y1)
            y1 = ay + p->h;
        any = 1;
    }
    if (!any || kit_bitmap_new(out, x1 - x0, y1 - y0) != 0) {
        bitmap_zero(out);
        return -1;
    }
    int w = x1 - x0;
    const unsigned char *tex = d + o.graphics_offset, *pal = d + c.data_offset;
    /* OAM entry 0 is in front (DS OBJ priority by index): paint the last first */
    for (int k = n - 1; k >= 0; k--) {
        const KitEfxOamPart *p = &parts[k];
        if (!p->affine && p->double_size)
            continue;
        int bpp = p->color_mode ? 8 : 4;
        for (int y = 0; y < p->h; y++)
            for (int x = 0; x < p->w; x++) {
                /* flips are attribute 1 bits 12-13 only without affine; with
                 * it they are bits of the matrix index (Oam_PackTransformFlags.c:5) */
                int u = !p->affine && p->hflip ? p->w - 1 - x : x;
                int v = !p->affine && p->vflip ? p->h - 1 - y : y;
                /* 1D mapping, 32-byte steps: tile N at OBJ VRAM + 32 N; a part's
                 * tiles follow each other row by row, an 8bpp tile two steps */
                unsigned long long t = (unsigned long long)((v / 8) * (p->w / 8) + u / 8);
                unsigned long long off = 32ull * ((unsigned long long)p->tile + t * (bpp == 8 ? 2u : 1u)) +
                                         (bpp == 4 ? (unsigned int)((v & 7) * 4 + (u & 7) / 2)
                                                   : (unsigned int)((v & 7) * 8 + (u & 7)));
                if (off >= o.graphics_bytes) {
                    kit_bitmap_free(out);
                    bitmap_zero(out);
                    return -1;
                }
                int ci = bpp == 4 ? (tex[off] >> (4 * (u & 1))) & 15 : tex[off];
                if (ci == 0)   /* OBJ colour 0 is transparent (GBATEK) */
                    continue;
                if (bpp == 4)
                    ci += 16 * p->palette;
                if (ci >= ncolors) {
                    kit_bitmap_free(out);
                    bitmap_zero(out);
                    return -1;
                }
                out->px[(size_t)(p->y + dy[k] - y0 + y) * w + (p->x + dx[k] - x0 + x)] =
                    premultiply(ui_rgb555(rd16(pal + 2 * ci)), 255);
            }
    }
    if (origin_x)
        *origin_x = -x0;
    if (origin_y)
        *origin_y = -y0;
    return 0;
}

/* -------------------------------------------------------------- BG3 */

int kit_efx_data_bg3(const unsigned char *d, unsigned int size, int i, KitEfxBg3 *out)
{
    KitEfxPayload pl;
    if (out)
        memset(out, 0, sizeof *out);
    if (!out || kit_efx_data_payload(d, size, KIT_EFX_BG3, i, &pl) != 0)
        return -1;
    unsigned int q = pl.payload;
    if (pl.end - q < 14)
        return -1;
    unsigned int format = rd16(d + q + 8), n = rd32(d + q + 10);
    unsigned long long cur = (unsigned long long)q + 14, pal = format == 8 ? 0x200 : 0;
    if (cur + pal + n > pl.end)
        return -1;
    out->number = pl.number;
    out->width = rd32(d + q), out->height = rd32(d + q + 4);
    out->format = (int)format;
    out->palette_offset = pal ? (unsigned int)cur : 0, out->palette_bytes = (unsigned int)pal;
    out->data_offset = (unsigned int)(cur + pal), out->data_bytes = n;
    return 0;
}

int kit_efx_data_bg3_image(const unsigned char *d, unsigned int size, int i, KitBitmap *out)
{
    KitEfxBg3 b;
    bitmap_zero(out);
    if (!out || kit_efx_data_bg3(d, size, i, &b) != 0 || b.format != 8)
        return -1;
    if (!((b.width == 128 && b.height == 128) || (b.width == 256 && b.height == 256)) ||
        b.data_bytes < b.width * b.height)
        return -1;
    unsigned int pal[256];
    for (int c = 0; c < 256; c++)
        pal[c] = premultiply(ui_rgb555(rd16(d + b.palette_offset + 2 * c)), 255);
    if (kit_bitmap_new(out, (int)b.width, (int)b.height) != 0)
        return -1;
    const unsigned char *px = d + b.data_offset;
    for (unsigned int k = 0; k < b.width * b.height; k++)
        out->px[k] = px[k] ? pal[px[k]] : 0;
    return 0;
}

/* ------------------------------------------------------------ pc.idx */

typedef struct {
    int slot, sub;
    uint64_t offset, size, extra;
    uint64_t keys;   /* list sub-entry: its (char, pos) pairs in pc.idx; 0 none */
} Ref;

typedef struct {
    int ref;         /* index into pc.refs */
    int names, first_name;
} Efx;

static struct {
    unsigned int opened;
    int loaded, ok;
    const unsigned char *idx, *bin;
    uint64_t idx_n, bin_n;
    uint32_t buckets;
    Ref *refs;
    int count, cap;
    int *first, *nrefs;   /* per slot */
    int *efx_of;          /* per ref: EFX file index or -1 */
    Efx *efx;
    int efx_count;
    int names_built;
    char (*names)[40];    /* candidate names grouped by file */
} pc;

static void pc_reset(void)
{
    free(pc.refs), free(pc.first), free(pc.nrefs), free(pc.efx_of), free(pc.efx), free(pc.names);
    memset(&pc, 0, sizeof pc);
}

static int idx_has(uint64_t off, uint64_t len) { return off <= pc.idx_n && len <= pc.idx_n - off; }

static int ref_push(Ref r)
{
    if (pc.count == pc.cap) {
        int c = pc.cap ? 2 * pc.cap : 2048;
        Ref *grown = realloc(pc.refs, (size_t)c * sizeof *grown);
        if (!grown)
            return -1;
        pc.refs = grown, pc.cap = c;
    }
    pc.refs[pc.count++] = r;
    return 0;
}

/* Every bucket of master/pc.idx (FileEntry_ResolvePackedPathInfo,
 * FileEntry.c:310-402; ffta2fs.PcArchive._bucket), then the EFX files. */
static int pc_walk(void)
{
    unsigned int n = 0, m = 0;
    pc.idx = romfs_file("master/pc.idx", &n);
    pc.bin = romfs_file("master/pc.bin", &m);
    pc.idx_n = n, pc.bin_n = m;
    if (!pc.idx || !pc.bin || n < 8)
        return -1;
    pc.buckets = rd32(pc.idx);
    if (!pc.buckets || (pc.buckets & (pc.buckets - 1)) || !idx_has(8, (uint64_t)pc.buckets * 9))
        return -1;
    pc.first = calloc(pc.buckets, sizeof *pc.first);
    pc.nrefs = calloc(pc.buckets, sizeof *pc.nrefs);
    if (!pc.first || !pc.nrefs)
        return -1;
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
            if (ref_push((Ref){(int)s, -1, (uint64_t)off << 2, words << 2, (uint64_t)b[8] << 2, 0}) != 0)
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
            if (ref_push((Ref){(int)s, (int)j, v0 << 2, v << 2, extra << 2, keys}) != 0)
                return -1;
        }
        pc.nrefs[s] = (int)cnt;
    }
    pc.efx_of = malloc((size_t)(pc.count ? pc.count : 1) * sizeof *pc.efx_of);
    pc.efx = malloc((size_t)(pc.count ? pc.count : 1) * sizeof *pc.efx);
    if (!pc.efx_of || !pc.efx)
        return -1;
    for (int k = 0; k < pc.count; k++) {
        const Ref *r = &pc.refs[k];
        pc.efx_of[k] = -1;
        /* a stored entry inside pc.bin that starts with "EFX" (ffta2efx.efx_refs) */
        if (r->extra || r->offset > pc.bin_n || r->size > pc.bin_n - r->offset || r->size < 3 ||
            memcmp(pc.bin + r->offset, "EFX", 3) != 0)
            continue;
        pc.efx_of[k] = pc.efx_count;
        pc.efx[pc.efx_count++] = (Efx){k, 0, 0};
    }
    return 0;
}

static int pc_load(void)
{
    if (pc.loaded && pc.opened == kit_open_count())
        return pc.ok ? 0 : -1;
    pc_reset();
    pc.opened = kit_open_count();
    if (!kit_ready())
        return -1;
    pc.loaded = 1;
    if (pc_walk() != 0) {
        unsigned int opened = pc.opened;
        pc_reset();
        pc.opened = opened, pc.loaded = 1;
        return -1;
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

/* The ref the game reads for PATH (FileEntry.c:347-385; romfs.c
 * pc_resolve), or -1. */
static int pc_find(const char *path)
{
    if (!path || !path[0])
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

int kit_efx_count(void)
{
    return pc_load() == 0 ? pc.efx_count : -1;
}

int kit_efx_find(const char *path)
{
    if (pc_load() != 0)
        return -1;
    int r = pc_find(path);
    return r < 0 ? -1 : pc.efx_of[r];
}

int kit_efx_at(int slot, int sub)
{
    if (pc_load() != 0)
        return -1;
    for (int k = 0; k < pc.efx_count; k++) {
        const Ref *r = &pc.refs[pc.efx[k].ref];
        if (r->slot == slot && r->sub == sub)
            return k;
    }
    return -1;
}

const unsigned char *kit_efx_bytes(int file, unsigned int *size)
{
    if (size)
        *size = 0;
    if (pc_load() != 0 || file < 0 || file >= pc.efx_count)
        return NULL;
    const Ref *r = &pc.refs[pc.efx[file].ref];
    if (size)
        *size = (unsigned int)r->size;
    return pc.bin + r->offset;
}

/* The candidate paths in ffta2efx.candidate_names order; I from 0, -1 past
 * the last. */
static int candidate(int i, char *buf, int size)
{
    static const int number_kinds[3] = {KIT_EFX_EVENT, KIT_EFX_MAP_COMMON, KIT_EFX_MAGIC};
    if (i < 0)
        return -1;
    if (i == 0)
        return kit_efx_path(KIT_EFX_COMMON, 0, 0, buf, size);
    if (i == 1)
        return kit_efx_path(KIT_EFX_TITLE, 0, 0, buf, size);
    i -= 2;
    if (i < 8)
        return kit_efx_path(i & 1 ? KIT_EFX_AUCTION : KIT_EFX_WORLDMAP, 0, i / 2, buf, size);
    i -= 8;
    if (i < 3000)
        return kit_efx_path(number_kinds[i / 1000], (unsigned int)(i % 1000), 0, buf, size);
    i -= 3000;
    if (i < 4000)
        return kit_efx_path(KIT_EFX_TITLELOOP, (unsigned int)(i % 1000), i / 1000, buf, size);
    return -1;
}

static int names_build(void)
{
    if (pc.names_built)
        return pc.names ? 0 : -1;
    pc.names_built = 1;
    char buf[40];
    int total = 0, n;
    for (int i = 0; candidate(i, buf, sizeof buf) >= 0; i++) {
        int r = pc_find(buf);
        if (r >= 0 && pc.efx_of[r] >= 0)
            pc.efx[pc.efx_of[r]].names++, total++;
    }
    pc.names = calloc((size_t)(total ? total : 1), sizeof *pc.names);
    if (!pc.names)
        return -1;
    n = 0;
    for (int k = 0; k < pc.efx_count; k++)
        pc.efx[k].first_name = n, n += pc.efx[k].names, pc.efx[k].names = 0;
    for (int i = 0; candidate(i, buf, sizeof buf) >= 0; i++) {
        int r = pc_find(buf);
        if (r < 0 || pc.efx_of[r] < 0)
            continue;
        Efx *e = &pc.efx[pc.efx_of[r]];
        memcpy(pc.names[e->first_name + e->names++], buf, sizeof buf);
    }
    return 0;
}

int kit_efx_name_count(int file)
{
    if (pc_load() != 0 || file < 0 || file >= pc.efx_count || names_build() != 0)
        return -1;
    return pc.efx[file].names;
}

const char *kit_efx_name(int file, int i)
{
    int n = kit_efx_name_count(file);
    if (n < 0 || i < 0 || i >= n)
        return NULL;
    return pc.names[pc.efx[file].first_name + i];
}

int kit_efx_info(int file, KitEfxInfo *out)
{
    unsigned int size;
    if (out)
        memset(out, 0, sizeof *out);
    const unsigned char *d = kit_efx_bytes(file, &size);
    if (!out || !d || kit_efx_data_info(d, size, out) != 0)
        return -1;
    const Ref *r = &pc.refs[pc.efx[file].ref];
    out->slot = r->slot, out->sub = r->sub;
    out->names = kit_efx_name_count(file);
    return 0;
}

/* ----------------------------------------------------- ROM wrappers */

#define BYTES(file) \
    unsigned int size_; \
    const unsigned char *d_ = kit_efx_bytes(file, &size_)

int kit_efx_payload(int file, int kind, int i, KitEfxPayload *out)
{
    BYTES(file);
    return kit_efx_data_payload(d_, d_ ? size_ : 0, kind, i, out);
}

int kit_efx_texture(int file, int i, KitEfxTexture *out)
{
    BYTES(file);
    return kit_efx_data_texture(d_, size_, i, out);
}

int kit_efx_texture_image(int file, int i, KitBitmap *out)
{
    BYTES(file);
    return kit_efx_data_texture_image(d_, size_, i, out);
}

int kit_efx_sprite(int file, int i, KitEfxSprite *out)
{
    BYTES(file);
    return kit_efx_data_sprite(d_, size_, i, out);
}

int kit_efx_sprite_record(int file, int i, int r, KitEfxSpriteRecord *out)
{
    BYTES(file);
    return kit_efx_data_sprite_record(d_, size_, i, r, out);
}

int kit_efx_sprite_frame(int file, int i, int f, int *first, int *count)
{
    BYTES(file);
    return kit_efx_data_sprite_frame(d_, size_, i, f, first, count);
}

int kit_efx_sprite_image(int file, int i, int r, KitBitmap *out)
{
    BYTES(file);
    return kit_efx_data_sprite_image(d_, size_, i, r, out);
}

int kit_efx_color(int file, int i, KitEfxColor *out)
{
    BYTES(file);
    return kit_efx_data_color(d_, size_, i, out);
}

int kit_efx_oam(int file, int i, KitEfxOam *out)
{
    BYTES(file);
    return kit_efx_data_oam(d_, size_, i, out);
}

int kit_efx_oam_part(int file, int i, int f, int p, KitEfxOamPart *out)
{
    BYTES(file);
    return kit_efx_data_oam_part(d_, size_, i, f, p, out);
}

int kit_efx_oam_image(int file, int i, int f, int color, KitBitmap *out, int *origin_x, int *origin_y)
{
    BYTES(file);
    return kit_efx_data_oam_image(d_, size_, i, f, color, out, origin_x, origin_y);
}

int kit_efx_bg3(int file, int i, KitEfxBg3 *out)
{
    BYTES(file);
    return kit_efx_data_bg3(d_, size_, i, out);
}

int kit_efx_bg3_image(int file, int i, KitBitmap *out)
{
    BYTES(file);
    return kit_efx_data_bg3_image(d_, size_, i, out);
}
