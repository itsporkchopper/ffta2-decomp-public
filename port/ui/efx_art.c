/* World map effect sprites (efx_art.h). The container and payload layouts
 * are docs/formats/efx.md's, as tools/ffta2efx.py parses them. */
#include "efx_art.h"

#include <stdlib.h>
#include <string.h>

#include "romfs.h"

enum {
    HEADER = 0x10, CHUNK_HEADER = 0xc,           /* Efx_ParseResource.c:49; ffta2efx.py */
    T_RESOURCE = 0xb00, K_SPRITE = 0x50, K_SEQUENCE = 0x51, K_TEXTURE = 0x52,
    RECORD = 0x70, TEXTURES = 256,
};

static const char *const PATH = "effect/common/us/c_all_worldmap.efx"; /* EfxReadCommonResourcePaths.c:8 ("us") */
static unsigned char *file;
static unsigned int size;
static int opened, failed;

typedef struct {
    int ready;
    UiImage image, mirrored;
} Texture;
static Texture textures[TEXTURES];

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static int rd32s(const unsigned char *p) { return (int)(p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24); }

static int open_file(void)
{
    if (!opened) {
        opened = 1;
        file = romfs_read(PATH, &size);
        failed = !file || size < HEADER || memcmp(file, "EFX00", 5) != 0;
    }
    return !failed;
}

/* The payload of resource chunk (0, KIND, NUMBER) and the bytes left in
 * its chunk; NULL when absent. Chunks: s32 length (whole chunk), u16
 * class, u16 type, u32 body size; a resource body starts with its key
 * (s16, u8 kind, u8 number) (Efx_ParseResource.c:58-62). */
static const unsigned char *resource(int kind, int number, unsigned int *left)
{
    if (!open_file())
        return NULL;
    unsigned int o = HEADER;
    while (o + CHUNK_HEADER + 4 <= size) {
        int length = rd32s(file + o);
        if (length < CHUNK_HEADER + 4 || o + (unsigned int)length > size)
            return NULL;
        if (rd16(file + o + 6) == T_RESOURCE && file[o + CHUNK_HEADER + 2] == kind && file[o + CHUNK_HEADER + 3] == number) {
            *left = (unsigned int)length - CHUNK_HEADER - 4;
            return file + o + CHUNK_HEADER + 4;
        }
        o += (unsigned int)length;
    }
    return NULL;
}

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

/* Texture NUMBER: u8 format, u8, u8 palette code, u8, u16 w, h, 8 bytes,
 * then the palette (code << 1 bytes for formats 6 and 7) and w * h texels
 * (Efx_ReadTextureResourcePayload.c:34-73). Format 7 is GX A3I5, 6 A5I3
 * (EfxTextureResourceHeapId.c:83-88): index and alpha bits as the DS
 * hardware splits them (GBATEK; art.c's texture decode). */
static const Texture *texture(int number)
{
    if (number < 0 || number >= TEXTURES)
        return NULL;
    Texture *t = &textures[number];
    if (t->ready)
        return t->ready > 0 ? t : NULL;
    t->ready = -1;
    unsigned int left;
    const unsigned char *p = resource(K_TEXTURE, number, &left);
    if (!p || left < 16)
        return NULL;
    int format = p[0], code = p[2], w = (int)rd16(p + 4), h = (int)rd16(p + 6);
    unsigned int pal_bytes = (unsigned int)code << 1;
    if ((format != 6 && format != 7) || w <= 0 || h <= 0 || 16 + pal_bytes + (unsigned int)(w * h) > left)
        return NULL;
    const unsigned char *pal = p + 16, *tx = pal + pal_bytes;
    unsigned int *px = malloc(sizeof *px * (size_t)(w * h)), *mx = malloc(sizeof *mx * (size_t)(w * h));
    if (!px || !mx) {
        free(px);
        free(mx);
        return NULL;
    }
    for (int i = 0; i < w * h; i++) {
        unsigned int v, a;
        if (format == 7)
            v = tx[i] & 31, a = (tx[i] >> 5) * 255 / 7;
        else
            v = tx[i] & 7, a = (tx[i] >> 3) * 255 / 31;
        unsigned int rgb = 2 * v + 2 <= pal_bytes ? ui_rgb555(rd16(pal + 2 * v)) : 0;
        px[i] = premultiply(rgb, a);
    }
    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            mx[y * w + x] = px[y * w + (w - 1 - x)];
    t->image = (UiImage){w, h, px};
    t->mirrored = (UiImage){w, h, mx};
    t->ready = 1;
    return t;
}

int efx_worldmap_frame(int sprite, int frame, int loop, int mirror, EfxFrame *out)
{
    memset(out, 0, sizeof *out);
    unsigned int left;
    const unsigned char *p = resource(K_SPRITE, sprite, &left);
    if (!p || left < 8)
        return 1;
    /* u16 records, u8 textures, u8, u32 logical frames, records, texture
     * numbers (Efx_ReadSpriteResourcePayload.c:13-34) */
    unsigned int records = rd16(p), ntex = p[2];
    if (8 + RECORD * records + ntex > left || frame < 0)
        return 1;
    const unsigned char *ids = p + 8 + RECORD * records;
    int logical_count = rd32s(p + 4);
    if (logical_count > 0 && frame >= logical_count)
        frame = loop ? frame % logical_count : logical_count - 1;
    int logical = -1;
    for (unsigned int i = 0; i < records; i++) {
        const unsigned char *r = p + 8 + RECORD * i;
        if (r[0x6c] & 1)
            logical++;
        if (logical < frame)
            continue;
        if (logical > frame || out->count == EFX_PARTS)
            break;
        if (r[0x6d] >= ntex)
            return 1;
        const Texture *t = texture(ids[r[0x6d]]);
        if (!t)
            return 1;
        /* the UVs (fx12 of the texture size) and the quad's vertices */
        int u0 = 1 << 30, u1 = -(1 << 30), v0 = 1 << 30, v1 = -(1 << 30);
        int x0 = 1 << 30, x1 = -(1 << 30), y0 = 1 << 30, y1 = -(1 << 30);
        for (int k = 0; k < 4; k++) {
            int u = rd32s(r + 0x40 + 8 * k) * t->image.w / 4096, v = rd32s(r + 0x44 + 8 * k) * t->image.h / 4096;
            int x = rd32s(r + 16 * k), y = rd32s(r + 16 * k + 4);
            if (u < u0) u0 = u;
            if (u > u1) u1 = u;
            if (v < v0) v0 = v;
            if (v > v1) v1 = v;
            if (x < x0) x0 = x;
            if (x > x1) x1 = x;
            if (y < y0) y0 = y;
            if (y > y1) y1 = y;
        }
        /* a UV past the texture's edge (sprite 10's frames reach row 33
         * of 32) is cut at the edge */
        if (u1 > t->image.w) u1 = t->image.w;
        if (v1 > t->image.h) v1 = t->image.h;
        if (u0 < 0 || v0 < 0 || u1 <= u0 || v1 <= v0 || x1 <= x0 || y1 <= y0)
            return 1;
        EfxPart *part = &out->parts[out->count++];
        part->ax = (-x0 * (u1 - u0) + (x1 - x0) / 2) / (x1 - x0);
        part->ay = (y1 * (v1 - v0) + (y1 - y0) / 2) / (y1 - y0);
        part->image = mirror ? &t->mirrored : &t->image;
        part->src = mirror ? (UiRect){t->image.w - u1, v0, u1 - u0, v1 - v0} : (UiRect){u0, v0, u1 - u0, v1 - v0};
        if (mirror)
            part->ax = (u1 - u0) - part->ax;
        if (r[0x6c] & 2)
            break;
    }
    return out->count ? 0 : 1;
}

int efx_worldmap_sequence(int sequence, const int playback[4], int *frame, int *ox, int *oy)
{
    unsigned int left;
    const unsigned char *p = resource(K_SEQUENCE, sequence, &left);
    /* u16 entries, then {s32 x, s32 y, u8 op, u8 duration, s16 frame,
     * s16 jump, u16} (Efx_ReadSpriteSequenceResourcePayload.c:19-42) */
    if (!p || left < 2)
        return 1;
    int count = (int)rd16(p);
    if (count <= 0 || 2 + 16 * (unsigned int)count > left)
        return 1;
    /* Efx_GetSpriteSequenceEntryForPlaybackState.c:16-78: op 0 shows its
     * entry while the progress is inside its duration, op 1 jumps (onto
     * itself: the last shown entry), op 2 or the end hold the last shown
     * entry (end mode 0), restart (1) or show nothing (2) */
    int index = playback[0], progress = playback[1], last = playback[2], end_mode = playback[3];
    int show = -1;
    for (int guard = 0; guard < 4 && show < 0; guard++) {
        int elapsed = 0, restart = 0;
        for (; index < count && show < 0 && !restart; index++) {
            const unsigned char *e = p + 2 + 16 * index;
            if (e[8] == 0) {
                if (elapsed + e[9] > progress)
                    show = index;
                else {
                    elapsed += e[9];
                    last = index;
                }
            } else if (e[8] == 1) {
                int jump = (short)rd16(e + 12);
                if (jump == index)
                    show = last;
                else
                    index = jump - 1;
            } else if (e[8] == 2) {
                if (end_mode == 0)
                    show = last;
                else if (end_mode == 1)
                    restart = 1;
                else
                    return 1;
            }
            if (show >= 0 || restart)
                break;
        }
        if (show >= 0)
            break;
        if (!restart && end_mode == 0)
            show = last;
        else if (!restart && end_mode != 1)
            return 1;
        progress -= elapsed;
        index = 0;
    }
    if (show < 0 || show >= count)
        return 1;
    const unsigned char *e = p + 2 + 16 * show;
    *ox = rd32s(e);
    *oy = rd32s(e + 4);
    *frame = (short)rd16(e + 10);
    return 0;
}
