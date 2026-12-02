/* port/ui/textwin.c against synthetic Obj windows and TextObjects built in a
 * fake main RAM at the offsets of docs/native/views/windows.md. The render
 * checks need the ROM's font and art (argv[1]); without it they are
 * skipped. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"
#include "font.h"
#include "input.h"
#include "motion.h"
#include "ram.h"
#include "text.h"
#include "textwin.h"
#include "widgets.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

/* ---- fake RAM ---- */
enum { BASE = 0x02000000, SIZE = 0x400000 };
static uint8_t ram[SIZE];

static uint8_t *at(uint32_t a, unsigned n)
{
    if (a < BASE || a - BASE > SIZE - n) {
        fprintf(stderr, "unguarded read at 0x%08x\n", a);
        abort();
    }
    return ram + (a - BASE);
}
uint32_t ui_read32(uint32_t a) { uint8_t *p = at(a, 4); return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
uint16_t ui_read16(uint32_t a) { uint8_t *p = at(a, 2); return (uint16_t)(p[0] | p[1] << 8); }
uint8_t ui_read8(uint32_t a) { return *at(a, 1); }
int ui_in_main_ram(uint32_t a, unsigned int offset) { return a >= BASE && a <= BASE + SIZE - 4 - offset; }
int ui_top_engine(void) { return 0; }

static void w8(uint32_t a, uint8_t v) { *at(a, 1) = v; }
static void w16(uint32_t a, uint16_t v) { uint8_t *p = at(a, 2); p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8); }
static void w32(uint32_t a, uint32_t v) { uint8_t *p = at(a, 4); for (int i = 0; i < 4; i++) p[i] = (uint8_t)(v >> 8 * i); }

enum {
    TEXT_OBJECTS = 0x021299d0, OBJ_MANAGER = 0x021299e8, OBJ_LIST = 0x02100000,
    EVENT_FACE = 0x0212eff8, FACE_ENTRY = 0x02100100,
};
static uint32_t heap;
static uint32_t alloc(unsigned n)
{
    uint32_t a = heap;
    heap += (n + 15) & ~15u;
    return a;
}

static void reset(void)
{
    memset(ram, 0, sizeof ram);
    heap = 0x02200000;
    w32(OBJ_MANAGER + 4, OBJ_LIST);
    w32(OBJ_LIST, 0);
    w32(TEXT_OBJECTS, 0);
    while (ui_input_pending())
        ui_input_take(0);
    textwin_steer_cancel();
}

/* A TextObject with N glyph bytes, the first REVEALED with countdown 0;
 * glyph i at x offset 6i. Linked at the head of gTextObjectLists. */
static uint32_t text_object(int id, int x, int y, const unsigned char *bytes, int n, int revealed)
{
    uint32_t t = alloc(0x158), text = alloc(n + 1);
    for (int i = 0; i < n; i++)
        w8(text + i, bytes[i]);
    w32(t + 4, ui_read32(TEXT_OBJECTS));
    w32(TEXT_OBJECTS, t);
    w16(t + 8, (uint16_t)id);
    w16(t + 0xa, (uint16_t)x);
    w16(t + 0xc, (uint16_t)y);
    w32(t + 0x20, 1);
    for (int i = 0; i < n; i++) {
        w8(t + 0x24 + 4 * i, (uint8_t)(6 * i));
        w16(t + 0x26 + 4 * i, (uint16_t)(0x8000 | 3 << 10 | (i < revealed ? 0 : 1 + i - revealed)));
    }
    w32(t + 0x11c, text);
    w16(t + 0x124, 0x7fff);
    return t;
}

static uint32_t window(int kind, int id, int x, int y, int width, int height, unsigned size)
{
    uint32_t w = alloc(size);
    /* append to the list */
    uint32_t p = OBJ_LIST, n;
    while ((n = ui_read32(p == OBJ_LIST ? p : p + 4)) != 0)
        p = n;
    w32(p == OBJ_LIST ? p : p + 4, w);
    w32(w + 8, (uint32_t)id);
    w32(w + 0xc, (uint32_t)kind);
    w16(w + 0x10, (uint16_t)x);
    w16(w + 0x12, (uint16_t)y);
    w16(w + 0x14, (uint16_t)width);
    w8(w + 0x16, (uint8_t)height);
    w32(w + 0x1a0, 2);
    w32(w + 0x1a4, 3);
    w32(w + 0x270, 4);
    return w;
}

static void ids(uint32_t a, const int *v, int n)
{
    for (int i = 0; i < n; i++)
        w16(a + 2 * i, (uint16_t)v[i]);
}

static const unsigned char abc[] = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19};

/* ---- reader ---- */

static void test_framed(void)
{
    reset();
    uint32_t w = window(1, 12, 40, 68, 175, 56, 0x390);
    text_object(21, 48, 72, abc, 10, 10);
    uint32_t t2 = text_object(22, 48, 88, abc, 8, 5);
    uint32_t t3 = text_object(23, 48, 104, abc, 4, 4);
    w32(t3 + 0x1c, 3); /* row start delay */
    int line[10] = {21, 22, 23, -1, -1, -1, -1, -1, -1, -1}, none[10];
    for (int i = 0; i < 10; i++) none[i] = -1;
    ids(w + 0x354, line, 10);
    ids(w + 0x368, none, 10);
    ids(w + 0x274 + 0xac, none, 4);
    w32(w + 0x274 + 0x14, 2);
    w32(w + 0x274 + 0x10, 2);
    w32(w + 0x38c, 1);
    /* an inline graphic on row 2 */
    w32(t2 + 0x128, 0x55);
    w8(t2 + 0x12c, 9);
    w8(t2 + 0x12d, 2);
    w8(t2 + 0x12e, 1);
    /* a closed window and a tile text window are skipped */
    uint32_t closed = window(1, 14, 0, 0, 100, 40, 0x390);
    w32(closed + 0x1a4, 5);
    window(3, 15, 0, 0, 0, 0, 0x3a0);

    TextWindows tw;
    CHECK(textwin_read(&tw) == 1);
    CHECK(tw.count == 1);
    const TextWindow *x = &tw.w[0];
    CHECK(x->kind == 1 && x->id == 12);
    CHECK(x->rect.x == 40 && x->rect.y == 68 && x->rect.w == 175 && x->rect.h == 56);
    CHECK(x->row_count == 3);
    CHECK(x->rows[0].glyphs == 10 && x->rows[0].revealed == 10);
    CHECK(x->rows[1].glyphs == 8 && x->rows[1].revealed == 5);
    CHECK(memcmp(x->rows[1].text, abc, 5) == 0 && x->rows[1].text[5] == 0);
    CHECK(x->rows[1].xoff[4] == 24 && x->rows[1].palette[4] == 3);
    CHECK(x->rows[2].glyphs == 4 && x->rows[2].revealed == 0 && x->rows[2].text[0] == 0);
    CHECK(x->rows[1].graphic_count == 1 && x->rows[1].graphics[0].id == 0x55 && x->rows[1].graphics[0].x == 9);
    CHECK(x->rows[0].choice == -1 && x->rows[0].y == 72);
    CHECK(x->page_state == 2 && x->waits_a == 1 && x->more_marker == 0 && !x->choosing);
    CHECK(x->placement == -1 && x->face == 0 && x->face_id == -1);

    /* a framed window without page advance waits for its owner, not A */
    w32(w + 0x38c, 0);
    textwin_read(&tw);
    CHECK(tw.w[0].waits_a == 0);
    w32(w + 0x38c, 1);
    /* text advance suppressed */
    w32(w + 0x274 + 0xdc, 2);
    textwin_read(&tw);
    CHECK(tw.w[0].waits_a == 0);
    /* hidden row reveals nothing */
    w32(w + 0x274 + 0xdc, 0);
    w32(ui_read32(TEXT_OBJECTS + 0) + 0x20, 0);
    textwin_read(&tw);
    CHECK(tw.w[0].waits_a == 1);
}

static void test_message_choices(void)
{
    reset();
    uint32_t w = window(0, 3, 6, 18, 250, 64, 0x368);
    text_object(7, 26, 25, abc, 6, 6);
    text_object(8, 38, 41, abc, 3, 3);
    text_object(9, 38, 57, abc, 4, 4);
    int line[3] = {7, 8, -1}, choice[4] = {8, 9, -1, -1};
    ids(w + 0x354, line, 3);
    ids(w + 0x274 + 0xac, choice, 4);
    w8(w + 0x274 + 0xa4, 2);
    w8(w + 0x274 + 0xa6, 1);
    w32(w + 0x274 + 0xb4, 1);   /* choice 0 disabled */
    w32(w + 0x274 + 0x14, 7);
    w32(w + 0x274 + 0x10, 1);
    w32(w + 0x270, 4 | 0x10);
    w32(w + 0x35c, 3);
    w32(w + 0x360, 1);
    w32(EVENT_FACE + 0x10, FACE_ENTRY);
    memcpy(at(FACE_ENTRY + 0x1c, 8), "face042", 8);
    w32(FACE_ENTRY + 0xc, 0x8000);

    TextWindows tw;
    CHECK(textwin_read(&tw) == 1);
    const TextWindow *x = &tw.w[0];
    CHECK(x->kind == 0 && x->row_count == 3);
    CHECK(x->choosing && x->cursor_shown && x->choice_count == 2 && x->cursor == 1);
    CHECK(x->rows[0].choice == -1);
    CHECK(x->rows[1].object_id == 8 && x->rows[1].choice == 0 && x->rows[1].disabled == 1);
    CHECK(x->rows[2].object_id == 9 && x->rows[2].choice == 1 && x->rows[2].disabled == 0);
    CHECK(x->waits_a == 0 && x->more_marker == 0);
    CHECK(x->placement == 3 && x->face == 1 && x->face_id == 42 && x->face_flipped == 1);

    /* a name that is not face%03d leaves the face id unknown */
    memcpy(at(FACE_ENTRY + 0x1c, 8), "face4x2", 8);
    textwin_read(&tw);
    CHECK(tw.w[0].face_id == -1);

    /* no choices, mode 1, shown: the more marker */
    w8(w + 0x274 + 0xa4, 0);
    w32(w + 0x274 + 0x14, 2);
    textwin_read(&tw);
    CHECK(tw.w[0].more_marker == 1 && tw.w[0].waits_a == 1 && !tw.w[0].choosing);
    /* a page that is still revealing waits for nothing */
    w32(w + 0x274 + 0x14, 1);
    textwin_read(&tw);
    CHECK(tw.w[0].more_marker == 0 && tw.w[0].waits_a == 0);
}

static uint32_t list_window(int count, int visible, int selected, int row_in_view)
{
    uint32_t w = window(2, 4, 0, 86, 120, 100, 0x908);
    for (int i = 0; i < count; i++) {
        unsigned char b[3] = {(unsigned char)(0x10 + i), 0x11, 0x12};
        w32(w + 0x274 + 4 * i, text_object(100 + i, 16, 100 + 16 * (i - (selected - row_in_view)), b, 3, 3));
    }
    w8(w + 0x68c, (uint8_t)count);
    w8(w + 0x68d, (uint8_t)visible);
    w8(w + 0x68e, (uint8_t)selected);
    w8(w + 0x68f, (uint8_t)row_in_view);
    w32(w + 0x1a0, 4);
    w32(w + 0x270, 4 | 0x10);
    w16(w + 0x832, 1);
    return w;
}

static void test_list(void)
{
    reset();
    uint32_t w = list_window(10, 4, 6, 1);
    w8(w + 0x79c + 7, 1);
    unsigned char v[2] = {0x20, 0x21};
    w32(w + 0x474 + 4 * 6, text_object(300, 90, 116, v, 2, 2));
    TextWindows tw;
    CHECK(textwin_read(&tw) == 1);
    const TextWindow *x = &tw.w[0];
    CHECK(x->kind == 2 && x->choosing && x->choice_count == 10 && x->cursor == 6);
    CHECK(x->first_visible == 5 && x->visible_rows == 4);
    CHECK(x->row_count == 5);
    int seen[10] = {0}, secondary = 0;
    for (int i = 0; i < x->row_count; i++) {
        const TextRow *r = &x->rows[i];
        if (r->column == 1) {
            secondary++;
            CHECK(r->choice == 6 && r->text[0] == 0x20);
            continue;
        }
        CHECK(r->choice >= 5 && r->choice <= 8);
        seen[r->choice]++;
        CHECK(r->text[0] == 0x10 + r->choice);
        CHECK(r->disabled == (r->choice == 7));
    }
    CHECK(secondary == 1 && seen[5] && seen[6] && seen[7] && seen[8]);
    CHECK(x->page_state == -1 && x->waits_a == 0);

    CHECK(x->cursor_shown);
    /* not current: the cursor is shown but takes no input */
    w32(w + 0x270, 4);
    textwin_read(&tw);
    CHECK(!tw.w[0].choosing && tw.w[0].cursor_shown);
    /* indicators off, or opening (status 1): no cursor */
    w16(w + 0x832, 0);
    textwin_read(&tw);
    CHECK(!tw.w[0].cursor_shown);
    w16(w + 0x832, 1);
    w32(w + 0x1a4, 1);
    textwin_read(&tw);
    CHECK(!tw.w[0].cursor_shown);
}

static void test_guards(void)
{
    reset();
    uint32_t w = window(1, 1, 0, 0, 100, 40, 0x390);
    int line[10] = {5, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    ids(w + 0x354, line, 10);
    ids(w + 0x368, line + 1, 9);
    w16(w + 0x368 + 18, 0xffff);
    uint32_t t = text_object(5, 8, 4, abc, 4, 4);
    w32(t + 0x11c, 0x09000000); /* text outside RAM */
    w32(ui_read32(TEXT_OBJECTS) + 4, 0x01000000); /* broken list link */
    uint32_t l = window(2, 2, 0, 0, 100, 40, 0x908);
    w8(l + 0x68c, 3);
    w8(l + 0x68d, 3);
    w32(l + 0x274, 0x0a000000); /* row pointer outside RAM */
    w32(l + 0x4, 0x02000010);   /* window link to junk (zeros) */
    TextWindows tw;
    int n = textwin_read(&tw);
    CHECK(n >= 2);
    CHECK(tw.w[0].row_count <= 1 && (tw.w[0].row_count == 0 || tw.w[0].rows[0].revealed == 0));
    /* a self-linked list ends */
    reset();
    uint32_t s = window(1, 1, 0, 0, 100, 40, 0x390);
    w32(s + 4, s);
    CHECK(textwin_read(&tw) <= TEXTWIN_MAX);
}

/* ---- input ---- */

static unsigned int drain(void)
{
    unsigned int keys = 0;
    while (ui_input_pending())
        keys |= ui_input_take(0).keys;
    return keys;
}

static void test_steer(void)
{
    reset();
    uint32_t w = list_window(10, 4, 6, 1);
    TextWindows tw;
    textwin_read(&tw);
    UiRect area = {0, 0, UI_W, UI_H};
    UiRect box = textwin_layout(&tw.w[0], area, TEXTWIN_INLINE);
    /* click the band of choice 8 */
    UiRect band = {0};
    int row8 = -1;
    for (int i = 0; i < tw.w[0].row_count; i++)
        if (tw.w[0].rows[i].choice == 8 && tw.w[0].rows[i].column == 0)
            row8 = i;
    CHECK(row8 >= 0 && textwin_row_band(&tw.w[0], box, row8, &band));
    CHECK(textwin_pointer(&tw.w[0], box, band.x + band.w / 2.0f, band.y + band.h / 2.0f) == 1);
    CHECK(drain() == 0x80);              /* Down */
    textwin_read(&tw);
    textwin_steer(&tw);                  /* cursor did not move yet: one more Down */
    CHECK(drain() == 0x80);
    w8(w + 0x68e, 7);
    textwin_read(&tw);
    textwin_steer(&tw);
    CHECK(drain() == 0x80);
    w8(w + 0x68e, 8);
    textwin_read(&tw);
    textwin_steer(&tw);
    CHECK(drain() == 0x1);               /* A on arrival */
    textwin_steer(&tw);
    CHECK(drain() == 0);                 /* done */

    /* clicking the selected row confirms at once */
    textwin_read(&tw);
    box = textwin_layout(&tw.w[0], area, TEXTWIN_INLINE);
    row8 = -1;
    for (int i = 0; i < tw.w[0].row_count; i++)
        if (tw.w[0].rows[i].choice == 8 && tw.w[0].rows[i].column == 0)
            row8 = i;
    CHECK(row8 >= 0 && textwin_row_band(&tw.w[0], box, row8, &band));
    textwin_pointer(&tw.w[0], box, band.x + 2.0f, band.y + 15.0f);
    CHECK(drain() == 0x1);
    /* an upward move presses Up */
    int first = -1;
    for (int i = 0; i < tw.w[0].row_count; i++)
        if (tw.w[0].rows[i].choice == tw.w[0].first_visible && tw.w[0].rows[i].column == 0)
            first = i;
    CHECK(first >= 0 && textwin_row_band(&tw.w[0], box, first, &band));
    textwin_pointer(&tw.w[0], box, band.x + 2.0f, band.y + 1.0f);
    CHECK(drain() == 0x40);              /* Up */

    /* the window closes: steering stops */
    w32(w + 0x1a4, 5);
    textwin_read(&tw);
    textwin_steer(&tw);
    CHECK(drain() == 0);

    /* a page waiting for A gets A; outside the box nothing */
    reset();
    uint32_t m = window(1, 12, 40, 68, 175, 56, 0x390);
    text_object(21, 48, 72, abc, 10, 10);
    int line[10] = {21, -1, -1, -1, -1, -1, -1, -1, -1, -1};
    ids(m + 0x354, line, 10);
    ids(m + 0x368, line + 1, 9);
    w16(m + 0x368 + 18, 0xffff);
    w32(m + 0x274 + 0x14, 2);
    w32(m + 0x274 + 0x10, 2);
    w32(m + 0x38c, 1);
    textwin_read(&tw);
    box = textwin_layout(&tw.w[0], area, TEXTWIN_MODAL);
    CHECK(textwin_pointer(&tw.w[0], box, box.x + 4.0f, box.y + 4.0f) == 1);
    CHECK(drain() == 0x1);
    CHECK(textwin_pointer(&tw.w[0], box, box.x - 4.0f, box.y + 4.0f) == 0);
    CHECK(drain() == 0);
    /* still revealing: a click is taken but sends nothing */
    w32(m + 0x274 + 0x14, 1);
    textwin_read(&tw);
    CHECK(textwin_pointer(&tw.w[0], box, box.x + 4.0f, box.y + 4.0f) == 1);
    CHECK(drain() == 0);
}

/* ---- renderer (needs the ROM) ---- */

static unsigned char *rom_data;
static unsigned int rom_size;
const unsigned char *card_rom(unsigned int *size)
{
    *size = rom_size;
    return rom_data;
}

static Canvas canvas_a, canvas_b;
static const unsigned int sentinel = UI_RGBA(1, 2, 3, 255);

static int outside_untouched(const Canvas *c, UiRect area)
{
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (!ui_hit(area, x + 0.5f, y + 0.5f) && c->px[y][x] != sentinel)
                return 0;
    return 1;
}

/* A framed window of three ASCII lines, the middle one half revealed. */
static void encoded_window(int revealed_middle)
{
    reset();
    uint32_t w = window(1, 12, 40, 68, 175, 56, 0x390);
    const char *lines[3] = {"One of your party is", "currently using that", "item."};
    int line[10] = {21, 22, 23, -1, -1, -1, -1, -1, -1, -1};
    for (int i = 0; i < 3; i++) {
        unsigned char b[64];
        int n = text_encode_ascii(lines[i], b, sizeof b);
        uint32_t t = text_object(21 + i, 48, 72 + 16 * i, b, n, i == 1 ? revealed_middle : n);
        /* real x offsets: the font's advances */
        int x = 0;
        for (int k = 0; k < n; k++) {
            w8(t + 0x24 + 4 * k, (uint8_t)x);
            w16(t + 0x26 + 4 * k, (uint16_t)(ui_read16(t + 0x26 + 4 * k) & ~(31u << 10)));
            x += font_glyph_width(b[k]);
        }
    }
    ids(w + 0x354, line, 10);
    ids(w + 0x368, line + 3, 7);
    w16(w + 0x368 + 14, 0xffff); w16(w + 0x368 + 16, 0xffff); w16(w + 0x368 + 18, 0xffff);
    w32(w + 0x274 + 0x14, 2);
    w32(w + 0x274 + 0x10, 2);
    w32(w + 0x38c, 1);
}

static void test_render(void)
{
    TextWindows full, half;
    encoded_window(4);
    textwin_read(&half);
    encoded_window(100);
    textwin_read(&full);
    CHECK(full.count == 1 && half.count == 1);
    CHECK(half.w[0].rows[1].revealed == 4 && full.w[0].rows[1].revealed == full.w[0].rows[1].glyphs);
    TextWindow blank = full.w[0];
    for (int i = 0; i < blank.row_count; i++) {
        blank.rows[i].revealed = 0;
        blank.rows[i].text[0] = 0;
    }

    const UiRect areas[3] = {{100, 40, 440, 280}, {16, 17, 608, 326}, {200, 120, 220, 72}};
    for (int style = TEXTWIN_MODAL; style <= TEXTWIN_INLINE; style++) {
        UiRect area = areas[style];
        UiRect box = textwin_layout(&full.w[0], area, style);
        CHECK(box.w > 0 && box.h > 0);
        CHECK(box.x >= area.x && box.y >= area.y && box.x + box.w <= area.x + area.w && box.y + box.h <= area.y + area.h);
        canvas_clear(&canvas_a, sentinel);
        textwin_draw(&canvas_a, &full.w[0], area, style);
        CHECK(outside_untouched(&canvas_a, area));
        canvas_clear(&canvas_b, sentinel);
        textwin_draw(&canvas_b, &blank, area, style);
        /* every differing pixel is in some row's band; every row drew */
        int drew[TEXTWIN_ROWS] = {0}, stray = 0;
        UiRect band[TEXTWIN_ROWS];
        for (int i = 0; i < full.w[0].row_count; i++)
            CHECK(textwin_row_band(&full.w[0], box, i, &band[i]));
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++) {
                if (canvas_a.px[y][x] == canvas_b.px[y][x])
                    continue;
                int in = 0;
                for (int i = 0; i < full.w[0].row_count; i++)
                    if (ui_hit(band[i], x + 0.5f, y + 0.5f) && ui_hit(box, x + 0.5f, y + 0.5f)) {
                        drew[i] = 1;
                        in = 1;
                    }
                stray += !in;
            }
        CHECK(stray == 0);
        for (int i = 0; i < full.w[0].row_count; i++)
            CHECK(drew[i]);
        if (style == TEXTWIN_DIALOGUE)
            CHECK(box.w >= 400 && box.w <= 448);

        /* typewriter: the half-revealed row draws a left part of the full row */
        static Canvas canvas_h;
        canvas_clear(&canvas_h, sentinel);
        textwin_draw(&canvas_h, &half.w[0], area, style);
        int half_px = 0, full_px = 0, half_right = -1, full_right = -1;
        for (int y = band[1].y; y < band[1].y + band[1].h; y++)
            for (int x = band[1].x; x < band[1].x + band[1].w; x++) {
                if (canvas_h.px[y][x] != canvas_b.px[y][x]) {
                    half_px++;
                    if (x > half_right) half_right = x;
                }
                if (canvas_a.px[y][x] != canvas_b.px[y][x]) {
                    full_px++;
                    if (x > full_right) full_right = x;
                }
            }
        CHECK(half_px > 0 && half_px < full_px && half_right < full_right);
    }

    /* a dialogue window with a face keeps the portrait inside the area */
    reset();
    uint32_t w = window(0, 3, 6, 18, 250, 64, 0x368);
    unsigned char b[32];
    int n = text_encode_ascii("Welcome!", b, sizeof b);
    text_object(7, 26, 25, b, n, n);
    int line[3] = {7, -1, -1}, none[4] = {-1, -1, -1, -1};
    ids(w + 0x354, line, 3);
    ids(w + 0x274 + 0xac, none, 4);
    w32(w + 0x274 + 0x14, 2);
    w32(w + 0x274 + 0x10, 1);
    w32(w + 0x35c, 1);
    w32(w + 0x360, 1);
    w32(EVENT_FACE + 0x10, FACE_ENTRY);
    memcpy(at(FACE_ENTRY + 0x1c, 8), "face212", 8);
    TextWindows tw;
    textwin_read(&tw);
    CHECK(tw.w[0].face_id == 212 && tw.w[0].more_marker);
    UiRect area = {16, 17, 608, 326};
    canvas_clear(&canvas_a, sentinel);
    textwin_draw(&canvas_a, &tw.w[0], area, TEXTWIN_DIALOGUE);
    CHECK(outside_untouched(&canvas_a, area));
    UiRect box = textwin_layout(&tw.w[0], area, TEXTWIN_DIALOGUE);
    int face_px = 0;
    for (int y = area.y; y < area.y + area.h; y++)
        for (int x = area.x; x < area.x + area.w; x++)
            if (!ui_hit(box, x + 0.5f, y + 0.5f) && canvas_a.px[y][x] != sentinel)
                face_px++;
    CHECK(face_px > 500);
    /* the more marker draws inside the box */
    TextWindow quiet = tw.w[0];
    quiet.more_marker = 0;
    canvas_clear(&canvas_b, sentinel);
    textwin_draw(&canvas_b, &quiet, area, TEXTWIN_DIALOGUE);
    int marker_px = 0, marker_out = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            if (canvas_a.px[y][x] != canvas_b.px[y][x]) {
                if (ui_hit(box, x + 0.5f, y + 0.5f)) marker_px++;
                else marker_out++;
            }
    CHECK(marker_px > 0 && marker_out == 0);

    /* a list: selection bar on the cursor row, disabled rows dimmed */
    reset();
    uint32_t l = list_window(6, 6, 2, 2);
    w8(l + 0x79c + 4, 1);
    textwin_read(&tw);
    area = (UiRect){8, 24, 200, 120};
    canvas_clear(&canvas_a, sentinel);
    textwin_draw(&canvas_a, &tw.w[0], area, TEXTWIN_INLINE);
    CHECK(outside_untouched(&canvas_a, area));
    TextWindow idle = tw.w[0];
    idle.cursor_shown = 0;
    canvas_clear(&canvas_b, sentinel);
    textwin_draw(&canvas_b, &idle, area, TEXTWIN_INLINE);
    box = textwin_layout(&tw.w[0], area, TEXTWIN_INLINE);
    for (int i = 0; i < tw.w[0].row_count; i++) {
        UiRect bd;
        CHECK(textwin_row_band(&tw.w[0], box, i, &bd));
        int diff = 0;
        for (int y = bd.y; y < bd.y + bd.h; y++)
            for (int x = bd.x; x < bd.x + bd.w; x++)
                diff += canvas_a.px[y][x] != canvas_b.px[y][x];
        CHECK((diff > 0) == (tw.w[0].rows[i].choice == 2));
    }
}

/* A modal fades in with its scrim over the first frames (motion.h): nothing
 * on its first frame, part of it midway, all of it (as with reduced motion)
 * by the sixth. */
static void test_modal_fade(void)
{
    encoded_window(100);
    TextWindows tw;
    textwin_read(&tw);
    CHECK(tw.count == 1);
    UiRect area = {100, 40, 440, 280};
    static Canvas full, step;
    motion_set_reduced(1);
    canvas_clear(&full, sentinel);
    textwin_draw(&full, &tw.w[0], area, TEXTWIN_MODAL);
    motion_set_reduced(0);
    int differs[3] = {0};
    const int frames[3] = {0, 3, 6};
    for (int k = 0; k < 3; k++) {
        motion_frame(10000 + (unsigned long long)frames[k]);
        canvas_clear(&step, sentinel);
        textwin_draw(&step, &tw.w[0], area, TEXTWIN_MODAL);
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++)
                differs[k] += k == 2 ? step.px[y][x] != full.px[y][x] : k == 0 ? step.px[y][x] != sentinel
                                                                                : step.px[y][x] == full.px[y][x] && full.px[y][x] != sentinel;
    }
    CHECK(differs[0] == 0);   /* first frame: the canvas untouched */
    CHECK(differs[1] == 0);   /* midway: every drawn pixel still mixed */
    CHECK(differs[2] == 0);   /* sixth frame: as drawn at once */
    motion_set_reduced(1);
}

int main(int argc, char **argv)
{
    test_framed();
    test_message_choices();
    test_list();
    test_guards();
    test_steer();
    if (argc > 1) {
        FILE *f = fopen(argv[1], "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            rom_size = (unsigned int)ftell(f);
            fseek(f, 0, SEEK_SET);
            rom_data = malloc(rom_size);
            if (!rom_data || fread(rom_data, 1, rom_size, f) != rom_size)
                rom_size = 0;
            fclose(f);
        }
    }
    /* the render checks draw each modal once: no fade */
    motion_set_reduced(1);
    if (rom_size && ui_kit_init() == 0) {
        test_render();
        test_modal_fade();
    }
    else
        printf("textwin: render checks skipped (no ROM)\n");
    free(rom_data);
    if (failures) {
        printf("textwin: %d failures\n", failures);
        return 1;
    }
    printf("textwin: ok\n");
    return 0;
}
