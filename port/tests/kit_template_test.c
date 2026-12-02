/* Scene templates (kit_template.h) and the animated PNG recorder
 * (kit_record.h). The template checks need no ROM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_record.h"
#include "kit_scene.h"
#include "kit_template.h"
#include "kit_actor.h"
#include "kit_vfx.h"
#include "kit_fx.h"
#include "kit_textfit.h"
#include "kit_theme.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            printf("FAIL %s:%d: ", __FILE__, __LINE__); \
            printf(__VA_ARGS__); \
            printf("\n"); \
        } \
    } while (0)

static Canvas a, b;

static const KitVar vars[] = {{"name", "Adelle"}, {"hp", "37"}, {"x", "-12"}, {"hex", "0x10"}, {"word", "abc"},
                              {"empty", ""}, {"tick", "5"}, {NULL, "skip"}, {"nul", NULL}};
enum { NVARS = 9 };

static void eval_is(const char *expr, unsigned int tick, long long want)
{
    long long v = -999;
    int rc = kit_template_eval(expr, vars, NVARS, tick, &v);
    CHECK(rc == 0 && v == want, "%s = %lld (rc %d), want %lld", expr, v, rc, want);
}

static void eval_fails(const char *expr)
{
    long long v = -999;
    CHECK(kit_template_eval(expr, vars, NVARS, 0, &v) != 0 && v == 0, "%s must fail (got %lld)", expr, v);
}

static void expands(const char *source, unsigned int tick, const char *want, int want_errors)
{
    int errors = -1;
    char *s = kit_template_expand(source, vars, NVARS, tick, &errors);
    CHECK(s && strcmp(s, want) == 0 && errors == want_errors, "expand [%s] = [%s] with %d errors, want [%s] with %d", source,
          s ? s : "(null)", errors, want, want_errors);
    free(s);
}

static void test_eval(void)
{
    eval_is("1 + 2 * 3", 0, 7);
    eval_is("(1 + 2) * 3", 0, 9);
    eval_is("7 / 2", 0, 3);
    eval_is("7 % 4", 0, 3);
    eval_is("-7 / 2", 0, -3);
    eval_is("- - 4", 0, 4);
    eval_is("0x10 + hex", 0, 32);
    eval_is("hp + x", 0, 25);
    eval_is("tick", 99, 5); /* the host's variable hides the built-in */
    eval_is("width - height", 0, 280);
    eval_is("3 < 4", 0, 1);
    eval_is("3 >= 4", 0, 0);
    eval_is("2 == 2", 0, 1);
    eval_is("2 != 2", 0, 0);
    eval_is("1 + 2 <= 3", 0, 1);
    eval_is("min(3, -4)", 0, -4);
    eval_is("max(3, -4)", 0, 3);
    eval_is("abs(-9)", 0, 9);
    eval_is("clamp(15, 0, 10)", 0, 10);
    eval_is("clamp(-5, 0, 10)", 0, 0);
    eval_is("clamp(5, 0, 10)", 0, 5);
    eval_is("if(hp < 40, 1, 2)", 0, 1);
    eval_is("if(0, 1, 2)", 0, 2);
    eval_is("lerp(100, 200, 0, 10)", 0, 100);
    eval_is("lerp(100, 200, 5, 10)", 0, 150);
    eval_is("lerp(100, 200, 10, 10)", 0, 200);
    eval_is("lerp(100, 200, -3, 10)", 0, 100);
    eval_is("lerp(100, 200, 99, 10)", 0, 200);
    eval_is("lerp(100, 200, 3, 0)", 0, 200);
    eval_is("lerp(200, 100, 5, 10)", 0, 150);
    eval_is("ease(0, 100, 0, 10)", 0, 0);
    eval_is("ease(0, 100, 10, 10)", 0, 100);
    eval_is("ease(0, 100, 5, 10)", 0, 75);
    eval_is("back(0, 100, 0, 20)", 0, 0);
    eval_is("back(0, 100, 15, 20)", 0, 110);
    eval_is("back(0, 100, 20, 20)", 0, 100);
    eval_is("ping(0, 32, 4)", 0, 0);
    eval_is("ping(16, 32, 4)", 0, 4);
    eval_is("ping(8, 32, 4)", 0, 2);
    eval_is("ping(24, 32, 4)", 0, 2);
    eval_is("ping(32, 32, 4)", 0, 0);
    eval_is("ping(-8, 32, 4)", 0, 2);
    eval_is("ping(5, 0, 4)", 0, 0);
    eval_is("loop(70, 60)", 0, 10);
    eval_is("loop(-10, 60)", 0, 50);
    eval_is("step(70, 24)", 0, 2);
    eval_is("step(-1, 24)", 0, -1);
    eval_is("lerp(0, min(hp, 10) * 2, 1, 2)", 0, 10);
    /* every ramp stays between its ends (ease) and ends on its target */
    for (int t = -5; t <= 45; t++) {
        char expr[64];
        long long v = 0, w = 0;
        snprintf(expr, sizeof expr, "ease(-240, 16, %d, 40)", t);
        CHECK(kit_template_eval(expr, NULL, 0, 0, &v) == 0 && v >= -240 && v <= 16, "%s in range (%lld)", expr, v);
        snprintf(expr, sizeof expr, "ease(-240, 16, %d, 40)", t + 1);
        CHECK(kit_template_eval(expr, NULL, 0, 0, &w) == 0 && w >= v, "ease never moves back at %d", t);
        snprintf(expr, sizeof expr, "back(-240, 16, %d, 40)", t);
        CHECK(kit_template_eval(expr, NULL, 0, 0, &v) == 0 && v >= -240 && v <= 16 + 26, "%s bounded (%lld)", expr, v);
    }
    /* huge values clamp instead of overflowing */
    long long v = 0;
    CHECK(kit_template_eval("999999999999 * 999999999999 * 999999999999", NULL, 0, 0, &v) == 0 && v == (1LL << 40), "product clamps");
    CHECK(kit_template_eval("0 - 999999999999 * 999999999999 - 999999999999999999", NULL, 0, 0, &v) == 0 && v == -(1LL << 40), "sum clamps");
    CHECK(kit_template_eval("99999999999999999999999999999", NULL, 0, 0, &v) == 0 && v == (1LL << 40), "literal clamps");
    eval_fails("");
    eval_fails("1 +");
    eval_fails("(1");
    eval_fails("1 2");
    eval_fails("1 / 0");
    eval_fails("1 % 0");
    eval_fails("missing + 1");
    eval_fails("word + 1");
    eval_fails("empty");
    eval_fails("nul");
    eval_fails("min(1)");
    eval_fails("min(1, 2, 3)");
    eval_fails("nosuch(1)");
    eval_fails("lerp(1, 2, 3, 4, 5)");
    eval_fails("loop(1, 0)");
    eval_fails("step(1, 0)");
    eval_is("wave(0, 40, 10)", 0, 0);
    eval_is("wave(10, 40, 10)", 0, 10);
    eval_is("wave(30, 40, 10)", 0, -10);
    eval_is("wave(-10, 40, 10)", 0, -10);
    eval_is("hop(0, 20, 16)", 0, 0);
    eval_is("hop(10, 20, 16)", 0, 16);
    eval_is("hop(30, 20, 16)", 0, 16);
    eval_is("hop(20, 20, 16)", 0, 0);
    eval_is("rand(7, 10) == rand(7, 10)", 0, 1);
    eval_is("rand(7, 1)", 0, 0);
    eval_is("rand(1, 1000) != rand(2, 1000)", 0, 1);
    eval_is("clamp(rand(tick, 5), 0, 4) == rand(tick, 5)", 33, 1);
    eval_is("shake(-1, 10, 5)", 0, 0);
    eval_is("shake(10, 10, 5)", 0, 0);
    eval_is("abs(shake(tick, 10, 5)) <= 5", 3, 1);
    eval_is("shake(tick, 10, 5) == shake(tick, 10, 5)", 4, 1);
    eval_is("shake(2, 10, 0)", 0, 0);
    eval_fails("wave(1, 0, 5)");
    eval_fails("hop(1, -3, 5)");
    eval_fails("rand(1, 0)");
    eval_fails("wave(1, 2)");
    eval_fails("1 ; 2");
    eval_fails("min(1, 2");
    char deep[400];
    memset(deep, '(', 150);
    strcpy(deep + 150, "1");
    eval_fails(deep);
    memset(deep, '-', 150);
    strcpy(deep + 150, "1");
    eval_fails(deep);
    CHECK(kit_template_eval(NULL, NULL, 0, 0, &v) != 0 && kit_template_eval("1", NULL, 0, 0, NULL) != 0, "null arguments");
    CHECK(kit_template_eval("1 + tick", NULL, -5, 7, &v) == 0 && v == 8, "built-in tick without variables");
}

static void test_expand(void)
{
    expands("plain text\nsecond line\n", 0, "plain text\nsecond line\n", 0);
    expands("", 0, "", 0);
    expands("$name and ${name}!", 0, "Adelle and Adelle!", 0);
    expands("${name}s", 0, "Adelles", 0);
    expands("$names", 0, "", 1);
    expands("cost $$5 $", 0, "cost $5 $", 0);
    expands("$ 5 and $9", 0, "$ 5 and $9", 0);
    expands("${missing|none} ${name|none} ${missing|}", 0, "none Adelle ", 0);
    expands("$missing|", 0, "|", 1);
    expands("${name", 0, "${name", 1);   /* unclosed: kept as written */
    expands("${}", 0, "${}", 1);
    expands("x=$(hp * 2) y=$(tick)", 0, "x=74 y=5", 0);
    expands("$(width / 2)", 3, "320", 0);
    expands("$(1 +) after", 0, "0 after", 1);
    expands("$(1 + 2", 0, "", 1);
    expands("$(1\n+ 2)", 0, "\n+ 2)", 1); /* an expression does not cross a line */
    expands("$(lerp(0, ${missing|10}, 1, 2)) $(${hp} + $x)", 0, "5 25", 0);
    expands("$(1 + $missing)", 0, "0", 1);
    expands("$empty$nul.", 0, ".", 0);
    expands("$(if(hp < 40, ease(0, 100, 5, 10), 0))", 0, "75", 0);
    int errors = 7;
    char *s = kit_template_expand("$tick", NULL, 0, 123, &errors);
    CHECK(s && strcmp(s, "123") == 0 && errors == 0, "built-in tick");
    free(s);
    CHECK(kit_template_expand(NULL, vars, NVARS, 0, &errors) == NULL, "no source");
    s = kit_template_expand("$name", vars, NVARS, 0, NULL);
    CHECK(s && strcmp(s, "Adelle") == 0, "errors may be NULL");
    free(s);
    /* a long source and many expansions */
    size_t n = 20000;
    char *big = malloc(n * 8 + 1), *want = malloc(n * 8 + 1);
    big[0] = want[0] = 0;
    for (size_t i = 0; i < n; i++)
        memcpy(big + i * 8, "$(1+2)\n ", 8), memcpy(want + i * 3, "3\n ", 3);
    big[n * 8] = 0, want[n * 3] = 0;
    s = kit_template_expand(big, NULL, 0, 0, &errors);
    CHECK(s && strcmp(s, want) == 0 && errors == 0, "20000 expansions");
    free(s), free(big), free(want);
}

static void test_draw(void)
{
    char error[256];
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    int failed = kit_template_draw(&a, KIT_ALL, "fill $(lerp(600, 500, tick, 10)) 300 ${w|20} $(hp) #ff0000\n", NULL, 0, 5, error,
                                   sizeof error);
    kit_scene_draw(&b, KIT_ALL, "fill 550 300 20 0 #ff0000\n", 5, NULL, 0);
    CHECK(failed == 1 && memcmp(&a, &b, sizeof a) == 0 && error[0], "a failed value is counted (%d: %s)", failed, error);
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    failed = kit_template_draw(&a, KIT_ALL, "fill $(lerp(600, 500, tick, 10)) 300 ${w|20} $(hp) #ff0000\n", vars, NVARS, 99, error,
                               sizeof error);
    kit_scene_draw(&b, KIT_ALL, "fill 550 300 20 37 #ff0000\n", 0, NULL, 0);
    CHECK(failed == 0 && memcmp(&a, &b, sizeof a) == 0 && a.px[310][555] != 0, "template draw = the expanded scene (%d)", failed);
    /* the tick animates: a box crossing the 16:9 canvas, past x 256 */
    int last = -1;
    for (unsigned int tick = 0; tick <= 60; tick += 10) {
        canvas_clear(&a, 0);
        CHECK(kit_template_draw(&a, KIT_ALL, "fill $(lerp(0, 600, tick, 60)) 200 8 8 #00ff00\n", NULL, 0, tick, NULL, 0) == 0, "tick %u", tick);
        int x = -1;
        for (int i = 0; i < UI_W && x < 0; i++)
            if (a.px[200][i])
                x = i;
        CHECK(x == (int)tick * 10 && x > last, "box at %d on tick %u", x, tick);
        last = x;
    }
    CHECK(kit_template_draw(&a, KIT_ALL, NULL, NULL, 0, 0, error, sizeof error) == -1, "no source");
    CHECK(kit_template_draw_file(&a, KIT_ALL, "/nonexistent/x.kit", NULL, 0, 0, error, sizeof error) == -1, "no file");
    CHECK(kit_template_draw_file(&a, KIT_ALL, NULL, NULL, 0, 0, NULL, 0) == -1, "no path");
}

static unsigned int be32(const unsigned char *p)
{
    return (unsigned int)p[0] << 24 | (unsigned int)p[1] << 16 | (unsigned int)p[2] << 8 | p[3];
}

/* Walk the file's chunks: CRCs right, the APNG order and counts, and the
 * first and last frames' pixels decoded back. */
static void check_apng(const char *path, int w, int h, int scale, int ticks, int frames, const Canvas *first, const Canvas *final, int ox, int oy)
{
    FILE *f = fopen(path, "rb");
    CHECK(f != NULL, "%s exists", path);
    if (!f)
        return;
    static unsigned char buf[8 << 20];
    size_t n = fread(buf, 1, sizeof buf, f);
    fclose(f);
    CHECK(n > 8 && n < sizeof buf && memcmp(buf, "\x89PNG\r\n\x1a\n", 8) == 0, "signature");
    size_t at = 8;
    int fctl = 0, idat = 0, fdat = 0, actl = 0, iend = 0, crc_bad = 0, order_bad = 0;
    unsigned int sequence = 0;
    size_t raw_size = (size_t)h * scale * (1 + (size_t)w * scale * 4);
    unsigned char *raw = malloc(raw_size);
    while (at + 12 <= n && !iend) {
        unsigned int size = be32(buf + at);
        const unsigned char *type = buf + at + 4, *data = type + 4;
        if (at + 12 + size > n) {
            order_bad++;
            break;
        }
        crc_bad += be32(data + size) != (unsigned int)crc32(crc32(0, type, 4), data, size);
        if (memcmp(type, "IHDR", 4) == 0)
            CHECK(at == 8 && size == 13 && be32(data) == (unsigned int)(w * scale) && be32(data + 4) == (unsigned int)(h * scale) &&
                      data[8] == 8 && data[9] == 6, "IHDR");
        else if (memcmp(type, "acTL", 4) == 0) {
            actl++;
            CHECK(be32(data) == (unsigned int)frames && be32(data + 4) == 0 && !fctl && !idat, "acTL says %u frames", be32(data));
        }
        else if (memcmp(type, "fcTL", 4) == 0) {
            order_bad += be32(data) != sequence++;
            CHECK(size == 26 && be32(data + 4) == (unsigned int)(w * scale) && be32(data + 8) == (unsigned int)(h * scale) &&
                      be32(data + 12) == 0 && be32(data + 16) == 0 && (data[20] << 8 | data[21]) == ticks &&
                      (data[22] << 8 | data[23]) == 60 && data[24] == 0 && data[25] == 0, "fcTL %d", fctl);
            fctl++;
        } else if (memcmp(type, "IDAT", 4) == 0 || memcmp(type, "fdAT", 4) == 0) {
            int later = type[0] == 'f';
            if (later)
                order_bad += be32(data) != sequence++, fdat++;
            else
                idat++, order_bad += fctl != 1;
            int index = fctl - 1;
            const Canvas *want = index == 0 ? first : index == frames - 1 ? final : NULL;
            uLongf got = (uLongf)raw_size;
            int rc = uncompress(raw, &got, data + (later ? 4 : 0), size - (later ? 4 : 0));
            CHECK(rc == Z_OK && got == raw_size, "frame %d inflates", index);
            if (want && rc == Z_OK) {
                int wrong = 0;
                for (int y = 0; y < h * scale; y++) {
                    const unsigned char *row = raw + (size_t)y * (1 + (size_t)w * scale * 4);
                    wrong += row[0] != 0;
                    for (int x = 0; x < w * scale; x++) {
                        int sx = ox + x / scale, sy = oy + y / scale;
                        unsigned int v = sx >= 0 && sy >= 0 && sx < UI_W && sy < UI_H ? want->px[sy][sx] : 0;
                        const unsigned char *p = row + 1 + (size_t)x * 4;
                        /* the test canvases are opaque or clear, so no unpremultiply rounding */
                        unsigned int got_px = (unsigned int)p[3] << 24 | (unsigned int)p[2] << 16 | (unsigned int)p[1] << 8 | p[0];
                        wrong += got_px != v;
                    }
                }
                CHECK(wrong == 0, "frame %d pixels (%d wrong)", index, wrong);
            }
        } else if (memcmp(type, "IEND", 4) == 0) {
            iend = 1;
            CHECK(size == 0 && at + 12 == n, "IEND ends the file");
        }
        else
            order_bad++;
        at += 12 + size;
    }
    free(raw);
    CHECK(iend && actl == 1 && fctl == frames && idat == 1 && fdat == frames - 1 && !crc_bad && !order_bad,
          "%s: %d fcTL, %d IDAT, %d fdAT, %d bad CRCs, %d out of order", path, fctl, idat, fdat, crc_bad, order_bad);
}

static void paint(Canvas *c, int k)
{
    canvas_clear(c, 0);
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if ((x + y + k * 7) % 5 != 0)
                c->px[y][x] = 0xff000000u | (unsigned int)((x * 3 + k) & 0xff) << 16 | (unsigned int)((y * 5) & 0xff) << 8 |
                              (unsigned int)((x ^ y ^ k) & 0xff);
}

static void test_record(const char *dir)
{
    char path[512];
    static Canvas first, final;
    static const struct {
        int w, h, scale, ticks, frames, x, y;
    } cases[] = {{UI_W, UI_H, 1, 2, 4, 0, 0}, {64, 48, 3, 1, 1, 300, 200}, {40, 30, 2, 7, 3, 620, 345}, {16, 16, 6, 600, 2, -8, -8}};
    for (int k = 0; k < 4; k++) {
        snprintf(path, sizeof path, "%s/record-%d.png", dir, k);
        KitRecorder *r = kit_record_begin(path, cases[k].w, cases[k].h, cases[k].scale, cases[k].ticks);
        CHECK(r != NULL && kit_record_count(r) == 0, "begin %d", k);
        for (int i = 0; i < cases[k].frames; i++) {
            paint(&a, i + k);
            if (i == 0)
                first = a;
            if (i == cases[k].frames - 1)
                final = a;
            CHECK(kit_record_frame(r, &a, cases[k].x, cases[k].y) == 0 && kit_record_count(r) == i + 1, "frame %d of %d", i, k);
        }
        CHECK(kit_record_end(r) == 0, "end %d", k);
        check_apng(path, cases[k].w, cases[k].h, cases[k].scale, cases[k].ticks, cases[k].frames, &first, &final, cases[k].x, cases[k].y);
    }
    snprintf(path, sizeof path, "%s/record-bad.png", dir);
    CHECK(kit_record_begin(NULL, 10, 10, 1, 1) == NULL && kit_record_begin(path, 0, 10, 1, 1) == NULL &&
              kit_record_begin(path, UI_W + 1, 10, 1, 1) == NULL && kit_record_begin(path, 10, 10, 0, 1) == NULL &&
              kit_record_begin(path, 10, 10, 7, 1) == NULL && kit_record_begin(path, 10, 10, 1, 0) == NULL &&
              kit_record_begin("/nonexistent/dir/x.png", 10, 10, 1, 1) == NULL, "bad begins");
    KitRecorder *r = kit_record_begin(path, 10, 10, 1, 1);
    CHECK(r && kit_record_frame(r, NULL, 0, 0) != 0 && kit_record_frame(NULL, &a, 0, 0) != 0, "bad frames");
    CHECK(kit_record_end(r) != 0, "no frames is not a finished file");
    CHECK(kit_record_end(NULL) != 0 && kit_record_count(NULL) == 0, "null recorder");
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: kit_template_test OUT_DIR [ROM EXAMPLES_DIR]\n");
        return 2;
    }
    test_eval();
    test_expand();
    test_draw();
    test_record(argv[1]);
    if (argc > 3 && kit_open(argv[2]) == 0) {
        /* the animated example: every frame draws without a failed line, frames differ, the variables reach the picture */
        char path[512], error[256];
        snprintf(path, sizeof path, "%s/motion.kit", argv[3]);
        static const KitVar who[] = {{"name", "Adelle"}, {"gil", "1840"}};
        static Canvas previous;
        int changed = 0;
        for (unsigned int tick = 0; tick <= 150; tick += 6) {
            canvas_clear(&a, 0);
            int failed = kit_template_draw_file(&a, KIT_ALL, path, who, 2, tick, error, sizeof error);
            CHECK(failed == 0, "motion.kit tick %u: %d failed: %s", tick, failed, error);
            changed += tick > 0 && memcmp(&a, &previous, sizeof a) != 0;
            previous = a;
        }
        CHECK(changed >= 20, "motion.kit moves (%d of 25 frames differ from the one before)", changed);
        canvas_clear(&b, 0);
        CHECK(kit_template_draw_file(&b, KIT_ALL, path, NULL, 0, 150, error, sizeof error) == 0, "defaults: %s", error);
        CHECK(memcmp(&a, &b, sizeof a) != 0, "the host's variables change the picture");
        /* the themed example in every theme: clean, each look different, and the theme does not leak out of the scene */
        snprintf(path, sizeof path, "%s/themed.kit", argv[3]);
        static const char *const names[] = {"game", "field", "dusk", "glass", "paper"};
        static Canvas looks[5];
        for (int i = 0; i < 5; i++) {
            KitVar theme = {"theme", names[i]};
            canvas_clear(&looks[i], 0);
            int themed_failed = kit_template_draw_file(&looks[i], KIT_ALL, path, &theme, 1, 200, error, sizeof error);
            CHECK(themed_failed == 0, "themed.kit as %s: %d failed: %s", names[i], themed_failed, error);
            for (int k = 0; k < i; k++)
                CHECK(memcmp(&looks[k], &looks[i], sizeof looks[i]) != 0, "themes %s and %s differ", names[k], names[i]);
            CHECK(kit_theme_current() == kit_theme(KIT_THEME_GAME), "the scene's theme ends with the scene");
        }
        {
            KitVar bad = {"theme", "nonesuch"};
            canvas_clear(&b, 0);
            CHECK(kit_template_draw_file(&b, KIT_ALL, path, &bad, 1, 200, error, sizeof error) == 1, "an unknown theme is one failed line");
            /* the new commands against the direct calls */
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            const char *scene = "fill 300 200 200 100 #336699\nfill 350 220 40 40 #ffcc00\n";
            kit_scene_draw(&a, KIT_ALL, scene, 0, NULL, 0), kit_scene_draw(&b, KIT_ALL, scene, 0, NULL, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "blur 300 200 200 100 radius=3 passes=2\nmosaic 300 200 50 50 4\ndesaturate 400 200 50 50 amount=200\n"
                                              "tint 450 200 50 50 #ff0000 amount=100\nvignette 300 250 200 50 inner=10 strength=200\n"
                                              "scanlines 300 200 200 100 strength=40\nshadow 520 300 60 30 blur=3 alpha=200\n", 0, error, sizeof error) == 0,
                  "effect commands: %s", error);
            kit_fx_blur(&b, KIT_ALL, (UiRect){300, 200, 200, 100}, 3, 2);
            kit_fx_mosaic(&b, KIT_ALL, (UiRect){300, 200, 50, 50}, 4);
            kit_fx_desaturate(&b, KIT_ALL, (UiRect){400, 200, 50, 50}, 200);
            kit_fx_tint(&b, KIT_ALL, (UiRect){450, 200, 50, 50}, 0xff0000ffu, 100);
            kit_fx_vignette(&b, KIT_ALL, (UiRect){300, 250, 200, 50}, 10, 200);
            kit_fx_scanlines(&b, KIT_ALL, (UiRect){300, 200, 200, 100}, 40);
            int differ = 0;
            for (int y = 200; y < 300; y++)
                differ += memcmp(&a.px[y][300], &b.px[y][300], 200 * 4) != 0;
            CHECK(differ == 0 && (a.px[320][540] >> 24) > 100 && a.px[290][540] == 0, "effect commands = the kit_fx calls (%d rows differ)", differ);
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "theme dusk\nsay 400 300 60 16 \"A long line that will not fit\" role=title fit=ellipsis\n"
                                              "bar 400 320 100 6 3 10\n", 0, error, sizeof error) == 0, "themed commands: %s", error);
            KitTextStyle st = kit_theme_text(kit_theme(KIT_THEME_DUSK), KIT_ROLE_TITLE, KIT_LEFT);
            kit_text_fitted(&b, KIT_ALL, (UiRect){400, 300, 60, 16}, "A long line that will not fit", &st, KIT_TEXT_ELLIPSIS, 0);
            kit_theme_gauge(&b, KIT_ALL, (UiRect){400, 320, 100, 6}, 3, 10, kit_theme(KIT_THEME_DUSK));
            CHECK(memcmp(&a, &b, sizeof a) == 0 && a.px[322][410] != 0, "say and bar = the themed calls");
            canvas_clear(&a, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "theme\nblur 0 0\nmosaic 0 0 10 10\ntint 0 0 10 10\nsay 0 0 10 10\nbar 0 0 10 10 1\nshadow 0 0 0 0\n"
                                              "say 0 0 50 16 \"{bad\"\nwindow 0 0\n", 0, error, sizeof error) == 9, "bad themed and effect commands fail");
        }
        /* sprites and effects from a scene */
        {
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "actor 300 200 8 1 palette=1 direction=2 scale=512 outline=#000000 flash=128 lift=6 trail=2 tdx=8\n"
                                              "glow 100 100 30 #ff8800 strength=200\nring 200 100 30 #ffffff thickness=4\n"
                                              "shockwave 100 250 60 #ffffff tick=8 duration=20\nrays 500 100 50 #ffee99 count=6 period=0\n"
                                              "particles 400 250 100 80 snow count=50 seed=4\nparticles 520 250 40 40 burst tick=10 add\n"
                                              "popup 300 60 77 kind=heal tick=20\npopup 380 60 \"Miss\" kind=miss tick=10\n", 5, error, sizeof error) == 0,
                  "sprite and effect commands: %s", error);
            KitActor actor = kit_actor(8, 1, 1, KIT_SPRITE_DIRECTION(2));
            actor.scale_x = actor.scale_y = 512, actor.outline = UI_RGBA(0, 0, 0, 255), actor.flash = 128, actor.lift = 6;
            actor.trail = 2, actor.trail_dx = 8;
            kit_actor_draw(&b, KIT_ALL, 300, 200, &actor, 5);
            kit_glow(&b, KIT_ALL, 100, 100, 30, UI_RGBA(255, 136, 0, 255), 200);
            kit_ring(&b, KIT_ALL, 200, 100, 30, 4, 0xffffffffu, 256);
            kit_shockwave(&b, KIT_ALL, 100, 250, 8, 20, 60, 0xffffffffu);
            kit_rays(&b, KIT_ALL, 500, 100, 50, 6, 5, 0, UI_RGBA(255, 238, 153, 255), 256);
            KitEmitter snow = kit_emitter(KIT_PARTICLE_SNOW, (UiRect){400, 250, 100, 80});
            snow.count = 50, snow.seed = 4;
            kit_particles(&b, KIT_ALL, &snow, 5);
            KitEmitter burst = kit_emitter(KIT_PARTICLE_BURST, (UiRect){520, 250, 40, 40});
            kit_particles(&b, KIT_ALL, &burst, 10);
            kit_popup_number(&b, KIT_ALL, 300, 60, 77, KIT_POPUP_HEAL, 20);
            kit_popup_text(&b, KIT_ALL, 380, 60, "Miss", 17, KIT_POPUP_MISS, 10);
            CHECK(memcmp(&a, &b, sizeof a) == 0 && a.px[100][100] != 0 && a.px[190][300] != 0, "sprite and effect commands = the direct calls");
            canvas_clear(&a, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "actor 300 200\nactor 300 200 99999 1\nglow 1 1 10\nring 1 1 10 red\nparticles 0 0 10 10 lava\n"
                                              "particles 0 0 10 10\npopup 5 5\nactor 300 200 8 1 outline=nope\n", 0, error, sizeof error) == 8,
                  "bad sprite and effect commands fail");
        }
        {
            const char *under = "gradient 0 0 640 360 #204060 #a06020\nfill 300 150 40 40 #ffffff\n";
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            kit_scene_draw(&a, KIT_ALL, under, 0, NULL, 0), kit_scene_draw(&b, KIT_ALL, under, 0, NULL, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "slash 320 170 40 #ffffff from=100 sweep=-300 tick=5 duration=12\nbolt 10 10 200 300 #88aaff seed=4\n"
                                              "bloom 200 100 240 160 threshold=150 radius=3 strength=200\nzoom 0 0 640 360 400 cx=100 cy=90\n"
                                              "aberration 0 180 640 180 2\nspeedlines 0 0 640 360 #ffffff cx=500 cy=200 inner=30 count=12 strength=99\n"
                                              "actor 100 300 8 1 gray=200 dissolve=100\n", 6, error, sizeof error) == 0, "camera and light commands: %s", error);
            kit_slash(&b, KIT_ALL, 320, 170, 40, 100, -300, 5, 12, 0xffffffffu);
            kit_bolt(&b, KIT_ALL, 10, 10, 200, 300, 4, UI_RGBA(136, 170, 255, 255), 256);
            kit_bloom(&b, KIT_ALL, (UiRect){200, 100, 240, 160}, 150, 3, 200);
            kit_zoom(&b, KIT_ALL, KIT_ALL, 100, 90, 400);
            kit_aberration(&b, KIT_ALL, (UiRect){0, 180, 640, 180}, 2);
            kit_speedlines(&b, KIT_ALL, KIT_ALL, 500, 200, 30, 12, 6, 0xffffffffu, 99);
            KitActor stone = kit_actor(8, 1, 0, 0);
            stone.gray = 200, stone.dissolve = 100;
            kit_actor_draw(&b, KIT_ALL, 100, 300, &stone, 6);
            CHECK(memcmp(&a, &b, sizeof a) == 0, "camera and light commands = the direct calls");
            canvas_clear(&a, 0);
            CHECK(kit_scene_draw(&a, KIT_ALL, "slash 1 1\nbolt 1 1 2 2\nbloom 1 1\nzoom 0 0 10 10\naberration 0 0 10\nspeedlines 0 0 10 10\n", 0, error,
                                 sizeof error) == 6, "bad camera and light commands fail");
        }
        /* the battle example: clean at every moment of its loop, and it moves */
        snprintf(path, sizeof path, "%s/battle.kit", argv[3]);
        for (unsigned int t = 0; t < 300; t += 7) {
            canvas_clear(&a, 0);
            int battle_failed = kit_template_draw_file(&a, KIT_ALL, path, NULL, 0, t, error, sizeof error);
            CHECK(battle_failed == 0, "battle.kit at %u: %d failed: %s", t, battle_failed, error);
            CHECK(t == 0 || memcmp(&a, &b, sizeof a) != 0, "battle.kit moves at %u", t);
            b = a;
        }
        /* the line-up example, with its defaults and with another sprite */
        snprintf(path, sizeof path, "%s/parade.kit", argv[3]);
        for (unsigned int t = 0; t < 160; t += 9) {
            KitVar other[] = {{"set", "20"}, {"anim", "0"}};
            canvas_clear(&a, 0);
            int parade_failed = kit_template_draw_file(&a, KIT_ALL, path, NULL, 0, t, error, sizeof error);
            CHECK(parade_failed == 0, "parade.kit at %u: %d failed: %s", t, parade_failed, error);
            parade_failed = kit_template_draw_file(&a, KIT_ALL, path, other, 2, t, error, sizeof error);
            CHECK(parade_failed == 0, "parade.kit with set 20 at %u: %d failed: %s", t, parade_failed, error);
        }
        /* the interactive example: clean with no input variables, and each input moves something */
        snprintf(path, sizeof path, "%s/menu.kit", argv[3]);
        canvas_clear(&a, 0);
        int failed = kit_template_draw_file(&a, KIT_ALL, path, NULL, 0, 60, error, sizeof error);
        CHECK(failed == 0, "menu.kit: %d failed: %s", failed, error);
        static const KitVar inputs[][1] = {{{"count_v", "2"}}, {{"count_h", "3"}}, {{"press_a", "1"}}, {{"mouse_x", "300"}}, {{"key_left", "1"}}};
        for (int i = 0; i < 5; i++) {
            canvas_clear(&b, 0);
            failed = kit_template_draw_file(&b, KIT_ALL, path, inputs[i], 1, 60, error, sizeof error);
            CHECK(failed == 0 && memcmp(&a, &b, sizeof a) != 0, "menu.kit reacts to %s (%d failed)", inputs[i][0].name, failed);
        }
    } else
        printf("skipped the ROM part\n");
    printf("kit_template_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
