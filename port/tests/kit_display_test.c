/* port/kit/kit_display.c against tools/native/kit_display_oracle.py, plus
 * the quad rasteriser on synthetic files, set_number, bad arguments and
 * truncated files, and a preview sheet.
 *
 *     kit_display_test ORACLE.txt ROM OUTDIR
 *
 * Links only kit_display.c, kit.c, kit_draw.c, kit_anim.c and port/ui's
 * romfs.c, canvas.c and font.c (port/tests/kit_display_test.sh). */
#include <limits.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#include <CommonCrypto/CommonDigest.h>

static void sha1_hex(const unsigned char *data, unsigned int size, char *out)
{
    unsigned char md[CC_SHA1_DIGEST_LENGTH];
    CC_SHA1(data, size, md);
    for (int i = 0; i < CC_SHA1_DIGEST_LENGTH; i++)
        sprintf(out + 2 * i, "%02x", md[i]);
}
#pragma clang diagnostic pop

#include "kit.h"
#include "kit_display.h"
#include "romfs.h"

/* kit.c calls these (after loading the font; from kit_set_language). Their
 * files (kit_text.c, art.c, dsl.c, text.c) are not in this test's link
 * list, which is kit_display.c's own dependencies, and nothing here draws
 * text, art or layouts or changes the language: empty stand-ins. */
void kit_text_install_inline_graphics(void) {}
int art_set_language(int index);
int dsl_set_language(int index);
int text_set_language(int index);
int art_set_language(int index) { return index < 0; }
int dsl_set_language(int index) { return index < 0; }
int text_set_language(int index) { return index < 0; }

static int failures, checks;

#define CHECK(cond, ...)                                  \
    do {                                                  \
        checks++;                                         \
        if (!(cond)) {                                    \
            if (failures++ < 40) {                        \
                fprintf(stderr, "FAIL %s:%d: ", __FILE__, __LINE__); \
                fprintf(stderr, __VA_ARGS__);             \
                fputc('\n', stderr);                      \
            }                                             \
        }                                                 \
    } while (0)

static unsigned int fbits(float f)
{
    unsigned int u;
    memcpy(&u, &f, sizeof u);
    return u;
}

static float bitsf(unsigned int u)
{
    float f;
    memcpy(&f, &u, sizeof f);
    return f;
}

static void image_sha1(const UiImage *img, char *out)
{
    size_t n = (size_t)img->w * img->h;
    unsigned char *b = malloc(n * 4 + 1);
    for (size_t i = 0; i < n; i++) {
        unsigned int p = img->px[i];
        b[4 * i] = p & 255, b[4 * i + 1] = p >> 8 & 255, b[4 * i + 2] = p >> 16 & 255, b[4 * i + 3] = p >> 24;
    }
    sha1_hex(b, (unsigned int)(n * 4), out);
    free(b);
}

/* ------------------------------------------------------------ oracle */

typedef struct {
    char ebn[96], obn[96];
} Pair;

static Pair pairs[64];
static int npairs;

static const char *pair_obn(const char *ebn)
{
    for (int i = 0; i < npairs; i++)
        if (!strcmp(pairs[i].ebn, ebn))
            return pairs[i].obn;
    return NULL;
}

/* The display made from EBN PATH and its paired .obn. */
static int display_for(const char *path, KitDisplay *d)
{
    const char *op = pair_obn(path);
    const KitObn *obn;
    const KitEbn *ebn;
    if (!op || kit_obn_open(op, &obn) != 0 || kit_ebn_open(path, obn, &ebn) != 0)
        return -1;
    return kit_display_make(ebn, obn, d);
}

static int split(char *line, char **f, int max)
{
    int n = 0;
    for (char *t = strtok(line, " \n"); t && n < max; t = strtok(NULL, " \n"))
        f[n++] = t;
    return n;
}

static void check_oracle(const char *path)
{
    FILE *fp = fopen(path, "r");
    if (!fp) {
        CHECK(0, "cannot open %s", path);
        return;
    }
    static char line[8192];
    static KitDisplay d;
    static KitDisplayState st[KIT_DISPLAY_MAX_NODES];
    char key[160] = "";
    int counts[10] = {0}, pal_lines = 0, recomputed = 0, table_pairs = 0;
    while (fgets(line, sizeof line, fp)) {
        char *f[64];
        int n = split(line, f, 64);
        if (n == 0)
            continue;
        if (!strcmp(f[0], "file") && n == 4) {
            unsigned int size = 0;
            unsigned char *data = romfs_read(f[1], &size);
            char hex[41] = "";
            if (data)
                sha1_hex(data, size, hex);
            CHECK(data && size == strtoul(f[2], NULL, 10) && !strcmp(hex, f[3]), "file %s", f[1]);
            free(data);
            counts[0]++;
        } else if (!strcmp(f[0], "pair") && n == 3) {
            if (npairs < 64) {
                snprintf(pairs[npairs].ebn, sizeof pairs[npairs].ebn, "%s", f[1]);
                snprintf(pairs[npairs].obn, sizeof pairs[npairs].obn, "%s", f[2]);
                npairs++;
            }
            /* The table pairs this .ebn with the .obn its loader names. */
            const char *lang = strstr(f[1], "/us/") ? "us" : strstr(f[1], "/de/") ? "de"
                               : strstr(f[1], "/es/") ? "es" : "fr";
            int hit = 0;
            for (int i = 0; i < kit_display_count(); i++) {
                char e[96], o[96];
                snprintf(e, sizeof e, kit_display_info(i)->ebn_format, lang);
                snprintf(o, sizeof o, kit_display_info(i)->obn_format, lang);
                if (!strcmp(e, f[1]))
                    hit = !strcmp(o, f[2]) ? 1 : -1;
            }
            CHECK(hit == 1, "table pairing of %s (want %s)", f[1], f[2]);
            table_pairs += hit == 1;
        } else if (!strcmp(f[0], "obn") && n == 7) {
            const KitObn *o;
            int ok = kit_obn_open(f[1], &o) == 0;
            CHECK(ok && o->count == atoi(f[2]) && o->texel_offset == atoi(f[3]) && o->texel_size == atoi(f[4]) &&
                      o->palette_offset == atoi(f[5]) && o->palette_size == atoi(f[6]),
                  "obn %s", f[1]);
            counts[1]++;
        } else if (!strcmp(f[0], "ent") && n == 13) {
            const KitObn *o;
            const KitObnEntry *e = kit_obn_open(f[1], &o) == 0 ? kit_obn_entry(o, (unsigned int)atoi(f[2])) : NULL;
            char hex[41] = "";
            if (e && e->image.px)
                image_sha1(&e->image, hex);
            else if (e)
                sha1_hex((const unsigned char *)"", 0, hex);
            CHECK(e && e->selector == atoi(f[3]) && e->colours == atoi(f[4]) && e->palette == atoi(f[5]) &&
                      e->texels == atoi(f[6]) && e->rect_count == atoi(f[7]) && e->x0 == atoi(f[8]) &&
                      e->y0 == atoi(f[9]) && e->image.w == atoi(f[10]) && e->image.h == atoi(f[11]) &&
                      !strcmp(hex, f[12]),
                  "ent %s %s", f[1], f[2]);
            counts[2]++;
        } else if (!strcmp(f[0], "ebn") && n == 6) {
            const KitObn *o;
            const KitEbn *e;
            const char *op = pair_obn(f[1]);
            int ok = op && kit_obn_open(op, &o) == 0 && kit_ebn_open(f[1], o, &e) == 0;
            CHECK(ok && e->record_count == atoi(f[2]) && fbits(e->duration) == strtoul(f[3], NULL, 16) &&
                      e->node_count == atoi(f[4]) && kit_display_ticks(e->duration) == atoi(f[5]),
                  "ebn %s", f[1]);
            /* The table's tick column. */
            for (int i = 0; i < kit_display_count(); i++) {
                const char *name = strrchr(f[1], '/') + 1;
                size_t len = strlen(kit_display_info(i)->name);
                if (!strncmp(name, kit_display_info(i)->name, len) && !strcmp(name + len, ".ebn"))
                    CHECK(kit_display_info(i)->ticks == atoi(f[5]), "table ticks %s", name);
            }
            counts[3]++;
        } else if (!strcmp(f[0], "clock") && n == 4) {
            const KitObn *o;
            const KitEbn *e;
            const char *op = pair_obn(f[1]);
            int ok = op && kit_obn_open(op, &o) == 0 && kit_ebn_open(f[1], o, &e) == 0;
            CHECK(ok && fbits(kit_display_clock(e->duration, atoi(f[2]), NULL)) == strtoul(f[3], NULL, 16),
                  "clock %s %s", f[1], f[2]);
            counts[4]++;
        } else if (!strcmp(f[0], "node") && n == 8) {
            const KitObn *o;
            const KitEbn *e;
            const char *op = pair_obn(f[1]);
            int ok = op && kit_obn_open(op, &o) == 0 && kit_ebn_open(f[1], o, &e) == 0;
            int k = atoi(f[2]);
            ok = ok && k >= 0 && k < e->node_count;
            const KitEbnNode *nd = ok ? &e->nodes[k] : NULL;
            CHECK(ok && nd->id == atoi(f[3]) && (nd->parent < 0 ? -1 : e->nodes[nd->parent].id) == atoi(f[4]) &&
                      nd->keyframes == atoi(f[5]) && fbits(nd->last_time) == strtoul(f[6], NULL, 16) &&
                      (int)(e->records[nd->id].flags >> 23 & 3) == atoi(f[7]),
                  "node %s %s", f[1], f[2]);
            /* Keyframe accessor: K-th record on the chain, variant 0. */
            if (ok) {
                int count = 0;
                while (kit_ebn_keyframe(e, k, count, 0))
                    count++;
                CHECK(count == nd->keyframes, "keyframes via accessor %s %d", f[1], k);
            }
            counts[5]++;
        } else if (!strcmp(f[0], "eval") && n == 5 + 19 + 12) {
            char k2[160];
            snprintf(k2, sizeof k2, "%s %s %s", f[1], f[2], f[3]);
            if (strcmp(k2, key)) {
                snprintf(key, sizeof key, "%s", k2);
                int ok = display_for(f[1], &d) == 0 &&
                         kit_display_eval(&d, bitsf((unsigned int)strtoul(f[3], NULL, 16)), atoi(f[2]), st,
                                          KIT_DISPLAY_MAX_NODES) == d.node_count;
                CHECK(ok, "eval %s", k2);
                if (!ok)
                    continue;
            }
            int ni = kit_display_find(&d, atoi(f[4]));
            if (ni < 0) {
                CHECK(0, "eval node %s %s", key, f[4]);
                continue;
            }
            const KitDisplayState *s = &st[ni];
            int got[31] = {s->start, s->end, s->factor, s->entry, s->tx, s->ty, s->tz, s->pre_x, s->pre_y,
                           s->scale_x, s->scale_y, s->rotation, (int)s->vertex_colour, s->alpha, s->mode,
                           s->strength, s->effect_r, s->effect_g, s->effect_b};
            memcpy(got + 19, s->m, sizeof s->m);
            int bad = -1;
            for (int i = 0; i < 31 && bad < 0; i++)
                if (got[i] != atoi(f[5 + i]))
                    bad = i;
            CHECK(bad < 0, "eval %s node %s field %d: %d, want %s", key, f[4], bad, bad >= 0 ? got[bad] : 0,
                  bad >= 0 ? f[5 + bad] : "");
            recomputed += s->recomputed;
            counts[6]++;
        } else if (!strcmp(f[0], "pal") && n == 6) {
            char k2[160];
            snprintf(k2, sizeof k2, "%s %s %s", f[1], f[2], f[3]);
            int ni = !strcmp(k2, key) ? kit_display_find(&d, atoi(f[4])) : -1;
            unsigned short pal[256];
            int np = ni >= 0 ? kit_display_palette(&d, &st[ni], pal, 256) : 0;
            char text[256 * 5 + 1] = "";
            for (int i = 0; i < np; i++)
                snprintf(text + strlen(text), sizeof text - strlen(text), i ? ",%04x" : "%04x", pal[i]);
            CHECK(np > 0 && !strcmp(text, f[5]), "pal %s node %s", key, f[4]);
            pal_lines++;
        }
    }
    fclose(fp);
    CHECK(recomputed == pal_lines, "recomputed nodes %d, oracle palettes %d", recomputed, pal_lines);
    CHECK(table_pairs == 24 && counts[0] == 38 && counts[3] == 24, "oracle coverage: %d pairs, %d files, %d ebn",
          table_pairs, counts[0], counts[3]);
    printf("oracle: %d files, %d obn, %d entries, %d ebn, %d clocks, %d nodes, %d evaluations, %d palettes\n",
           counts[0], counts[1], counts[2], counts[3], counts[4], counts[5], counts[6], pal_lines);
}

/* ------------------------------------------------------------ synthetic files */

static void put16(unsigned char *p, unsigned int v)
{
    p[0] = v & 255, p[1] = v >> 8 & 255;
}

static void put32(unsigned char *p, unsigned int v)
{
    put16(p, v & 0xffff), put16(p + 2, v >> 16);
}

static void putf(unsigned char *p, float f)
{
    put32(p, fbits(f));
}

/* An A3I5 image W x H (one rectangle at RX, RY), texel k = index k % 31 + 1,
 * alpha 7; colour i = i (red) | (31 - i) << 10 (blue). */
static unsigned int synth_obn(unsigned char *b, int w, int h, int rx, int ry)
{
    unsigned int tex = (unsigned int)(w * h + 15) & ~15u;
    memset(b, 0, 0x10 + tex + 0x40 + 0x20);
    put16(b, 1), put16(b + 2, tex / 16), put16(b + 4, 1 + tex / 16), put16(b + 6, 4);
    unsigned int table = 0x10 + tex + 0x40;
    put32(b + 8, table), put32(b + 12, 1);
    for (int k = 0; k < w * h; k++)
        b[0x10 + k] = (unsigned char)(7 << 5 | (k % 31 + 1));
    for (int i = 0; i < 32; i++)
        put16(b + 0x10 + tex + 2 * i, (unsigned int)(i | (31 - i) << 10));
    put16(b + table, 4);
    unsigned char *e = b + table + 4;
    e[0] = 32, e[1] = 3, put16(e + 2, 0), put16(e + 4, 0), put16(e + 6, 1);
    put16(e + 8, (unsigned int)rx), put16(e + 10, (unsigned int)ry), put16(e + 12, (unsigned int)w),
        put16(e + 14, (unsigned int)h);
    return table + 4 + 16;
}

/* Root (hidden, no entry) with one child drawing entry 0. */
static unsigned int synth_ebn(unsigned char *b, float rot, float sx, float sy, int px, int py, int tx, int ty,
                              unsigned int extra_flags)
{
    memset(b, 0, 0x20 + 2 * 0x3c);
    put16(b, 2), put16(b + 2, 2), putf(b + 4, 1.0f);
    unsigned char *r0 = b + 0x20, *r1 = b + 0x20 + 0x3c;
    put32(r0, 0x04003e00), putf(r0 + 4, 1), putf(r0 + 8, 1), put32(r0 + 0x20, 0xffffffffu), put16(r0 + 0x24, 0x7fff);
    put16(r0 + 0x2c, 1), put16(r0 + 0x30, 0xffff), put16(r0 + 0x34, 0xffff), put16(r0 + 0x38, 0xffff);
    put32(r1, 0x00003e00 | extra_flags), putf(r1 + 4, sx), putf(r1 + 8, sy);
    put16(r1 + 0xc, (unsigned int)tx), put16(r1 + 0xe, (unsigned int)ty);
    put16(r1 + 0x12, (unsigned int)px), put16(r1 + 0x14, (unsigned int)py);
    putf(r1 + 0x1c, rot), put32(r1 + 0x20, 0), put16(r1 + 0x24, 0x7fff);
    put16(r1 + 0x2c, 0xffff), put16(r1 + 0x30, 0xffff), put16(r1 + 0x34, 0xffff), put16(r1 + 0x38, 0xffff);
    return 0x20 + 2 * 0x3c;
}

static Canvas canvas_a, canvas_b;

/* Pixel (X, Y) of A against texel (U, V) of IMG. */
static int same(int x, int y, const UiImage *img, int u, int v)
{
    return canvas_a.px[y][x] == img->px[(size_t)v * img->w + u];
}

static void check_synthetic(void)
{
    static unsigned char ob[4096], eb[512];
    const int W = 6, H = 3;
    unsigned int osize = synth_obn(ob, W, H, 0, 0);
    KitObn obn;
    CHECK(kit_obn_parse(ob, osize, &obn) == 0 && obn.count == 1, "synthetic obn");
    const UiImage *img = &obn.entries[0].image;
    struct {
        float rot, sx, sy;
        int px, py;
    } cases[] = {{0, 1, 1, 0, 0}, {90, 1, 1, 0, 0}, {180, 1, 1, 0, 0}, {270, 1, 1, 0, 0}, {0, 2, 1, 0, 0},
                 {0, 1, 3, 0, 0}, {90, 1, 1, 5, 2}};
    for (unsigned int c = 0; c < sizeof cases / sizeof cases[0]; c++) {
        unsigned int esize = synth_ebn(eb, cases[c].rot, cases[c].sx, cases[c].sy, cases[c].px, cases[c].py, 0, 0, 0);
        KitEbn ebn;
        KitDisplay d;
        int ok = kit_ebn_parse(eb, esize, &obn, &ebn) == 0 && kit_display_make(&ebn, &obn, &d) == 0;
        CHECK(ok, "synthetic ebn %u", c);
        if (!ok)
            continue;
        canvas_clear(&canvas_a, 0);
        const int ox = 100, oy = 80;
        kit_display_draw(&canvas_a, KIT_ALL, ox, oy, &d, 0, NULL);
        int drawn = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                drawn += canvas_a.px[y][x] != 0;
        int sx = (int)cases[c].sx, sy = (int)cases[c].sy, px = cases[c].px, py = cases[c].py, good = 1;
        for (int v = 0; v < H; v++)
            for (int u = 0; u < W; u++)
                for (int j = 0; j < sy; j++)
                    for (int i = 0; i < sx; i++) {
                        /* Row vectors through scale, pre-translation, then
                         * RotZ (x' = x cos - y sin, y' = x sin + y cos). */
                        int lx = u * sx + i + px, ly = v * sy + j + py, X, Y;
                        if (cases[c].rot == 0)
                            X = ox + lx, Y = oy + ly;
                        else if (cases[c].rot == 90)
                            X = ox - 1 - ly, Y = oy + lx;
                        else if (cases[c].rot == 180)
                            X = ox - 1 - lx, Y = oy - 1 - ly;
                        else
                            X = ox + ly, Y = oy - 1 - lx;
                        good &= same(X, Y, img, u, v);
                    }
        CHECK(good && drawn == W * H * sx * sy, "synthetic rot %g scale %g,%g pre %d,%d: %d pixels", cases[c].rot,
              cases[c].sx, cases[c].sy, px, py, drawn);
        kit_ebn_free(&ebn);
    }
    /* Vertex colour and alpha: half alpha keyframe (16) and red vertex. */
    {
        unsigned int esize = synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        put32(eb + 0x20 + 0x3c, 0x00002000);   /* alpha 16 */
        put16(eb + 0x20 + 0x3c + 0x24, 0x001f); /* vertex colour red */
        KitEbn ebn;
        KitDisplay d;
        int ok = kit_ebn_parse(eb, esize, &obn, &ebn) == 0 && kit_display_make(&ebn, &obn, &d) == 0;
        KitDisplayState st[2];
        ok = ok && kit_display_eval(&d, 0.0f, 0, st, 2) == 2;
        /* 16 * 31 / 31 = 16, then node alpha 31: FX_Div(31 * 16 << 12, 31 << 12) = 16. */
        CHECK(ok && st[1].alpha == 16 && st[1].vertex_colour == 0x1f && st[1].drawn, "alpha/vertex state");
        canvas_clear(&canvas_a, 0);
        kit_display_draw(&canvas_a, KIT_ALL, 10, 10, &d, 0, NULL);
        unsigned int p = canvas_a.px[10][10];
        /* Blue and green modulated to 0 by the red vertex colour; alpha
         * 255 * 16 / 31. */
        CHECK(ok && (p >> 8 & 255) == 0 && (p >> 16 & 255) == 0 && (p >> 24) == (255 * 16 + 15) / 31,
              "vertex colour and alpha pixel %08x", p);
        /* Half alpha control bit (a padded 0): node alpha 31 >> 1 = 15. */
        d.node[1].control = 3;
        ok = ok && kit_display_eval(&d, 0.0f, 0, st, 2) == 2;
        /* (31 << 12) >> 1 is 15.5 in fx12: 15.5 * 16 / 31 = 8 (FX_Div). */
        CHECK(ok && st[1].alpha == 8, "half alpha: %d", st[1].alpha);
        d.node[1].control = 0;
        ok = ok && kit_display_eval(&d, 0.0f, 0, st, 2) == 2;
        CHECK(ok && st[1].alpha == 0 && !st[1].drawn, "hidden node");
        kit_ebn_free(&ebn);
    }
    /* Palette effects in the draw and in kit_display_palette. Mode 1 at
     * strength 31 with a white effect colour adds 31 to every channel. */
    {
        unsigned int esize = synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        put32(eb + 0x20 + 0x3c, 0x00003e00 | 1 << 5 | 31);   /* alpha 31, mode 1, strength 31 */
        put16(eb + 0x20 + 0x3c + 0x26, 0x7fff);
        KitEbn ebn;
        KitDisplay d;
        KitDisplayState st[2];
        int ok = kit_ebn_parse(eb, esize, &obn, &ebn) == 0 && kit_display_make(&ebn, &obn, &d) == 0 &&
                 kit_display_eval(&d, 0.0f, 0, st, 2) == 2;
        CHECK(ok && st[1].recomputed && st[1].buffer_palette && ebn.nodes[1].palette_colours == 32, "mode 1 state");
        canvas_clear(&canvas_a, 0);
        kit_display_draw(&canvas_a, KIT_ALL, 10, 10, &d, 0, NULL);
        unsigned int p = canvas_a.px[10][10];
        /* Texel alpha 7 (255), colour (31, 31, 31): ui_rgb555's white. */
        CHECK(ok && p == ui_rgb555(0x7fff), "mode 1 pixel %08x", p);
        /* Modes 2-4 as written (:338-360), saturating inputs. */
        struct {
            int mode, effect, want_r, want_b;
        } m[] = {{2, 0x7fff, 0, 0}, {3, 0x7fff, 31, 31}, {3, 0, 0, 0}, {4, 0x7fff, 31, 31}, {4, 0, 0, 0}};
        for (unsigned int k = 0; ok && k < sizeof m / sizeof m[0]; k++) {
            KitDisplayState s = st[1];
            unsigned short pal[32];
            s.mode = m[k].mode;
            s.strength = 31 * 4096;
            s.effect_r = (m[k].effect & 31) * 4096, s.effect_g = (m[k].effect >> 5 & 31) * 4096;
            s.effect_b = (m[k].effect >> 10 & 31) * 4096;
            int n = kit_display_palette(&d, &s, pal, 32);
            /* Colour 5 of the synthetic palette is red 5, blue 26. */
            CHECK(n == 32 && (pal[5] & 31) == m[k].want_r && (pal[5] >> 10 & 31) == m[k].want_b,
                  "mode %d effect %04x: %04x", m[k].mode, m[k].effect, pal[5]);
        }
        if (ok)
            kit_ebn_free(&ebn);
    }

    /* Clip: nothing outside it. */
    {
        unsigned int esize = synth_ebn(eb, 0, 4, 4, 0, 0, 0, 0, 0);
        KitEbn ebn;
        KitDisplay d;
        if (kit_ebn_parse(eb, esize, &obn, &ebn) == 0 && kit_display_make(&ebn, &obn, &d) == 0) {
            canvas_clear(&canvas_a, 0);
            UiRect clip = {12, 11, 5, 4};
            kit_display_draw(&canvas_a, clip, 10, 10, &d, 0, NULL);
            int outside = 0, inside = 0;
            for (int y = 0; y < UI_H; y++)
                for (int x = 0; x < UI_W; x++) {
                    int in = x >= clip.x && x < clip.x + clip.w && y >= clip.y && y < clip.y + clip.h;
                    if (canvas_a.px[y][x])
                        in ? inside++ : outside++;
                }
            CHECK(outside == 0 && inside == clip.w * clip.h, "clip: %d inside, %d outside", inside, outside);
            /* Far off the canvas and huge: no crash, nothing drawn. */
            canvas_clear(&canvas_a, 0);
            kit_display_draw(&canvas_a, KIT_ALL, -100000, 100000, &d, 0, NULL);
            kit_ebn_free(&ebn);
        }
    }
    /* Truncated and corrupt files. */
    {
        unsigned int esize = synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        KitEbn ebn;
        KitObn o2;
        int bad = 0;
        for (unsigned int n = 0; n < osize; n++)
            bad += kit_obn_parse(ob, n, &o2) == 0;
        for (unsigned int n = 0; n < esize; n++)
            bad += kit_ebn_parse(eb, n, &obn, &ebn) == 0;
        CHECK(bad == 0, "%d truncated synthetic files parsed", bad);
        put16(eb + 0x20 + 0x34, 0);   /* record 0's next keyframe is itself */
        CHECK(kit_ebn_parse(eb, esize, &obn, &ebn) != 0 && !ebn.records, "keyframe loop accepted");
        synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        put16(eb + 0x20 + 0x3c + 0x30, 0);   /* record 1's sibling is record 0: a tree cycle */
        CHECK(kit_ebn_parse(eb, esize, &obn, &ebn) != 0, "tree cycle accepted");
        synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        put32(eb + 0x20 + 0x3c + 0x28, 0x7fc00000);   /* NaN time */
        CHECK(kit_ebn_parse(eb, esize, &obn, &ebn) != 0, "NaN time accepted");
        synth_ebn(eb, 0, 1, 1, 0, 0, 0, 0, 0);
        put16(eb + 0x20 + 0x3c + 0x2c, 7);   /* child past the records */
        CHECK(kit_ebn_parse(eb, esize, &obn, &ebn) != 0, "link out of range accepted");
        unsigned char ob2[4096];
        memcpy(ob2, ob, osize);
        put16(ob2 + 0x10 + ((W * H + 15) & ~15) + 0x40 + 4 + 12, 0x7fff);   /* rectangle width past the texels */
        CHECK(kit_obn_parse(ob2, osize, &o2) != 0 && !o2.entries, "oversized rectangle accepted");
        memcpy(ob2, ob, osize);
        ob2[0x10 + ((W * H + 15) & ~15) + 0x40 + 4 + 1] = 9;   /* selector */
        CHECK(kit_obn_parse(ob2, osize, &o2) != 0, "selector 9 accepted");
    }
    kit_obn_free(&obn);
}

/* ------------------------------------------------------------ ROM checks */

static void check_rom(void)
{
    static KitDisplay d;
    KitDisplayState st[KIT_DISPLAY_MAX_NODES];
    /* Bad arguments. */
    CHECK(kit_display_open(0, "xx", &d) != 0 && !d.ebn, "language xx");
    CHECK(kit_display_open(-1, "us", &d) != 0 && kit_display_open(kit_display_count(), "us", &d) != 0, "index");
    CHECK(kit_display_open(0, NULL, &d) != 0 && kit_display_open(0, "us", NULL) != 0, "NULLs");
    CHECK(kit_display_open_name("nope", "us", &d) != 0 && !d.ebn, "name");
    CHECK(kit_display_eval(NULL, 0, 0, st, 8) == -1 && kit_display_set_number(NULL, 1, 0) == -1, "NULL display");
    const KitObn *o = (const KitObn *)1;
    CHECK(kit_obn_open("battle/st_num/us/none.obn", &o) != 0 && o == NULL, "missing file");
    kit_display_draw(NULL, KIT_ALL, 0, 0, &d, 0, NULL);
    kit_display_draw(&canvas_a, KIT_ALL, 0, 0, NULL, 0, NULL);
    CHECK(kit_display_info(-1) == NULL && kit_display_info(kit_display_count()) == NULL, "info range");
    /* The game's fixed origin is data only: banners (128, 96), indicators none. */
    for (int i = 0; i < kit_display_count(); i++) {
        const KitDisplayInfo *in = kit_display_info(i);
        int banner = i < kit_display_index("bt_num");
        CHECK(in->has_origin == banner && (!banner || (in->origin_x == 128 && in->origin_y == 96)), "origin %s",
              in->name);
    }

    /* Every display opens in every language. */
    static const char *const langs[] = {"us", "de", "es", "fr"};
    int opened = 0;
    for (int i = 0; i < kit_display_count(); i++)
        for (int l = 0; l < 4; l++) {
            int ok = kit_display_open(i, langs[l], &d) == 0;
            CHECK(ok && d.info == i, "open %s %s", kit_display_info(i)->name, langs[l]);
            if (ok)
                CHECK(kit_display_ticks(d.ebn->duration) == kit_display_info(i)->ticks, "ticks %s %s",
                      kit_display_info(i)->name, langs[l]);
            opened += ok;
        }
    printf("opened %d displays (%d names x 4 languages)\n", opened, kit_display_count());

    /* Truncated ROM files never parse (every record and entry is used). */
    {
        const char *files[] = {"battle/st_num/us/bt_num.ebn", "battle/st_num/us/bt_num.obn",
                               "battle/low/laweff/us/Law_Ihan.ebn", "battle/bt_title/us/GameOver.obn"};
        int bad = 0;
        for (int k = 0; k < 4; k++) {
            unsigned int size = 0;
            unsigned char *data = romfs_read(files[k], &size);
            if (!data) {
                CHECK(0, "read %s", files[k]);
                continue;
            }
            for (unsigned int n = 0; n < size; n += (k & 1) ? 7 : 1) {
                KitObn ob;
                KitEbn eb;
                bad += (k & 1) ? kit_obn_parse(data, n, &ob) == 0 : kit_ebn_parse(data, n, NULL, &eb) == 0;
            }
            free(data);
        }
        CHECK(bad == 0, "%d truncated ROM files parsed", bad);
    }

    /* set_number (Graphics_SetDisplayInstanceNumber.c:16-47). */
    CHECK(kit_display_open_name("bt_num_dmg", "us", &d) == 0, "open bt_num_dmg");
    int n4 = kit_display_find(&d, 4), n18 = kit_display_find(&d, 18), n32 = kit_display_find(&d, 32);
    CHECK(n4 >= 0 && d.ebn->nodes[n4].next_sibling == n18 && d.ebn->nodes[n18].next_sibling == n32 &&
              d.ebn->nodes[n32].next_sibling < 0,
          "digit nodes 4, 18, 32");
    struct {
        int value, pad, shown, off[3], ctl[3];
    } nums[] = {
        {0, 0, 1, {0, 0, 0}, {1, 0, 0}},       {7, 0, 1, {7, 0, 0}, {1, 0, 0}},
        {42, 0, 2, {2, 4, 0}, {1, 1, 0}},      {999, 0, 3, {9, 9, 9}, {1, 1, 1}},
        {1234, 0, 3, {4, 3, 2}, {1, 1, 1}},    {-56, 0, 2, {6, 5, 0}, {1, 1, 0}},
        {5, 2, 3, {5, 0, 0}, {1, 3, 3}},       {5, 1, 3, {5, 0, 0}, {1, 1, 1}},
        {5, 3, 3, {5, 0, 0}, {1, 3, 3}},       {INT_MIN, 0, 3, {8, 4, 6}, {1, 1, 1}},
    };
    for (unsigned int k = 0; k < sizeof nums / sizeof nums[0]; k++) {
        int shown = kit_display_set_number(&d, nums[k].value, nums[k].pad);
        int ni[3] = {n4, n18, n32}, good = shown == nums[k].shown;
        for (int j = 0; j < 3; j++)
            good &= d.node[ni[j]].entry_offset == nums[k].off[j] && d.node[ni[j]].control == nums[k].ctl[j];
        CHECK(good, "set_number %d pad %d: shown %d", nums[k].value, nums[k].pad, shown);
    }
    /* The digit picks the entry: bt_num.obn entry = digit (keyframe entry 0). */
    kit_display_set_number(&d, 305, 0);
    CHECK(kit_display_eval(&d, 0.5f, 0, st, KIT_DISPLAY_MAX_NODES) > 0 && st[n4].entry == 5 && st[n18].entry == 0 &&
              st[n32].entry == 3,
          "digit entries %d %d %d", st[n4].entry, st[n18].entry, st[n32].entry);
    /* Centring: 2 of 3 digits shown moves node 2 by (-(1 << 3)) >> 1. */
    int n2 = kit_display_find(&d, 2);
    CHECK(kit_display_number(&d, 42) == 2 && d.node[n2].tx == -4 && kit_display_number(&d, 7) == 1 &&
              d.node[n2].tx == -8 && kit_display_number(&d, 123) == 3 && d.node[n2].tx == 0,
          "centring");
    CHECK(kit_display_number_offset(0) == 0 && kit_display_number_offset(2) == -8, "number offset");
    KitDisplay law;
    CHECK(kit_display_open_name("Law_Ihan", "us", &law) == 0 && kit_display_set_number(&law, 3, 0) == -1 &&
              kit_display_set_number_at(&law, 999, 3, 0) == -1,
          "no number node");

    /* Indicator kinds (BattleVisual_CreatePositionedResourceDisplay.c:21-36). */
    int idx, src;
    CHECK(kit_display_indicator(0, &idx, &src) == 0 && idx == kit_display_index("Efe_Moji") && src == 71, "kind 0");
    CHECK(kit_display_indicator(2, &idx, &src) == 0 && idx == kit_display_index("Efe_Moji_2") && src == 73, "kind 2");
    CHECK(kit_display_indicator(13, &idx, &src) == 0 && idx == kit_display_index("ST_bad") && src == 0, "kind 13");
    CHECK(kit_display_indicator(17, &idx, &src) == 0 && idx == kit_display_index("ST_good") && src == 4, "kind 17");
    CHECK(kit_display_indicator(13 + 73, &idx, &src) != 0 && idx == -1 && kit_display_indicator(-1, NULL, NULL) != 0,
          "kind past the lists");

    /* The rasteriser against a plain blit: Law_Ihan's banner node between
     * keyframes 5 and 6 (1.7 s to 3 s) is at scale 1, alpha 31, white. */
    {
        KitDisplay l;
        CHECK(kit_display_open_name("Law_Ihan", "us", &l) == 0, "Law_Ihan");
        int tick = 150;
        float t = kit_display_clock(l.ebn->duration, tick, NULL);
        int ni = kit_display_find(&l, 2);
        CHECK(kit_display_eval(&l, t, 0, st, KIT_DISPLAY_MAX_NODES) > 0 && ni >= 0 && st[ni].scale_x == 4096 &&
                  st[ni].scale_y == 4096 && st[ni].alpha == 31 && st[ni].vertex_colour == 0x7fff && st[ni].m[1] == 0,
              "Law_Ihan state at tick %d", tick);
        const KitObnEntry *e = kit_obn_entry(l.obn, (unsigned int)st[ni].entry);
        /* At (400, 250) the 256-wide banner spans x 272..527, y 234..265:
         * all of it past the DS's 256 x 192, so a cut there would show. */
        canvas_clear(&canvas_a, 0xff808080u);
        canvas_clear(&canvas_b, 0xff808080u);
        kit_display_draw(&canvas_a, KIT_ALL, 400, 250, &l, tick, NULL);
        if (e)
            kit_image(&canvas_b, KIT_ALL, 400 + st[ni].m[9] + e->x0, 250 + st[ni].m[10] + e->y0, &e->image, kit_paint());
        int diff = 0, changed = 0;
        for (int y = 0; y < UI_H; y++) {
            diff += memcmp(canvas_a.px[y], canvas_b.px[y], sizeof canvas_a.px[y]) != 0;
            for (int x = 0; x < UI_W; x++)
                changed += canvas_a.px[y][x] != 0xff808080u && x >= 256 && y >= 192;
        }
        CHECK(e && diff == 0 && changed > 1000, "Law_Ihan draw differs from the entry blit on %d rows (%d px past 256/192)",
              diff, changed);
    }

    /* 16:9: every display drawn at a far canvas offset equals the near draw
     * translated, pixel for pixel, and loses nothing (same pixel count). */
    {
        int bad = 0, total = 0;
        const int nx = 150, ny = 60, fx = 490, fy = 300;
        for (int i = 0; i < kit_display_count(); i++) {
            KitDisplay t;
            if (kit_display_open(i, "us", &t) != 0)
                continue;
            if (kit_display_info(i)->number_node >= 0)
                kit_display_number(&t, 88);
            KitDisplayDraw opt = kit_display_draw_default();
            opt.source_entry = i >= kit_display_index("ST_bad") ? 5 : -1;
            int ticks = kit_display_ticks(t.ebn->duration);
            for (int k = 1; k < 4; k++) {
                int tick = ticks * k / 4;
                canvas_clear(&canvas_a, 0);
                canvas_clear(&canvas_b, 0);
                kit_display_draw(&canvas_a, KIT_ALL, nx, ny, &t, tick, &opt);
                kit_display_draw(&canvas_b, KIT_ALL, fx, fy, &t, tick, &opt);
                int na = 0, nb = 0, mismatch = 0;
                for (int y = 0; y < UI_H; y++)
                    for (int x = 0; x < UI_W; x++) {
                        na += canvas_a.px[y][x] != 0;
                        nb += canvas_b.px[y][x] != 0;
                        int X = x + fx - nx, Y = y + fy - ny;
                        if (X < UI_W && Y < UI_H && canvas_a.px[y][x] != canvas_b.px[Y][X])
                            mismatch++;
                    }
                /* Only displays that fit at both offsets are compared whole. */
                int a_fits = 1;
                for (int y = 0; y < UI_H; y++)
                    for (int x = 0; x < UI_W; x++)
                        if (canvas_a.px[y][x] && (x + fx - nx >= UI_W || y + fy - ny >= UI_H))
                            a_fits = 0;
                if (a_fits) {
                    total++;
                    bad += mismatch != 0 || na != nb;
                }
            }
        }
        CHECK(bad == 0 && total > 12, "%d of %d far-offset draws differ from the translated near draw", bad, total);
    }

    /* The stale palette buffer (start mode 1, end mode 0): ST_bad node 12
     * from 0.25 s. Find such a tick and draw it. */
    {
        KitDisplay s;
        CHECK(kit_display_open_name("ST_bad", "us", &s) == 0, "ST_bad");
        int found = -1, ni = kit_display_find(&s, 12);
        for (int tick = 0; tick < 55 && found < 0; tick++) {
            kit_display_eval(&s, kit_display_clock(s.ebn->duration, tick, NULL), 0, st, KIT_DISPLAY_MAX_NODES);
            if (st[ni].drawn && st[ni].buffer_palette && !st[ni].recomputed)
                found = tick;
        }
        CHECK(found > 0, "no stale-buffer tick in ST_bad");
        canvas_clear(&canvas_a, 0xff808080u);
        KitDisplayDraw opt = kit_display_draw_default();
        opt.source_entry = 0;
        kit_display_draw(&canvas_a, KIT_ALL, 100, 100, &s, found, &opt);
    }

    /* The loop range (UiWindow_HandleResourceRequestDisplayMessage.c:98-101)
     * against a plain loop. */
    {
        float loop[2] = {0.5f, -1.0f}, loop2[2] = {0.25f, 1.0f};
        int good = 1;
        for (int tick = 0; tick < 700; tick += 37) {
            const float *lp = tick & 1 ? loop : loop2;
            float t = 0.0f, end = lp[1] == -1.0f ? 6.0f : lp[1];
            for (int i = 0; i < tick; i++) {
                t = t + 0.016666668f;
                if (t >= end)
                    t = lp[0];
                if (t >= 6.0f)
                    t = 6.0f;
            }
            good &= fbits(kit_display_clock(6.0f, tick, lp)) == fbits(t);
        }
        CHECK(good, "loop clock");
        CHECK(kit_display_clock(6.0f, INT_MAX, loop2) <= 1.0f && kit_display_clock(6.0f, INT_MAX, NULL) == 6.0f,
              "clock at INT_MAX");
        float far[2] = {0.5f, 9.0f}, nan2[2] = {NAN, 1.0f};
        CHECK(kit_display_clock(6.0f, INT_MAX, far) == 6.0f && kit_display_clock(6.0f, 100, nan2) == 0.0f,
              "loop end past the duration, NaN loop");
        CHECK(kit_display_ticks(1e6f) == 0 && kit_display_ticks(NAN) == 0 && kit_display_ticks(-1.0f) == 0 &&
                  kit_display_clock(1e9f, 10, NULL) == 0.0f && kit_display_ticks(0.0f) == 0,
              "clock bounds");
    }

    /* Source nodes take the draw's texels: two sources, two pictures. */
    {
        KitDisplay e;
        CHECK(kit_display_open_name("Efe_Moji", "us", &e) == 0, "Efe_Moji");
        KitDisplayDraw opt = kit_display_draw_default();
        canvas_clear(&canvas_a, 0);
        canvas_clear(&canvas_b, 0);
        opt.source_entry = 71;
        kit_display_draw(&canvas_a, KIT_ALL, 100, 100, &e, 30, &opt);
        opt.source_entry = 72;
        kit_display_draw(&canvas_b, KIT_ALL, 100, 100, &e, 30, &opt);
        CHECK(memcmp(&canvas_a, &canvas_b, sizeof canvas_a) != 0, "source_entry ignored");
    }
}

/* ------------------------------------------------------------ preview */

static void paste(KitBitmap *sheet, int dx, int dy, const Canvas *c, UiRect r, int scale)
{
    for (int y = 0; y < r.h * scale; y++)
        for (int x = 0; x < r.w * scale; x++) {
            int X = dx + x, Y = dy + y;
            if (X < 0 || Y < 0 || X >= sheet->img.w || Y >= sheet->img.h)
                continue;
            sheet->px[(size_t)Y * sheet->img.w + X] = c->px[r.y + y / scale][r.x + x / scale];
        }
}

static int preview(const char *dir)
{
    char path[512];
    const unsigned int grey = 0xff808080u;
    /* Banners in 256 x 192 cells (preview layout only: the DS screen they
     * were made for) with the origin at the table's (128, 96); 5 times each. */
    const char *banners[] = {"Title_Quest", "Battle_Start_1", "Battle_Start_2", "Battle_Start_3", "GameOver",
                             "Law_Ihan"};
    KitBitmap sheet;
    if (kit_bitmap_new(&sheet, 5 * 258, 6 * 194) != 0)
        return -1;
    for (int b = 0; b < 6; b++) {
        KitDisplay d;
        if (kit_display_open_name(banners[b], "us", &d) != 0)
            continue;
        int ticks = kit_display_ticks(d.ebn->duration);
        for (int k = 0; k < 5; k++) {
            int tick = ticks * (2 * k + 1) / 10;
            canvas_clear(&canvas_a, grey);
            kit_display_draw(&canvas_a, (UiRect){0, 0, 256, 192}, kit_display_info(d.info)->origin_x,
                             kit_display_info(d.info)->origin_y, &d, tick, NULL);
            paste(&sheet, k * 258, b * 194, &canvas_a, (UiRect){0, 0, 256, 192}, 1);
        }
    }
    snprintf(path, sizeof path, "%s/display-banners.png", dir);
    int rc = kit_write_png(&sheet.img, path);
    kit_bitmap_free(&sheet);
    /* Indicators, 3x: numbers (three variants), status words, effects. */
    struct {
        const char *name;
        int variant, value, source;
    } rows[] = {{"bt_num_dmg", 0, 1234, -1}, {"bt_num_dmg", 1, 56, -1}, {"bt_num_dmg", 2, 7, -1},
                {"bt_num", 0, 305, -1},      {"ST_bad", 0, 0, 1},       {"ST_good", 0, 0, 4},
                {"Efe_Moji", 0, 0, 71},      {"Efe_Moji_2", 0, 0, 73}};
    const int cw = 80, chh = 56, sc = 3, frames = 6;
    if (kit_bitmap_new(&sheet, frames * (cw * sc + 2), 8 * (chh * sc + 2)) != 0)
        return -1;
    for (int r = 0; r < 8; r++) {
        KitDisplay d;
        if (kit_display_open_name(rows[r].name, "us", &d) != 0)
            continue;
        if (kit_display_info(d.info)->number_node >= 0)
            kit_display_number(&d, rows[r].value);
        KitDisplayDraw opt = kit_display_draw_default();
        opt.variant = rows[r].variant;
        opt.source_entry = rows[r].source;
        int ticks = kit_display_ticks(d.ebn->duration);
        for (int k = 0; k < frames; k++) {
            int tick = ticks * k / (frames - 1);
            canvas_clear(&canvas_a, grey);
            kit_display_draw(&canvas_a, (UiRect){0, 0, cw, chh}, cw / 2, 40, &d, tick, &opt);
            paste(&sheet, k * (cw * sc + 2), r * (chh * sc + 2), &canvas_a, (UiRect){0, 0, cw, chh}, sc);
        }
    }
    snprintf(path, sizeof path, "%s/display-indicators.png", dir);
    rc |= kit_write_png(&sheet.img, path);
    kit_bitmap_free(&sheet);
    /* The banners on the whole 640 x 360 canvas, origin at its centre, at
     * the middle of each: what the 256-wide art shows past the DS screen. */
    if (kit_bitmap_new(&sheet, 2 * 642, 3 * 362) != 0)
        return -1;
    for (int b = 0; b < 6; b++) {
        KitDisplay d;
        if (kit_display_open_name(banners[b], "us", &d) != 0)
            continue;
        canvas_clear(&canvas_a, grey);
        kit_display_draw(&canvas_a, KIT_ALL, UI_W / 2, UI_H / 2, &d, kit_display_ticks(d.ebn->duration) / 2, NULL);
        paste(&sheet, (b & 1) * 642, (b >> 1) * 362, &canvas_a, KIT_ALL, 1);
    }
    snprintf(path, sizeof path, "%s/display-banners-canvas.png", dir);
    rc |= kit_write_png(&sheet.img, path);
    kit_bitmap_free(&sheet);
    return rc;
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        fprintf(stderr, "usage: kit_display_test ORACLE.txt ROM OUTDIR\n");
        return 2;
    }
    check_synthetic();   /* before kit_open: no ROM needed (kit_sin falls back to the formula) */
    if (kit_open(argv[2]) != 0)
        return 1;
    check_synthetic();   /* and with the ROM's sine table */
    check_oracle(argv[1]);
    check_rom();
    CHECK(preview(argv[3]) == 0, "preview");
    printf("kit_display: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
