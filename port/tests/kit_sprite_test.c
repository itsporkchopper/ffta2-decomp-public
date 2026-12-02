/* The kit's unit sprites (port/kit/kit_sprite.c) against
 * tools/native/kit_sprite_oracle.py: every set, frame (size, origin, SHA-1
 * of the premultiplied pixels) and animation layer (counts, length, and a
 * hash of the per-tick states looping and once), the unit -> set table;
 * bad arguments; truncated and corrupted entries; drawing against the
 * frame images (plain, mirrored, clipped); draws anywhere on the 640x360
 * canvas equal a near-origin draw moved (no 256x192 clip). Writes preview
 * sheets.
 *   kit_sprite_test ORACLE_DIR ROM PREVIEW_DIR */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "kit_sprite.h"
#include "romfs.h"

/* kit.c calls this from kit_open; it belongs to port/kit/kit_text.c, which
 * this test does not link (sprites need no text). */
void kit_text_install_inline_graphics(void) {}

static int failures, checks;
#define CHECK(cond) do { checks++; if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

static Canvas canvas, expect;

/* ----------------------------------------------------------------- SHA-1 */

typedef struct {
    unsigned int h[5];
    unsigned long long n;
    unsigned char buf[64];
} Sha1;

static unsigned int rol(unsigned int x, int k) { return x << k | x >> (32 - k); }

static void sha1_block(Sha1 *s, const unsigned char *p)
{
    unsigned int w[80], a = s->h[0], b = s->h[1], c = s->h[2], d = s->h[3], e = s->h[4];
    for (int i = 0; i < 16; i++)
        w[i] = (unsigned int)p[4 * i] << 24 | p[4 * i + 1] << 16 | p[4 * i + 2] << 8 | p[4 * i + 3];
    for (int i = 16; i < 80; i++)
        w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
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
    static const unsigned int h0[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    memcpy(s->h, h0, sizeof h0);
    s->n = 0;
}

static void sha1_update(Sha1 *s, const void *data, size_t len)
{
    const unsigned char *p = data;
    for (size_t i = 0; i < len; i++) {
        s->buf[s->n % 64] = p[i];
        if (++s->n % 64 == 0)
            sha1_block(s, s->buf);
    }
}

static void sha1_hex(Sha1 *s, char out[41])
{
    unsigned long long bits = s->n * 8;
    unsigned char pad = 0x80, zero = 0, len[8];
    sha1_update(s, &pad, 1);
    while (s->n % 64 != 56)
        sha1_update(s, &zero, 1);
    for (int i = 0; i < 8; i++)
        len[i] = (unsigned char)(bits >> (56 - 8 * i));
    sha1_update(s, len, 8);
    for (int i = 0; i < 5; i++)
        snprintf(out + 8 * i, 9, "%08x", s->h[i]);
}

static void sha1_pixels(const unsigned int *px, int n, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    for (int i = 0; i < n; i++) {
        unsigned char b[4] = {px[i] & 255, px[i] >> 8 & 255, px[i] >> 16 & 255, px[i] >> 24};
        sha1_update(&s, b, 4);
    }
    sha1_hex(&s, out);
}

/* ---------------------------------------------------------------- helpers */

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc(n + 1);
    if (!buf || fread(buf, 1, n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return NULL;
    }
    buf[n] = 0;
    fclose(f);
    *size = (unsigned int)n;
    return buf;
}

/* The oracle's tick-state hash, from kit_sprite_step. */
static void step_hash(int set, int anim, int bank, int layer, int loop, int ticks, char out[41])
{
    Sha1 s;
    sha1_init(&s);
    for (int t = 0; t < ticks; t++) {
        KitSpriteStep st;
        kit_sprite_step(set, anim, bank, layer, (unsigned int)t, loop, &st);
        unsigned int f = st.frame < 0 ? 0xffff : (unsigned int)st.frame;
        unsigned char b[6] = {st.command & 255, st.command >> 8 & 255, f & 255, f >> 8 & 255, st.palette & 255,
                              st.shown ? 1 : 0};
        sha1_update(&s, b, 6);
    }
    sha1_hex(&s, out);
}

static int same_canvas(const Canvas *a, const Canvas *b, const char *what)
{
    int bad = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (a->px[y][x] != b->px[y][x]) {
                if (!bad)
                    printf("FAIL %s: first difference at %d,%d: %08x, expected %08x\n", what, x, y, a->px[y][x],
                           b->px[y][x]);
                bad++;
            }
    checks++;
    if (bad)
        failures++;
    return bad == 0;
}

/* ---------------------------------------------------------- bad arguments */

static void bad_arguments(void)
{
    int sets = kit_sprite_set_count(), frames = kit_sprite_frame_count(0);
    UiImage img = {7, 7, (const unsigned int *)&img};
    int ax = 5, ay = 5;
    CHECK(kit_sprite_frame_image(-1, 0, 0, &img, &ax, &ay) == -1 && img.px == NULL && img.w == 0 && ax == 0 && ay == 0);
    img.w = 7, ax = 5;
    CHECK(kit_sprite_frame_image(sets, 0, 0, &img, &ax, &ay) == -1 && img.px == NULL && ax == 0);
    CHECK(kit_sprite_frame_image(0, frames, 0, &img, &ax, &ay) == -1 && img.px == NULL);
    CHECK(kit_sprite_frame_image(0, -1, 0, &img, NULL, NULL) == -1);
    CHECK(kit_sprite_frame_image(0, 0, -1, &img, NULL, NULL) == -1);
    CHECK(kit_sprite_frame_image(0, 0, kit_sprite_palette_count(0), &img, NULL, NULL) == -1);
    CHECK(kit_sprite_frame_image(0, 0, 0, NULL, NULL, NULL) == -1);
    CHECK(kit_sprite_frame_count(-1) == -1 && kit_sprite_frame_count(sets) == -1);
    CHECK(kit_sprite_format(sets) == -1 && kit_sprite_palette_count(-5) == -1);
    unsigned int pal[4] = {1, 2, 3, 4};
    CHECK(kit_sprite_palette(0, -1, pal, 4) == -1 && pal[0] == 0 && pal[3] == 0);
    CHECK(kit_sprite_palette(0, 0, NULL, 4) == -1 && kit_sprite_palette(0, 0, pal, 0) == -1);
    CHECK(kit_sprite_palette(0, 0, pal, 4) == 4 && pal[0] != 0);
    UiRect pieces[2] = {{1, 1, 1, 1}, {1, 1, 1, 1}};
    CHECK(kit_sprite_frame_pieces(0, frames, pieces, 2) == -1 && pieces[0].w == 0);
    int slots = kit_sprite_animation_slots();
    CHECK(kit_sprite_layer_mask(0, -1) == -1 && kit_sprite_layer_mask(0, slots) == -1);
    CHECK(kit_sprite_animation_id(0, -1) == -1 && kit_sprite_animation_id(0, slots) == -1);
    KitSpriteLayer ly = {9, 9, 9, 9};
    int a0 = kit_sprite_animation_id(0, 0);
    CHECK(kit_sprite_layer(0, a0, 2, 0, &ly) == -1 && ly.commands == 0 && ly.length == 0);
    CHECK(kit_sprite_layer(0, a0, 0, 4, &ly) == -1 && kit_sprite_layer(0, a0, 0, 0, NULL) == -1);
    CHECK(kit_sprite_layer(sets, a0, 0, 0, &ly) == -1);
    KitSpriteCommand cmd = {9, 9, 9, 9, 9, 9, 9, 9, 9};
    CHECK(kit_sprite_layer(0, a0, 0, 0, &ly) == 0);
    CHECK(kit_sprite_command(0, a0, 0, 0, ly.commands, &cmd) == -1 && cmd.op == 0 && cmd.duration == 0);
    CHECK(kit_sprite_command(0, a0, 0, 0, -1, &cmd) == -1);
    KitSpriteStep st = {9, 9, 9, 9, 9, 9};
    CHECK(kit_sprite_step(0, slots, 0, 0, 0, 1, &st) == -1 && st.command == 0 && st.frame == -1 && st.shown == 0);
    CHECK(kit_sprite_length(0, -1, 0) == -1 && kit_sprite_length(sets, a0, 0) == -1);
    /* an id with no layer */
    int missing = -1;
    for (int a = 0; a < slots && missing < 0; a++)
        if (kit_sprite_layer_mask(0, a) == 0)
            missing = a;
    if (missing >= 0) {
        CHECK(kit_sprite_length(0, missing, 0) == -1);
        CHECK(kit_sprite_draw(&canvas, KIT_ALL, 10, 10, 0, missing, 0, 0, 0, kit_paint()) == -1);
    }
    CHECK(kit_sprite_draw(NULL, KIT_ALL, 10, 10, 0, a0, 0, 0, 0, kit_paint()) == -1);
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, 10, 10, sets, a0, 0, 0, 0, kit_paint()) == -1);
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, 10, 10, 0, a0, 0, -1, 0, kit_paint()) == -1);
    UiRect r = {1, 1, 1, 1};
    CHECK(kit_sprite_bounds(-1, a0, 0, 0, &r) == -1 && r.w == 0);
    int set = 9, palette = 9;
    CHECK(kit_sprite_unit(1, 0, 0, NULL, &palette) == -1 && palette == 0);
    /* drawing far off the canvas or with an empty clip writes nothing */
    canvas_clear(&canvas, 0);
    canvas_clear(&expect, 0);
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, -500, -500, 0, a0, 0, 0, 0, kit_paint()) == 0);
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, 5000, 5000, 0, a0, 0, 0, 0, kit_paint()) == 0);
    CHECK(kit_sprite_draw(&canvas, (UiRect){100, 100, 0, 0}, 100, 100, 0, a0, 0, 0, 0, kit_paint()) == 0);
    KitPaint clear = kit_paint();
    clear.alpha = 0;
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, 100, 100, 0, a0, 0, 0, 0, clear) == 0);
    same_canvas(&canvas, &expect, "nothing drawn");
    (void)set;
}

/* ---------------------------------------------------- truncated / corrupt */

/* Parse SST and CG with one of them (CG when WHICH) cut to every length
 * (all of the first 256 and last 64, a sample between). Returns the
 * shortest length that parses, -1 when one parses and a longer one does
 * not, or a shorter one parses and a longer one fails. */
static int truncations(const unsigned char *sst, unsigned int sn, const unsigned char *cg, unsigned int cn,
                       const unsigned char *masks, int slots, int which)
{
    unsigned int size = which ? cn : sn;
    int first_ok = -1;
    for (unsigned int n = 0; n <= size;
         n = n < 256 || n + 64 >= size ? n + 1 : n + 1 + size / 97 < size - 64 ? n + 1 + size / 97 : size - 64) {
        unsigned char *t = malloc(n ? n : 1);
        memcpy(t, which ? cg : sst, n);
        int ok = (which ? kit_sprite_parse(sst, sn, t, n, masks, slots, NULL, NULL)
                        : kit_sprite_parse(t, n, cg, cn, masks, slots, NULL, NULL)) == 0;
        free(t);
        if (ok && first_ok < 0)
            first_ok = (int)n;
        if (!ok && first_ok >= 0)
            return -1;
    }
    return first_ok;
}

static void bad_data(const char *oracle_frames_note)
{
    (void)oracle_frames_note;
    int slots = kit_sprite_animation_slots();
    unsigned char masks[256];
    int sets_to_try[] = {0, 8, 143};
    for (unsigned int k = 0; k < sizeof sets_to_try / sizeof *sets_to_try; k++) {
        int r = sets_to_try[k];
        unsigned int sn = 0, cn = 0;
        unsigned char *sst = romfs_pak_entry("char/rom/rom_idx/UnitSst.rom_idx", "char/rom/pak/UnitSst.pak", r, &sn);
        unsigned char *cg = romfs_pak_entry("char/rom/rom_idx/UnitCg.rom_idx", "char/rom/pak/UnitCg.pak", r, &cn);
        CHECK(sst && cg && slots > 0 && slots <= 256);
        if (!sst || !cg || slots <= 0 || slots > 256) {
            free(sst);
            free(cg);
            continue;
        }
        for (int a = 0; a < slots; a++)
            masks[a] = (unsigned char)kit_sprite_layer_mask(r, a);
        int frames = -1, layers = -1, want_layers = 0;
        for (int a = 0; a < slots; a++)
            for (int b = 0; b < 8; b++)
                want_layers += masks[a] >> b & 1;
        CHECK(kit_sprite_parse(sst, sn, cg, cn, masks, slots, &frames, &layers) == 0);
        CHECK(frames == kit_sprite_frame_count(r) && layers == want_layers);
        /* truncations of each buffer, in copies of the exact size so ASan
         * sees a read past them: every one fails until the data the set
         * needs is all there, and only padding follows it (0-15 zero bytes
         * to the SST's 16-byte step, 0-3 after the last Cg stream;
         * sprites.md) */
        int sst_ok = truncations(sst, sn, cg, cn, masks, slots, 0);
        int cg_ok = truncations(sst, sn, cg, cn, masks, slots, 1);
        CHECK(sst_ok >= 0 && sn - (unsigned int)sst_ok < 16);
        CHECK(cg_ok >= 0 && cn - (unsigned int)cg_ok < 4);
        CHECK(kit_sprite_parse(sst, sn, cg, cn, masks, 0, &frames, &layers) == -1 && frames == 0);
        CHECK(kit_sprite_parse(NULL, sn, cg, cn, masks, slots, NULL, NULL) == -1);
        /* corrupted bytes: no crash (ASan), any result */
        unsigned int seed = 12345u + (unsigned int)r;
        for (int i = 0; i < 300; i++) {
            unsigned char *t = malloc(sn);
            memcpy(t, sst, sn);
            for (int j = 0; j < 4; j++) {
                seed = seed * 1103515245u + 12345u;
                t[(seed >> 8) % sn] ^= (unsigned char)(seed >> 3 | 1);
            }
            kit_sprite_parse(t, sn, cg, cn, masks, slots, NULL, NULL);
            free(t);
        }
        /* a cyclic tree: node 0's children point back at node 0 */
        unsigned char *t = malloc(sn);
        memcpy(t, sst, sn);
        t[4] = t[6] = 0, t[5] = t[7] = 0;
        t[0] = 0x01, t[1] = 0x00;   /* key 1 matches nothing the walk wants */
        CHECK(kit_sprite_parse(t, sn, cg, cn, masks, slots, NULL, NULL) == -1);
        free(t);
        free(sst);
        free(cg);
    }
}

/* ------------------------------------------------------------- drawing */

/* A one-layer animation step of SET drawn alone equals its frame image
 * blitted at the origin; also mirrored (caller flip X) and clipped. */
static int draw_cases;

static void mirrored(const UiImage *img, KitBitmap *out)
{
    kit_bitmap_new(out, img->w, img->h);
    for (int y = 0; y < img->h; y++)
        for (int x = 0; x < img->w; x++)
            out->px[y * img->w + x] = img->px[y * img->w + img->w - 1 - x];
}

static void draw_check(int set)
{
    int slots = kit_sprite_animation_slots();
    for (int a = 0; a < slots; a++) {
        if ((kit_sprite_layer_mask(set, a) & 15) != 1)   /* bank 0: layer 0 only */
            continue;
        KitSpriteLayer ly;
        kit_sprite_layer(set, a, 0, 0, &ly);
        for (int t = 0; t < ly.length; t += 3) {
            KitSpriteStep st;
            KitSpriteCommand cmd;
            kit_sprite_step(set, a, 0, 0, (unsigned int)t, 1, &st);
            kit_sprite_command(set, a, 0, 0, st.command, &cmd);
            if (!st.shown || (cmd.flags & 6) || ly.alpha_reduction)
                continue;
            UiImage img;
            int ax, ay;
            if (kit_sprite_frame_image(set, st.frame, 0, &img, &ax, &ay) != 0)
                continue;
            /* the frame image uses the first op-1 palette of the frame:
             * compare only where the step shows that one */
            int first_pal = -1;
            for (int a2 = 0; a2 < slots && first_pal < 0; a2++)
                for (int b = 0; b < 2 && first_pal < 0; b++)
                    for (int l = 0; l < 4 && first_pal < 0; l++) {
                        KitSpriteLayer l2;
                        if (kit_sprite_layer(set, a2, b, l, &l2) != 0)
                            continue;
                        for (int i = 0; i < l2.commands; i++) {
                            KitSpriteCommand c2;
                            kit_sprite_command(set, a2, b, l, i, &c2);
                            if (c2.op == 1 && c2.frame == st.frame) {
                                first_pal = c2.palette;
                                break;
                            }
                        }
                    }
            if (first_pal != st.palette)
                continue;
            int x = 300, y = 200;
            canvas_clear(&canvas, 0);
            canvas_clear(&expect, 0);
            CHECK(kit_sprite_draw(&canvas, KIT_ALL, x, y, set, a, (unsigned int)t, 0, 0, kit_paint()) == 0);
            kit_image(&expect, KIT_ALL, x + cmd.x - ax, y + KIT_SPRITE_ORIGIN_Y + cmd.y - ay, &img, kit_paint());
            same_canvas(&canvas, &expect, "draw = frame image at the origin");
            /* bounds: the frame's box at the origin */
            UiRect bb;
            CHECK(kit_sprite_bounds(set, a, (unsigned int)t, 0, &bb) == 0);
            CHECK(bb.x == cmd.x - ax && bb.y == KIT_SPRITE_ORIGIN_Y + cmd.y - ay && bb.w == img.w && bb.h == img.h);
            /* mirrored: pixel x -> -x about the origin, offset negated */
            KitBitmap m;
            mirrored(&img, &m);
            canvas_clear(&canvas, 0);
            canvas_clear(&expect, 0);
            int flip_ok = set == 0x8f || (set >= 0x91 && set <= 0x98) ? 0 : 1;
            kit_sprite_draw(&canvas, KIT_ALL, x, y, set, a, (unsigned int)t, 0, KIT_SPRITE_FLIP_X, kit_paint());
            if (flip_ok)
                kit_image(&expect, KIT_ALL, x - cmd.x - (img.w - 1 - ax), y + KIT_SPRITE_ORIGIN_Y + cmd.y - ay, &m.img,
                          kit_paint());
            else
                kit_image(&expect, KIT_ALL, x + cmd.x - ax, y + KIT_SPRITE_ORIGIN_Y + cmd.y - ay, &img, kit_paint());
            same_canvas(&canvas, &expect, "mirrored draw");
            /* the same through the paint's flip */
            KitPaint pf = kit_paint();
            pf.flip = KIT_FLIP_X;
            canvas_clear(&canvas, 0);
            kit_sprite_draw(&canvas, KIT_ALL, x, y, set, a, (unsigned int)t, 0, 0, pf);
            same_canvas(&canvas, &expect, "mirrored by paint");
            kit_bitmap_free(&m);
            /* clipped: only the clip's pixels */
            UiRect clip = {x - 5, y - 30, 12, 20};
            canvas_clear(&canvas, 0);
            canvas_clear(&expect, 0);
            kit_sprite_draw(&canvas, clip, x, y, set, a, (unsigned int)t, 0, 0, kit_paint());
            kit_blit(&expect, clip, (UiRect){x + cmd.x - ax, y + KIT_SPRITE_ORIGIN_Y + cmd.y - ay, img.w, img.h}, &img,
                     (UiRect){0, 0, 0, 0}, kit_paint());
            same_canvas(&canvas, &expect, "clipped draw");
            draw_cases++;
            return;
        }
    }
}

/* 16:9: the whole 640x360 canvas is drawable, with no DS 256x192 clip.
 * A pose drawn at TX, TY equals the same pose drawn near the origin,
 * moved: pixels that land on the canvas are there, the rest are cut only
 * at the canvas edge. Returns the drawn pixels at x >= 256 or y >= 192. */
static Canvas near_origin;

static int translated(int set, int anim, unsigned int tick, int flags, int tx, int ty)
{
    const int x0 = 60, y0 = 70;
    canvas_clear(&near_origin, 0);
    canvas_clear(&canvas, 0);
    CHECK(kit_sprite_draw(&near_origin, KIT_ALL, x0, y0, set, anim, tick, 0, flags, kit_paint()) == 0);
    CHECK(kit_sprite_draw(&canvas, KIT_ALL, tx, ty, set, anim, tick, 0, flags, kit_paint()) == 0);
    int dx = tx - x0, dy = ty - y0, bad = 0, beyond_ds = 0, drawn = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            int sx = x - dx, sy = y - dy;
            unsigned int want = sx >= 0 && sy >= 0 && sx < UI_W && sy < UI_H ? near_origin.px[sy][sx] : 0;
            if (canvas.px[y][x] != want)
                bad++;
            if (canvas.px[y][x]) {
                drawn++;
                beyond_ds += x >= 256 || y >= 192;
            }
        }
    checks++;
    if (bad || !drawn) {
        printf("FAIL set %d anim %d drawn at %d,%d: %d pixels differ from the near-origin draw moved, %d drawn\n", set,
               anim, tx, ty, bad, drawn);
        failures++;
    }
    return beyond_ds;
}

static void wide_canvas(void)
{
    int sets_to_try[] = {0, 8, 143};
    for (unsigned int k = 0; k < sizeof sets_to_try / sizeof *sets_to_try; k++) {
        int set = sets_to_try[k];
        for (int n = 0; n < 3 && n < kit_sprite_animation_count(set); n++) {
            int a = kit_sprite_animation_id(set, n);
            for (int f = 0; f < 2; f++) {
                int flags = f ? KIT_SPRITE_DIRECTION(3) : 0;
                CHECK(translated(set, a, 5, flags, 400, 250) > 0);   /* fully inside, past the DS screen */
                CHECK(translated(set, a, 5, flags, 600, 340) > 0);   /* the bottom-right corner */
                CHECK(translated(set, a, 5, flags, 628, 375) > 0);   /* partly off the right and bottom edges */
                CHECK(translated(set, a, 5, flags, 256, 192) > 0);   /* across x 256 and y 192 */
                CHECK(translated(set, a, 5, flags, 630, 20) >= 0);   /* partly off the top */
            }
        }
    }
    /* a draw straddling x 256 / y 192 has pixels on both sides */
    int a = kit_sprite_animation_id(0, 0), left = 0, right = 0, above = 0, below = 0;
    canvas_clear(&canvas, 0);
    kit_sprite_draw(&canvas, KIT_ALL, 256, 192 + 20, 0, a, 0, 0, 0, kit_paint());
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (canvas.px[y][x]) {
                left += x < 256, right += x >= 256;
                above += y < 192, below += y >= 192;
            }
    CHECK(left > 0 && right > 0 && above > 0 && below > 0);
}

/* ------------------------------------------------------------- preview */

static void sheet(const char *path, const int *sets, int nsets, int layered)
{
    canvas_clear(&canvas, kit_rgba(40, 44, 60, 255));
    int cw = 64, ch = 60;
    for (int r = 0; r < nsets; r++) {
        int set = sets[r], col = 0;
        for (int n = 0; col < 9 && n < kit_sprite_animation_count(set); n++) {
            int a = kit_sprite_animation_id(set, n);
            int mask = kit_sprite_layer_mask(set, a);
            if (layered && !(mask & 0x0e))
                continue;
            int len = kit_sprite_length(set, a, 0);
            int ticks = layered ? 9 : 3;
            for (int k = 0; k < ticks && col < 9; k++, col++) {
                unsigned int t = (unsigned int)(len * k / ticks);
                int x = col * cw + cw / 2, y = r * ch + ch - 14;
                kit_fill(&canvas, KIT_ALL, (UiRect){col * cw + 1, r * ch + 1, cw - 2, ch - 2}, kit_rgba(60, 66, 88, 255));
                kit_sprite_draw(&canvas, (UiRect){col * cw + 1, r * ch + 1, cw - 2, ch - 2}, x, y, set, a, t, 0,
                                layered && (k & 1) ? KIT_SPRITE_BANK1 : 0, kit_paint());
            }
            if (layered)
                break;
        }
    }
    CHECK(kit_canvas_write_png(&canvas, KIT_ALL, path) == 0);
}

/* ------------------------------------------------------------------ main */

int main(int argc, char **argv)
{
    if (argc != 4) {
        fprintf(stderr, "usage: kit_sprite_test ORACLE_DIR ROM PREVIEW_DIR\n");
        return 2;
    }
    char path[700];
    unsigned int list_size;
    snprintf(path, sizeof path, "%s/sprite.txt", argv[1]);
    char *list = (char *)load(path, &list_size);
    if (!list) {
        printf("FAIL cannot read %s\n", path);
        return 1;
    }
    /* before a ROM: everything fails */
    CHECK(kit_sprite_set_count() == -1 && kit_sprite_frame_count(0) == -1);
    int s0 = 1, p0 = 1;
    CHECK(kit_sprite_unit(0, 0, 0, &s0, &p0) == -1 && s0 == 0 && p0 == 0);
    if (kit_open(argv[2]) != 0) {
        printf("FAIL kit_open %s\n", argv[2]);
        return 1;
    }
    bad_arguments();

    int sets = 0, frames = 0, layers = 0, units = 0, arts = 0, set_layers = 0, cur_set = -1;
    char want_line[256];
    for (char *line = strtok(list, "\n"); line; line = strtok(NULL, "\n")) {
        int r, g, w, h, ax, ay, np, a, b, l, cnt, alpha, fmt, len, pb, npal, nf, nids, nl, slots, i, s1, s2, p1, p2;
        char sha[64], loop[64], once[64], kind[16];
        snprintf(want_line, sizeof want_line, "%s", line);
        if (sscanf(line, "table %d %d", &r, &slots) == 2) {
            CHECK(kit_sprite_set_count() == r);
            CHECK(kit_sprite_animation_slots() == slots);
        } else if (sscanf(line, "set %d %d %d %d %63s %d %d %d", &r, &fmt, &pb, &npal, sha, &nf, &nids, &nl) == 8) {
            if (cur_set >= 0)
                CHECK(set_layers == 0);   /* every layer of the last set was listed */
            cur_set = r;
            sets++;
            int ok = kit_sprite_format(r) == fmt && kit_sprite_palette_count(r) == npal &&
                     kit_sprite_frame_count(r) == nf && kit_sprite_animation_count(r) == nids;
            Sha1 s;
            sha1_init(&s);
            int ncol = kit_sprite_palette_colors(r);
            unsigned int colours[256];
            for (int p = 0; p < npal; p++) {
                ok &= kit_sprite_palette(r, p, colours, 256) == ncol;
                for (int c = 0; c < ncol; c++) {
                    unsigned char by[4] = {colours[c] & 255, colours[c] >> 8 & 255, colours[c] >> 16 & 255,
                                           colours[c] >> 24};
                    sha1_update(&s, by, 4);
                }
            }
            char got[41];
            sha1_hex(&s, got);
            ok &= strcmp(got, sha) == 0;
            ok &= kit_sprite_palette_bytes(r) == (fmt == 1 ? 0x10 : fmt == 2 ? 0x100 : 0x40);
            int count = 0;
            for (int an = 0; an < kit_sprite_animation_slots(); an++)
                for (int bit = 0; bit < 8; bit++)
                    count += kit_sprite_layer_mask(r, an) >> bit & 1;
            ok &= count == nl;
            set_layers = nl;
            checks++;
            if (!ok) {
                printf("FAIL %s: format %d, palettes %d, frames %d, ids %d, layers %d, palette sha %s\n", want_line,
                       kit_sprite_format(r), kit_sprite_palette_count(r), kit_sprite_frame_count(r),
                       kit_sprite_animation_count(r), count, got);
                failures++;
            }
            if (r % 8 == 0)
                draw_check(r);
        } else if (sscanf(line, "frame %d %d %d %d %d %d %d %63s", &r, &g, &w, &h, &ax, &ay, &np, sha) == 8) {
            frames++;
            UiImage img;
            int gx = -1, gy = -1;
            int ok = kit_sprite_frame_image(r, g, 0, &img, &gx, &gy) == 0 && img.w == w && img.h == h && gx == ax &&
                     gy == ay && kit_sprite_frame_pieces(r, g, NULL, 0) == np;
            char got[41] = "";
            if (ok) {
                sha1_pixels(img.px, w * h, got);
                ok = strcmp(got, sha) == 0;
                UiImage again;
                ok &= kit_sprite_frame_image(r, g, 0, &again, NULL, NULL) == 0 && again.px == img.px;   /* cached */
            }
            checks++;
            if (!ok) {
                printf("FAIL %s: %dx%d origin %d,%d sha %s\n", want_line, img.w, img.h, gx, gy, got);
                failures++;
            }
        } else if (sscanf(line, "layer %d %d %d %d %d %d %d %d %63s %63s", &r, &a, &b, &l, &cnt, &alpha, &fmt, &len,
                          loop, once) == 10) {
            layers++;
            set_layers--;
            KitSpriteLayer ly;
            int ok = kit_sprite_layer(r, a, b, l, &ly) == 0 && ly.commands == cnt && ly.alpha_reduction == alpha &&
                     ly.format == fmt && ly.length == len && (kit_sprite_layer_mask(r, a) >> (l + 4 * b) & 1);
            char got_loop[41] = "-", got_once[41] = "-";
            if (ok && strcmp(loop, "-") != 0) {
                step_hash(r, a, b, l, 1, 2 * len + 3, got_loop);
                ok &= strcmp(got_loop, loop) == 0;
            }
            if (ok && strcmp(once, "-") != 0) {
                step_hash(r, a, b, l, 0, len + 3, got_once);
                ok &= strcmp(got_once, once) == 0;
            }
            checks++;
            if (!ok) {
                printf("FAIL %s: commands %d alpha %d format %d length %d, loop %s once %s\n", want_line, ly.commands,
                       ly.alpha_reduction, ly.format, ly.length, got_loop, got_once);
                failures++;
            }
        } else if (sscanf(line, "unit %15s %d %d %d %d %d", kind, &i, &s1, &s2, &p1, &p2) == 6) {
            int tmpl = strcmp(kind, "template") == 0;
            if (tmpl && i == 0)
                continue;   /* template 0 means "no template": the type table */
            units++;
            int set, pal, eset, epal;
            int ok = kit_sprite_unit(tmpl ? i : 0, tmpl ? 0 : i, 0, &set, &pal) == 0 &&
                     kit_sprite_unit(tmpl ? i : 0, tmpl ? 0 : i, 1, &eset, &epal) == 0 && set == s1 && eset == s2 &&
                     pal == p1 && epal == p2;
            checks++;
            if (!ok) {
                printf("FAIL %s: %d %d %d %d\n", want_line, set, eset, pal, epal);
                failures++;
            }
        } else if (sscanf(line, "unitart %15s %d %d %d %d %d", kind, &i, &s1, &s2, &p1, &p2) == 6) {
            int tmpl = strcmp(kind, "template") == 0;
            if (tmpl && i == 0)
                continue;
            int face, eface, top, etop, only = -1;
            int ok = kit_sprite_unit_art(tmpl ? i : 0, tmpl ? 0 : i, 0, &face, &top) == 0 &&
                     kit_sprite_unit_art(tmpl ? i : 0, tmpl ? 0 : i, 1, &eface, &etop) == 0 && face == s1 && eface == s2 &&
                     top == (p1 ? p1 - 1 : 0) && etop == (p2 ? p2 - 1 : 0) &&
                     kit_sprite_unit_art(tmpl ? i : 0, tmpl ? 0 : i, 0, NULL, NULL) == 0 &&
                     kit_sprite_unit_art(tmpl ? i : 0, tmpl ? 0 : i, 0, &only, NULL) == 0 && only == s1;
            checks++;
            arts += face != 0;
            if (!ok) {
                printf("FAIL %s: %d %d %d %d\n", want_line, face, eface, top, etop);
                failures++;
            }
        } else {
            printf("FAIL unknown oracle line: %s\n", line);
            failures++;
        }
    }
    CHECK(set_layers == 0);
    CHECK(sets > 300 && frames > 6000 && layers > 17000 && units > 200);
    CHECK(draw_cases >= 10);
    /* clamped indexes, as UnitTemplate_GetData / UnitType_GetData */
    int sa, pa, sb, pb2;
    {
        /* faces are real face ids and the clamps match kit_sprite_unit's */
        int fa, fb, ma, mb;
        CHECK(arts > 100);
        CHECK(kit_sprite_unit_art(0, 500, 0, &fa, &ma) == 0 && kit_sprite_unit_art(0, 162, 0, &fb, &mb) == 0 && fa == fb && ma == mb);
        CHECK(kit_sprite_unit_art(900, 0, 1, &fa, &ma) == 0 && kit_sprite_unit_art(113, 0, 1, &fb, &mb) == 0 && fa == fb && ma == mb);
    }
    CHECK(kit_sprite_unit(0, 500, 0, &sa, &pa) == 0 && kit_sprite_unit(0, 162, 0, &sb, &pb2) == 0 && sa == sb && pa == pb2);
    CHECK(kit_sprite_unit(0, -3, 0, &sa, &pa) == 0 && kit_sprite_unit(0, 0, 0, &sb, &pb2) == 0 && sa == sb);

    /* direction helper and flip-ignoring sets */
    CHECK(KIT_SPRITE_DIRECTION(0) == 0 && KIT_SPRITE_DIRECTION(1) == KIT_SPRITE_BANK1 &&
          KIT_SPRITE_DIRECTION(2) == KIT_SPRITE_FLIP_X && KIT_SPRITE_DIRECTION(3) == (KIT_SPRITE_BANK1 | KIT_SPRITE_FLIP_X));

    wide_canvas();
    bad_data(NULL);

    /* the cache drops everything when asked; images come back equal */
    UiImage before, after;
    CHECK(kit_sprite_frame_image(5, 0, 0, &before, NULL, NULL) == 0);
    char h1[41], h2[41];
    sha1_pixels(before.px, before.w * before.h, h1);
    kit_sprite_reset();
    CHECK(kit_sprite_frame_image(5, 0, 0, &after, NULL, NULL) == 0);
    sha1_pixels(after.px, after.w * after.h, h2);
    CHECK(strcmp(h1, h2) == 0);

    /* preview sheets: six sets each, three animations at three ticks;
     * then layered animations at nine ticks, banks alternating */
    static const int a_sets[] = {0, 8, 31, 50, 70, 100}, b_sets[] = {143, 154, 200, 250, 290, 320};
    static const int c_sets[] = {8, 31, 1, 2, 3, 4};
    snprintf(path, sizeof path, "%s/kit_sprite_preview_1.png", argv[3]);
    sheet(path, a_sets, 6, 0);
    snprintf(path, sizeof path, "%s/kit_sprite_preview_2.png", argv[3]);
    sheet(path, b_sets, 6, 0);
    snprintf(path, sizeof path, "%s/kit_sprite_preview_layers.png", argv[3]);
    sheet(path, c_sets, 6, 1);

    printf("kit_sprite_test: %d sets, %d frames, %d layers, %d units, %d draw cases; %d checks, %d failures\n", sets,
           frames, layers, units, draw_cases, checks, failures);
    free(list);
    return failures != 0;
}
