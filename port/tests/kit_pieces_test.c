/* kit_pieces_test [ROM [SHEET_DIR]]: the kit pieces ported from the
 * one-screen UI (port/ui): kit_hit, keyed motion and the sliding selection
 * bar, the soft edge extension, parchment and feathered blend (these need
 * no ROM), then with a ROM the text without inline graphics and the hint
 * bar, the pad shape-button colours, rebox, the status strip, the dialogue
 * with the face beside it, per-glyph text and the face cropped on its eye
 * line, and the scene commands. Each piece: what it does, nothing outside
 * the clip on a sentinel canvas, extreme arguments, NULL arguments. With
 * SHEET_DIR, a sheet of the pieces goes to SHEET_DIR/pieces.png. */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "font.h"
#include "kit.h"
#include "kit_draw.h"
#include "kit_layout.h"
#include "kit_motion.h"
#include "kit_nc.h"
#include "kit_paper.h"
#include "kit_scene.h"
#include "kit_screen.h"
#include "kit_text.h"
#include "kit_widgets.h"
#include "text.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 40) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static Canvas a, b, ref;
static const unsigned int SENT = 0x5a3c96e1u;
static const int X[] = {INT_MIN, INT_MIN + 1, -100000, -17, -1, 0, 1, 7, 359, 640, 100000, INT_MAX - 1, INT_MAX};
enum { NX = sizeof X / sizeof X[0] };

/* Pixels of C outside OK (cut to the canvas) that are not VALUE. */
static long outside(const Canvas *c, UiRect ok, unsigned int value)
{
    ok = ui_rect_intersect(ok, KIT_ALL);
    long n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (!(ok.w > 0 && ok.h > 0 && x >= ok.x && y >= ok.y && x < ok.x + ok.w && y < ok.y + ok.h) &&
                c->px[y][x] != value)
                n++;
    return n;
}

/* Pixels of C inside R (cut to the canvas) that are not VALUE. */
static long inside(const Canvas *c, UiRect r, unsigned int value)
{
    r = ui_rect_intersect(r, KIT_ALL);
    long n = 0;
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++)
            n += c->px[y][x] != value;
    return n;
}

static int premultiplied(const Canvas *c)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            unsigned int p = c->px[y][x], al = p >> 24;
            if ((p & 0xff) > al || (p >> 8 & 0xff) > al || (p >> 16 & 0xff) > al)
                return 0;
        }
    return 1;
}

static int same(const Canvas *p, const Canvas *q)
{
    return memcmp(p, q, sizeof *p) == 0;
}

static unsigned int ch(unsigned int p, int k)
{
    return p >> (8 * k) & 255;
}

/* A rect from the extremes, by index. */
static UiRect xrect(int i)
{
    return (UiRect){X[i % NX], X[(i * 3 + 1) % NX], X[(i * 5 + 2) % NX], X[(i * 7 + 3) % NX]};
}

/* -------------------------------------------------- 10: kit_hit */

static void test_hit(void)
{
    UiRect r = {10, 20, 30, 40};
    CHECK(kit_hit(r, 10, 20) && kit_hit(r, 39, 59) && kit_hit(r, 25, 30), "points inside a rect");
    CHECK(!kit_hit(r, 40, 20) && !kit_hit(r, 10, 60) && !kit_hit(r, 9, 20) && !kit_hit(r, 10, 19), "the far edges are out");
    CHECK(!kit_hit((UiRect){5, 5, 0, 10}, 5, 5) && !kit_hit((UiRect){5, 5, 10, 0}, 5, 5) && !kit_hit((UiRect){5, 5, -3, 10}, 4, 6),
          "an empty rect holds no point");
    /* the far edge past INT_MAX: a sum in int would overflow */
    CHECK(kit_hit((UiRect){INT_MAX - 5, INT_MAX - 5, 10, 10}, INT_MAX, INT_MAX), "a rect over INT_MAX holds INT_MAX");
    CHECK(!kit_hit((UiRect){INT_MAX - 5, 0, 10, 10}, INT_MAX - 6, 0), "and not the point before it");
    CHECK(kit_hit((UiRect){INT_MIN, INT_MIN, INT_MAX, INT_MAX}, -2, -2) && !kit_hit((UiRect){INT_MIN, INT_MIN, INT_MAX, INT_MAX}, -1, -1),
          "a rect from INT_MIN ends at -1");
    CHECK(kit_hit((UiRect){INT_MIN, 0, INT_MAX, 1}, INT_MIN, 0) && kit_hit((UiRect){0, 0, INT_MAX, INT_MAX}, INT_MAX - 1, 0) &&
              !kit_hit((UiRect){0, 0, INT_MAX, INT_MAX}, INT_MAX, 0),
          "edges at the int range");
    /* against the reference's test, on every small case */
    int agree = 1;
    for (int rx = -3; rx <= 3; rx++)
        for (int rw = -2; rw <= 4; rw++)
            for (int px = -5; px <= 8; px++) {
                int want = px >= rx && px < rx + rw; /* ui_hit's test, y inside */
                agree = agree && kit_hit((UiRect){rx, 0, rw, 3}, px, 0) == want;
            }
    CHECK(agree, "kit_hit agrees with ui_hit on small rects");
    for (int i = 0; i < NX * NX; i++)
        (void)kit_hit(xrect(i), X[i % NX], X[(i / NX) % NX]);
}

/* -------------------------------------------------- 6: keyed motion */

/* The reference's ease (motion.c:48-56) for FRAMES small. */
static int ref_ease(int from, int to, long long elapsed, int frames)
{
    if (frames <= 0 || elapsed >= frames)
        return to;
    long long left = frames - elapsed, span = (long long)frames * frames, done = span - left * left;
    return from + (int)((long long)(to - from) * done / span);
}

static void test_motion(void)
{
    KitMotion m;
    memset(&m, 0, sizeof m);
    kit_motion_frame(&m, 100);
    CHECK(kit_motion_track(&m, 1, 100, 10) == 100, "a new key starts at its target");
    kit_motion_frame(&m, 101);
    CHECK(kit_motion_track(&m, 1, 200, 10) == 100, "a new target starts where it was");
    int prev = 100, exact = 1, rising = 1;
    for (int f = 102; f <= 115; f++) {
        kit_motion_frame(&m, (unsigned long long)f);
        int v = kit_motion_track(&m, 1, 200, 10);
        exact = exact && v == ref_ease(100, 200, f - 101, 10);
        rising = rising && v >= prev && v <= 200;
        prev = v;
    }
    CHECK(exact && rising && prev == 200, "an ease-out over 10 frames to 200, never past it (%d)", prev);
    /* the middle of a move: two steps in, the ease is past a third */
    kit_motion_frame(&m, 200);
    kit_motion_track(&m, 2, 0, 8);
    kit_motion_frame(&m, 201);
    kit_motion_track(&m, 2, 80, 8);
    kit_motion_frame(&m, 203);
    int mid = kit_motion_track(&m, 2, 80, 8);
    CHECK(mid == ref_ease(0, 80, 2, 8) && mid > 80 / 3 && mid < 80, "two frames into 8 (%d)", mid);
    /* a new target mid-move starts from where it is */
    kit_motion_frame(&m, 204);
    int before = ref_ease(0, 80, 3, 8);
    CHECK(kit_motion_track(&m, 2, -40, 8) == before, "retargeting starts from the value shown (%d)", before);
    kit_motion_frame(&m, 220);
    CHECK(kit_motion_track(&m, 2, -40, 8) == -40, "and arrives");
    /* down as well as up, rounded toward the start */
    kit_motion_frame(&m, 300);
    kit_motion_track(&m, 3, 10, 4);
    kit_motion_frame(&m, 301);
    kit_motion_track(&m, 3, 0, 4);
    kit_motion_frame(&m, 302);
    CHECK(kit_motion_track(&m, 3, 0, 4) == ref_ease(10, 0, 1, 4), "a move down (%d)", ref_ease(10, 0, 1, 4));
    /* stale: unasked for more than 8 frames, a key starts at its target again */
    kit_motion_frame(&m, 400);
    kit_motion_track(&m, 4, 0, 10);
    kit_motion_frame(&m, 408);
    CHECK(kit_motion_track(&m, 4, 50, 10) == 0, "8 frames unasked is not stale");
    kit_motion_frame(&m, 500);
    CHECK(kit_motion_track(&m, 4, 90, 10) == 90, "more than 8 is: it jumps");
    /* keys are independent */
    kit_motion_frame(&m, 600);
    kit_motion_track(&m, 5, 0, 6), kit_motion_track(&m, 6, 1000, 6);
    kit_motion_frame(&m, 601);
    kit_motion_track(&m, 5, 60, 6), kit_motion_track(&m, 6, 400, 6);
    kit_motion_frame(&m, 603);
    CHECK(kit_motion_track(&m, 5, 60, 6) == ref_ease(0, 60, 2, 6) && kit_motion_track(&m, 6, 400, 6) == ref_ease(1000, 400, 2, 6),
          "two keys move on their own");
    /* reduced motion: at the target at once, a fade full at once */
    kit_motion_set_reduced(&m, 7);
    CHECK(kit_motion_reduced(&m) == 1, "reduced is on");
    kit_motion_frame(&m, 700);
    kit_motion_track(&m, 7, 0, 30);
    kit_motion_frame(&m, 701);
    CHECK(kit_motion_track(&m, 7, 300, 30) == 300, "reduced motion jumps to the target");
    kit_motion_frame(&m, 702);
    CHECK(kit_motion_track(&m, 5, -77, 30) == -77, "a key under way jumps too");
    CHECK(kit_motion_fade(&m, 8, 1, 30) == 255, "a reduced fade is full at once");
    kit_motion_set_reduced(&m, 0);
    CHECK(kit_motion_reduced(&m) == 0, "reduced is off");
    /* the fade: 0 when it starts, rising over FRAMES, 0 at once when off */
    KitMotion f;
    memset(&f, 0, sizeof f);
    kit_motion_frame(&f, 10);
    CHECK(kit_motion_fade(&f, 9, 1, 12) == 0, "a fade starts at 0");
    int fp = 0, frise = 1;
    for (int t = 11; t <= 22; t++) {
        kit_motion_frame(&f, (unsigned long long)t);
        int v = kit_motion_fade(&f, 9, 1, 12);
        frise = frise && v >= fp && v == ref_ease(0, 255, t - 10, 12);
        fp = v;
    }
    CHECK(frise && fp == 255, "and rises to 255 over 12 frames (%d)", fp);
    kit_motion_frame(&f, 23);
    CHECK(kit_motion_fade(&f, 9, 0, 12) == 0, "off is 0 at once");
    kit_motion_frame(&f, 24);
    CHECK(kit_motion_fade(&f, 9, 1, 12) == 0, "on again starts over");
    /* more keys than slots: the least recently asked gives way and starts afresh */
    KitMotion g;
    memset(&g, 0, sizeof g);
    kit_motion_frame(&g, 1);
    kit_motion_track(&g, 1000, 0, 10);
    kit_motion_frame(&g, 2);
    kit_motion_track(&g, 1000, 100, 10);
    for (int k = 0; k < KIT_MOTION_SLOTS; k++)
        kit_motion_track(&g, k, k, 10);
    kit_motion_frame(&g, 3);
    CHECK(kit_motion_track(&g, 1000, 100, 10) == 100, "a key pushed out starts at its target");
    /* extremes */
    KitMotion e;
    memset(&e, 0, sizeof e);
    int bounded = 1;
    for (int i = 0; i < NX; i++)
        for (int j = 0; j < NX; j++) {
            int from = X[i], to = X[j], frames = X[(i + j) % NX];
            unsigned long long base = 100ull * (unsigned long long)(i * NX + j + 1);
            /* a new key each round, so it starts at FROM */
            kit_motion_frame(&e, base);
            kit_motion_track(&e, 1000 + i * NX + j, from, frames);
            kit_motion_frame(&e, base + 1);
            kit_motion_track(&e, 1000 + i * NX + j, to, frames);
            kit_motion_frame(&e, base + 4);
            int v = kit_motion_track(&e, 1000 + i * NX + j, to, frames);
            bounded = bounded && v >= (from < to ? from : to) && v <= (from < to ? to : from);
            kit_motion_fade(&e, X[i], X[j] & 1, frames);
        }
    CHECK(bounded, "a value stays between its ends whatever the numbers");
    kit_motion_frame(&e, ULLONG_MAX);
    kit_motion_track(&e, 1, 5, INT_MAX);
    kit_motion_frame(&e, 0);
    CHECK(kit_motion_track(&e, 1, 9, INT_MAX) == 5, "a frame count that goes back: not stale, the move starts where it was");
    kit_motion_frame(&e, ULLONG_MAX - 3);
    kit_motion_track(&e, 2, INT_MIN, INT_MAX);
    kit_motion_frame(&e, ULLONG_MAX);
    int top = kit_motion_track(&e, 2, INT_MAX, INT_MAX);
    CHECK(top == INT_MIN, "at the top of the frame range a move just begun is at its start (%d)", top);
    /* NULL */
    kit_motion_frame(NULL, 4), kit_motion_set_reduced(NULL, 1);
    CHECK(kit_motion_track(NULL, 1, 42, 9) == 42 && kit_motion_fade(NULL, 1, 1, 9) == 255 && kit_motion_fade(NULL, 1, 0, 9) == 0 &&
              kit_motion_reduced(NULL) == 1,
          "NULL answers as reduced motion");

    /* the sliding selection bar: the bar's row moves toward R's over 5 frames */
    unsigned int bar = UI_RGBA(236, 120, 64, 255);
    KitMotion s;
    memset(&s, 0, sizeof s);
    kit_motion_frame(&s, 1);
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, &s, 0x5320, (UiRect){100, 40, 200, 16}, bar);
    CHECK(a.px[40][150] == bar && a.px[39][150] == 0, "the bar starts at its row");
    kit_motion_frame(&s, 2);
    kit_motion_track(&s, 0x5320, 40, 5);
    kit_motion_frame(&s, 2);
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, &s, 0x5320, (UiRect){100, 140, 200, 16}, bar);
    CHECK(a.px[40][150] == bar && a.px[140][150] == 0, "on the frame the row changes it is still at the old row");
    kit_motion_frame(&s, 4);
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, &s, 0x5320, (UiRect){100, 140, 200, 16}, bar);
    int at = -1;
    for (int y = 0; y < UI_H && at < 0; y++)
        if (a.px[y][150] == bar)
            at = y;
    CHECK(at == ref_ease(40, 140, 2, KIT_SELECT_SLIDE_FRAMES) && at > 40 && at < 140, "two frames on it is between (%d)", at);
    kit_motion_frame(&s, 7);
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, &s, 0x5320, (UiRect){100, 140, 200, 16}, bar);
    CHECK(a.px[140][150] == bar && a.px[139][150] == 0, "after 5 frames it is at the new row");
    kit_motion_set_reduced(&s, 1);
    kit_motion_frame(&s, 8);
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, &s, 0x5320, (UiRect){100, 300, 200, 16}, bar);
    CHECK(a.px[300][150] == bar && a.px[299][150] == 0, "with reduced motion it jumps");
    canvas_clear(&a, 0);
    kit_select_bar_slide(&a, KIT_ALL, NULL, 1, (UiRect){100, 60, 200, 16}, bar);
    CHECK(a.px[60][150] == bar, "no motion state: the bar at R");
    for (int i = 0; i < NX * 3; i++) {
        UiRect clip = i % 3 ? (UiRect){120, 50, 100, 90} : xrect(i + 1);
        canvas_clear(&a, SENT);
        kit_motion_frame(&s, (unsigned long long)i);
        kit_motion_set_reduced(&s, i & 1);
        kit_select_bar_slide(&a, clip, &s, i % 4, xrect(i), bar);
        CHECK(outside(&a, clip, SENT) == 0, "a sliding bar stays in its clip (%d)", i);
    }
    kit_select_bar_slide(NULL, KIT_ALL, &s, 1, (UiRect){0, 0, 10, 10}, bar);
}

/* ------------------------------------------------- 3: soft extension */

/* shell_kit.c:215-293 verbatim, on a whole canvas, for comparison */
static unsigned int ref_average(Canvas *c, int x0, int x1, int y0, int y1)
{
    unsigned int sum[3] = {0}, n = 0;
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < UI_H; y++)
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < UI_W; x++) {
            unsigned int p = c->px[y][x];
            for (int k = 0; k < 3; k++)
                sum[k] += (p >> (8 * k)) & 255;
            n++;
        }
    if (!n)
        return UI_RGBA(0, 0, 0, 255);
    return UI_RGBA(sum[0] / n, sum[1] / n, sum[2] / n, 255);
}

static void ref_extend_sides(Canvas *c, UiRect column, int band)
{
    enum { ROWS = 96 };
    static unsigned int left[UI_H], right[UI_H];
    for (int y = 0; y < UI_H; y++) {
        int y0 = y - ROWS / 2, y1 = y + ROWS / 2;
        if (y0 < column.y) y0 = column.y;
        if (y1 > column.y + column.h) y1 = column.y + column.h;
        left[y] = ref_average(c, column.x, column.x + band, y0, y1);
        right[y] = ref_average(c, column.x + column.w - band, column.x + column.w, y0, y1);
    }
    for (int y = 0; y < UI_H; y++) {
        for (int x = 0; x < column.x; x++) {
            unsigned int keep = 115 + 140 * (unsigned int)x / (unsigned int)(column.x ? column.x : 1);
            unsigned int p = left[y], out = 255u << 24;
            for (int k = 0; k < 24; k += 8)
                out |= (((p >> k) & 255) * keep / 255) << k;
            c->px[y][x] = out;
        }
        int r0 = column.x + column.w;
        for (int x = r0; x < UI_W; x++) {
            unsigned int keep = 115 + 140 * (unsigned int)(UI_W - 1 - x) / (unsigned int)(UI_W - r0 > 1 ? UI_W - r0 - 1 : 1);
            unsigned int p = right[y], out = 255u << 24;
            for (int k = 0; k < 24; k += 8)
                out |= (((p >> k) & 255) * keep / 255) << k;
            c->px[y][x] = out;
        }
    }
}

static unsigned int ref_faded(unsigned int p, unsigned int keep)
{
    unsigned int out = 255u << 24;
    for (int k = 0; k < 24; k += 8)
        out |= (((p >> k) & 255) * keep / 255) << k;
    return out;
}

static void ref_extend_around(Canvas *c, UiRect picture)
{
    enum { BAND = 2, COLS = 96 };
    static unsigned int top[UI_W], bottom[UI_W];
    int y0 = picture.y, y1 = picture.y + picture.h;
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        int x0 = x - COLS / 2, x1 = x + COLS / 2;
        if (x0 < picture.x) x0 = picture.x;
        if (x1 > picture.x + picture.w) x1 = picture.x + picture.w;
        top[x] = ref_average(c, x0, x1, y0, y0 + BAND);
        bottom[x] = ref_average(c, x0, x1, y1 - BAND, y1);
    }
    for (int x = picture.x; x < picture.x + picture.w; x++) {
        for (int y = 0; y < y0; y++)
            c->px[y][x] = ref_faded(top[x], 115 + 140 * (unsigned int)y / (unsigned int)(y0 > 1 ? y0 : 1));
        for (int y = y1; y < UI_H; y++)
            c->px[y][x] = ref_faded(bottom[x], 115 + 140 * (unsigned int)(UI_H - 1 - y) / (unsigned int)(UI_H - y1 > 1 ? UI_H - y1 - 1 : 1));
    }
    ref_extend_sides(c, (UiRect){picture.x, 0, picture.w, UI_H}, BAND);
}

/* A picture with structure: bands of colour that change along both axes. */
static void picture(Canvas *c, UiRect r)
{
    for (int y = r.y; y < r.y + r.h; y++)
        for (int x = r.x; x < r.x + r.w; x++)
            c->px[y][x] = UI_RGBA((x * 7 + y) & 255, (y * 3) & 255, ((x + y) / 2) & 255, 255);
}

static void test_soft(void)
{
    const unsigned int ground = UI_RGBA(9, 9, 9, 255);
    /* sides: a full-height column, the reference's case: the same pixels */
    UiRect column = {192, 0, 256, UI_H};
    canvas_clear(&a, ground), picture(&a, column);
    memcpy(&ref, &a, sizeof a);
    kit_extend_soft(&a, KIT_ALL, column, KIT_SOFT_SIDES);
    ref_extend_sides(&ref, column, 16);
    CHECK(same(&a, &ref), "sides: the reference's pixels for a full-height column");
    CHECK(inside(&a, (UiRect){0, 0, 192, UI_H}, ground) == 192 * UI_H, "sides: everything left of it written");
    /* the darkening: a flat red edge gives red at 254/255 beside it, 115/255 at the canvas edge */
    canvas_clear(&a, ground);
    kit_fill(&a, KIT_ALL, (UiRect){200, 60, 240, 240}, UI_RGBA(200, 0, 0, 255));
    kit_fill(&a, KIT_ALL, (UiRect){320, 60, 120, 240}, UI_RGBA(0, 0, 200, 255));
    memcpy(&b, &a, sizeof a);
    kit_extend_soft(&a, KIT_ALL, (UiRect){200, 60, 240, 240}, KIT_SOFT_SIDES);
    CHECK(a.px[180][199] == UI_RGBA(200 * (115 + 140 * 199 / 200) / 255, 0, 0, 255) && a.px[180][0] == UI_RGBA(200 * 115 / 255, 0, 0, 255),
          "sides: full colour beside the content, 45%% at the edge (%08x %08x)", a.px[180][199], a.px[180][0]);
    CHECK(a.px[180][440] == UI_RGBA(0, 0, 200, 255) && a.px[180][639] == UI_RGBA(0, 0, 200 * 115 / 255, 255),
          "sides: the right side from the right edge (%08x %08x)", a.px[180][440], a.px[180][639]);
    int darkens = 1;
    for (int x = 1; x < 200; x++)
        darkens = darkens && ch(a.px[180][x], 0) >= ch(a.px[180][x - 1], 0);
    CHECK(darkens, "sides: darker toward the canvas edge");
    CHECK(memcmp(&a.px[0][200], &b.px[0][200], 240 * 4) == 0 && memcmp(&a.px[359][200], &b.px[359][200], 240 * 4) == 0 &&
              memcmp(&a.px[180][200], &b.px[180][200], 240 * 4) == 0,
          "sides: the content's own columns are left alone");
    /* rows past the content take its nearest row, not black (the kit's) */
    CHECK(a.px[0][100] == a.px[59][100] && a.px[359][100] == a.px[300][100] && ch(a.px[0][100], 0) > 100,
          "sides: rows past the content take its nearest row (%08x)", a.px[0][100]);
    /* the 96-row window: a row deep in green takes green, a row at the seam a mix */
    canvas_clear(&a, ground);
    kit_fill(&a, KIT_ALL, (UiRect){200, 0, 240, 180}, UI_RGBA(0, 200, 0, 255));
    kit_fill(&a, KIT_ALL, (UiRect){200, 180, 240, 180}, UI_RGBA(200, 0, 0, 255));
    kit_extend_soft(&a, KIT_ALL, (UiRect){200, 0, 240, UI_H}, KIT_SOFT_SIDES);
    CHECK(ch(a.px[100][150], 0) == 0 && ch(a.px[100][150], 1) > 150, "sides: 48 rows from the seam is all green");
    CHECK(ch(a.px[180][150], 0) > 50 && ch(a.px[180][150], 1) > 50, "sides: at the seam a mix (%08x)", a.px[180][150]);
    CHECK(ch(a.px[131][150], 0) == 0 && ch(a.px[133][150], 0) > 0, "sides: the window is 96 rows (%08x %08x)", a.px[131][150], a.px[133][150]);

    /* around: the reference's pixels for a picture inside the canvas */
    UiRect pic = {192, 84, 256, 192};
    canvas_clear(&a, ground), picture(&a, pic);
    memcpy(&ref, &a, sizeof a);
    kit_extend_soft(&a, KIT_ALL, pic, KIT_SOFT_AROUND);
    ref_extend_around(&ref, pic);
    CHECK(same(&a, &ref), "around: the reference's pixels");
    CHECK(inside(&a, (UiRect){0, 0, UI_W, 84}, ground) == UI_W * 84 && inside(&a, (UiRect){0, 276, UI_W, 84}, ground) == UI_W * 84,
          "around: above and below written");
    /* the clip changes nothing inside it */
    static const UiRect clips[] = {{50, 30, 100, 100}, {0, 0, 640, 40}, {180, 70, 300, 30}, {600, 300, 100, 100}};
    for (int mode = 0; mode < 2; mode++)
        for (int i = 0; i < 4; i++) {
            canvas_clear(&b, ground), picture(&b, pic);
            memcpy(&ref, &b, sizeof b);
            kit_extend_soft(&b, clips[i], pic, mode);
            canvas_clear(&a, ground), picture(&a, pic);
            kit_extend_soft(&a, KIT_ALL, pic, mode);
            UiRect cut = ui_rect_intersect(clips[i], KIT_ALL);
            int in_ok = 1, out_ok = 1;
            for (int y = 0; y < UI_H; y++)
                for (int x = 0; x < UI_W; x++) {
                    int in = kit_hit(cut, x, y);
                    if (in)
                        in_ok = in_ok && b.px[y][x] == a.px[y][x];
                    else
                        out_ok = out_ok && b.px[y][x] == ref.px[y][x];
                }
            CHECK(in_ok && out_ok, "mode %d clip %d: the whole canvas's result inside the clip, nothing outside", mode, i);
        }
    /* content off the canvas, empty, or partly off */
    canvas_clear(&a, SENT);
    kit_extend_soft(&a, KIT_ALL, (UiRect){700, 10, 50, 50}, KIT_SOFT_AROUND);
    kit_extend_soft(&a, KIT_ALL, (UiRect){10, 10, 0, 50}, KIT_SOFT_SIDES);
    CHECK(outside(&a, (UiRect){0, 0, 0, 0}, SENT) == 0, "content off the canvas draws nothing");
    canvas_clear(&a, ground), picture(&a, (UiRect){0, 0, 300, UI_H});
    memcpy(&ref, &a, sizeof a);
    kit_extend_soft(&a, KIT_ALL, (UiRect){-100, -50, 400, 1000}, KIT_SOFT_SIDES);
    ref_extend_sides(&ref, (UiRect){0, 0, 300, UI_H}, 16);
    CHECK(same(&a, &ref), "content partly off: as the part on the canvas");
    /* extremes, clips, NULL */
    for (int i = 0; i < NX * 4; i++) {
        UiRect clip = i % 2 ? (UiRect){100, 60, 200, 150} : xrect(i + 5), content = i % 3 ? xrect(i) : (UiRect){120, 80, 90, 70};
        canvas_clear(&a, SENT);
        kit_extend_soft(&a, clip, content, i & 2 ? KIT_SOFT_AROUND : X[i % NX]);
        CHECK(outside(&a, clip, SENT) == 0, "soft extension %d stays in its clip", i);
        UiRect in = ui_rect_intersect(content, KIT_ALL);
        CHECK(inside(&a, ui_rect_intersect(in, clip), SENT) == 0, "and leaves its content alone (%d)", i);
    }
    kit_extend_soft(NULL, KIT_ALL, pic, KIT_SOFT_AROUND);
}

/* ------------------------------------------------ 11: paper */

/* view_clan.c:131-181 on a whole canvas, from SRC's PATCH and TONE */
static void ref_parchment(Canvas *c, const UiImage *src, UiRect patch, const int mean[3])
{
    int PW = patch.w, PH = patch.h;
    static int grain[256][256][3];
    for (int y = 0; y < PH; y++)
        for (int x = 0; x < PW; x++)
            for (int k = 0; k < 3; k++) {
                int local = 0, n = 0;
                for (int dy = -2; dy <= 2; dy++)
                    for (int dx = -2; dx <= 2; dx++) {
                        int yy = y + dy, xx = x + dx;
                        if (yy < 0 || yy >= PH || xx < 0 || xx >= PW)
                            continue;
                        local += (int)ch(src->px[(patch.y + yy) * src->w + patch.x + xx], k);
                        n++;
                    }
                grain[y][x][k] = (int)ch(src->px[(patch.y + y) * src->w + patch.x + x], k) - local / n;
            }
    for (int y = 0; y < UI_H; y++) {
        int ty = y % (2 * PH);
        ty = ty < PH ? ty : 2 * PH - 1 - ty;
        int dy = 2 * y - UI_H;
        for (int x = 0; x < UI_W; x++) {
            int tx = x % (2 * PW);
            tx = tx < PW ? tx : 2 * PW - 1 - tx;
            int dx = (2 * x - UI_W) * UI_H / UI_W;
            int keep = 256 - 96 * (dx * dx + dy * dy) / (2 * UI_H * UI_H);
            unsigned int out = 0xff000000u;
            for (int k = 0; k < 3; k++) {
                int v = mean[k] * keep / 256 + grain[ty][tx][k];
                out |= (unsigned int)(v < 0 ? 0 : v > 255 ? 255 : v) << (8 * k);
            }
            c->px[y][x] = out;
        }
    }
}

static unsigned int paper_px[64 * 48];

static void test_paper(void)
{
    UiImage src = {64, 48, paper_px};
    /* a flat picture has no grain: the tone, darkened toward the corners */
    for (int i = 0; i < 64 * 48; i++)
        paper_px[i] = UI_RGBA(120, 100, 80, 255);
    canvas_clear(&a, 0);
    CHECK(kit_parchment(&a, KIT_ALL, KIT_ALL, &src, (UiRect){4, 4, 16, 30}, UI_RGBA(120, 100, 80, 255)) == 0, "parchment draws");
    CHECK(a.px[180][320] == UI_RGBA(120, 100, 80, 255), "the tone at the centre (%08x)", a.px[180][320]);
    CHECK(a.px[0][0] == UI_RGBA(120 * 160 / 256, 100 * 160 / 256, 80 * 160 / 256, 255), "62%% in the corner (%08x)", a.px[0][0]);
    /* with grain: the reference's pixels when AREA is the canvas */
    for (int y = 0; y < 48; y++)
        for (int x = 0; x < 64; x++)
            paper_px[y * 64 + x] = UI_RGBA(140 + (x * 37 + y * 11) % 41 - 20, 120 + (x * 13 + y * 29) % 31 - 15, 90 + (x ^ y) % 17, 255);
    int mean[3] = {150, 128, 96};
    UiRect patch = {6, 3, 16, 40};
    canvas_clear(&a, 0);
    kit_parchment(&a, KIT_ALL, KIT_ALL, &src, patch, UI_RGBA(150, 128, 96, 255));
    ref_parchment(&ref, &src, patch, mean);
    CHECK(same(&a, &ref), "parchment: the reference's pixels over the canvas");
    int varies = 0;
    for (int x = 300; x < 340; x++)
        varies += a.px[180][x] != a.px[180][x + 1];
    CHECK(varies > 10, "and it has grain (%d)", varies);
    /* an area: the vignette and tiles follow it; nothing outside it is written */
    UiRect area = {100, 50, 200, 100};
    canvas_clear(&a, SENT);
    kit_parchment(&a, KIT_ALL, area, &src, patch, UI_RGBA(150, 128, 96, 255));
    CHECK(outside(&a, area, SENT) == 0 && inside(&a, area, SENT) == 200 * 100, "parchment fills its area alone");
    for (int i = 0; i < 64 * 48; i++)
        paper_px[i] = UI_RGBA(120, 100, 80, 255);
    kit_parchment(&a, KIT_ALL, area, &src, patch, UI_RGBA(120, 100, 80, 255));
    CHECK(a.px[100][200] == UI_RGBA(120, 100, 80, 255) && a.px[50][100] == UI_RGBA(75, 62, 50, 255), "its centre and corner (%08x %08x)",
          a.px[100][200], a.px[50][100]);
    /* the ring mean */
    for (int y = 0; y < 48; y++)
        for (int x = 0; x < 64; x++)
            paper_px[y * 64 + x] = x < 6 || y < 6 || x >= 58 || y >= 42 ? UI_RGBA(30, 60, 90, 255) : UI_RGBA(250, 0, 0, 255);
    CHECK(kit_ring_mean(&src, (UiRect){0, 0, 64, 48}, 6) == UI_RGBA(30, 60, 90, 255), "the ring's mean leaves the middle out");
    CHECK(kit_ring_mean(&src, (UiRect){0, 0, 64, 48}, 0) == UI_RGBA(0, 0, 0, 255) &&
              kit_ring_mean(&src, (UiRect){100, 0, 10, 10}, 3) == UI_RGBA(0, 0, 0, 255) && kit_ring_mean(NULL, KIT_ALL, 3) == UI_RGBA(0, 0, 0, 255),
          "no ring pixels: black");
    CHECK(kit_ring_mean(&src, (UiRect){10, 10, 20, 20}, 100) == UI_RGBA(250, 0, 0, 255), "a ring wider than the rect is all of it");

    /* feather: the edge fades in over FEATHER pixels */
    for (int i = 0; i < 64 * 48; i++)
        paper_px[i] = UI_RGBA(240, 0, 0, 255);
    const unsigned int blue = UI_RGBA(0, 0, 200, 255);
    canvas_clear(&a, blue);
    kit_feather(&a, KIT_ALL, 100, 100, &src, (UiRect){0, 0, 0, 0}, 10);
    CHECK(a.px[100][100] == blue && a.px[124][100] == blue, "the outermost pixels keep the ground");
    CHECK(a.px[124][105] == UI_RGBA(240 * 128 / 256, 0, 200 * 128 / 256, 255), "5 of 10 in is half (%08x)", a.px[124][105]);
    CHECK(a.px[124][132] == UI_RGBA(240, 0, 0, 255) && a.px[110][110] == UI_RGBA(240, 0, 0, 255), "past the feather the picture");
    CHECK(outside(&a, (UiRect){100, 100, 64, 48}, blue) == 0 && premultiplied(&a), "only its own rect");
    int ramp = 1;
    for (int x = 101; x < 112; x++)
        ramp = ramp && ch(a.px[124][x], 0) >= ch(a.px[124][x - 1], 0);
    CHECK(ramp, "a ramp from the edge in");
    canvas_clear(&a, blue);
    kit_feather(&a, KIT_ALL, 100, 100, &src, (UiRect){0, 0, 0, 0}, 0);
    CHECK(a.px[100][100] == UI_RGBA(240, 0, 0, 255), "feather 0 is a hard edge");
    kit_feather(&a, KIT_ALL, 0, 0, &src, (UiRect){10, 10, 20, 20}, 4);
    CHECK(a.px[10][10] == UI_RGBA(240, 0, 0, 255) && a.px[0][0] == blue, "a part of the picture");
    /* a translucent picture mixes as premultiplied colour */
    for (int i = 0; i < 64 * 48; i++)
        paper_px[i] = UI_RGBA(60, 0, 0, 128);
    canvas_clear(&a, blue);
    kit_feather(&a, KIT_ALL, 100, 100, &src, (UiRect){0, 0, 0, 0}, 0);
    CHECK(a.px[120][120] == UI_RGBA(60, 0, 200 * 127 / 255, 255) && premultiplied(&a), "translucent: source over (%08x)", a.px[120][120]);
    /* clips, extremes, NULL */
    for (int i = 0; i < NX * 3; i++) {
        UiRect clip = i % 2 ? (UiRect){100, 60, 200, 150} : xrect(i + 2);
        canvas_clear(&a, SENT);
        kit_parchment(&a, clip, i % 3 ? xrect(i) : KIT_ALL, &src, i % 4 ? xrect(i + 1) : patch, (unsigned int)X[i % NX]);
        kit_feather(&a, clip, X[i % NX], X[(i + 3) % NX], &src, i % 2 ? xrect(i) : (UiRect){0, 0, 0, 0}, X[(i + 5) % NX]);
        kit_feather(&a, clip, 150 + i, 100 - i, &src, (UiRect){0, 0, 0, 0}, X[i % NX]);
        CHECK(outside(&a, clip, SENT) == 0, "paper %d stays in its clip", i);
        (void)kit_ring_mean(&src, xrect(i), X[(i + 4) % NX]);
    }
    CHECK(kit_parchment(&a, KIT_ALL, KIT_ALL, NULL, patch, 0) == -1 && kit_parchment(&a, KIT_ALL, KIT_ALL, &src, (UiRect){70, 0, 5, 5}, 0) == -1 &&
              kit_parchment(NULL, KIT_ALL, KIT_ALL, &src, patch, 0) == 0,
          "parchment's bad arguments");
    UiImage empty = {0, 0, NULL};
    kit_feather(NULL, KIT_ALL, 0, 0, &src, KIT_ALL, 3), kit_feather(&a, KIT_ALL, 0, 0, NULL, KIT_ALL, 3);
    kit_feather(&a, KIT_ALL, 0, 0, &empty, KIT_ALL, 3);
}

/* ------------------------------------------- 1: text without inline graphics */

static int enc(const char *markup, unsigned char *out, int cap)
{
    int n = kit_text_encode(markup, out, cap);
    return n > 0 ? n : 0;
}

static void test_no_inline(void)
{
    unsigned char with[64], plain[64], icon[16];
    int nw = enc("{A}Go", with, sizeof with), np = enc("Go", plain, sizeof plain), ni = enc("{A}", icon, sizeof icon);
    KitTextStyle st = kit_text_style(KIT_INK_DEFAULT, KIT_LEFT), off = st;
    st.valign = off.valign = KIT_TOP;
    off.no_inline = 1;
    KitTextInfo iw = kit_text_measure(with, nw, 0, &st), io = kit_text_measure(with, nw, 0, &off), ip = kit_text_measure(plain, np, 0, &st);
    CHECK(io.w == ip.w && iw.w > ip.w, "an icon is not measured with no_inline (%d %d %d)", iw.w, io.w, ip.w);
    CHECK(iw.units == 3 && io.units == 2, "nor counted for the reveal (%d %d)", iw.units, io.units);
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_draw(&a, KIT_ALL, (UiRect){100, 100, 200, 16}, icon, ni, &off);
    kit_text_draw(&b, KIT_ALL, (UiRect){100, 100, 200, 16}, icon, ni, &st);
    CHECK(outside(&a, (UiRect){0, 0, 0, 0}, 0) == 0 && outside(&b, (UiRect){0, 0, 0, 0}, 0) > 20, "an icon is not drawn with no_inline, is without");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_draw(&a, KIT_ALL, (UiRect){100, 100, 200, 16}, with, nw, &off);
    kit_text_draw(&b, KIT_ALL, (UiRect){100, 100, 200, 16}, plain, np, &st);
    CHECK(same(&a, &b) && outside(&a, (UiRect){0, 0, 0, 0}, 0) > 20, "\"{A}Go\" without icons draws as \"Go\"");
    off.align = KIT_RIGHT, st.align = KIT_RIGHT;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_markup(&a, KIT_ALL, (UiRect){100, 100, 200, 16}, "{icon:5}Back{B}", &off);
    kit_text_markup(&b, KIT_ALL, (UiRect){100, 100, 200, 16}, "Back", &st);
    CHECK(same(&a, &b), "and is aligned by its width without them");
    /* the hint bar: a label's own button icon leaves it as the plain label */
    KitHint h1[2] = {{UI_GLYPH_A, "{A}OK"}, {UI_GLYPH_B, "{B} Back"}}, h2[2] = {{UI_GLYPH_A, "OK"}, {UI_GLYPH_B, " Back"}};
    for (int align = 0; align < 2; align++) {
        KitHints o = {UI_DEVICE_GAMEPAD, UI_PAD_DS, 0, KIT_INK_DEFAULT, align ? KIT_LEFT : KIT_RIGHT};
        UiRect hit1[2], hit2[2];
        canvas_clear(&a, 0), canvas_clear(&b, 0);
        kit_hint_bar(&a, KIT_ALL, (UiRect){0, 344, 640, 16}, h1, 2, &o, hit1);
        kit_hint_bar(&b, KIT_ALL, (UiRect){0, 344, 640, 16}, h2, 2, &o, hit2);
        CHECK(same(&a, &b) && memcmp(hit1, hit2, sizeof hit1) == 0, "hint labels lose their icons, drawn and measured (align %d)", align);
    }
    /* every other caller is as before: the icon draws */
    canvas_clear(&a, 0);
    kit_text_markup(&a, KIT_ALL, (UiRect){100, 100, 200, 16}, "{A}", NULL);
    CHECK(outside(&a, (UiRect){0, 0, 0, 0}, 0) > 20, "the default style draws icons");
    for (int i = 0; i < NX; i++) {
        canvas_clear(&a, SENT);
        UiRect clip = {150, 90, 120, 40};
        off.wrap = i & 1, off.reveal = X[i], off.page = i % 3 ? 0 : X[i];
        kit_text_draw(&a, clip, xrect(i), with, nw, &off);
        kit_hint_bar(&a, clip, xrect(i + 1), h1, 2, NULL, NULL);
        CHECK(outside(&a, clip, SENT) == 0, "no_inline text %d stays in its clip", i);
    }
}

/* ---------------------------------------------- 2: pad shape-button colours */

static void test_button_colors(void)
{
    UiImage keys;
    unsigned int light = 0, dark = 0, want_light = 0, want_dark = 0;
    int lo = INT_MAX, hi = -1;
    CHECK(art_ui_texture("com_key", &keys) == 0 && keys.w >= 16 && keys.h >= 160, "com_key loads");
    for (int y = 0; y < 16; y++)
        for (int x = 0; x < 16; x++) {
            unsigned int p = keys.px[(144 + y) * keys.w + x];
            if (p >> 24 != 255)
                continue;
            int luma = (int)ch(p, 0) * 3 + (int)ch(p, 1) * 6 + (int)ch(p, 2);
            if (luma < lo)
                lo = luma, want_dark = p;
            if (luma > hi)
                hi = luma, want_light = p;
        }
    CHECK(kit_button_colors(&light, &dark) == 0 && light == want_light && dark == want_dark,
          "sampled from com_key's A: light %08x (want %08x), dark %08x (want %08x)", light, want_light, dark, want_dark);
    CHECK(light != UI_RGBA(248, 248, 248, 255) && dark != UI_RGBA(24, 24, 24, 255),
          "the art's colours are not the fallback ones (%08x %08x)", light, dark);
    CHECK(kit_button_colors(NULL, NULL) == 0, "NULL pointers");
    static const UiGlyph faces[4] = {UI_GLYPH_A, UI_GLYPH_B, UI_GLYPH_X, UI_GLYPH_Y};
    for (int i = 0; i < 4; i++) {
        UiGlyphArt art = ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, faces[i]);
        canvas_clear(&a, 0);
        int w = kit_button(&a, KIT_ALL, 100, 100, faces[i], UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION);
        int fallback = 0;
        for (int y = 100; y < 116; y++)
            for (int x = 100; x < 116; x++)
                fallback += a.px[y][x] == UI_RGBA(248, 248, 248, 255) || a.px[y][x] == UI_RGBA(24, 24, 24, 255);
        CHECK(art.kind == UI_GLYPH_ART_SHAPE && w == 16 && a.px[103][107] == light && a.px[101][107] == dark && fallback == 0,
              "playstation %d: face in the art's light, rim in its dark (%08x %08x)", i, a.px[103][107], a.px[101][107]);
        CHECK(outside(&a, (UiRect){100, 100, 16, 16}, 0) == 0, "a shape button is 16 x 16");
        canvas_clear(&a, SENT);
        kit_button(&a, (UiRect){104, 104, 6, 6}, 100, 100, faces[i], UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION);
        CHECK(outside(&a, (UiRect){104, 104, 6, 6}, SENT) == 0, "a shape button is clipped");
        for (int k = 0; k < NX; k++)
            kit_button(&a, KIT_ALL, X[k], X[(k + 4) % NX], faces[i], UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION);
    }
}

/* ------------------------------------------------------------- 4: rebox */

static const int frame_ids[] = {0x00, 0x01, 0x03, 0x04, 0x06, 0x08, 0x0b};
enum { NFRAME = sizeof frame_ids / sizeof frame_ids[0] };

static void test_rebox(void)
{
    KitLayout *l = NULL;
    CHECK(kit_layout_open("name", 0xa, &l) == 0 && l, "name layout 0xa opens");
    if (!l)
        return;
    const DslLayout *info = kit_layout_info(l);
    DslElement file[NFRAME];
    long long x0 = LLONG_MAX, y0 = LLONG_MAX, x1 = LLONG_MIN, y1 = LLONG_MIN;
    int images = 0;
    for (int i = 0; i < NFRAME; i++) {
        KitElement *k = kit_layout_find(l, frame_ids[i]);
        CHECK(k && k->e.kind == DSL_IMAGE, "element %#x is an image", frame_ids[i]);
        if (!k)
            return;
        file[i] = info->elements[k - kit_layout_at(l, 0)];
        x0 = file[i].x < x0 ? file[i].x : x0, y0 = file[i].y < y0 ? file[i].y : y0;
        x1 = file[i].x + file[i].w > x1 ? file[i].x + file[i].w : x1;
        y1 = file[i].y + file[i].h > y1 ? file[i].y + file[i].h : y1;
        images += file[i].w > 0 && file[i].h > 0;
    }
    UiRect box = {(int)x0, (int)y0, (int)(x1 - x0), (int)(y1 - y0)};
    CHECK(kit_layout_rebox(l, frame_ids, NFRAME, box) == images, "rebox to its own box shows them");
    int identity = 1;
    for (int i = 0; i < NFRAME; i++) {
        const DslElement *e = &kit_layout_find(l, frame_ids[i])->e;
        identity = identity && e->x == file[i].x && e->y == file[i].y && e->w == file[i].w && e->h == file[i].h;
    }
    CHECK(identity, "its own box leaves every element where it was");
    /* grown and moved: each element by the rule for its place in the box */
    UiRect t = {box.x - 30, box.y + 10, box.w + 60, box.h + 40};
    kit_layout_rebox(l, frame_ids, NFRAME, t);
    int stretched = 0, far = 0, near = 0, rule = 1;
    for (int i = 0; i < NFRAME; i++) {
        const DslElement *e = &kit_layout_find(l, frame_ids[i])->e, *f = &file[i];
        int n0 = f->x <= box.x + 16, n1 = f->x + f->w >= box.x + box.w - 16;
        if (n0 && n1)
            rule = rule && e->x == f->x - 30 && e->w == f->w + 60, stretched++;
        else if (n1)
            rule = rule && e->x == f->x + 30 && e->w == f->w, far++;
        else
            rule = rule && e->x == f->x - 30 && e->w == f->w, near++;
        int m0 = f->y <= box.y + 16, m1 = f->y + f->h >= box.y + box.h - 16;
        if (m0 && m1)
            rule = rule && e->y == f->y + 10 && e->h == f->h + 40;
        else if (m1)
            rule = rule && e->y == f->y + 50 && e->h == f->h;
        else
            rule = rule && e->y == f->y + 10 && e->h == f->h;
    }
    CHECK(rule && stretched > 0 && far > 0 && near > 0, "each element kept, moved or stretched by its place (%d %d %d)", stretched, far, near);
    /* from the file's geometry: a second call does not compound */
    KitElement once[NFRAME], twice[NFRAME];
    UiRect t2 = {box.x + 5, box.y - 7, box.w + 20, box.h + 3};
    kit_layout_rebox(l, frame_ids, NFRAME, t2);
    for (int i = 0; i < NFRAME; i++)
        twice[i] = *kit_layout_find(l, frame_ids[i]);
    kit_layout_reset(l);
    kit_layout_rebox(l, frame_ids, NFRAME, t2);
    for (int i = 0; i < NFRAME; i++)
        once[i] = *kit_layout_find(l, frame_ids[i]);
    CHECK(memcmp(once, twice, sizeof once) == 0, "rebox twice is rebox once");
    /* drawn alone, everything lands in the target */
    for (int i = 0; i < kit_layout_count(l); i++)
        kit_layout_at(l, i)->visible = 0;
    UiRect big = {40, 30, 300, 150};
    kit_layout_rebox(l, frame_ids, NFRAME, big);
    canvas_clear(&a, SENT);
    CHECK(kit_layout_draw(&a, KIT_ALL, 100, 20, l, NULL) == 0, "the reboxed frame draws");
    CHECK(outside(&a, (UiRect){140, 50, 300, 150}, SENT) == 0 && inside(&a, (UiRect){140, 50, 300, 150}, SENT) > 300 * 150 / 2,
          "within the target and over most of it");
    CHECK(a.px[50 + 75][140 + 150] != SENT && a.px[50 + 2][140 + 299 - 2] != SENT, "the body and the far corner (%08x)", a.px[125][290]);
    /* too small: the elements that lose their area are hidden, not failures */
    int shown = kit_layout_rebox(l, frame_ids, NFRAME, (UiRect){0, 0, 6, 6}), visible = 0;
    for (int i = 0; i < NFRAME; i++)
        visible += kit_layout_find(l, frame_ids[i])->visible;
    CHECK(shown == visible && shown < images, "a tiny target hides what has no room (%d of %d)", shown, images);
    canvas_clear(&a, SENT);
    CHECK(kit_layout_draw(&a, KIT_ALL, 0, 0, l, NULL) == 0, "and draws without failures");
    /* skips, NULL, extremes */
    static const int bogus[] = {0x7fff, -1};
    kit_layout_reset(l);
    CHECK(kit_layout_rebox(l, bogus, 2, big) == 0 && kit_layout_find(l, 0)->e.x == file[0].x, "unknown ids change nothing");
    CHECK(kit_layout_rebox(NULL, frame_ids, NFRAME, big) == 0 && kit_layout_rebox(l, NULL, 3, big) == 0 &&
              kit_layout_rebox(l, frame_ids, 0, big) == 0 && kit_layout_rebox(l, frame_ids, INT_MIN, big) == 0,
          "bad arguments");
    for (int i = 0; i < NX * 2; i++) {
        UiRect clip = i & 1 ? (UiRect){100, 60, 200, 150} : xrect(i + 3);
        kit_layout_rebox(l, frame_ids, NFRAME, xrect(i));
        canvas_clear(&a, SENT);
        kit_layout_draw(&a, clip, X[(i + 2) % NX], X[(i + 6) % NX], l, NULL);
        kit_layout_draw(&a, clip, 0, 0, l, NULL);
        CHECK(outside(&a, clip, SENT) == 0, "reboxed to extreme %d stays in its clip", i);
    }
    kit_layout_free(l);
}

/* ---------------------------------------------------- 5: status strip */

static void test_status(void)
{
    const unsigned int black = UI_RGBA(0, 0, 0, 255);
    UiRect band = {0, 0, 640, 16};
    CHECK(font_palette_count() > 17, "inks 15 and 17 exist (%d blocks)", font_palette_count());
    canvas_clear(&b, black);
    kit_fill(&b, KIT_ALL, band, UI_RGBA(12, 10, 14, 200));
    kit_fill(&b, KIT_ALL, (UiRect){0, 16, 640, 1}, UI_RGBA(255, 230, 180, 48));
    unsigned int ground = b.px[1][636], line = b.px[16][300];
    canvas_clear(&a, black);
    kit_status_strip(&a, KIT_ALL, band, NULL);
    CHECK(same(&a, &b), "no status: the band and its hairline on the row below");
    KitStatus s = kit_status_default();
    s.title = "Pieces", s.gil = 12345;
    canvas_clear(&a, black);
    kit_status_strip(&a, KIT_ALL, band, &s);
    CHECK(a.px[1][636] == ground && a.px[16][3] == line && a.px[17][3] == black && outside(&a, (UiRect){0, 0, 640, 17}, black) == 0,
          "the ground, the hairline, nothing below");
    CHECK(inside(&a, (UiRect){8, 0, 100, 16}, ground) > 20, "the title's glyphs");
    CHECK(inside(&a, (UiRect){532, 0, 100, 16}, ground) > 40, "the money and \"Gil\"");
    /* (a glyph's outline reaches a pixel past its advance: "Gil" ends at 632 inclusive) */
    CHECK(inside(&a, (UiRect){0, 0, 8, 16}, ground) == 0 && inside(&a, (UiRect){633, 0, 7, 16}, ground) == 0, "8 clear at either end");
    /* the number sits left of "Gil", 4 clear of it */
    int gw = kit_text_message(NULL, KIT_ALL, (UiRect){0, 0, 100, 16}, 18014, NULL).w;
    canvas_clear(&b, black);
    s.gil = 7;
    kit_status_strip(&b, KIT_ALL, band, &s);
    int rightmost = -1;
    for (int x = 0; x < UI_W; x++)
        for (int y = 0; y < 16; y++)
            if (a.px[y][x] != b.px[y][x])
                rightmost = x;
    CHECK(gw > 0 && rightmost >= 0 && rightmost < 632 - gw - 4 + 1, "the number ends left of \"Gil\" (%d, label %d wide)", rightmost, gw);
    s.gil = -1;
    canvas_clear(&b, black);
    kit_status_strip(&b, KIT_ALL, band, &s);
    CHECK(inside(&b, (UiRect){400, 0, 240, 16}, ground) == 0, "no money: nothing at the right");
    s.title = NULL, s.title_message = 18014;
    canvas_clear(&b, black);
    kit_status_strip(&b, KIT_ALL, band, &s);
    CHECK(inside(&b, (UiRect){8, 0, 60, 16}, ground) > 10, "a title by message");
    /* any band, clips, extremes, NULL */
    canvas_clear(&a, black);
    kit_status_strip(&a, KIT_ALL, (UiRect){100, 200, 300, 24}, &(KitStatus){0, "Mid", 9, 15, 17});
    CHECK(outside(&a, (UiRect){100, 200, 300, 25}, black) == 0 && inside(&a, (UiRect){100, 224, 300, 1}, black) == 300 &&
              a.px[201][399] == ground && inside(&a, (UiRect){108, 200, 40, 24}, ground) > 10,
          "anywhere");
    for (int i = 0; i < NX * 2; i++) {
        UiRect clip = i & 1 ? (UiRect){100, 0, 200, 30} : xrect(i + 1);
        KitStatus e = {X[i % NX], i & 2 ? "{A}T" : NULL, (long)X[(i + 1) % NX], X[(i + 2) % NX], X[(i + 3) % NX]};
        canvas_clear(&a, SENT);
        kit_status_strip(&a, clip, i % 3 ? xrect(i) : band, &e);
        kit_status_strip(&a, clip, band, &(KitStatus){0, "x", LONG_MAX, 15, 17});
        CHECK(outside(&a, clip, SENT) == 0, "status %d stays in its clip", i);
    }
    kit_status_strip(NULL, KIT_ALL, band, &s);
}

/* -------------------------------------------------------- 7: dialogue */

static void test_dialogue(void)
{
    UiImage img;
    CHECK(art_face(12, &img) == 0, "face 12 loads");
    unsigned char text[256];
    int n = enc("A word with the speaker.", text, sizeof text);
    KitDialogue d = kit_dialogue_default();
    d.face = 12;
    UiRect face, box = kit_dialogue_layout(KIT_ALL, text, n, &d, &face);
    int fw = img.w + 4, bw = 448 < 640 - 16 - fw ? 448 : 640 - 16 - fw;
    CHECK(box.w == bw && box.h == 64 && box.x == (640 - bw - fw) / 2 + fw && box.y == 360 - 64 - 8,
          "the box: %d wide, 3 rows, centred with the face, 8 above the bottom (%d %d %d %d)", bw, box.x, box.y, box.w, box.h);
    CHECK(face.x == box.x - 4 - img.w && face.y + face.h == box.y + box.h && face.w == img.w && face.h == img.h,
          "the face 4 left of it, bottoms level");
    d.face_right = 1;
    box = kit_dialogue_layout(KIT_ALL, text, n, &d, &face);
    CHECK(box.x == (640 - bw - fw) / 2 && face.x == box.x + box.w + 4, "the face at the right");
    d.face_right = 0;
    /* drawn: the frame, the face, the text; nothing outside the two */
    canvas_clear(&a, SENT);
    box = kit_dialogue(&a, KIT_ALL, KIT_ALL, text, n, &d);
    kit_dialogue_layout(KIT_ALL, text, n, &d, &face);
    long stray = 0, in_face = 0, in_box = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++) {
            int f = kit_hit(face, x, y), bx = kit_hit(box, x, y);
            if (a.px[y][x] == SENT)
                continue;
            stray += !f && !bx, in_face += f, in_box += bx;
        }
    CHECK(stray == 0 && in_face > 500 && in_box > box.w * box.h / 2, "frame and face drawn, nothing else (%ld %ld %ld)", stray, in_face, in_box);
    CHECK(inside(&a, (UiRect){box.x - 4, box.y, 4, box.h}, SENT) == 0, "the gap between face and box is clear");
    canvas_clear(&b, SENT);
    kit_face(&b, KIT_ALL, face, 12, 0, KIT_FACE_CENTER, kit_paint());
    int face_same = 1;
    for (int y = face.y; y < face.y + face.h; y++)
        for (int x = face.x; x < face.x + face.w && x < box.x; x++)
            face_same = face_same && a.px[y][x] == b.px[y][x];
    CHECK(face_same, "the face is kit_face's");
    /* the text: inside the box less 4, from 12, 8 */
    KitDialogue quiet = d;
    canvas_clear(&b, SENT);
    kit_dialogue(&b, KIT_ALL, KIT_ALL, text, 0, &quiet);
    int tx0 = INT_MAX, ty0 = INT_MAX, tx1 = -1, ty1 = -1;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (a.px[y][x] != b.px[y][x]) {
                tx0 = x < tx0 ? x : tx0, ty0 = y < ty0 ? y : ty0;
                tx1 = x > tx1 ? x : tx1, ty1 = y > ty1 ? y : ty1;
            }
    CHECK(tx0 >= box.x + 12 && ty0 >= box.y + 8 && tx0 <= box.x + 14 && ty1 < box.y + 8 + 16 && tx1 < box.x + box.w - 4,
          "the row at 12, 8 inside the box (%d,%d..%d,%d)", tx0, ty0, tx1, ty1);
    /* more rows make it taller; WIDTH narrows it; no face centres it */
    int nl = enc("one\ntwo\nthree\nfour\nfive", text, sizeof text);
    box = kit_dialogue_layout(KIT_ALL, text, nl, &d, NULL);
    CHECK(box.h == 5 * 16 + 16, "five rows: 96 high (%d)", box.h);
    d.width = 200;
    box = kit_dialogue_layout(KIT_ALL, text, nl, &d, NULL);
    CHECK(box.w == 200, "WIDTH caps it");
    d.width = 0, d.face = 0;
    box = kit_dialogue_layout((UiRect){100, 0, 400, 200}, text, n, &d, &face);
    CHECK(box.w == 400 - 16 && box.x == 108 && face.w == 0, "no face: centred, no face rect");
    box = kit_dialogue_layout((UiRect){0, 0, 100, 30}, text, n, &(KitDialogue){12, 0, 0, -1, 0, 0, 0, 0, 17, KIT_FRAME_FRAMED, {-1, 0, 0, 0, 0, 0}}, NULL);
    CHECK(box.w == (100 - 16 - fw > 0 ? 100 - 16 - fw : 0) && box.h == 22, "a small area: the width and height cut (%d %d)", box.w, box.h);
    box = kit_dialogue_layout((UiRect){0, 0, 60, 4}, text, n, &(KitDialogue){12, 0, 0, -1, 0, 0, 0, 0, 17, KIT_FRAME_FRAMED, {-1, 0, 0, 0, 0, 0}}, NULL);
    CHECK(box.w == 0 && box.h == 0, "no room: an empty box (%d %d)", box.w, box.h);
    /* the long words wrap at the box's width less 24 */
    d = kit_dialogue_default();
    int nlong = enc("These words run on past the end of one row so that they have to wrap onto another", text, sizeof text);
    box = kit_dialogue_layout((UiRect){0, 0, 300, 360}, text, nlong, &d, NULL);
    KitTextStyle st = kit_text_style(17, KIT_LEFT);
    st.wrap = 1;
    CHECK(box.h == (kit_text_measure(text, nlong, box.w - 24, &st).lines > 3 ? kit_text_measure(text, nlong, box.w - 24, &st).lines : 3) * 16 + 16,
          "wrapped at the width less 24");
    /* clips, extremes, NULL */
    d.face = 12, d.more = 1;
    for (int i = 0; i < NX * 2; i++) {
        UiRect clip = i & 1 ? (UiRect){100, 200, 300, 100} : xrect(i + 4), area = i % 3 ? xrect(i) : KIT_ALL;
        KitDialogue e = d;
        e.width = X[(i + 1) % NX], e.reveal = X[(i + 2) % NX], e.page = i % 4 ? 0 : X[i % NX], e.face_right = i & 2;
        e.face = i % 5 ? 12 : X[i % NX];
        canvas_clear(&a, SENT);
        kit_dialogue(&a, clip, area, text, i % 7 ? nlong : X[i % NX] & 0xff, &e);
        CHECK(outside(&a, clip, SENT) == 0 && outside(&a, area, SENT) == 0, "dialogue %d stays in its clip and area", i);
    }
    canvas_clear(&a, SENT);
    kit_dialogue(&a, KIT_ALL, KIT_ALL, NULL, 5, NULL);
    kit_dialogue_markup(&a, KIT_ALL, KIT_ALL, NULL, NULL);
    CHECK(inside(&a, KIT_ALL, SENT) > 0, "NULL text and style: the box alone");
    kit_dialogue(NULL, KIT_ALL, KIT_ALL, text, n, &d);
    kit_dialogue_layout(KIT_ALL, NULL, 0, NULL, NULL);
}

/* --------------------------------------------------- 8: per-glyph text */

static void test_glyphs(void)
{
    unsigned char g[8];
    int n = text_encode_ascii("AB", g, sizeof g);
    unsigned int c0[4], c8[4], c9[4];
    CHECK(n == 2 && font_palette_colors(0, c0) == 0 && font_palette_colors(8, c8) == 0 && font_palette_colors(9, c9) == 0, "glyphs and inks");
    int xoff[2] = {0, 30}, inks[2] = {8, 9};
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_text_glyphs(&a, KIT_ALL, 100, 100, g, xoff, NULL, 2, 0) == 2, "two glyphs placed");
    font_draw_colors(&b, KIT_ALL, 100, 100, &g[0], 1, c0);
    font_draw_colors(&b, KIT_ALL, 130, 100, &g[1], 1, c0);
    CHECK(same(&a, &b) && outside(&a, (UiRect){0, 0, 0, 0}, 0) > 20, "each at its own offset");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_glyphs(&a, KIT_ALL, 100, 100, g, xoff, inks, 2, 0);
    font_draw_colors(&b, KIT_ALL, 100, 100, &g[0], 1, c8);
    font_draw_colors(&b, KIT_ALL, 130, 100, &g[1], 1, c9);
    CHECK(same(&a, &b), "each in its own ink");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_text_glyphs(&a, KIT_ALL, 100, 100, g, NULL, NULL, 2, 0);
    KitTextStyle st = kit_text_style(0, KIT_LEFT);
    st.valign = KIT_TOP;
    kit_text_draw(&b, KIT_ALL, (UiRect){100, 100, 200, 16}, g, 2, &st);
    CHECK(same(&a, &b), "no offsets: set by their widths, as a row draws");
    unsigned char mixed[4] = {g[0], 0xc5, 0, g[1]};
    int moff[4] = {0, 10, 20, 30}, bad[2] = {0, 99999};
    CHECK(kit_text_glyphs(&a, KIT_ALL, 0, 0, mixed, moff, NULL, 4, 0) == 2 && kit_text_glyphs(NULL, KIT_ALL, 0, 0, mixed, moff, NULL, 4, 0) == 2,
          "control bytes and 0 skipped");
    canvas_clear(&a, 0);
    CHECK(kit_text_glyphs(&a, KIT_ALL, 100, 100, g, xoff, bad, 2, 0) == 1 && inside(&a, (UiRect){130, 100, 16, 16}, 0) == 0,
          "a glyph in no ink is not drawn");
    int wobble[8];
    for (int i = 0; i < NX; i++) {
        UiRect clip = {120, 90, 40, 30};
        for (int k = 0; k < 8; k++)
            wobble[k] = X[(i + k) % NX];
        canvas_clear(&a, SENT);
        kit_text_glyphs(&a, clip, X[i], X[(i + 5) % NX], g, wobble, wobble, 2, X[i]);
        kit_text_glyphs(&a, clip, 110, 95, g, wobble, NULL, 2, 0);
        CHECK(outside(&a, clip, SENT) == 0, "per-glyph text %d stays in its clip", i);
        canvas_clear(&a, SENT);
        kit_text_glyphs(&a, xrect(i), 120, 100, g, NULL, NULL, 2, 0);
        CHECK(outside(&a, xrect(i), SENT) == 0, "and in an extreme clip %d", i);
    }
    CHECK(kit_text_glyphs(&a, KIT_ALL, 0, 0, NULL, xoff, inks, 2, 0) == 0 && kit_text_glyphs(&a, KIT_ALL, 0, 0, g, xoff, inks, INT_MIN, 0) == 0,
          "NULL glyphs, negative count");
}

/* ------------------------------------------------ 9: face on its eye line */

static void test_face_crop(void)
{
    UiImage img;
    if (art_face(12, &img) != 0)
        return;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    CHECK(kit_face_crop(&a, KIT_ALL, 100, 50, 12, 28, 28, -1, kit_paint()) == 0, "a crop draws");
    int sx = (img.w - 28) / 2, sy = img.h - KIT_FACE_EYE_ABOVE_BOTTOM - 28 * 2 / 5;
    kit_blit(&b, KIT_ALL, (UiRect){100, 50, 28, 28}, &img, (UiRect){sx, sy, 28, 28}, kit_paint());
    CHECK(same(&a, &b) && outside(&a, (UiRect){0, 0, 0, 0}, 0) > 100, "28 x 28, centred, the eye line two fifths down (from %d, %d)", sx, sy);
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_face_crop(&a, KIT_ALL, 300, 50, 12, 64, 72, 5, kit_paint());
    kit_blit(&b, KIT_ALL, (UiRect){300, 50, 64, 72}, &img, (UiRect){(img.w - 64) / 2, 5, 64, 72}, kit_paint());
    CHECK(same(&a, &b), "TOP >= 0 starts at that row");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_face_crop(&a, KIT_ALL, 100, 200, 12, img.w + 20, 20, 0, kit_paint());
    kit_blit(&b, KIT_ALL, (UiRect){110, 200, img.w, 20}, &img, (UiRect){0, 0, img.w, 20}, kit_paint());
    CHECK(same(&a, &b), "a window wider than the picture: the whole width, centred");
    canvas_clear(&a, SENT);
    kit_face_crop(&a, KIT_ALL, 100, 200, 12, 30, 40, img.h - 10, kit_paint());
    CHECK(outside(&a, (UiRect){100, 200, 30, 10}, SENT) == 0, "a window past the bottom is cut there");
    KitPaint flip = kit_paint();
    flip.flip = KIT_FLIP_X;
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_face_crop(&a, KIT_ALL, 100, 50, 12, 28, 28, -1, flip);
    kit_blit(&b, KIT_ALL, (UiRect){100, 50, 28, 28}, &img, (UiRect){sx, sy, 28, 28}, flip);
    CHECK(same(&a, &b), "PAINT's flip mirrors it");
    CHECK(kit_face_crop(&a, KIT_ALL, 0, 0, -3, 10, 10, -1, kit_paint()) == -1 && kit_face_crop(&a, KIT_ALL, 0, 0, 0, 10, 10, -1, kit_paint()) == -1 &&
              kit_face_crop(NULL, KIT_ALL, 0, 0, 12, 10, 10, -1, kit_paint()) == 0,
          "bad face, NULL canvas");
    canvas_clear(&a, SENT);
    CHECK(kit_face_crop(&a, KIT_ALL, 0, 0, 12, 0, 10, -1, kit_paint()) == 0 && kit_face_crop(&a, KIT_ALL, 0, 0, 12, 10, -5, -1, kit_paint()) == 0 &&
              outside(&a, (UiRect){0, 0, 0, 0}, SENT) == 0,
          "no width or height draws nothing");
    for (int i = 0; i < NX * 2; i++) {
        UiRect clip = i & 1 ? (UiRect){100, 60, 50, 50} : xrect(i + 2);
        canvas_clear(&a, SENT);
        kit_face_crop(&a, clip, X[i % NX], X[(i + 3) % NX], 12, X[(i + 1) % NX], X[(i + 2) % NX], X[(i + 4) % NX], kit_paint());
        kit_face_crop(&a, clip, 90, 50, 12, X[(i + 1) % NX], X[(i + 2) % NX], X[(i + 4) % NX], kit_paint());
        CHECK(outside(&a, clip, SENT) == 0, "face crop %d stays in its clip", i);
    }
}

/* ------------------------------------------------------- scene commands */

static void test_scene(void)
{
    char err[256];
    canvas_clear(&a, 0);
    int r = kit_scene_draw(&a, KIT_ALL,
                           "fill 200 60 240 240 #604020\n"
                           "softextend 200 60 240 240 around\n"
                           "strip 0 0 640 16 \"Pieces\" gil=500\n"
                           "dialogue 0 0 640 360 \"Hello there.\" face=12 more\n",
                           0, err, sizeof err);
    CHECK(r == 0, "the three commands draw (%s)", r ? err : "");
    CHECK(a.px[2][2] != 0 && a.px[30][100] != 0 && a.px[340][320] != 0, "and draw something");
    /* each against its call */
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_scene_draw(&a, KIT_ALL, "origin 10 20\nstrip 0 0 300 16 \"T\" gil=42 ink=15 valueink=17\n", 0, NULL, 0);
    kit_status_strip(&b, KIT_ALL, (UiRect){10, 20, 300, 16}, &(KitStatus){0, "T", 42, 15, 17});
    CHECK(same(&a, &b), "strip is kit_status_strip");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_fill(&a, KIT_ALL, (UiRect){100, 100, 50, 50}, UI_RGBA(200, 0, 0, 255));
    kit_fill(&b, KIT_ALL, (UiRect){100, 100, 50, 50}, UI_RGBA(200, 0, 0, 255));
    kit_scene_draw(&a, KIT_ALL, "softextend 100 100 50 50\n", 0, NULL, 0);
    kit_extend_soft(&b, KIT_ALL, (UiRect){100, 100, 50, 50}, KIT_SOFT_SIDES);
    CHECK(same(&a, &b) && a.px[120][10] != 0, "softextend is kit_extend_soft");
    canvas_clear(&a, 0), canvas_clear(&b, 0);
    kit_scene_draw(&a, KIT_ALL, "dialogue 0 0 640 360 \"Hi\" face=12 right width=300\n", 9, NULL, 0);
    KitDialogue d = kit_dialogue_default();
    d.face = 12, d.face_right = 1, d.width = 300, d.tick = 9;
    kit_dialogue_markup(&b, KIT_ALL, KIT_ALL, "Hi", &d);
    CHECK(same(&a, &b), "dialogue is kit_dialogue");
    CHECK(kit_scene_draw(&a, KIT_ALL, "dialogue 0 0 640\nstrip 0 0\nsoftextend 1 2 3\n", 0, NULL, 0) == 3, "missing arguments fail");
    canvas_clear(&a, SENT);
    kit_scene_draw(&a, (UiRect){50, 50, 100, 100},
                   "softextend 60 60 20 20 around\nstrip -5 40 900 30 \"x\" gil=1\ndialogue -100 -100 2000 2000 \"y\" face=12\n", 0, NULL, 0);
    CHECK(outside(&a, (UiRect){50, 50, 100, 100}, SENT) == 0, "the scene's clip holds");
}

/* ------------------------------------------------------------- the sheet */

static void sheet(const char *dir)
{
    static Canvas s;
    canvas_clear(&s, UI_RGBA(18, 20, 34, 255));
    /* a parchment from a sub-screen scene's grain, a face feathered into it */
    UiImage scene;
    if (kit_nc_scene(1, &scene, NULL) == 0) {
        UiRect paper = {8, 24, 300, 172};
        kit_parchment(&s, KIT_ALL, paper, &scene, (UiRect){8, 8, 64, 64}, kit_ring_mean(&scene, (UiRect){0, 0, scene.w, 192}, 6));
        UiImage face;
        if (art_face(12, &face) == 0)
            kit_feather(&s, paper, 8 + (300 - face.w) / 2, 24 + (172 - face.h) / 2, &face, (UiRect){0, 0, 0, 0}, 12);
        /* the same scene soft-extended round a small copy of it */
        UiRect pic = {420, 40, 128, 96}, area = {316, 24, 316, 172};
        kit_blit(&s, KIT_ALL, pic, &scene, (UiRect){0, 0, 256, 192}, kit_paint());
        kit_extend_soft(&s, area, pic, KIT_SOFT_AROUND);
        kit_outline(&s, KIT_ALL, kit_inset(pic, -1), 1, UI_RGBA(255, 255, 255, 120));
    }
    /* the name entry's frame reboxed twice */
    KitLayout *l = NULL;
    if (kit_layout_open("name", 0xa, &l) == 0) {
        for (int i = 0; i < kit_layout_count(l); i++)
            kit_layout_at(l, i)->visible = 0;
        kit_layout_rebox(l, frame_ids, NFRAME, (UiRect){0, 0, 150, 60});
        kit_layout_draw(&s, KIT_ALL, 8, 204, l, NULL);
        kit_layout_rebox(l, frame_ids, NFRAME, (UiRect){0, 0, 90, 30});
        kit_layout_draw(&s, KIT_ALL, 168, 204, l, NULL);
        kit_layout_free(l);
    }
    /* faces on their eye line, per-glyph text, shape buttons, a slid bar */
    for (int i = 0; i < 4; i++)
        kit_face_crop(&s, KIT_ALL, 270 + i * 34, 204, 4 + i * 8, 28, 28, -1, kit_paint());
    unsigned char g[32];
    int n = text_encode_ascii("Wavering", g, sizeof g), xo[32], ink[32], pen = 0;
    for (int i = 0; i < n; i++) {
        xo[i] = pen + (i % 2) * 2;
        ink[i] = i % 2 ? 9 : 0;
        pen += font_glyph_width(g[i]) + 1;
    }
    kit_text_glyphs(&s, KIT_ALL, 270, 238, g, xo, ink, n, 0);
    for (int i = 0; i < 4; i++)
        kit_button(&s, KIT_ALL, 420 + i * 20, 206, (UiGlyph)(UI_GLYPH_A + i), UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION);
    KitMotion m;
    memset(&m, 0, sizeof m);
    kit_motion_frame(&m, 1);
    kit_select_bar_slide(&s, KIT_ALL, &m, 1, (UiRect){500, 206, 130, 14}, kit_select_color(220));
    kit_motion_frame(&m, 2);
    kit_select_bar_slide(&s, KIT_ALL, &m, 1, (UiRect){500, 246, 130, 14}, kit_select_color(220));
    kit_motion_frame(&m, 4);
    kit_select_bar_slide(&s, KIT_ALL, &m, 1, (UiRect){500, 246, 130, 14}, kit_select_color(220));
    /* the strip, a dialogue with the face beside it, a hint bar whose labels carry icons */
    kit_status_strip(&s, KIT_ALL, (UiRect){0, 0, 640, 16}, &(KitStatus){0, "Pieces", 12345, 15, 17});
    KitDialogue d = kit_dialogue_default();
    d.face = 12, d.more = 1, d.width = 440;
    kit_dialogue_markup(&s, KIT_ALL, (UiRect){0, 260, 640, 84}, "A face beside the box, not inside it.", &d);
    KitHint h[2] = {{UI_GLYPH_A, "{A}Confirm"}, {UI_GLYPH_B, "{B}Back"}};
    kit_hint_bar(&s, KIT_ALL, (UiRect){0, 344, 640, 16}, h, 2, NULL, NULL);
    char path[1024];
    snprintf(path, sizeof path, "%s/pieces.png", dir);
    CHECK(kit_canvas_write_png(&s, KIT_ALL, path) == 0, "write %s", path);
}

int main(int argc, char **argv)
{
    test_hit();
    test_motion();
    test_soft();
    test_paper();
    if (argc < 2 || kit_open(argv[1]) != 0) {
        printf("kit_pieces_test (no ROM): %d checks, %d failures\n", checks, failures);
        return failures != 0;
    }
    test_no_inline();
    test_button_colors();
    test_rebox();
    test_status();
    test_dialogue();
    test_glyphs();
    test_face_crop();
    test_scene();
    if (argc > 2)
        sheet(argv[2]);
    printf("kit_pieces_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
