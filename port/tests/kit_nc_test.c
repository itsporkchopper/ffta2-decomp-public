/* The kit's sub-screen menu graphics (port/kit/kit_nc.c) against
 * tools/native/kit_nc_oracle.py: every entry kind, palette, character set
 * and tilemap, every sprite part and assembled list of every sprite entry,
 * every scene layer and scene, SubResPos.bin, every icon_anim keyframe and
 * curve samples, job labels, in all four languages; bad arguments,
 * truncated entries and a truncated ROM fail with zeroed outputs; images
 * are cached. Writes preview sheets.
 *   kit_nc_test ORACLE_DIR ROM PREVIEW_DIR
 *   kit_nc_test --truncated ROM */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "kit_nc.h"
#include "romfs.h"

/* kit.c installs the text kit's inline graphics on open and passes
 * kit_set_language to art, dsl and text; those need the whole text stack,
 * which this test does not link (kit_nc takes its own language). */
void kit_text_install_inline_graphics(void) {}
int art_set_language(int index);
int dsl_set_language(int index);
int text_set_language(int index);
int art_set_language(int index) { return index < 0 || index > 3; }
int dsl_set_language(int index) { return index < 0 || index > 3; }
int text_set_language(int index) { return index < 0 || index > 3; }

static int failures, checks;
#define CHECK(cond) do { checks++; if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)
#define CHECKF(cond, ...) do { checks++; if (!(cond)) { printf("FAIL %s:%d ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); failures++; } } while (0)

/* ------------------------------------------------------------ SHA-1 */

typedef struct {
    unsigned int h[5];
    unsigned char buf[64];
    unsigned long long n;
} Sha1;

static unsigned int rol(unsigned int v, int s)
{
    return v << s | v >> (32 - s);
}

static void sha1_block(Sha1 *s, const unsigned char *p)
{
    unsigned int w[80];
    for (int i = 0; i < 16; i++)
        w[i] = (unsigned int)p[4 * i] << 24 | p[4 * i + 1] << 16 | p[4 * i + 2] << 8 | p[4 * i + 3];
    for (int i = 16; i < 80; i++)
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    unsigned int a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4];
    for (int i = 0; i < 80; i++) {
        unsigned int f, k;
        if (i < 20)
            f = (b & c) | (~b & d), k = 0x5a827999;
        else if (i < 40)
            f = b ^ c ^ d, k = 0x6ed9eba1;
        else if (i < 60)
            f = (b & c) | (b & d) | (c & d), k = 0x8f1bbcdc;
        else
            f = b ^ c ^ d, k = 0xca62c1d6;
        unsigned int t = rol(a, 5) + f + e + k + w[i];
        e = d, d = c, c = rol(b, 30), b = a, a = t;
    }
    s->h[0] += a, s->h[1] += b, s->h[2] += c, s->h[3] += d, s->h[4] += e;
}

static void sha1_init(Sha1 *s)
{
    *s = (Sha1){{0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0}, {0}, 0};
}

static void sha1_add(Sha1 *s, const unsigned char *p, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        s->buf[s->n % 64] = p[i];
        s->n++;
        if (s->n % 64 == 0)
            sha1_block(s, s->buf);
    }
}

static void sha1_hex(Sha1 *s, char out[41])
{
    unsigned long long bits = s->n * 8;
    unsigned char one = 0x80, zero = 0;
    sha1_add(s, &one, 1);
    while (s->n % 64 != 56)
        sha1_add(s, &zero, 1);
    for (int i = 7; i >= 0; i--) {
        unsigned char b = (unsigned char)(bits >> (8 * i));
        sha1_add(s, &b, 1);
    }
    for (int i = 0; i < 5; i++)
        snprintf(out + 8 * i, 9, "%08x", s->h[i]);
}

static void sha_bytes(const unsigned char *p, size_t n, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    sha1_add(&s, p, n);
    sha1_hex(&s, out);
}

/* Words as little-endian bytes (RGBA8 0xAABBGGRR is R, G, B, A). */
static void sha_words(const unsigned int *w, size_t n, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    for (size_t i = 0; i < n; i++) {
        unsigned char b[4] = {(unsigned char)w[i], (unsigned char)(w[i] >> 8), (unsigned char)(w[i] >> 16),
                              (unsigned char)(w[i] >> 24)};
        sha1_add(&s, b, 4);
    }
    sha1_hex(&s, out);
}

static void sha_halves(const unsigned short *w, size_t n, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    for (size_t i = 0; i < n; i++) {
        unsigned char b[2] = {(unsigned char)w[i], (unsigned char)(w[i] >> 8)};
        sha1_add(&s, b, 2);
    }
    sha1_hex(&s, out);
}

static void sha_image(const UiImage *img, char out[41])
{
    sha_words(img->px, (size_t)img->w * img->h, out);
}

/* ------------------------------------------------------------ helpers */

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc((size_t)n + 1);
    if (!buf || fread(buf, 1, (size_t)n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return NULL;
    }
    buf[n] = 0;
    fclose(f);
    *size = (unsigned int)n;
    return buf;
}

static int zeroed(const UiImage *img)
{
    return img->w == 0 && img->h == 0 && img->px == NULL;
}

static const UiImage junk = {7, 7, (const unsigned int *)&junk};

static int kind_of(const char *s)
{
    if (!strcmp(s, "palette"))
        return KIT_NC_PALETTE;
    if (!strcmp(s, "character"))
        return KIT_NC_CHARACTER;
    if (!strcmp(s, "tilemap"))
        return KIT_NC_TILEMAP;
    if (!strcmp(s, "sprite"))
        return KIT_NC_SPRITE;
    return -1;
}

/* ------------------------------------------------------------ oracle lines */

static int lines_checked[16];
static int scene_lines[KIT_NC_LANGS];

static void check_line(char *line)
{
    char word[16];
    if (sscanf(line, "%15s", word) != 1)
        return;
    char *rest = line + strlen(word);
    char sha[41], sha2[41], want[64], want2[64], name[128];
    int l, e, n, k;
    if (!strcmp(word, "kind")) {
        CHECK(sscanf(rest, "%d %63s", &e, want) == 2);
        CHECKF(kit_nc_kind(e) == kind_of(want), "kind %d: %d, expected %s", e, kit_nc_kind(e), want);
        lines_checked[0]++;
    } else if (!strcmp(word, "pal")) {
        CHECK(sscanf(rest, "%d %d %d %63s %63s", &l, &e, &n, want, want2) == 5);
        kit_nc_set_language(l);
        const unsigned int *cols;
        const unsigned short *bgr;
        int count;
        CHECKF(kit_nc_palette(e, &cols, &bgr, &count) == 0 && count == n, "pal %d %d", l, e);
        if (count == n) {
            sha_words(cols, (size_t)n, sha);
            sha_halves(bgr, (size_t)n, sha2);
            CHECKF(!strcmp(sha, want) && !strcmp(sha2, want2), "pal %d %d colours differ", l, e);
        }
        lines_checked[1]++;
    } else if (!strcmp(word, "chr")) {
        unsigned int size;
        CHECK(sscanf(rest, "%d %d %d %63s", &l, &e, &n, want) == 4);
        kit_nc_set_language(l);
        const unsigned char *d;
        CHECKF(kit_nc_character(e, &d, &size) == 0 && size == (unsigned int)n, "chr %d %d", l, e);
        if (d) {
            sha_bytes(d, size, sha);
            CHECKF(!strcmp(sha, want), "chr %d %d bytes differ", l, e);
        }
        lines_checked[2]++;
    } else if (!strcmp(word, "map")) {
        CHECK(sscanf(rest, "%d %d %d %63s", &l, &e, &n, want) == 4);
        kit_nc_set_language(l);
        const unsigned short *m;
        int count;
        CHECKF(kit_nc_tilemap(e, &m, &count) == 0 && count == n, "map %d %d", l, e);
        if (m) {
            sha_halves(m, (size_t)count, sha);
            CHECKF(!strcmp(sha, want), "map %d %d entries differ", l, e);
        }
        lines_checked[3]++;
    } else if (!strcmp(word, "spr")) {
        int lists, texels, bpp, pal, gb, gp;
        CHECK(sscanf(rest, "%d %d %d %d %d %d", &l, &e, &lists, &texels, &bpp, &pal) == 6);
        kit_nc_set_language(l);
        const unsigned char *t;
        unsigned int size;
        CHECKF(kit_nc_sprite_lists(e) == lists, "spr %d %d lists %d", l, e, kit_nc_sprite_lists(e));
        CHECKF(kit_nc_sprite_texels(e, &t, &size) == 0 && size == (unsigned int)texels, "spr %d %d texels", l, e);
        CHECKF(kit_nc_sprite_format(e, &gb, &gp) == 0 && gb == bpp && gp == pal, "spr %d %d format", l, e);
        lines_checked[4]++;
    } else if (!strcmp(word, "list")) {
        int list, parts, w, h, ox, oy;
        char ws[16], hs[16], oxs[16], oys[16];
        CHECK(sscanf(rest, "%d %d %d %d %15s %15s %15s %15s %63s", &l, &e, &list, &parts, ws, hs, oxs, oys, want) == 9);
        kit_nc_set_language(l);
        CHECKF(kit_nc_sprite_parts(e, list) == parts, "list %d %d %d parts", l, e, list);
        UiImage img = junk;
        int gx = 7, gy = 7;
        if (parts == 0) {
            CHECKF(kit_nc_sprite(e, list, -1, &img, &gx, &gy) != 0 && zeroed(&img) && gx == 0 && gy == 0,
                   "list %d %d %d empty", l, e, list);
        } else {
            w = atoi(ws), h = atoi(hs), ox = atoi(oxs), oy = atoi(oys);
            int r = kit_nc_sprite(e, list, -1, &img, &gx, &gy);
            CHECKF(r == 0 && img.w == w && img.h == h && gx == ox && gy == oy, "list %d %d %d: %dx%d at %d,%d", l, e,
                   list, img.w, img.h, gx, gy);
            if (r == 0) {
                sha_image(&img, sha);
                CHECKF(!strcmp(sha, want), "list %d %d %d pixels differ", l, e, list);
                UiImage again;
                kit_nc_sprite(e, list, -1, &again, NULL, NULL);
                CHECK(again.px == img.px);
            }
        }
        lines_checked[5]++;
    } else if (!strcmp(word, "part")) {
        int list, i, v[19];
        CHECK(sscanf(rest, "%d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d", &l, &e, &list, &i,
                     &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7], &v[8], &v[9], &v[10], &v[11], &v[12],
                     &v[13], &v[14], &v[15], &v[16], &v[17], &v[18]) == 23);
        kit_nc_set_language(l);
        KitNcSpritePart p;
        CHECK(kit_nc_sprite_part(e, list, i, &p) == 0);
        int got[19] = {p.x, p.y, p.affine, p.unk05, p.hflip, p.vflip, p.double_size, p.unk09, p.color_mode, p.shape,
                       p.size, p.palette, p.tile, p.w, p.h, p.unread[0], p.unread[1], p.unread[2], p.unread[3]};
        CHECKF(!memcmp(got, v, sizeof v), "part %d %d %d %d differs", l, e, list, i);
        lines_checked[6]++;
    } else if (!strcmp(word, "layer")) {
        int s, bg, ce, me, pe, bpp, base, prio;
        CHECK(sscanf(rest, "%d %d %d %d %d %d %d %d %d %d %63s", &l, &s, &n, &bg, &ce, &me, &pe, &bpp, &base, &prio,
                     want) == 11);
        kit_nc_set_language(l);
        KitNcLayer y;
        CHECK(kit_nc_scene_layer(s, n, &y) == 0);
        CHECKF(y.bg == bg && y.character == ce && y.tilemap == me && y.palette == pe && y.bpp == bpp &&
                   y.tile_base == base && y.priority == prio && y.x == 0 && y.y == 0,
               "layer %d %d differs", s, n);
        UiImage img = junk;
        CHECKF(kit_nc_background_ex(ce, me, pe, bpp, base, &img) == 0 && img.w == 256 && img.h == 256, "layer %d %d",
               s, n);
        if (img.px && img.w == 256) {
            sha_image(&img, sha);
            CHECKF(!strcmp(sha, want), "layer %d %d %d pixels differ", l, s, n);
        }
        UiImage via = junk;
        CHECKF(kit_nc_background(ce, me, pe, &via) == 0 && via.px == img.px, "kit_nc_background %d %d %d", ce, me, pe);
        lines_checked[7]++;
    } else if (!strcmp(word, "scene")) {
        int s, w, h;
        CHECK(sscanf(rest, "%d %d %d %d %63s %127[^\n]", &l, &s, &w, &h, want, name) == 6);
        kit_nc_set_language(l);
        UiImage img = junk;
        const char *got = NULL;
        CHECKF(kit_nc_scene(s, &img, &got) == 0 && img.w == w && img.h == h, "scene %d %d", l, s);
        CHECKF(got && !strcmp(got, name), "scene %d name %s, expected %s", s, got ? got : "(null)", name);
        if (img.px) {
            sha_image(&img, sha);
            CHECKF(!strcmp(sha, want), "scene %d %d pixels differ", l, s);
        }
        scene_lines[l]++;
        lines_checked[8]++;
    } else if (!strcmp(word, "subres")) {
        int sec, count, pos;
        CHECK(sscanf(rest, "%d %d %d%n", &l, &sec, &count, &pos) == 3);
        kit_nc_set_language(l);
        CHECKF(kit_nc_subres_count(sec) == count, "subres %d %d count", l, sec);
        char *p = rest + pos;
        for (int i = 0; i < count; i++) {
            int want_v = (int)strtol(p, &p, 10), v = 12345;
            CHECKF(kit_nc_subres_value(sec, i, &v) == 0 && v == want_v, "subres %d %d %d", l, sec, i);
        }
        int v = 9;
        CHECK(kit_nc_subres_value(sec, count, &v) != 0 && v == 0);
        lines_checked[9]++;
    } else if (!strcmp(word, "key")) {
        int ch, t, v, gt, gv;
        CHECK(sscanf(rest, "%d %d %d %d %d", &e, &ch, &k, &t, &v) == 5);
        CHECKF(kit_curve_key(e, ch, k, &gt, &gv) == 0 && gt == t && gv == v, "key %d %d %d", e, ch, k);
        CHECK(kit_curve_keys(e, ch) > k);
        lines_checked[10]++;
    } else if (!strcmp(word, "curve")) {
        int ch, t, v;
        CHECK(sscanf(rest, "%d %d %d %d", &e, &ch, &t, &v) == 4);
        CHECKF(kit_curve_eval(e, ch, t) == v, "curve %d %d at %d: %d, expected %d", e, ch, t, kit_curve_eval(e, ch, t), v);
        lines_checked[11]++;
    } else if (!strcmp(word, "job")) {
        int job;
        CHECK(sscanf(rest, "%d %d %63s", &l, &job, want) == 3);
        kit_nc_set_language(l);
        UiImage img = junk;
        CHECKF(kit_nc_job_label(job, &img) == 0 && img.w == 64 && img.h == 16, "job %d %d", l, job);
        if (img.px) {
            sha_image(&img, sha);
            CHECKF(!strcmp(sha, want), "job %d %d pixels differ", l, job);
        }
        lines_checked[12]++;
    } else {
        CHECKF(0, "unknown oracle line %s", word);
    }
}

/* ------------------------------------------------------------ bad input */

static void bad_arguments(void)
{
    kit_nc_set_language(KIT_NC_US);
    CHECK(kit_nc_set_language(-1) != 0 && kit_nc_set_language(4) != 0 && kit_nc_language() == KIT_NC_US);
    CHECK(kit_nc_kind(-1) == KIT_NC_NONE && kit_nc_kind(KIT_NC_ENTRIES) == KIT_NC_NONE);
    const unsigned int *cols = (const unsigned int *)&junk;
    const unsigned short *bgr = (const unsigned short *)&junk;
    int count = 5;
    CHECK(kit_nc_palette(0x01, &cols, &bgr, &count) != 0 && !cols && !bgr && count == 0);
    CHECK(kit_nc_palette(KIT_NC_ENTRIES, &cols, &bgr, &count) != 0 && !cols && count == 0);
    const unsigned char *d = (const unsigned char *)&junk;
    unsigned int size = 5;
    CHECK(kit_nc_character(0x00, &d, &size) != 0 && !d && size == 0);
    const unsigned short *m = (const unsigned short *)&junk;
    CHECK(kit_nc_tilemap(0x01, &m, &count) != 0 && !m && count == 0);
    CHECK(kit_nc_sprite_lists(0x00) == 0 && kit_nc_sprite_parts(0x05, -1) == 0 && kit_nc_sprite_parts(0x05, 9999) == 0);
    KitNcSpritePart p;
    memset(&p, 0x55, sizeof p);
    KitNcSpritePart z;
    memset(&z, 0, sizeof z);
    CHECK(kit_nc_sprite_part(0x05, 0, -1, &p) != 0 && !memcmp(&p, &z, sizeof p));
    memset(&p, 0x55, sizeof p);
    CHECK(kit_nc_sprite_part(0x05, 0, 255, &p) != 0 && !memcmp(&p, &z, sizeof p));
    int bpp = 3, pe = 3;
    CHECK(kit_nc_sprite_format(0x00, &bpp, &pe) != 0 && bpp == 0 && pe == 0);
    UiImage img = junk;
    int ox = 3, oy = 3;
    CHECK(kit_nc_sprite(0x05, 9999, -1, &img, &ox, &oy) != 0 && zeroed(&img) && ox == 0 && oy == 0);
    img = junk;
    CHECK(kit_nc_sprite(0x00, 0, -1, &img, &ox, &oy) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_sprite(0x05, 0, 0x01, &img, &ox, &oy) != 0 && zeroed(&img));   /* not a palette */
    img = junk;
    CHECK(kit_nc_sprite_ex(0x05, 0, -1, 16, &img, &ox, &oy) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_background_ex(0x0c, 0x0d, 0x0b, 5, 0, &img) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_background_ex(0x0c, 0x0d, 0x0b, 4, -1, &img) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_background_ex(0x0d, 0x0c, 0x0b, 4, 0, &img) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_background(0x0c, 0x0d, 0x00, &img) != 0 && zeroed(&img));   /* not a combination the game uses */
    img = junk;
    const char *name = "x";
    CHECK(kit_nc_scene(-1, &img, &name) != 0 && zeroed(&img) && name == NULL);
    img = junk;
    CHECK(kit_nc_scene(kit_nc_scene_count(), &img, NULL) != 0 && zeroed(&img));
    KitNcLayer y;
    memset(&y, 0x55, sizeof y);
    KitNcLayer yz;
    memset(&yz, 0, sizeof yz);
    CHECK(kit_nc_scene_layer(0, 99, &y) != 0 && !memcmp(&y, &yz, sizeof y));
    CHECK(kit_nc_scene_layers(-1) == 0);
    int v = 3;
    CHECK(kit_nc_subres_count(4) == -1 && kit_nc_subres_value(-1, 0, &v) != 0 && v == 0);
    v = 3;
    CHECK(kit_nc_subres_value(0, -1, &v) != 0 && v == 0);
    CHECK(kit_curve_keys(21, 0) == -1 && kit_curve_keys(0, 3) == -1 && kit_curve_eval(-1, 0, 0) == 0);
    int t = 3;
    v = 3;
    CHECK(kit_curve_key(0, 0, 99, &t, &v) != 0 && t == 0 && v == 0);
    img = junk;
    CHECK(kit_nc_job_label(-1, &img) != 0 && zeroed(&img));
    img = junk;
    CHECK(kit_nc_job_label(256, &img) != 0 && zeroed(&img));
    KitNcLayout lay;
    memset(&lay, 0x55, sizeof lay);
    KitNcLayout lz;
    memset(&lz, 0, sizeof lz);
    CHECK(kit_nc_layout(NULL, 100, KIT_NC_PALETTE, &lay) != 0 && !memcmp(&lay, &lz, sizeof lay));
    unsigned char small[16] = {0};
    memset(&lay, 0x55, sizeof lay);
    CHECK(kit_nc_layout(small, 16, 9, &lay) != 0 && !memcmp(&lay, &lz, sizeof lay));
    /* a list count no file could hold */
    unsigned char big[16] = {0xff, 0xff, 0xff, 0x7f};
    CHECK(kit_nc_layout(big, 16, KIT_NC_SPRITE, &lay) != 0);
    /* a byte count past the end */
    unsigned char over[16] = {0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xff, 0xff, 0xff};
    CHECK(kit_nc_layout(over, 16, KIT_NC_PALETTE, &lay) != 0);
}

/* Every prefix of a real entry of each kind shorter than what the reader
 * reads fails; the whole entry parses to the same layout as the API's. */
static void truncated_entries(void)
{
    static const int sample[] = {0x00, 0x01, 0x02, 0x05, 0x10, 0x24, 0x2b, 0x52};
    kit_nc_set_language(KIT_NC_US);
    for (size_t i = 0; i < sizeof sample / sizeof *sample; i++) {
        int e = sample[i], kind = kit_nc_kind(e);
        unsigned int n;
        unsigned char *d = romfs_pak_entry("menu/nc_rom/us/nc_rom.idx", "menu/nc_rom/us/nc.pak", e, &n);
        CHECK(d != NULL);
        if (!d)
            continue;
        KitNcLayout full, api;
        CHECK(kit_nc_layout(d, n, kind, &full) == 0 && kit_nc_entry_layout(e, &api) == 0 &&
              !memcmp(&full, &api, sizeof full));
        unsigned int need = full.data_offset + full.data_size;
        int bad = 0;
        for (unsigned int k = 0; k < need; k++) {
            unsigned char *copy = malloc(k ? k : 1);
            memcpy(copy, d, k);
            KitNcLayout l;
            if (kit_nc_layout(copy, k, kind, &l) == 0)
                bad++;
            free(copy);
        }
        CHECKF(bad == 0, "entry %#x: %d truncated prefixes parse", e, bad);
        free(d);
    }
}

/* With only the first megabyte of the ROM, every call fails cleanly. */
static int truncated_rom(const char *rom_path)
{
    unsigned int size;
    unsigned char *rom = load(rom_path, &size);
    if (!rom) {
        printf("FAIL cannot read %s\n", rom_path);
        return 1;
    }
    kit_open_memory(rom, size < (1u << 20) ? size : 1u << 20);
    for (int l = 0; l < KIT_NC_LANGS; l++) {
        kit_nc_set_language(l);
        const unsigned int *cols = (const unsigned int *)&junk;
        int count = 3;
        CHECK(kit_nc_palette(0x00, &cols, NULL, &count) != 0 && !cols && count == 0);
        UiImage img = junk;
        CHECK(kit_nc_sprite(0x05, 0, -1, &img, NULL, NULL) != 0 && zeroed(&img));
        img = junk;
        CHECK(kit_nc_scene(0, &img, NULL) != 0 && zeroed(&img));
        img = junk;
        CHECK(kit_nc_job_label(1, &img) != 0 && zeroed(&img));
        CHECK(kit_nc_subres_count(0) == -1);
    }
    static Canvas c;
    canvas_clear(&c, 0xff123456u);
    CHECK(kit_nc_scene_draw(&c, (UiRect){0, 0, UI_W, UI_H}, 0, 0, 0) != 0);
    int touched = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            touched += c.px[y][x] != 0xff123456u;
    CHECK(touched == 0);
    CHECK(kit_curve_keys(0, 0) == -1 && kit_curve_eval(0, 0, 0) == 0);
    printf("kit_nc_test --truncated: %d checks, %d failures\n", checks, failures);
    free(rom);
    return failures != 0;
}

/* ------------------------------------------------------------ preview */

/* Copy IMG into SHEET at X, Y over a checkerboard where transparent. */
static void put(KitBitmap *sheet, const UiImage *img, int x, int y, int scale)
{
    for (int v = 0; v < img->h * scale; v++)
        for (int u = 0; u < img->w * scale; u++) {
            int sx = x + u, sy = y + v;
            if (sx < 0 || sy < 0 || sx >= sheet->img.w || sy >= sheet->img.h)
                continue;
            unsigned int c = img->px[(v / scale) * img->w + u / scale];
            if ((c >> 24) == 0)
                c = ((u / 4 + v / 4) & 1) ? 0xff505050u : 0xff404040u;
            sheet->px[(size_t)sy * sheet->img.w + sx] = c;
        }
}

static void preview(const char *dir)
{
    char path[600];
    kit_nc_set_language(KIT_NC_US);
    int n = kit_nc_scene_count(), cols = 4;
    KitBitmap sheet;
    if (n > 0 && kit_bitmap_new(&sheet, cols * 264, ((n + cols - 1) / cols) * 264) == 0) {
        for (int i = 0; i < n; i++) {
            UiImage img;
            if (kit_nc_scene(i, &img, NULL) == 0)
                put(&sheet, &img, (i % cols) * 264, (i / cols) * 264, 1);
        }
        snprintf(path, sizeof path, "%s/nc-scenes.png", dir);
        CHECK(kit_write_png(&sheet.img, path) == 0);
        kit_bitmap_free(&sheet);
    }
    /* job labels 0-127 at 2x, 8 to a row */
    if (kit_bitmap_new(&sheet, 8 * 132, 16 * 36) == 0) {
        for (int job = 0; job < 128; job++) {
            UiImage img;
            if (kit_nc_job_label(job, &img) == 0)
                put(&sheet, &img, (job % 8) * 132, (job / 8) * 36, 2);
        }
        snprintf(path, sizeof path, "%s/nc-jobs.png", dir);
        CHECK(kit_write_png(&sheet.img, path) == 0);
        kit_bitmap_free(&sheet);
    }
    /* every list of every sprite entry, flowed into rows, at 2x */
    static const int sprites[] = {0x05, 0x08, 0x10, 0x24, 0x2b, 0x49, 0x52};
    int width = 1600, x = 0, y = 0, row = 0;
    for (int pass = 0; pass < 2; pass++) {
        if (pass == 1 && kit_bitmap_new(&sheet, width, y + row + 4) != 0)
            return;
        x = 0, y = 0, row = 0;
        for (size_t s = 0; s < sizeof sprites / sizeof *sprites; s++) {
            for (int l = 0; l < kit_nc_sprite_lists(sprites[s]); l++) {
                UiImage img;
                if (kit_nc_sprite(sprites[s], l, -1, &img, NULL, NULL) != 0)
                    continue;
                int w = img.w * 2 + 4, h = img.h * 2 + 4;
                if (x + w > width)
                    x = 0, y += row, row = 0;
                if (pass == 1)
                    put(&sheet, &img, x, y, 2);
                x += w;
                if (h > row)
                    row = h;
            }
            x = 0, y += row + 8, row = 0;
        }
    }
    snprintf(path, sizeof path, "%s/nc-sprites.png", dir);
    CHECK(kit_write_png(&sheet.img, path) == 0);
    kit_bitmap_free(&sheet);
}

/* 16:9: every scene drawn onto the 640 x 360 canvas at 0, 0 and at 380,
 * 160 equals kit_nc_scene's image translated, rows past y 192 and columns
 * past x 256 included; nothing else is written; CLIP is honoured. */
static void canvas_draws(void)
{
    enum { SENTINEL = 0xff123456u };
    static const int at[][2] = {{0, 0}, {380, 160}, {-40, -30}};
    Canvas *c = malloc(sizeof *c);
    if (!c) {
        CHECK(0);
        return;
    }
    UiRect all = {0, 0, UI_W, UI_H};
    for (int l = 0; l < KIT_NC_LANGS; l++) {
        kit_nc_set_language(l);
        for (int i = 0; i < kit_nc_scene_count(); i++) {
            UiImage img;
            if (kit_nc_scene(i, &img, NULL) != 0) {
                CHECKF(0, "scene %d %d", l, i);
                continue;
            }
            for (size_t a = 0; a < sizeof at / sizeof *at; a++) {
                int x = at[a][0], y = at[a][1], bad = 0, past = 0;
                canvas_clear(c, SENTINEL);
                CHECK(kit_nc_scene_draw(c, all, i, x, y) == 0);
                for (int cy = 0; cy < UI_H; cy++)
                    for (int cx = 0; cx < UI_W; cx++) {
                        int ix = cx - x, iy = cy - y;
                        int in = ix >= 0 && iy >= 0 && ix < img.w && iy < img.h;
                        unsigned int want = in ? img.px[iy * img.w + ix] : SENTINEL;
                        bad += c->px[cy][cx] != want;
                        past += in && (cx >= 256 || cy >= 192);
                    }
                CHECKF(bad == 0, "scene %d %d at %d, %d: %d pixels differ", l, i, x, y, bad);
                if (x == 380)
                    CHECKF(past == 256 * 200, "scene %d at 380, 160: %d pixels past 256 x 192", i, past);
                if (x == 0)
                    CHECKF(past == 256 * 64, "scene %d at 0, 0: %d pixels past y 192", i, past);
            }
        }
    }
    /* a clip rectangle bounds what is written */
    kit_nc_set_language(KIT_NC_US);
    UiImage img;
    CHECK(kit_nc_scene(0, &img, NULL) == 0);
    UiRect clip = {500, 300, 30, 20};
    canvas_clear(c, SENTINEL);
    CHECK(kit_nc_scene_draw(c, clip, 0, 380, 160) == 0);
    int bad = 0;
    for (int cy = 0; cy < UI_H; cy++)
        for (int cx = 0; cx < UI_W; cx++) {
            int in = cx >= clip.x && cy >= clip.y && cx < clip.x + clip.w && cy < clip.y + clip.h;
            unsigned int want = in ? img.px[(cy - 160) * img.w + cx - 380] : SENTINEL;
            bad += c->px[cy][cx] != want;
        }
    CHECKF(bad == 0, "clipped scene draw: %d pixels differ", bad);
    /* bad arguments write nothing */
    canvas_clear(c, SENTINEL);
    CHECK(kit_nc_scene_draw(NULL, all, 0, 0, 0) != 0);
    CHECK(kit_nc_scene_draw(c, all, -1, 0, 0) != 0);
    CHECK(kit_nc_scene_draw(c, all, kit_nc_scene_count(), 0, 0) != 0);
    CHECK(kit_nc_scene_draw(c, all, 0, 10000, -10000) == 0);
    bad = 0;
    for (int cy = 0; cy < UI_H; cy++)
        for (int cx = 0; cx < UI_W; cx++)
            bad += c->px[cy][cx] != SENTINEL;
    CHECKF(bad == 0, "failed or off-canvas scene draws wrote %d pixels", bad);
    free(c);
}

int main(int argc, char **argv)
{
    if (argc == 3 && !strcmp(argv[1], "--truncated"))
        return truncated_rom(argv[2]);
    if (argc != 4) {
        fprintf(stderr, "usage: kit_nc_test ORACLE_DIR ROM PREVIEW_DIR | --truncated ROM\n");
        return 2;
    }
    if (kit_open(argv[2]) != 0) {
        printf("FAIL kit_open\n");
        return 1;
    }
    char path[600];
    snprintf(path, sizeof path, "%s/nc.txt", argv[1]);
    unsigned int size;
    char *text = (char *)load(path, &size);
    if (!text) {
        printf("FAIL no oracle %s\n", path);
        return 1;
    }
    for (char *line = strtok(text, "\n"); line; line = strtok(NULL, "\n"))
        check_line(line);
    free(text);
    for (int l = 0; l < KIT_NC_LANGS; l++)
        CHECKF(scene_lines[l] == kit_nc_scene_count(), "language %d: %d scenes in the oracle, %d in the kit", l,
               scene_lines[l], kit_nc_scene_count());
    bad_arguments();
    truncated_entries();
    canvas_draws();
    preview(argv[3]);
    printf("kit_nc_test: %d kinds, %d palettes, %d character sets, %d tilemaps, %d sprite entries, %d lists, %d parts, "
           "%d layers, %d scenes, %d SubResPos sections, %d keys, %d curve samples, %d job labels\n",
           lines_checked[0], lines_checked[1], lines_checked[2], lines_checked[3], lines_checked[4], lines_checked[5],
           lines_checked[6], lines_checked[7], lines_checked[8], lines_checked[9], lines_checked[10],
           lines_checked[11], lines_checked[12]);
    printf("kit_nc_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
