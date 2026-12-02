/* The font and text code (port/ui/font.c, port/ui/text.c) against
 * tools/native/font_oracle.py: glyph pixels and colours, widths, message
 * bytes, advances and rasters, clipping, and the ASCII encoder.
 *   font_test ORACLE_DIR ROM */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"
#include "font.h"
#include "romfs.h"
#include "text.h"

static int failures, checks;
#define CHECK(cond) do { checks++; if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

#define SENTINEL UI_RGBA(1, 2, 3, 4)

static Canvas canvas;
static unsigned short colours[256];
static int ncolours;
static char dir[512];

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc(n + 1);     /* NUL-terminated for the text files */
    if (fread(buf, 1, n, f) != (size_t)n) {
        free(buf);
        fclose(f);
        return NULL;
    }
    buf[n] = 0;
    fclose(f);
    *size = (unsigned int)n;
    return buf;
}

static unsigned char *oracle(const char *name, unsigned int *size)
{
    char path[600];
    snprintf(path, sizeof path, "%s/%s", dir, name);
    unsigned char *d = load(path, size);
    if (!d) {
        printf("FAIL missing oracle file %s\n", path);
        failures++;
    }
    return d;
}

static unsigned int colour(int palette, int v)
{
    return v ? ui_rgb555(colours[4 * palette + v]) : SENTINEL;
}

/* Pixels outside R that are not the sentinel. */
static int touched_outside(UiRect r)
{
    int n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if ((x < r.x || x >= r.x + r.w || y < r.y || y >= r.y + r.h) && canvas.px[y][x] != SENTINEL)
                n++;
    return n;
}

/* Pixels inside CLIP that differ from RASTER (W x H values) placed at X, Y. */
static int raster_diff(const unsigned char *raster, int w, int h, int x0, int y0, UiRect clip, int palette)
{
    int n = 0;
    for (int y = clip.y; y < clip.y + clip.h; y++)
        for (int x = clip.x; x < clip.x + clip.w; x++) {
            if (x < 0 || y < 0 || x >= UI_W || y >= UI_H)
                continue;
            int rx = x - x0, ry = y - y0;
            int v = rx >= 0 && ry >= 0 && rx < w && ry < h ? raster[ry * w + rx] : 0;
            if (canvas.px[y][x] != colour(palette, v))
                n++;
        }
    return n;
}

static void glyphs(void)
{
    unsigned int size, wsize;
    unsigned char *cells = oracle("glyphs.bin", &size);
    char *widths = (char *)oracle("widths.txt", &wsize);
    if (!cells || !widths)
        return;
    int count = size / 256, wrong_width = 0, wrong_pixels = 0, spill = 0;
    char *line = widths;
    UiRect full = {0, 0, UI_W, UI_H};
    for (int b = 1; b <= count; b++) {
        int ob, ow;
        if (sscanf(line, "%d %d", &ob, &ow) != 2 || ob != b)
            break;
        line = strchr(line, '\n') + 1;
        if (font_glyph_width(b) != ow)
            wrong_width++;
        unsigned char enc = (unsigned char)b;
        for (int p = 0; p < ncolours / 4; p += 3) {
            canvas_clear(&canvas, SENTINEL);
            if (font_draw(&canvas, full, 32, 24, &enc, 1, p) != ow)
                wrong_width++;
            wrong_pixels += raster_diff(cells + 256 * (b - 1), 16, 16, 32, 24, (UiRect){32, 24, 16, 16}, p);
            if (p == 0)
                spill += touched_outside((UiRect){32, 24, 16, 16});
        }
    }
    CHECK(count == 168);
    CHECK(wrong_width == 0);
    CHECK(wrong_pixels == 0);
    CHECK(spill == 0);
    CHECK(font_glyph_width(0) == 0);
    CHECK(font_glyph_width(count + 1) == 0);
    CHECK(font_glyph_width(0x100) == 0);
    printf("font: %d glyphs, widths and pixels in %d palettes checked\n", count, (ncolours / 4 + 2) / 3);
    free(cells);
    free(widths);
}

static void messages(void)
{
    int done = 0;
    for (int k = 0; k < 3; k++) {
        char name[32];
        unsigned int tsize, esize, isize;
        snprintf(name, sizeof name, "msg%d.txt", k);
        char *txt = (char *)oracle(name, &tsize);
        snprintf(name, sizeof name, "msg%d.enc", k);
        unsigned char *enc = oracle(name, &esize);
        snprintf(name, sizeof name, "msg%d.idx", k);
        unsigned char *raster = oracle(name, &isize);
        int table, id, length, adv, w, h;
        if (!txt || !enc || !raster || sscanf(txt, "%d %d %d %d %d %d", &table, &id, &length, &adv, &w, &h) != 6) {
            failures++;
            continue;
        }
        int got_length = -1;
        const unsigned char *msg = text_message(table, id, &got_length);
        CHECK(msg && got_length == length && (unsigned int)length == esize && !memcmp(msg, enc, esize));
        CHECK(font_measure(enc, length) == adv);

        /* the whole message, at an offset */
        UiRect full = {0, 0, UI_W, UI_H};
        canvas_clear(&canvas, SENTINEL);
        CHECK(font_draw(&canvas, full, 100, 50, enc, length, 0) == adv);
        CHECK(raster_diff(raster, w, h, 100, 50, full, 0) == 0);

        /* a 40-pixel clip: nothing outside it, the right pixels inside it */
        UiRect clip = {105, 50, 40, 16};
        canvas_clear(&canvas, SENTINEL);
        CHECK(font_draw(&canvas, clip, 100, 50, enc, length, 4) == adv);
        CHECK(touched_outside(clip) == 0);
        CHECK(raster_diff(raster, w, h, 100, 50, clip, 4) == 0);

        /* past every canvas edge, with a clip larger than the canvas */
        UiRect huge = {-500, -500, UI_W + 1000, UI_H + 1000};
        int corners[4][2] = {{-7, -5}, {UI_W - 10, UI_H - 10}, {-w + 3, UI_H - 3}, {UI_W - 2, -h + 2}};
        for (int c = 0; c < 4; c++) {
            canvas_clear(&canvas, SENTINEL);
            CHECK(font_draw(&canvas, huge, corners[c][0], corners[c][1], enc, length, 1) == adv);
            CHECK(raster_diff(raster, w, h, corners[c][0], corners[c][1], full, 1) == 0);
        }
        /* clips that miss the canvas or are empty */
        canvas_clear(&canvas, SENTINEL);
        font_draw(&canvas, (UiRect){UI_W, 0, 50, 50}, UI_W, 0, enc, length, 0);
        font_draw(&canvas, (UiRect){100, 50, 0, 16}, 100, 50, enc, length, 0);
        font_draw(&canvas, (UiRect){100, 50, -5, -5}, 100, 50, enc, length, 0);
        CHECK(touched_outside((UiRect){0, 0, 0, 0}) == 0);
        /* a palette out of range draws nothing */
        CHECK(font_draw(&canvas, full, 100, 50, enc, length, ncolours / 4) == adv);
        CHECK(font_draw(&canvas, full, 100, 50, enc, length, -1) == adv);
        CHECK(touched_outside((UiRect){0, 0, 0, 0}) == 0);
        done++;
        free(txt);
        free(enc);
        free(raster);
    }
    printf("text: %d messages match bytes, advance and raster\n", done);
    CHECK(done == 3);
    int length = 7;
    CHECK(text_message(-1, 0, &length) == NULL);
    CHECK(text_message(25, 0, &length) == NULL);        /* a type-7 (missing) group */
    CHECK(text_message(3, 100000, &length) == NULL);
    CHECK(text_message(100000, 0, &length) == NULL);
}

/* Runs the font code must measure without reading past LENGTH. */
static void layout(void)
{
    int w = font_glyph_width(0x02);
    struct { unsigned char b[6]; int n; int adv; } cases[] = {
        {{0x02, 0xcd, 5, 0x02}, 4, 2 * w + 5},      /* code 13: right 5 */
        {{0x02, 0xcc, 3, 0x02}, 4, 2 * w - 3},      /* code 12: left 3 */
        {{0xcf, 0}, 2, 6},                          /* code 15, argument 0 */
        {{0xcf, 1}, 2, 0},
        {{0x02, 0xc8, 0, 0x02}, 4, w + 12},         /* code 8 line counts 12 more */
        {{0x02, 0x02, 0xc0, 0, 0x02}, 5, 2 * w},    /* widest line */
        {{0x02, 0, 0x02}, 3, w},                    /* byte 0 ends the run */
        {{0x02, 0xc4, 9, 0x02}, 4, 2 * w},          /* other codes are skipped */
        {{0x02, 0xe0 | 13, 5}, 3, w + 5},           /* bit 5 aliases */
    };
    for (unsigned int i = 0; i < sizeof cases / sizeof cases[0]; i++) {
        unsigned char *b = malloc(cases[i].n);
        memcpy(b, cases[i].b, cases[i].n);
        CHECK(font_measure(b, cases[i].n) == cases[i].adv);
        free(b);
    }
    /* a control byte as the last byte: its argument is past LENGTH */
    unsigned char *one = malloc(1);
    one[0] = 0xc0 | 13;
    CHECK(font_measure(one, 1) == 0);
    canvas_clear(&canvas, SENTINEL);
    CHECK(font_draw(&canvas, (UiRect){0, 0, UI_W, UI_H}, 0, 0, one, 1, 0) == 0);
    free(one);
    unsigned char *two = malloc(2);
    two[0] = 0x02, two[1] = 0xc0 | 13;
    CHECK(font_measure(two, 2) == w);
    CHECK(font_draw(&canvas, (UiRect){0, 0, UI_W, UI_H}, 0, 0, two, 2, 0) == w);
    free(two);
    CHECK(font_measure(NULL, 5) == 0);
    CHECK(font_measure((const unsigned char *)"", 0) == 0);
}

static void encoder(void)
{
    unsigned int size;
    char *txt = (char *)oracle("ascii.txt", &size);
    if (!txt)
        return;
    int rows = 0, wrong = 0;
    char *line = txt;
    while (line && *line) {
        unsigned int c, e0, e1;
        char row[32];
        snprintf(row, sizeof row, "%.*s", (int)strcspn(line, "\n"), line);
        int n = sscanf(row, "%x %x %x", &c, &e0, &e1);
        char s[2] = {(char)c, 0};
        unsigned char out[4];
        int got = text_encode_ascii(s, out, sizeof out);
        if (n == 2 && !(got == 1 && out[0] == e0))
            wrong++, printf("FAIL encode 0x%02x\n", c);
        if (n == 3 && !(got == 2 && out[0] == e0 && out[1] == e1))
            wrong++, printf("FAIL encode 0x%02x\n", c);
        rows++;
        line = strchr(line, '\n');
        if (line)
            line++;
    }
    CHECK(rows == 96);
    CHECK(wrong == 0);
    printf("text: %d ASCII codes encode as the oracle's\n", rows);
    free(txt);

    unsigned char *one = malloc(1);
    CHECK(text_encode_ascii("A", one, 1) == 1 && one[0] == 0x02);
    CHECK(text_encode_ascii("AB", one, 1) == -1);
    CHECK(text_encode_ascii("\n", one, 1) == -1);
    CHECK(text_encode_ascii("", one, 0) == 0);
    CHECK(text_encode_ascii("A", one, 0) == -1);
    free(one);
    unsigned char buf[16];
    CHECK(text_encode_ascii("Az0\n", buf, sizeof buf) == 5);
    CHECK(buf[0] == 0x02 && buf[1] == 0x35 && buf[2] == 0x67 && buf[3] == 0xc0 && buf[4] == 0);
    CHECK(text_encode_ascii("\x80\x01", buf, sizeof buf) == 2 && buf[0] == 0x74 && buf[1] == 0x74);
}

/* Control code 11 (an inline graphic): 0 wide with no hook; with one, as
 * wide as the hook says, drawn by it at the pen, on the line it is on. */
static int hook_calls, hook_x[4], hook_y[4], hook_id[4];
static int test_hook(Canvas *canvas, UiRect clip, int x, int y, unsigned int id)
{
    (void)clip;
    if (canvas && hook_calls < 4) {
        hook_x[hook_calls] = x;
        hook_y[hook_calls] = y;
        hook_id[hook_calls++] = (int)id;
    }
    return id == 5 ? 14 : 0;
}

static void inline_graphics(void)
{
    static Canvas canvas;
    /* glyph 0x02, graphic 5, glyph 0x02; then a line break and graphic 5 */
    const unsigned char text[] = {0x02, 0xcb, 0x05, 0x02, 0xc0, 0x00, 0xcb, 0x05};
    int w = font_glyph_width(0x02);
    font_set_inline_graphic(NULL);
    CHECK(font_measure(text, 4) == 2 * w);
    font_set_inline_graphic(test_hook);
    CHECK(font_measure(text, 4) == 2 * w + 14);
    CHECK(font_measure(text, (int)sizeof text) == 2 * w + 14);
    hook_calls = 0;
    font_draw(&canvas, (UiRect){0, 0, UI_W, UI_H}, 100, 50, text, (int)sizeof text, 0);
    CHECK(hook_calls == 2);
    CHECK(hook_x[0] == 100 + w && hook_y[0] == 50 && hook_id[0] == 5);
    CHECK(hook_x[1] == 100 && hook_y[1] == 66 && hook_id[1] == 5);
    font_set_inline_graphic(NULL);
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "usage: font_test ORACLE_DIR ROM\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    unsigned int rom_size, psize;
    unsigned char *rom = load(argv[2], &rom_size);
    unsigned char *pal = oracle("palette.bin", &psize);
    if (!rom || !pal) {
        fprintf(stderr, "cannot read the ROM or palette.bin\n");
        return 2;
    }
    ncolours = psize / 2 < 256 ? psize / 2 : 256;
    for (int i = 0; i < ncolours; i++)
        colours[i] = pal[2 * i] | pal[2 * i + 1] << 8;
    free(pal);

    CHECK(font_load() != 0);                    /* no ROM open yet */
    CHECK(font_glyph_width(0x02) == 0);
    CHECK(romfs_open(rom, rom_size) == 0);
    CHECK(font_load() == 0);
    glyphs();
    messages();
    layout();
    encoder();
    inline_graphics();
    free(rom);
    printf("%s (%d checks, %d failures)\n", failures ? "FAIL" : "PASS", checks, failures);
    return failures != 0;
}
