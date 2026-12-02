/* Display instances: .obn images, .ebn node trees, their evaluation and
 * drawing (kit_display.h; docs/formats/ebn-obn.md). Sources are src/main
 * unless named. */
#include "kit_display.h"

#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit_anim.h"
#include "romfs.h"

/* FX() below must round twice in float, as the game's software float does:
 * no fused multiply-add. */
#pragma STDC FP_CONTRACT OFF

enum { NONE16 = 0xffff, REC = 0x3c, SHARED_ENTRY = 0x54 };

static unsigned int rd16(const unsigned char *p)
{
    return (unsigned int)p[0] | (unsigned int)p[1] << 8;
}

static unsigned int rd32(const unsigned char *p)
{
    return (unsigned int)p[0] | (unsigned int)p[1] << 8 | (unsigned int)p[2] << 16 | (unsigned int)p[3] << 24;
}

static float rdf(const unsigned char *p)
{
    unsigned int u = rd32(p);
    float f;
    memcpy(&f, &u, sizeof f);
    return f;
}

static unsigned int premultiply(unsigned int rgb, unsigned int a)
{
    unsigned int r = rgb & 255, g = (rgb >> 8) & 255, b = (rgb >> 16) & 255;
    return UI_RGBA((r * a + 127) / 255, (g * a + 127) / 255, (b * a + 127) / 255, a);
}

/* ------------------------------------------------------------ .obn */

/* Selector -> textureFormat, colour 0 transparent
 * (Graphics_DrawDisplayNodeTextureRects.c:109-130). */
static const int GX_FORMAT[5] = {2, 3, 4, 1, 6};
static const int ZERO_CLEAR[5] = {1, 1, 1, 0, 0};

/* Texel bytes of one rectangle (:160-170). */
static unsigned int rect_bytes(int gx, const KitObnRect *r)
{
    unsigned int n = (unsigned int)r->w * (unsigned int)r->h;
    return gx == 2 ? n >> 2 : gx == 3 ? n >> 1 : n;
}

/* Palette size ffta2obn.entry_image assumes for a colour count of 0. */
static int default_colours(int gx)
{
    return gx == 1 ? 32 : gx == 2 ? 4 : gx == 3 ? 16 : gx == 4 ? 256 : 8;
}

/* Index and 8-bit alpha of texel K of a rectangle whose texels start at
 * byte TB of DATA (DS GX formats, GBATEK; low bits first; as
 * ffta2sprite.texel_rgba and port/ui/art.c). */
static void texel(const unsigned char *data, unsigned int tb, int gx, int zero, unsigned int k, int *index,
                  int *alpha)
{
    int i, a;
    switch (gx) {
    case 2: i = data[tb + (k >> 2)] >> ((k & 3) * 2) & 3, a = zero && i == 0 ? 0 : 255; break;
    case 3: i = data[tb + (k >> 1)] >> ((k & 1) * 4) & 15, a = zero && i == 0 ? 0 : 255; break;
    case 1: i = data[tb + k] & 31, a = (data[tb + k] >> 5) * 255 / 7; break;
    case 6: i = data[tb + k] & 7, a = (data[tb + k] >> 3) * 255 / 31; break;
    default: i = data[tb + k], a = zero && i == 0 ? 0 : 255; break;
    }
    *index = i, *alpha = a;
}

/* Colour I of entry E's palette as BGR555; 0x7c1f (magenta) past NCOL, 0
 * past the file (ffta2png.palette). */
static unsigned int entry_colour(const KitObn *o, const KitObnEntry *e, int i)
{
    int ncol = e->colours ? e->colours : default_colours(e->gx_format);
    if (i >= ncol)
        return 0x7c1f;
    unsigned long long at = (unsigned long long)o->palette_offset + (unsigned int)e->palette + 2u * (unsigned int)i;
    return at + 2 <= o->size ? rd16(o->data + at) : 0;
}

typedef struct {
    unsigned char *data;
    KitObnEntry *entries;
    KitObnRect *rects;
    unsigned int *pixels;
} ObnOwned;

void kit_obn_free(KitObn *obn)
{
    if (!obn)
        return;
    ObnOwned *w = obn->owned_;
    if (w) {
        free(w->data);
        free(w->entries);
        free(w->rects);
        free(w->pixels);
        free(w);
    }
    memset(obn, 0, sizeof *obn);
}

int kit_obn_parse(const unsigned char *data, unsigned int size, KitObn *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (!data || size < 0x10)
        return -1;
    unsigned long long to = rd16(data) * 16ull, ts = rd16(data + 2) * 16ull;
    unsigned long long po = rd16(data + 4) * 16ull, ps = rd16(data + 6) * 16ull;
    unsigned long long eo = rd32(data + 8), ec = rd32(data + 12);
    /* Header 0x10 bytes; blocks and the u16 entry table inside the file
     * (Graphics_QueueDisplayTextureUpload.c:7-8, Graphics_QueueDisplayPaletteUpload.c:7-8,
     * Graphics_GetDisplayResourceEntry.c:6-8). */
    if (to + ts > size || po + ps > size || ec > 0xffff || eo + 2 * ec > size)
        return -1;
    /* First pass: check every entry, count rectangles and pixels. */
    unsigned long long nrects = 0, npixels = 0;
    for (unsigned int i = 0; i < ec; i++) {
        unsigned long long a = eo + rd16(data + eo + 2 * i);
        if (a + 8 > size)
            return -1;
        int sel = data[a + 1], rc = (short)rd16(data + a + 6);
        if (sel > 4 || rc < 0 || a + 8 + 8ull * (unsigned int)rc > size)
            return -1;
        int gx = GX_FORMAT[sel];
        unsigned long long bytes = 0;
        int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
        for (int j = 0; j < rc; j++) {
            const unsigned char *r = data + a + 8 + 8 * j;
            KitObnRect q = {(short)rd16(r), (short)rd16(r + 2), (short)rd16(r + 4), (short)rd16(r + 6)};
            if (q.w <= 0 || q.h <= 0)
                return -1;
            bytes += rect_bytes(gx, &q);
            x0 = q.x < x0 ? q.x : x0, y0 = q.y < y0 ? q.y : y0;
            x1 = q.x + q.w > x1 ? q.x + q.w : x1, y1 = q.y + q.h > y1 ? q.y + q.h : y1;
        }
        /* Texels and colours inside their blocks (ffta2obn.parse_obn). */
        if (rd16(data + a + 4) * 16ull + bytes > ts || rd16(data + a + 2) * 16ull + 2ull * data[a] > ps)
            return -1;
        if (rc && ((unsigned long long)(x1 - x0) * (unsigned int)(y1 - y0) > (1u << 22)))
            return -1;
        nrects += (unsigned int)rc;
        if (rc)
            npixels += (unsigned long long)(x1 - x0) * (unsigned int)(y1 - y0);
    }
    ObnOwned *w = calloc(1, sizeof *w);
    if (!w)
        return -1;
    w->data = malloc(size);
    w->entries = calloc(ec ? ec : 1, sizeof *w->entries);
    w->rects = calloc(nrects ? nrects : 1, sizeof *w->rects);
    w->pixels = calloc(npixels ? npixels : 1, sizeof *w->pixels);
    out->owned_ = w;
    if (!w->data || !w->entries || !w->rects || !w->pixels) {
        kit_obn_free(out);
        return -1;
    }
    memcpy(w->data, data, size);
    out->data = w->data, out->size = size;
    out->texel_offset = (int)to, out->texel_size = (int)ts;
    out->palette_offset = (int)po, out->palette_size = (int)ps;
    out->count = (int)ec;
    out->entries = w->entries;
    KitObnRect *rp = w->rects;
    unsigned int *pp = w->pixels;
    for (unsigned int i = 0; i < ec; i++) {
        unsigned int a = (unsigned int)eo + rd16(data + eo + 2 * i);
        KitObnEntry *e = &w->entries[i];
        e->colours = data[a];
        e->selector = data[a + 1];
        e->gx_format = GX_FORMAT[e->selector];
        e->transparent0 = ZERO_CLEAR[e->selector];
        e->palette = (int)rd16(data + a + 2) * 16;
        e->texels = (int)rd16(data + a + 4) * 16;
        e->rect_count = (short)rd16(data + a + 6);
        e->rects = rp;
        int x0 = INT_MAX, y0 = INT_MAX, x1 = INT_MIN, y1 = INT_MIN;
        for (int j = 0; j < e->rect_count; j++) {
            const unsigned char *r = data + a + 8 + 8 * j;
            KitObnRect q = {(short)rd16(r), (short)rd16(r + 2), (short)rd16(r + 4), (short)rd16(r + 6)};
            rp[j] = q;
            e->texel_bytes += (int)rect_bytes(e->gx_format, &q);
            x0 = q.x < x0 ? q.x : x0, y0 = q.y < y0 ? q.y : y0;
            x1 = q.x + q.w > x1 ? q.x + q.w : x1, y1 = q.y + q.h > y1 ? q.y + q.h : y1;
        }
        rp += e->rect_count;
        if (!e->rect_count)
            continue;
        int iw = x1 - x0, ih = y1 - y0;
        e->x0 = x0, e->y0 = y0;
        e->image = (UiImage){iw, ih, pp};
        /* ffta2obn.entry_image: each rectangle's texels in turn, written at
         * its x, y over what an earlier one wrote. */
        unsigned int tb = (unsigned int)to + (unsigned int)e->texels;
        for (int j = 0; j < e->rect_count; j++) {
            const KitObnRect *q = &e->rects[j];
            for (unsigned int k = 0; k < (unsigned int)q->w * (unsigned int)q->h; k++) {
                int idx, al;
                texel(data, tb, e->gx_format, e->transparent0, k, &idx, &al);
                unsigned int c = entry_colour(out, e, idx);
                unsigned int rgb = c == 0x7c1f && idx >= (e->colours ? e->colours : default_colours(e->gx_format))
                                       ? UI_RGBA(255, 0, 255, 255)
                                       : ui_rgb555(c);
                int px = q->x - x0 + (int)(k % (unsigned int)q->w), py = q->y - y0 + (int)(k / (unsigned int)q->w);
                pp[(size_t)py * iw + px] = premultiply(rgb, (unsigned int)al);
            }
            tb += rect_bytes(e->gx_format, q);
        }
        pp += (size_t)iw * ih;
    }
    return 0;
}

const KitObnEntry *kit_obn_entry(const KitObn *obn, unsigned int index)
{
    return obn && index < (unsigned int)obn->count ? &obn->entries[index] : NULL;
}

/* ------------------------------------------------------------ .ebn */

typedef struct {
    unsigned char *data;
    KitEbnRecord *records;
    KitEbnNode *nodes;
} EbnOwned;

void kit_ebn_free(KitEbn *ebn)
{
    if (!ebn)
        return;
    EbnOwned *w = ebn->owned_;
    if (w) {
        free(w->data);
        free(w->records);
        free(w->nodes);
        free(w);
    }
    memset(ebn, 0, sizeof *ebn);
}

static int finite_in(float f, float limit)
{
    return f == f && f <= limit && f >= -limit;
}

/* No cycle along LINK (offset into the record) from any record. */
static int chains_ok(const KitEbnRecord *r, int n, int keyframe)
{
    unsigned char *state = calloc((size_t)n, 1);
    if (!state)
        return 0;
    int ok = 1;
    for (int s = 0; s < n && ok; s++) {
        int i = s;
        while (i != NONE16 && state[i] == 0) {
            state[i] = 1;
            i = keyframe ? r[i].next_keyframe : r[i].next_variant;
        }
        if (i != NONE16 && state[i] == 1)
            ok = 0;
        for (i = s; i != NONE16 && state[i] == 1; i = keyframe ? r[i].next_keyframe : r[i].next_variant)
            state[i] = 2;
    }
    free(state);
    return ok;
}

/* Graphics_BuildDisplayInstanceTree.c:46-101 from record I under PARENT. */
static int build(KitEbn *e, KitEbnNode *nodes, unsigned char *seen, int i, int parent, int depth)
{
    int prev = -1, first = -1;
    if (depth > KIT_DISPLAY_MAX_NODES)
        return -2;
    while (i != NONE16) {
        if (seen[i] || e->node_count >= KIT_DISPLAY_MAX_NODES)
            return -2;
        seen[i] = 1;
        int me = e->node_count++;
        nodes[me] = (KitEbnNode){i, parent, -1, -1, 0, 0.0f, 0};
        if (first < 0)
            first = me;
        if (prev >= 0)
            nodes[prev].next_sibling = me;
        if (e->records[i].child != NONE16) {
            int c = build(e, nodes, seen, e->records[i].child, me, depth + 1);
            if (c < 0)
                return -2;
            nodes[me].first_child = c;
        }
        prev = me;
        i = e->records[i].sibling;
    }
    return first;
}

int kit_ebn_parse(const unsigned char *data, unsigned int size, const KitObn *obn, KitEbn *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (!data || size < 8)
        return -1;
    unsigned int arr = rd16(data + 2) * 16;  /* Graphics_GetDisplayResourceNodeArray.c:4 */
    if (arr < 8 || arr > size)
        return -1;
    unsigned int n = (size - arr) / REC;
    float duration = rdf(data + 4);
    if (n == 0 || n >= NONE16 || !finite_in(duration, 1e5f) || duration < 0.0f)
        return -1;
    EbnOwned *w = calloc(1, sizeof *w);
    if (!w)
        return -1;
    out->owned_ = w;
    w->data = malloc(size);
    w->records = calloc(n, sizeof *w->records);
    w->nodes = calloc(KIT_DISPLAY_MAX_NODES, sizeof *w->nodes);
    unsigned char *seen = calloc(n, 1);
    if (!w->data || !w->records || !w->nodes || !seen) {
        free(seen);
        kit_ebn_free(out);
        return -1;
    }
    memcpy(w->data, data, size);
    out->data = w->data, out->size = size, out->duration = duration;
    out->record_count = (int)n, out->records = w->records, out->nodes = w->nodes;
    for (unsigned int k = 0; k < sizeof out->name - 1 && 8 + k < arr && data[8 + k]; k++)
        out->name[k] = (char)data[8 + k];
    int ok = 1;
    for (unsigned int i = 0; i < n && ok; i++) {
        const unsigned char *p = data + arr + REC * i;
        KitEbnRecord *r = &w->records[i];
        r->flags = rd32(p);
        r->scale_x = rdf(p + 4), r->scale_y = rdf(p + 8);
        r->tx = (short)rd16(p + 0xc), r->ty = (short)rd16(p + 0xe), r->tz = (short)rd16(p + 0x10);
        r->pre_x = (short)rd16(p + 0x12), r->pre_y = (short)rd16(p + 0x14);
        r->variant = (short)rd16(p + 0x16), r->align_width = (short)rd16(p + 0x18);
        r->rotation = rdf(p + 0x1c);
        r->entry = rd32(p + 0x20);
        r->vertex_colour = (unsigned short)rd16(p + 0x24), r->effect_colour = (unsigned short)rd16(p + 0x26);
        r->time = rdf(p + 0x28);
        r->child = (unsigned short)rd16(p + 0x2c), r->sibling = (unsigned short)rd16(p + 0x30);
        r->next_keyframe = (unsigned short)rd16(p + 0x34), r->next_variant = (unsigned short)rd16(p + 0x38);
        /* Values the fx conversions below can hold (4096 * v in s32). */
        ok = finite_in(r->scale_x, 1e5f) && finite_in(r->scale_y, 1e5f) && finite_in(r->rotation, 1e5f) &&
             finite_in(r->time, 1e7f);
        unsigned short links[4] = {r->child, r->sibling, r->next_keyframe, r->next_variant};
        for (int k = 0; k < 4; k++)
            if (links[k] != NONE16 && links[k] >= n)
                ok = 0;
    }
    if (ok)
        ok = chains_ok(w->records, (int)n, 1) && chains_ok(w->records, (int)n, 0);
    if (ok)
        ok = build(out, w->nodes, seen, 0, -1, 0) == 0;
    free(seen);
    if (!ok) {
        kit_ebn_free(out);
        return -1;
    }
    for (int k = 0; k < out->node_count; k++) {
        KitEbnNode *nd = &w->nodes[k];
        const KitEbnRecord *root = &w->records[nd->id];
        int colours = 0;
        for (int i = nd->id; i != NONE16; i = w->records[i].next_keyframe) {
            nd->keyframes++;
            if (w->records[i].time > nd->last_time)
                nd->last_time = w->records[i].time;
            /* Graphics_BuildDisplayInstanceTree.c:50-71 */
            for (int v = i; v != NONE16; v = w->records[v].next_variant)
                if (!(root->flags & KIT_EBN_HIDDEN) && KIT_EBN_MODE(w->records[v].flags) != 0) {
                    const KitObnEntry *e = kit_obn_entry(obn, w->records[v].entry);
                    if (e && e->colours > colours)
                        colours = e->colours;
                }
        }
        nd->palette_colours = colours;
    }
    return 0;
}

const KitEbnRecord *kit_ebn_keyframe(const KitEbn *ebn, int node, int k, int variant)
{
    if (!ebn || node < 0 || node >= ebn->node_count || k < 0)
        return NULL;
    int i = ebn->nodes[node].id;
    for (; i != NONE16 && k > 0; k--)
        i = ebn->records[i].next_keyframe;
    if (i == NONE16)
        return NULL;
    for (int v = i; v != NONE16; v = ebn->records[v].next_variant)
        if (ebn->records[v].variant == variant)
            return &ebn->records[v];
    return &ebn->records[i];
}

/* ------------------------------------------------------------ caches */

typedef struct ObnCache {
    struct ObnCache *next;
    char *path;
    KitObn obn;
} ObnCache;

typedef struct EbnCache {
    struct EbnCache *next;
    char *path;
    KitEbn ebn;
} EbnCache;

static ObnCache *obn_cache;
static EbnCache *ebn_cache;

int kit_obn_open(const char *path, const KitObn **out)
{
    if (!out)
        return -1;
    *out = NULL;
    if (!path)
        return -1;
    for (ObnCache *c = obn_cache; c; c = c->next)
        if (!strcmp(c->path, path)) {
            *out = &c->obn;
            return 0;
        }
    unsigned int size = 0;
    unsigned char *data = romfs_read(path, &size);
    if (!data)
        return -1;
    ObnCache *c = calloc(1, sizeof *c);
    char *p = malloc(strlen(path) + 1);
    if (!c || !p || kit_obn_parse(data, size, &c->obn) != 0) {
        free(data), free(c), free(p);
        return -1;
    }
    free(data);
    strcpy(p, path);
    c->path = p, c->next = obn_cache, obn_cache = c;
    *out = &c->obn;
    return 0;
}

int kit_ebn_open(const char *path, const KitObn *obn, const KitEbn **out)
{
    if (!out)
        return -1;
    *out = NULL;
    if (!path)
        return -1;
    for (EbnCache *c = ebn_cache; c; c = c->next)
        if (!strcmp(c->path, path)) {
            *out = &c->ebn;
            return 0;
        }
    unsigned int size = 0;
    unsigned char *data = romfs_read(path, &size);
    if (!data)
        return -1;
    EbnCache *c = calloc(1, sizeof *c);
    char *p = malloc(strlen(path) + 1);
    if (!c || !p || kit_ebn_parse(data, size, obn, &c->ebn) != 0) {
        free(data), free(c), free(p);
        return -1;
    }
    free(data);
    strcpy(p, path);
    c->path = p, c->next = ebn_cache, ebn_cache = c;
    *out = &c->ebn;
    return 0;
}

/* ------------------------------------------------------------ evaluation */

/* FX(e) (Graphics_TraverseAnimatedDisplayNodes.c:94): two float roundings.
 * A value s32 cannot hold saturates (only the clamped factor sees one). */
static int fx(float e)
{
    float m = 4096.0f * e;
    float v;
    if (e > 0.0f)
        v = 0.5f + m;
    else
        v = m - 0.5f;
    if (v != v)
        return 0;
    if (v >= 2147483520.0f)
        return INT_MAX;
    if (v <= -2147483648.0f)
        return INT_MIN;
    return (int)v;
}

/* :96-100 */
static int fxm(int a, int b)
{
    return (int)(((long long)a * b + 0x800) >> 12);
}

/* FX_Div (FX_DivAsync.c: 64/32 divide of a << 32; FX_GetDivResult.c:
 * (v + 0x80000) >> 20). */
static int fx_div(int a, int b)
{
    long long v = (long long)a * 4294967296LL / b;
    return (int)((v + 0x80000) >> 20);
}

/* MTX_Concat43.c: A x B. */
static void concat(const int *a, const int *b, int *out)
{
    int r[12];
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            r[3 * i + j] = (int)(((long long)a[3 * i] * b[j] + (long long)a[3 * i + 1] * b[3 + j] +
                                  (long long)a[3 * i + 2] * b[6 + j]) >> 12);
    for (int j = 0; j < 3; j++)
        r[9 + j] = (int)(b[9 + j] + (((long long)a[9] * b[j] + (long long)a[10] * b[3 + j] +
                                       (long long)a[11] * b[6 + j]) >> 12));
    memcpy(out, r, sizeof r);
}

static void identity(int *m)
{
    static const int id[12] = {0x1000, 0, 0, 0, 0x1000, 0, 0, 0, 0x1000, 0, 0, 0};
    memcpy(m, id, sizeof id);
}

static const KitEbnRecord *rec(const KitEbn *e, unsigned int i)
{
    return i == NONE16 ? NULL : &e->records[i];   /* Graphics_GetDisplayResourceNode.c:5-6 */
}

static int channel(unsigned int c, int shift)
{
    return (int)(c >> shift & 31) * 4096;
}

/* One node at TIME (Graphics_TraverseAnimatedDisplayNodes.c:148-311). */
static void eval_one(const KitDisplay *d, int ni, const int *parent, int inherited, float time, int variant,
                     KitDisplayState *s)
{
    const KitEbn *e = d->ebn;
    const KitDisplayNode *dn = &d->node[ni];
    const KitEbnRecord *root = &e->records[e->nodes[ni].id];
    float t = time;
    memset(s, 0, sizeof *s);
    s->id = e->nodes[ni].id;
    if (root->flags & KIT_EBN_WRAP_FILE) {                               /* :151-157 */
        if (t > e->duration)
            t = (float)fmod((double)time, (double)e->duration);
    }
    if (root->flags & KIT_EBN_WRAP_LAST) {                               /* :158-182 */
        float mx = 0.0f;
        for (const KitEbnRecord *k = root; k; k = rec(e, k->next_keyframe))
            for (const KitEbnRecord *v = k;; v = rec(e, v->next_variant)) {
                if (!v || v->variant == variant) {
                    if (!(mx >= k->time))
                        mx = k->time;
                    break;
                }
            }
        if (0.0f == mx)
            t = 0.0f;
        else if (t > mx)
            t = (float)fmod((double)t, (double)mx);
    }
    const KitEbnRecord *cur = root, *start = NULL, *var;
    for (;;) {                                                           /* :183-197 */
        for (var = cur;; var = rec(e, var->next_variant)) {
            if (!var) {
                var = cur;
                break;
            }
            if (var->variant == variant)
                break;
        }
        if (var->time < t && cur->next_keyframe != NONE16) {
            start = var;
            cur = rec(e, cur->next_keyframe);
            continue;
        }
        if (var->time == t || !start)
            start = var;
        break;
    }
    int rot = fx(start->rotation);                                       /* :198-216 */
    int tx = start->tx * 4096, ty = start->ty * 4096, tz = start->tz * 4096;
    int px = start->pre_x * 4096, py = start->pre_y * 4096;
    int sx = fx(start->scale_x), sy = fx(start->scale_y);
    int vr = channel(start->vertex_colour, 0), vg = channel(start->vertex_colour, 5);
    int vb = channel(start->vertex_colour, 10);
    int alpha = KIT_EBN_ALPHA(start->flags) * inherited / 31 * 4096;
    int mode = KIT_EBN_MODE(start->flags);
    int strength = (mode == 0 ? 0 : KIT_EBN_STRENGTH(start->flags)) * 4096;
    int er = channel(start->effect_colour, 0), eg = channel(start->effect_colour, 5);
    int eb = channel(start->effect_colour, 10);
    s->start = (int)(start - e->records);
    s->end = -1;
    s->factor = -1;
    if (var != start) {                                                  /* :217-276 */
        float dt = var->time - start->time;
        int f;
        if (0.0f != dt) {
            float num = t - start->time;
            f = fx(num / dt);
        } else {
            f = 0x1000;
        }
        if (f > 0x1000)
            f = 0x1000;
        if (f < 0)
            f = 0;
        int nrot = fx(var->rotation);
        int nalpha = KIT_EBN_ALPHA(var->flags) * inherited / 31;
        int nmode = KIT_EBN_MODE(var->flags);
        int nstrength = nmode == 0 ? 0 : KIT_EBN_STRENGTH(var->flags);
        tx += fxm(var->tx * 4096 - tx, f);
        ty += fxm(var->ty * 4096 - ty, f);
        tz += fxm(var->tz * 4096 - tz, f);
        px += fxm(var->pre_x * 4096 - px, f);
        py += fxm(var->pre_y * 4096 - py, f);
        sx += fxm(fx(var->scale_x) - sx, f);
        sy += fxm(fx(var->scale_y) - sy, f);
        vr += fxm(channel(var->vertex_colour, 0) - vr, f);
        vg += fxm(channel(var->vertex_colour, 5) - vg, f);
        vb += fxm(channel(var->vertex_colour, 10) - vb, f);
        er += fxm(channel(var->effect_colour, 0) - er, f);
        eg += fxm(channel(var->effect_colour, 5) - eg, f);
        eb += fxm(channel(var->effect_colour, 10) - eb, f);
        alpha += fxm(nalpha * 4096 - alpha, f);
        strength += fxm(nstrength * 4096 - strength, f);
        if (nrot - rot > 0xb4000)                                        /* :269-274 */
            rot += 0x168000;
        if (nrot - rot < -0xb4000)
            rot -= 0x168000;
        rot += fxm(nrot - rot, f);
        if (rot < 0)
            rot += 0x168000;
        if (rot > 0x168000)
            rot -= 0x168000;
        if (nmode != mode)
            mode = 0;
        s->end = (int)(var - e->records);
        s->factor = f;
    }
    px += dn->pre_x * 4096;                                              /* :277-280 */
    py += dn->pre_y * 4096;
    tx += dn->tx * 4096;
    ty += dn->ty * 4096;
    int tm[12], pm[12], sm[12], rm[12], m[12];                           /* :281-294 */
    identity(tm);
    tm[9] = tx >> 12, tm[10] = ty >> 12, tm[11] = tz >> 12;
    identity(pm);
    pm[9] = px >> 12, pm[10] = py >> 12;
    identity(sm);
    sm[0] = sx, sm[4] = sy;
    int deg = rot >> 12;
    int angle = (int)(int32_t)((uint32_t)deg * 0xffffu) / 360;
    int sn = kit_sin((unsigned short)angle), cs = kit_cos((unsigned short)angle);
    identity(rm);
    rm[0] = cs, rm[1] = sn, rm[3] = -sn, rm[4] = cs;                     /* MTX_RotZ43_.s */
    int na = dn->alpha * 4096;                                           /* :295-300 */
    if ((dn->control & 1) == 0)
        na = 0;
    if (dn->control & 2)
        na >>= 1;
    alpha = fx_div(fxm(na, alpha), 0x1f000);
    concat(sm, pm, m);                                                   /* :301-304 */
    concat(m, rm, m);
    concat(m, tm, m);
    concat(m, parent, m);
    unsigned int entry = start->entry + dn->entry_offset;               /* :305 */
    s->entry = entry < (unsigned int)d->obn->count ? (int)entry : -1;
    s->tx = tx, s->ty = ty, s->tz = tz, s->pre_x = px, s->pre_y = py;
    s->scale_x = sx, s->scale_y = sy, s->rotation = rot;
    s->vertex_colour = (unsigned int)((vr >> 12) | (vg >> 12) << 5 | (vb >> 12) << 10) & 0xffff;
    s->alpha = alpha >> 12;
    s->mode = mode;
    s->strength = strength;
    s->effect_r = er, s->effect_g = eg, s->effect_b = eb;
    memcpy(s->m, m, sizeof m);
    int buffer = e->nodes[ni].palette_colours > 0;
    s->recomputed = buffer && mode != 0 && s->entry >= 0;              /* :313 */
    s->buffer_palette = buffer && KIT_EBN_MODE(start->flags) != 0;     /* Graphics_DrawDisplayNodeTextureRects.c:142 */
    s->drawn = s->alpha > 1 && !(root->flags & KIT_EBN_HIDDEN) && s->entry >= 0;  /* ibid. :106-108 */
}

static void walk(const KitDisplay *d, int ni, const int *parent, int inherited, float time, int variant,
                 KitDisplayState *out)
{
    for (; ni >= 0; ni = d->ebn->nodes[ni].next_sibling) {             /* :147, :384 */
        eval_one(d, ni, parent, inherited, time, variant, &out[ni]);
        if (d->ebn->nodes[ni].first_child >= 0)                          /* :381-383 */
            walk(d, d->ebn->nodes[ni].first_child, out[ni].m, out[ni].alpha & 0xff, time, variant, out);
    }
}

static int display_ok(const KitDisplay *d)
{
    return d && d->ebn && d->obn && d->node_count == d->ebn->node_count && d->node_count > 0 &&
           d->node_count <= KIT_DISPLAY_MAX_NODES;
}

int kit_display_eval(const KitDisplay *d, float time, int variant, KitDisplayState *out, int max)
{
    if (!display_ok(d) || !out || max < d->node_count)
        return -1;
    int parent[12];
    identity(parent);
    walk(d, 0, parent, 0x1f, time, variant, out);   /* Graphics_TraverseDisplayInstance.c:12 */
    return d->node_count;
}

static int gray_level(unsigned int c)
{
    /* Color_GetWeightedGrayLevel.c with Color_Bgr555ToFx32.c */
    int r = channel(c, 0), g = channel(c, 5), b = channel(c, 10);
    int w = fxm(b, 0x1d5) + (fxm(r, 0x4c8) + fxm(g, 0x963));
    unsigned int lvl = (unsigned int)((w & -0x1000) + (w < 0x800 ? 0 : 0x1000));
    lvl = (lvl << 4) >> 16;
    return lvl > 0x1f ? 0x1f : (int)lvl;
}

int kit_display_palette(const KitDisplay *d, const KitDisplayState *s, unsigned short *out, int max)
{
    if (!display_ok(d) || !s || !out || !s->recomputed || s->entry < 0)
        return 0;
    const KitObnEntry *e = &d->obn->entries[s->entry];
    const unsigned char *src = d->obn->data + d->obn->palette_offset + e->palette;   /* :317 */
    int n = e->colours < max ? e->colours : max;
    int er = s->effect_r, eg = s->effect_g, eb = s->effect_b, st = s->strength;
    for (int i = 0; i < n; i++) {                                        /* :321-370 */
        unsigned int c = rd16(src + 2 * i);
        int r = (int)(c & 31), g = (int)(c >> 5 & 31), b = (int)(c >> 10 & 31);
        switch (s->mode) {
        case 1:
            r += (fxm(er, st) >> 12) / 31;
            g += (fxm(eg, st) >> 12) / 31;
            b += (fxm(eb, st) >> 12) / 31;
            break;
        case 2:
            r -= (fxm(er, st) >> 12) / 31;
            g -= (fxm(eg, st) >> 12) / 31;
            b -= (fxm(eb, st) >> 12) / 31;
            break;
        case 3:
            r = r * (fxm(er, st) >> 12) / 31;
            g = g * (fxm(eg, st) >> 12) / 31;
            b = b * (fxm(eb, st) >> 12) / 31;
            break;
        case 4: {
            int gl = gray_level((unsigned int)((er >> 12) | (eg >> 12) << 5 | (eb >> 12) << 10));
            r += (int)((long long)st * (gl * (er >> 12) / 31 - r) / 31);
            g += (int)((long long)st * (gl * (eg >> 12) / 31 - g) / 31);
            b += (int)((long long)st * (gl * (eb >> 12) / 31 - b) / 31);
            break;
        }
        }
        r = r < 0 ? 0 : r > 31 ? 31 : r;
        g = g < 0 ? 0 : g > 31 ? 31 : g;
        b = b < 0 ? 0 : b > 31 ? 31 : b;
        out[i] = (unsigned short)(r | g << 5 | b << 10);
    }
    return n;
}

/* ------------------------------------------------------------ clock */

static const float STEP = 0.016666668f;   /* UiWindow_HandleResourceRequestDisplayMessage.c:97 */

/* Seconds the clock functions take: past this the float step stops
 * advancing the clock (its half ulp passes 1/60 near 2^19 s). */
#define MAX_SECONDS 1e5f

float kit_display_clock(float duration, int tick, const float *loop)
{
    float t = 0.0f;
    if (!finite_in(duration, MAX_SECONDS) || duration < 0.0f)
        return 0.0f;
    if (loop && (!finite_in(loop[0], MAX_SECONDS) || !finite_in(loop[1], MAX_SECONDS)))
        return 0.0f;
    float end = loop ? (loop[1] == -1.0f ? duration : loop[1]) : 0.0f;   /* :99 */
    float after = duration + STEP;
    int reset = -1;
    for (int i = 0; i < tick; i++) {
        t = t + STEP;
        int back = 0;
        if (loop && t >= end) {                                          /* :100 */
            t = loop[0];
            back = 1;
        }
        if (t >= duration)                                               /* :102 */
            t = duration;
        if (t == duration && (!loop || !(after >= end)))
            break;   /* it stays at the duration */
        if (back) {
            /* The clock repeats from here: skip whole periods. */
            if (reset >= 0 && i - reset > 0)
                i += (tick - 1 - i) / (i - reset) * (i - reset);
            reset = i;
        }
    }
    return t;
}

int kit_display_ticks(float duration)
{
    if (!finite_in(duration, MAX_SECONDS) || duration < 0.0f)
        return 0;
    float t = 0.0f;
    int n = 0;
    while (!(t >= duration)) {                                           /* :82 */
        t = t + STEP;
        n++;
    }
    return n;
}

/* ------------------------------------------------------------ drawing */

static unsigned int ch8(unsigned int c, int shift)
{
    return (c >> shift) & 255;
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
        unsigned int v = ch8(src, shift) + (ch8(dst, shift) * inv + 127) / 255;
        out |= (v > 255 ? 255 : v) << shift;
    }
    return out;
}

/* Texture x vertex colour, one 5-bit channel each: the DS's modulation
 * ((a + 1) * (b + 1) - 1) / 64 on 6-bit values (GBATEK; external), the
 * 5-bit values doubled as port/ui/canvas.c's compose_rgb6 does, the 6-bit
 * result widened to 8 bits as ui_rgb555. With a white vertex colour this
 * is ui_rgb555's channel. */
static unsigned int modulate(unsigned int c5, unsigned int v5)
{
    unsigned int r6 = ((2 * c5 + 1) * (2 * v5 + 1) - 1) >> 6;
    return r6 << 2 | r6 >> 4;
}

/* RECT of entry E (texels from byte TB) through matrix M with its origin at
 * OX, OY: each pixel whose centre maps inside the rectangle takes the
 * texel under it (Graphics_DrawDisplayNodeTextureRects.c:173-197: texture
 * coordinates 0..w, 0..h on the corners). */
static void quad(Canvas *c, UiRect clip, double ox, double oy, const int *m, const KitObn *o, const KitObnEntry *e,
                 const KitObnRect *r, unsigned int tb, const unsigned short *pal, int npal, unsigned int vcol,
                 int alpha)
{
    double a = m[0], b = m[1], cc = m[3], dd = m[4];
    double det = a * dd - b * cc;
    if (fabs(det) < 1.0)
        return;
    double xs[4], ys[4];
    int lx[4] = {r->x, r->x, r->x + r->w, r->x + r->w}, ly[4] = {r->y, r->y + r->h, r->y + r->h, r->y};
    double x0 = 1e18, x1 = -1e18, y0 = 1e18, y1 = -1e18;
    for (int k = 0; k < 4; k++) {
        xs[k] = ox + (lx[k] * a + ly[k] * cc) / 4096.0;
        ys[k] = oy + (lx[k] * b + ly[k] * dd) / 4096.0;
        x0 = fmin(x0, xs[k]), x1 = fmax(x1, xs[k]), y0 = fmin(y0, ys[k]), y1 = fmax(y1, ys[k]);
    }
    double cx0 = fmax(floor(x0), clip.x), cx1 = fmin(ceil(x1), clip.x + clip.w);
    double cy0 = fmax(floor(y0), clip.y), cy1 = fmin(ceil(y1), clip.y + clip.h);
    if (cx0 >= cx1 || cy0 >= cy1)
        return;
    unsigned int vr = vcol & 31, vg = vcol >> 5 & 31, vb = vcol >> 10 & 31;
    for (int py = (int)cy0; py < (int)cy1; py++)
        for (int px = (int)cx0; px < (int)cx1; px++) {
            double dx = px + 0.5 - ox, dy = py + 0.5 - oy;
            double u = 4096.0 * (dx * dd - dy * cc) / det - r->x;
            double v = 4096.0 * (dy * a - dx * b) / det - r->y;
            if (!(u >= 0.0 && v >= 0.0 && u < r->w && v < r->h))
                continue;
            unsigned int k = (unsigned int)floor(v) * (unsigned int)r->w + (unsigned int)floor(u);
            int idx, ta;
            texel(o->data, tb, e->gx_format, e->transparent0, k, &idx, &ta);
            if (ta == 0)
                continue;
            unsigned int col = idx < npal ? pal[idx] : 0x7c1f;
            unsigned int al = ((unsigned int)ta * (unsigned int)alpha + 15) / 31;
            unsigned int rgb = UI_RGBA(modulate(col & 31, vr), modulate(col >> 5 & 31, vg),
                                       modulate(col >> 10 & 31, vb), 255);
            c->px[py][px] = over(c->px[py][px], premultiply(rgb, al));
        }
}

static void draw_node(Canvas *c, UiRect clip, int x, int y, const KitDisplay *d, int ni, const KitDisplayState *s,
                      const KitDisplayState *stale, const KitDisplayDraw *opt)
{
    const KitObn *o = d->obn;
    const KitObnEntry *e = &o->entries[s->entry];
    unsigned short pal[256];
    int npal = e->colours ? e->colours : default_colours(e->gx_format);
    if (npal > 256)
        npal = 256;
    for (int i = 0; i < npal; i++)
        pal[i] = (unsigned short)entry_colour(o, e, i);
    if (s->buffer_palette) {
        /* The node's buffer: recomputed this frame, else what an earlier
         * frame left there (STALE), else (never written) the entry's own
         * colours: what that VRAM held is not established. */
        unsigned short buf[256];
        int n = 0;
        if (s->recomputed)
            n = kit_display_palette(d, s, buf, 256);
        else if (stale)
            n = kit_display_palette(d, stale, buf, 256);
        for (int i = 0; i < n && i < npal; i++)
            pal[i] = buf[i];
    }
    unsigned int tb = (unsigned int)o->texel_offset + (unsigned int)e->texels;   /* :150 */
    int src = d->node[ni].texels == KIT_TEXELS_SOURCE ? opt->source_entry
              : d->node[ni].texels == KIT_TEXELS_SHARED ? SHARED_ENTRY : -1;
    if (src >= 0 && src < o->count)
        tb = (unsigned int)o->texel_offset + (unsigned int)o->entries[src].texels;   /* :147-149 */
    if ((unsigned long long)tb + (unsigned int)e->texel_bytes > (unsigned long long)o->texel_offset + o->texel_size)
        return;
    for (int j = 0; j < e->rect_count; j++) {                            /* :156-201 */
        quad(c, clip, x + (double)s->m[9], y + (double)s->m[10], s->m, o, e, &e->rects[j], tb, pal, npal,
             s->vertex_colour, s->alpha);
        tb += rect_bytes(e->gx_format, &e->rects[j]);
    }
}

void kit_display_draw(Canvas *c, UiRect clip, int x, int y, const KitDisplay *d, int tick, const KitDisplayDraw *opt)
{
    if (!c || !display_ok(d))
        return;
    KitDisplayDraw o = opt ? *opt : kit_display_draw_default();
    clip = ui_rect_intersect(clip, (UiRect){0, 0, UI_W, UI_H});
    if (clip.w <= 0 || clip.h <= 0)
        return;
    if (tick < 0)
        tick = 0;
    static KitDisplayState st[KIT_DISPLAY_MAX_NODES], back[KIT_DISPLAY_MAX_NODES];
    float t = kit_display_clock(d->ebn->duration, tick, o.loop);
    int n = kit_display_eval(d, t, o.variant, st, KIT_DISPLAY_MAX_NODES);
    for (int i = 0; i < n; i++) {
        if (!st[i].drawn)
            continue;
        const KitDisplayState *stale = NULL;
        if (st[i].buffer_palette && !st[i].recomputed) {
            /* The last earlier update that recomputed it, playing from 0. */
            int last = tick, limit = kit_display_ticks(d->ebn->duration) + 1;
            if (!o.loop && last > limit)   /* the clock stands still at the duration */
                last = limit;
            for (int k = last - 1; k >= 0 && !stale; k--) {
                kit_display_eval(d, kit_display_clock(d->ebn->duration, k, o.loop), o.variant, back,
                                 KIT_DISPLAY_MAX_NODES);
                if (back[i].recomputed)
                    stale = &back[i];
            }
        }
        draw_node(c, clip, x, y, d, i, &st[i], stale, &o);
    }
}

/* ------------------------------------------------------------ instances */

int kit_display_make(const KitEbn *ebn, const KitObn *obn, KitDisplay *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (!ebn || !obn || ebn->node_count <= 0 || ebn->node_count > KIT_DISPLAY_MAX_NODES)
        return -1;
    out->ebn = ebn, out->obn = obn, out->info = -1, out->node_count = ebn->node_count;
    for (int i = 0; i < out->node_count; i++)
        out->node[i] = (KitDisplayNode){0x1f, 1, 0, 0, 0, 0, 0, KIT_TEXELS_OWN};   /* BuildDisplayInstanceTree.c:73, :85-86 */
    return 0;
}

int kit_display_find(const KitDisplay *d, int id)
{
    if (!display_ok(d))
        return -1;
    for (int i = 0; i < d->node_count; i++)   /* build order is Graphics_FindDisplayTreeNode.c's search order */
        if (d->ebn->nodes[i].id == id)
            return i;
    return -1;
}

/* ------------------------------------------------------------ the table */

/* The pairings (docs/formats/ebn-obn.md "Loaders"); ticks are
 * kit_display_ticks of each file's duration, the same in every language
 * (port/tests/kit_display_test.c checks both against the ROM). */
static const KitDisplayInfo TABLE[] = {
    {"Title_Quest", "battle/bt_title/%s/Title_Quest.ebn", "battle/bt_title/%s/Title_Quest.obn",
     "quest title banner (its text is drawn by text bindings, not here)",
     "UiWindow_BuildEntryTitleSequence.c:26-27", 360, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    {"Battle_Start_1", "battle/bt_title/%s/Battle_Start_1.ebn", "battle/bt_title/%s/Battle_Start_1.obn",
     "battle start banner",
     "UiWindow_BuildBattleStartBannerSequence.c:32-33", 91, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    {"Battle_Start_2", "battle/bt_title/%s/Battle_Start_2.ebn", "battle/bt_title/%s/Battle_Start_1.obn",
     "battle start text banner",
     "UiWindow_BuildBattleStartTextSequence.c:41-42", 85, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    {"Battle_Start_3", "battle/bt_title/%s/Battle_Start_3.ebn", "battle/bt_title/%s/Battle_Start_2.obn",
     "timed battle start banner",
     "UiWindow_BuildTimedBattleStartSequence.c:40-41", 241, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    {"GameOver", "battle/bt_title/%s/GameOver.ebn", "battle/bt_title/%s/GameOver.obn",
     "game over banner",
     "UiWindow_BuildGameOverSequence.c:46-47", 721, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    {"Law_Ihan", "battle/low/laweff/%s/Law_Ihan.ebn", "battle/low/laweff/%s/Law_Ihan.obn",
     "law violation banner",
     "BattleVisual_RunUnitPresentationSequence.c:72-75", 211, -1, {-1, -1, -1}, {-1, -1}, 1, 128, 96},
    /* BattleVisual_CreateNumericDisplayInstance.c:15-19: bt_num when the
     * queue entry's kind byte is 1 (BattleVisual_ProcessIndicatorQueues.c:37),
     * else bt_num_dmg; both with bt_num.obn (name 5). */
    {"bt_num", "battle/st_num/%s/bt_num.ebn", "battle/st_num/%s/bt_num.obn",
     "battle number, indicator kind byte 1",
     "BattleVisual_CreateNumericDisplayInstance.c:18-19", 36, 4, {-1, -1, -1}, {-1, -1}, 0, 0, 0},
    {"bt_num_dmg", "battle/st_num/%s/bt_num_dmg.ebn", "battle/st_num/%s/bt_num.obn",
     "battle number, other indicator kinds",
     "BattleVisual_CreateNumericDisplayInstance.c:18-19", 36, 4, {-1, -1, -1}, {-1, -1}, 0, 0, 0},
    /* BattleVisual_CreatePositionedResourceDisplay.c:50-67: texel sources. */
    {"ST_bad", "battle/st_num/%s/ST_bad.ebn", "battle/st_num/%s/ST_00.obn",
     "status word, first kind list",
     "BattleVisual_CreatePositionedResourceDisplay.c:26-39", 55, -1, {8, 12, -1}, {4, -1}, 0, 0, 0},
    {"ST_good", "battle/st_num/%s/ST_good.ebn", "battle/st_num/%s/ST_00.obn",
     "status word, second kind list",
     "BattleVisual_CreatePositionedResourceDisplay.c:26-39", 55, -1, {8, 12, -1}, {4, -1}, 0, 0, 0},
    {"Efe_Moji", "battle/st_num/%s/Efe_Moji.ebn", "battle/st_num/%s/ST_00.obn",
     "effect word, kinds 0-12 except 2",
     "BattleVisual_CreatePositionedResourceDisplay.c:21-23, :39", 49, -1, {2, -1, -1}, {-1, -1}, 0, 0, 0},
    {"Efe_Moji_2", "battle/st_num/%s/Efe_Moji_2.ebn", "battle/st_num/%s/ST_00.obn",
     "effect word, kind 2",
     "BattleVisual_CreatePositionedResourceDisplay.c:21-23, :39", 49, -1, {2, -1, -1}, {-1, -1}, 0, 0, 0},
};
static const int TABLE_COUNT = (int)(sizeof TABLE / sizeof TABLE[0]);

int kit_display_set_number_at(KitDisplay *d, int id, int value, int pad_flags)
{
    int ni = kit_display_find(d, id);
    if (ni < 0)
        return -1;
    char text[0x20];
    /* abs, then "%d" (gGraphicsDisplayInstanceNumberFormatStorage): abs of
     * INT_MIN stays negative, its '-' giving offset -3. */
    snprintf(text, sizeof text, "%d", value == INT_MIN ? value : abs(value));
    int digits = (int)strlen(text), shown = 0;
    for (int i = 0; ni >= 0; ni = d->ebn->nodes[ni].next_sibling, i++) {   /* :26-46 */
        KitDisplayNode *n = &d->node[ni];
        n->control &= (unsigned char)~3;
        if (i < digits) {
            n->entry_offset = (unsigned short)(text[digits - i - 1] - '0');
            shown++;
            n->control |= 1;
        } else {
            n->entry_offset = 0;
            if (pad_flags & 2) {
                shown++;
                n->control |= 3;
            } else if (pad_flags & 1) {
                shown++;
                n->control |= 1;
            }
        }
    }
    return shown;
}

int kit_display_number_offset(int hidden)
{
    /* (-(r << 3)) >> 1: exact, r << 3 is even; in long long, clamped, as
     * HIDDEN may be any int */
    long long v = (-(hidden * 8LL)) / 2;
    return v < -2147483647LL - 1 ? -2147483647 - 1 : v > 2147483647LL ? 2147483647 : (int)v;
}

int kit_display_set_number(KitDisplay *d, int value, int pad_flags)
{
    if (!display_ok(d) || d->info < 0 || d->info >= TABLE_COUNT || TABLE[d->info].number_node < 0)
        return -1;
    return kit_display_set_number_at(d, TABLE[d->info].number_node, value, pad_flags);
}

int kit_display_number(KitDisplay *d, int value)
{
    int shown = kit_display_set_number(d, value, 0);   /* BattleVisual_CreateNumericDisplayInstance.c:24 */
    if (shown < 0)
        return -1;
    int ni = kit_display_find(d, TABLE[d->info].number_node), total = 0;
    for (int i = ni; i >= 0; i = d->ebn->nodes[i].next_sibling)   /* Graphics_CountDisplayNodeSiblings.c */
        total++;
    int parent = d->ebn->nodes[ni].parent;
    if (parent >= 0)
        d->node[parent].tx = (short)kit_display_number_offset(total - shown);   /* :26-28 */
    return shown;
}

int kit_display_count(void)
{
    return TABLE_COUNT;
}

const KitDisplayInfo *kit_display_info(int index)
{
    return index >= 0 && index < TABLE_COUNT ? &TABLE[index] : NULL;
}

int kit_display_index(const char *name)
{
    for (int i = 0; name && i < TABLE_COUNT; i++)
        if (!strcmp(TABLE[i].name, name))
            return i;
    return -1;
}

int kit_display_open(int index, const char *lang, KitDisplay *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    static const char *const LANGS[] = {"us", "de", "es", "fr"};   /* Language_GetResourceCode.c:12-22 */
    int ok = 0;
    for (int i = 0; lang && i < 4; i++)
        ok |= !strcmp(lang, LANGS[i]);
    const KitDisplayInfo *info = kit_display_info(index);
    if (!ok || !info)
        return -1;
    char ep[96], op[96];
    snprintf(ep, sizeof ep, info->ebn_format, lang);
    snprintf(op, sizeof op, info->obn_format, lang);
    const KitObn *obn;
    const KitEbn *ebn;
    if (kit_obn_open(op, &obn) != 0 || kit_ebn_open(ep, obn, &ebn) != 0 || kit_display_make(ebn, obn, out) != 0) {
        memset(out, 0, sizeof *out);
        return -1;
    }
    out->info = index;
    for (int k = 0; k < 3 && info->source_nodes[k] >= 0; k++) {
        int ni = kit_display_find(out, info->source_nodes[k]);
        if (ni >= 0)
            out->node[ni].texels = KIT_TEXELS_SOURCE;
    }
    for (int k = 0; k < 2 && info->shared_nodes[k] >= 0; k++) {
        int ni = kit_display_find(out, info->shared_nodes[k]);
        if (ni >= 0)
            out->node[ni].texels = KIT_TEXELS_SHARED;
    }
    return 0;
}

int kit_display_open_name(const char *name, const char *lang, KitDisplay *out)
{
    int i = kit_display_index(name);
    if (i < 0) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_display_open(i, lang, out);
}

int kit_display_indicator(int kind, int *index, int *source_entry)
{
    if (index)
        *index = -1;
    if (source_entry)
        *source_entry = -1;
    int id, name;
    if (kind < 0)
        return -1;
    if (kind < 13) {                                  /* BattleVisual_CreatePositionedResourceDisplay.c:21-23 */
        id = kind + 71;
        name = kind == 2 ? 11 : 10;                   /* name 7 Efe_Moji_2, else name 4 Efe_Moji */
    } else {
        id = kind - 13;                               /* :25-35 */
        static const unsigned char BAD[] = {0,  1,  2,  3,  9,  10, 11, 12, 13, 17, 21, 23, 24, 27, 28,
                                            29, 30, 31, 32, 33, 35, 37, 39, 41, 43, 45, 46, 48, 70};
        static const unsigned char GOOD[] = {4,  5,  6,  7,  8,  14, 15, 16, 18, 19, 20, 22, 25, 26, 34,
                                             36, 38, 40, 42, 44, 47, 49, 50, 51, 52, 53, 54, 55, 56, 57,
                                             58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 71, 72};
        name = -1;
        for (unsigned int k = 0; k < sizeof BAD; k++)
            if (BAD[k] == id)
                name = 8;                              /* name 2 ST_bad */
        for (unsigned int k = 0; k < sizeof GOOD; k++)
            if (GOOD[k] == id)
                name = 9;                              /* name 3 ST_good */
        if (name < 0)
            return -1;
    }
    if (index)
        *index = name;
    if (source_entry)
        *source_entry = id;
    return 0;
}
