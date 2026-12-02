/* The art loader (port/ui/art.c) against tools/native/art_oracle.py: UI
 * textures by name (sizes for every code-named texture, pixels for one of
 * each format), faces, window skins and item icons byte for byte; bad
 * arguments and a truncated ROM fail with zeroed outputs; images are
 * cached. Writes a preview canvas.
 *   art_test ORACLE_DIR ROM PREVIEW.png */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "canvas.h"
#include "romfs.h"

static int failures, checks;
#define CHECK(cond) do { checks++; if (!(cond)) { printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

static char dir[512];
static Canvas canvas;

static unsigned char *load(const char *path, unsigned int *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    fseek(f, 0, SEEK_END);
    long n = ftell(f);
    fseek(f, 0, SEEK_SET);
    unsigned char *buf = malloc(n + 1);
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

static int zeroed(const UiImage *img)
{
    return img->w == 0 && img->h == 0 && img->px == NULL;
}

static const UiImage junk = {7, 7, (const unsigned int *)&junk};

/* IMG equals the oracle's FILE (W x H RGBA bytes). */
static void same_pixels(const char *what, const UiImage *img, int w, int h, const char *file)
{
    char path[700];
    unsigned int n;
    snprintf(path, sizeof path, "%s/%s", dir, file);
    unsigned char *d = load(path, &n);
    checks++;
    if (!d || n != (unsigned int)(w * h * 4)) {
        printf("FAIL %s: oracle file %s missing or %u bytes\n", what, path, d ? n : 0);
        failures++;
        free(d);
        return;
    }
    if (img->w != w || img->h != h || !img->px) {
        printf("FAIL %s: %dx%d, expected %dx%d\n", what, img->w, img->h, w, h);
        failures++;
        free(d);
        return;
    }
    int bad = 0, first = -1;
    for (int i = 0; i < w * h; i++) {
        unsigned int want = d[4 * i] | d[4 * i + 1] << 8 | d[4 * i + 2] << 16 | (unsigned int)d[4 * i + 3] << 24;
        if (img->px[i] != want) {
            if (first < 0)
                first = i;
            bad++;
        }
    }
    if (bad) {
        unsigned int want = d[4 * first] | d[4 * first + 1] << 8 | d[4 * first + 2] << 16 | (unsigned int)d[4 * first + 3] << 24;
        printf("FAIL %s: %d of %d pixels differ, first at %d,%d: %08x, expected %08x\n",
               what, bad, w * h, first % w, first / w, img->px[first], want);
        failures++;
    }
    free(d);
}

/* canvas_nine tiles where the game stretches: equal only if each edge
 * piece repeats one row/column and the centre is one colour. */
static void tiles_like_stretch(const char *what, const UiImage *img, UiRect src, int b)
{
    int bad = 0;
    for (int y = src.y; y < src.y + src.h; y++)
        for (int x = src.x + b; x < src.x + src.w - b; x++)
            if (img->px[y * img->w + x] != img->px[y * img->w + src.x + b])
                bad++;       /* top edge, centre row, bottom edge: constant along x */
    for (int y = src.y + b; y < src.y + src.h - b; y++)
        for (int x = src.x; x < src.x + src.w; x++)
            if (img->px[y * img->w + x] != img->px[(src.y + b) * img->w + x])
                bad++;       /* left edge, centre, right edge: constant along y */
    checks++;
    if (bad) {
        printf("FAIL %s: %d edge/centre pixels vary, tiling would differ from the game's stretch\n", what, bad);
        failures++;
    }
}

static void bad_arguments(void)
{
    UiImage img = junk;
    UiRect src = {1, 2, 3, 4};
    int border = 9;
    char longname[200];
    memset(longname, 'a', sizeof longname - 1);
    longname[sizeof longname - 1] = 0;

    img = junk; CHECK(art_ui_texture(NULL, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_ui_texture("", &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_ui_texture(longname, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_ui_texture("../win_sys_1", &img) != 0 && zeroed(&img));
    CHECK(art_ui_texture("win_sys_1", NULL) != 0);
    img = junk; CHECK(art_face(-1, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_face(0, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_face(100000, &img) != 0 && zeroed(&img));
    {
        int ax = 7, ay = 7;
        CHECK(art_face_anchor(0, &ax, &ay) != 0);
        CHECK(art_face_anchor(-1, &ax, &ay) != 0);
        CHECK(art_face_anchor(1, NULL, &ay) != 0 && art_face_anchor(1, &ax, NULL) != 0);
    }
    img = junk; CHECK(art_item_icon(-1, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_item_icon(0x10000, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_unit_image(-1, 0, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_unit_image(0, 5, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_unit_image(0, -1, &img) != 0 && zeroed(&img));
    img = junk; CHECK(art_unit_image(100000, 0, &img) != 0 && zeroed(&img));
    img = junk;
    CHECK(art_window_skin(3, &img, &src, &border) != 0 && zeroed(&img) && border == 0 &&
          src.x == 0 && src.y == 0 && src.w == 0 && src.h == 0);
    img = junk; CHECK(art_window_skin(-1, &img, &src, &border) != 0 && zeroed(&img));
    img = junk; CHECK(art_window_skin(0x20, &img, &src, &border) != 0 && zeroed(&img));
}

/* Every loader on a ROM cut to 1 MiB: nothing loads, nothing crashes
 * (ASan), outputs zeroed. Runs before anything is cached. */
static void truncated(const unsigned char *rom)
{
    UiImage img = junk;
    UiRect src;
    int border;
    if (romfs_open(rom, 1u << 20) == 0) {
        img = junk; CHECK(art_ui_texture("win_sys_1", &img) != 0 && zeroed(&img));
        img = junk; CHECK(art_ui_texture("shop_menu", &img) != 0 && zeroed(&img));
        img = junk; CHECK(art_face(1, &img) != 0 && zeroed(&img));
        img = junk; CHECK(art_window_skin(0, &img, &src, &border) != 0 && zeroed(&img));
        img = junk; CHECK(art_item_icon(1, &img) != 0 && zeroed(&img));
        img = junk; CHECK(art_unit_image(1, 0, &img) != 0 && zeroed(&img));
    } else {
        img = junk; CHECK(art_ui_texture("win_sys_1", &img) != 0 && zeroed(&img));
        img = junk; CHECK(art_item_icon(1, &img) != 0 && zeroed(&img));
    }
}

static void preview(const char *path)
{
    UiImage skin, icon, face;
    UiRect src;
    int border;
    canvas_clear(&canvas, UI_RGBA(40, 56, 72, 255));
    const int styles[3] = {ART_WINDOW_FRAMED, ART_WINDOW_LIST, ART_WINDOW_FULL};
    /* one row per style (framed, list, full width), three sizes each */
    const UiRect sizes[3] = {{8, 0, 96, 48}, {112, 0, 128, 72}, {248, 0, 224, 104}};
    for (int s = 0; s < 3; s++) {
        if (art_window_skin(styles[s], &skin, &src, &border) != 0)
            continue;
        for (int k = 0; k < 3; k++) {
            UiRect r = sizes[k];
            r.y = 8 + 120 * s;
            canvas_nine(&canvas, r, &skin, src, border);
        }
    }
    static const int items[10] = {1, 2, 37, 100, 255, 256, 301, 512, 600, 633};
    const UiRect all = {0, 0, UI_W, UI_H};
    for (int i = 0; i < 10; i++)
        if (art_item_icon(items[i], &icon) == 0)
            canvas_blit(&canvas, all, 488 + 28 * (i % 5), 8 + 28 * (i / 5), &icon, (UiRect){0, 0, 16, 16});
    for (int i = 0; i < 2; i++)
        if (art_face(1 + 2 * i, &face) == 0)
            canvas_blit(&canvas, all, 488 + 72 * i, 72, &face, (UiRect){0, 0, face.w, face.h});
    UiImage unit;
    for (int i = 0; i < 5; i++)
        if (art_unit_image(i, 0, &unit) == 0)
            canvas_blit(&canvas, all, 488 + 36 * i, 200, &unit, (UiRect){0, 0, unit.w, unit.h});
    CHECK(canvas_write_png(&canvas, path) == 0);
}

int main(int argc, char **argv)
{
    if (argc != 4) {
        fprintf(stderr, "usage: art_test ORACLE_DIR ROM PREVIEW.png\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    unsigned int rom_size, list_size;
    unsigned char *rom = load(argv[2], &rom_size);
    char path[700];
    snprintf(path, sizeof path, "%s/art.txt", dir);
    char *list = (char *)load(path, &list_size);
    if (!rom || !list) {
        printf("FAIL cannot read %s or %s\n", argv[2], path);
        return 1;
    }

    truncated(rom);
    if (romfs_open(rom, rom_size) != 0) {
        printf("FAIL romfs_open\n");
        return 1;
    }
    bad_arguments();

    int cases = 0;
    for (char *line = strtok(list, "\n"); line; line = strtok(NULL, "\n")) {
        char kind[16], key[64], file[128];
        int w, h, b;
        UiImage img = junk;
        cases++;
        if (sscanf(line, "tex %63s %d %d %127s", key, &w, &h, file) == 4) {
            CHECK(art_ui_texture(key, &img) == 0);
            if (strcmp(file, "-") == 0) {
                checks++;
                if (img.w != w || img.h != h) {
                    printf("FAIL tex %s: %dx%d, expected %dx%d\n", key, img.w, img.h, w, h);
                    failures++;
                }
            } else {
                same_pixels(line, &img, w, h, file);
            }
            UiImage again;
            CHECK(art_ui_texture(key, &again) == 0 && again.px == img.px);   /* cached */
        } else if (sscanf(line, "face %d missin%1s", &w, kind) == 2) {
            CHECK(art_face(w, &img) != 0 && zeroed(&img));
        } else if (sscanf(line, "face %63s %d %d %127s", key, &w, &h, file) == 4) {
            CHECK(art_face(atoi(key), &img) == 0);
            same_pixels(line, &img, w, h, file);
            int ax = -1, ay = -1;   /* the draw point: on the bottom edge (art.h) */
            CHECK(art_face_anchor(atoi(key), &ax, &ay) == 0 && ay == img.h && ax >= 0 && ax <= img.w);
        } else if (sscanf(line, "skin %63s %d %d %d %127s", key, &w, &h, &b, file) == 5) {
            UiRect src = {9, 9, 9, 9};
            int border = -1;
            CHECK(art_window_skin(atoi(key), &img, &src, &border) == 0);
            same_pixels(line, &img, w, h, file);
            CHECK(border == b);
            CHECK(src.w > 2 * border && src.h > 2 * border && src.x >= 0 && src.y >= 0 &&
                  src.x + src.w <= img.w && src.y + src.h <= img.h);
            if (img.px && src.x + src.w <= img.w && src.y + src.h <= img.h)
                tiles_like_stretch(line, &img, src, border);
        } else if (sscanf(line, "unit %d %d %d %d %127s", &b, &w, &h, &h, file) == 5) {
            int entry, image;
            sscanf(line, "unit %d %d %d %d", &entry, &image, &w, &h);
            CHECK(art_unit_image(entry, image, &img) == 0);
            same_pixels(line, &img, w, h, file);
            UiImage again;
            CHECK(art_unit_image(entry, image, &again) == 0 && again.px == img.px);   /* cached */
        } else if (sscanf(line, "item %63s %d %d %127s", key, &w, &h, file) == 4) {
            CHECK(art_item_icon(atoi(key), &img) == 0);
            same_pixels(line, &img, w, h, file);
            int opaque = 0;
            for (int i = 0; img.px && i < img.w * img.h; i++)
                opaque += (img.px[i] >> 24) == 255;
            CHECK(opaque > 0 && opaque < 256);   /* a drawn icon on colour 0 (art.h) */
        } else {
            printf("FAIL unknown oracle line: %s\n", line);
            failures++;
        }
    }
    CHECK(cases > 40);
    preview(argv[3]);

    printf("art_test: %d cases, %d checks, %d failures\n", cases, checks, failures);
    free(list);
    free(rom);
    return failures != 0;
}
