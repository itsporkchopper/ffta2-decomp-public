/* kit_ui_test [ROM]: checks of port/kit/kit_ui (the kit's stateful layer).
 * Every state check runs without a ROM; with ROM the drawing checks run
 * too (a menu drawn through kit_list_window anywhere on the 16:9 canvas,
 * hits from the drawing driving the menu, the typewriter measuring text). */
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* every kit header beside kit_ui.h: a name clash is a compile error */
#include "kit.h"
#include "kit_anim.h"
#include "kit_assets.h"
#include "kit_display.h"
#include "kit_draw.h"
#include "kit_fx.h"
#include "kit_layout.h"
#include "kit_nc.h"
#include "kit_record.h"
#include "kit_scene.h"
#include "kit_screen.h"
#include "kit_sound.h"
#include "kit_sprite.h"
#include "kit_template.h"
#include "kit_text.h"
#include "kit_textfit.h"
#include "kit_theme.h"
#include "kit_ui.h"
#include "kit_view.h"
#include "kit_widgets.h"
#include "kit_window.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 60) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

/* ---- input helpers ---- */

static KitInput in;
static unsigned int now;

static void input_reset(unsigned int tick)
{
    in = (KitInput){0};
    now = tick;
    kit_input_step(&in, 0, now);
}

static KitMenuEvent mstep(KitMenu *m, unsigned int keys)
{
    kit_input_step(&in, keys, ++now);
    return kit_menu_step(m, &in);
}

/* A press on one tick and the release on the next; the press's event. */
static KitMenuEvent tap(KitMenu *m, unsigned int key)
{
    KitMenuEvent e = mstep(m, key), r = mstep(m, 0);
    CHECK(!r.moved && !r.confirmed && !r.cancelled && !r.refused && r.sound == KIT_UI_NO_SOUND,
          "a release does nothing (key %#x)", key);
    return e;
}

static KitMenuEvent pstep(KitMenu *m, int x, int y, int down)
{
    kit_input_pointer(&in, x, y, down, 0);
    kit_input_step(&in, 0, ++now);
    return kit_menu_step(m, &in);
}

static int is(KitMenuEvent e, const KitMenu *m, int sel, int first, int moved, int confirmed, int cancelled,
              int refused, int sound)
{
    return m->selected == sel && m->first == first && e.moved == moved && e.confirmed == confirmed &&
           e.cancelled == cancelled && e.refused == refused && e.sound == sound;
}

#define MENU_IS(e, m, s_, f_, mv, cf, cn, rf, snd, what) \
    CHECK(is(e, m, s_, f_, mv, cf, cn, rf, snd), "%s: got sel %d first %d moved %d conf %d canc %d ref %d snd %d", \
          what, (m)->selected, (m)->first, (e).moved, (e).confirmed, (e).cancelled, (e).refused, (e).sound)

/* ---- input ---- */

static void test_input(void)
{
    KitInput k = {0};
    kit_input_step(&k, KIT_KEY_UP, 100);
    CHECK(k.pressed == KIT_KEY_UP && k.repeat == KIT_KEY_UP && k.held == KIT_KEY_UP && !k.released, "first press");
    /* held: repeats exactly where kit_key_repeat says (17, 21, 25, ...) */
    int fired[64] = {0}, mismatch = 0;
    for (unsigned int t = 101; t < 160; t++) {
        kit_input_step(&k, KIT_KEY_UP, t);
        int h = (int)(t - 100);
        fired[h] = (k.repeat & KIT_KEY_UP) != 0;
        if (fired[h] != kit_key_repeat(h) || k.pressed || k.released)
            mismatch++;
    }
    CHECK(mismatch == 0, "repeat follows kit_key_repeat (%d mismatches)", mismatch);
    CHECK(!fired[16] && fired[17] && !fired[18] && !fired[20] && fired[21] && fired[25] && fired[57], "repeat 17 then every 4");
    kit_input_step(&k, 0, 160);
    CHECK(k.released == KIT_KEY_UP && !k.pressed && !k.repeat && !k.held, "release");

    /* confirm, cancel and menu never repeat (Pad.c:31 mask 0xff0) */
    int extra = 0;
    kit_input_step(&k, KIT_KEY_CONFIRM | KIT_KEY_CANCEL | KIT_KEY_MENU, 200);
    CHECK(k.repeat == (KIT_KEY_CONFIRM | KIT_KEY_CANCEL | KIT_KEY_MENU), "a press acts once");
    for (unsigned int t = 201; t < 260; t++) {
        kit_input_step(&k, KIT_KEY_CONFIRM | KIT_KEY_CANCEL | KIT_KEY_MENU, t);
        extra += k.repeat != 0;
    }
    CHECK(extra == 0, "confirm/cancel/menu do not repeat (%d)", extra);
    /* page keys and directions do */
    kit_input_step(&k, 0, 299);
    kit_input_step(&k, KIT_KEY_PAGE_NEXT | KIT_KEY_LEFT, 300);
    for (unsigned int t = 301; t <= 317; t++)
        kit_input_step(&k, KIT_KEY_PAGE_NEXT | KIT_KEY_LEFT, t);
    CHECK(k.repeat == (KIT_KEY_PAGE_NEXT | KIT_KEY_LEFT), "page and side keys repeat");

    /* opposite directions: up and left win (Pad.c:53-58) */
    kit_input_step(&k, 0, 400);
    kit_input_step(&k, KIT_KEY_UP | KIT_KEY_DOWN | KIT_KEY_LEFT | KIT_KEY_RIGHT, 401);
    CHECK(k.held == (KIT_KEY_UP | KIT_KEY_LEFT) && k.pressed == (KIT_KEY_UP | KIT_KEY_LEFT), "opposites");
    kit_input_step(&k, 0xffffffffu, 402);
    CHECK(k.held == (KIT_KEY_ALL & ~(unsigned int)(KIT_KEY_DOWN | KIT_KEY_RIGHT)), "unknown bits dropped");

    /* changing the held set restarts the repeat (Pad.c:64, :83-86) */
    kit_input_step(&k, 0, 499);
    kit_input_step(&k, KIT_KEY_DOWN, 500);
    int first_repeat = -1;
    for (unsigned int t = 501; t < 560 && first_repeat < 0; t++) {
        kit_input_step(&k, t >= 510 ? KIT_KEY_DOWN | KIT_KEY_CONFIRM : KIT_KEY_DOWN, t);
        if (t == 510)
            CHECK(k.pressed == KIT_KEY_CONFIRM && k.repeat == KIT_KEY_CONFIRM, "the added key's press only");
        else if (k.repeat & KIT_KEY_DOWN)
            first_repeat = (int)t;
    }
    CHECK(first_repeat == 527, "repeat restarts at the change (got %d)", first_repeat);

    /* a skipped stretch still repeats if a repeat tick fell in it */
    kit_input_step(&k, 0, 599);
    kit_input_step(&k, KIT_KEY_RIGHT, 600);
    kit_input_step(&k, KIT_KEY_RIGHT, 610);
    CHECK(!(k.repeat & KIT_KEY_RIGHT), "no repeat before 17");
    kit_input_step(&k, KIT_KEY_RIGHT, 618);
    CHECK(k.repeat & KIT_KEY_RIGHT, "17 inside a gap");
    kit_input_step(&k, KIT_KEY_RIGHT, 618);
    CHECK(!k.repeat && !k.pressed, "the same tick twice acts once");
    kit_input_step(&k, KIT_KEY_RIGHT, 619);
    CHECK(!k.repeat, "18 does not repeat");
    kit_input_step(&k, KIT_KEY_RIGHT, 1000000);
    CHECK(k.repeat & KIT_KEY_RIGHT, "a long gap repeats");
    kit_input_step(&k, KIT_KEY_RIGHT, 50);
    CHECK(!k.repeat, "a tick going back restarts");
    kit_input_step(&k, KIT_KEY_RIGHT, 67);
    CHECK(k.repeat & KIT_KEY_RIGHT, "17 after the restart");
    /* the unsigned tick wraps */
    kit_input_step(&k, 0, 0xfffffff0u);
    kit_input_step(&k, KIT_KEY_UP, 0xfffffff8u);
    kit_input_step(&k, KIT_KEY_UP, 0x00000009u);
    CHECK(k.repeat & KIT_KEY_UP, "repeat across the tick wrap");

    /* pointer edges */
    KitInput p = {0};
    kit_input_pointer(&p, 10, 20, 0, 0);
    kit_input_step(&p, 0, 1);
    CHECK(!p.pointer_pressed && !p.pointer_released && !p.pointer_moved, "pointer at rest");
    kit_input_pointer(&p, 10, 20, 5, 0);
    kit_input_step(&p, 0, 2);
    CHECK(p.pointer_pressed && !p.pointer_released && !p.pointer_moved && p.down == 1, "pointer press");
    kit_input_pointer(&p, 11, 20, 1, 0);
    kit_input_step(&p, 0, 3);
    CHECK(!p.pointer_pressed && p.pointer_moved, "pointer drag");
    kit_input_pointer(&p, 11, 20, 0, 0);
    kit_input_step(&p, 0, 4);
    CHECK(p.pointer_released && !p.pointer_moved, "pointer release");
    KitInput q = {0};
    kit_input_pointer(&q, 3, 3, 1, 0);
    kit_input_step(&q, 0, 0);
    CHECK(q.pointer_pressed && !q.pointer_moved, "a first frame with the button down presses");

    /* consume */
    KitInput c = {0};
    kit_input_step(&c, KIT_KEY_CONFIRM | KIT_KEY_DOWN, 1);
    kit_input_consume(&c, KIT_KEY_CONFIRM);
    CHECK(c.pressed == KIT_KEY_DOWN && c.repeat == KIT_KEY_DOWN && c.held == (KIT_KEY_CONFIRM | KIT_KEY_DOWN), "consume");

    kit_input_step(NULL, 1, 1);
    kit_input_pointer(NULL, 1, 1, 1, 1);
    kit_input_consume(NULL, 1);
    CHECK(1, "NULL input calls");
}

/* ---- list menus ---- */

static int odd_disabled(void *user, int item)
{
    (void)user;
    return item & 1;
}

static void test_menu_list(void)
{
    KitMenu m;
    KitMenuEvent e;
    input_reset(1000);
    kit_menu_init(&m, 10, 4, 1);
    CHECK(m.wrap == 1 && m.selected == 0 && m.first == 0 && m.hover == -1 && kit_menu_rows(&m) == 10, "init");
    e = mstep(&m, 0);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "idle");
    CHECK(e.item == 0 && e.side == 0, "idle item");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "down");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 2, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "down 2");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "down 3 (last row in view)");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 4, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "down scrolls one row");
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 3, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "up inside the view");
    e = tap(&m, KIT_KEY_UP);
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 1, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "up to the view's top");
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "up scrolls");
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 9, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "up wraps to the last page");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "down wraps to the top");

    /* held down: moves on the press and every repeat, stops at the end */
    int moves = 0, wrong = 0;
    unsigned int t0 = now + 1;
    for (int h = 0; h < 60; h++) {
        e = mstep(&m, KIT_KEY_DOWN);
        int expect_move = kit_key_repeat(h) && m.selected <= 9 && moves < 9;
        if (e.moved != expect_move || (e.moved && e.sound != KIT_SOUND_MOVE) || (!e.moved && e.sound))
            wrong++;
        moves += e.moved;
    }
    CHECK(wrong == 0 && moves == 9 && m.selected == 9 && m.first == 6, "held down: 9 moves, no wrap on repeat (wrong %d moves %d sel %d)",
          wrong, moves, m.selected);
    CHECK(now - t0 == 59, "60 ticks");
    mstep(&m, 0);
    /* held up from the bottom: the same, no wrap at the top */
    moves = 0;
    for (int h = 0; h < 80; h++)
        moves += mstep(&m, KIT_KEY_UP).moved;
    CHECK(moves == 9 && m.selected == 0 && m.first == 0, "held up stops at the top (%d)", moves);
    mstep(&m, 0);

    /* pages: 10 rows, 4 in view */
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 4, 4, 1, 0, 0, 0, KIT_SOUND_MOVE, "page next");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 6, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "page next clamps to the last page");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 9, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "page next at the last page goes to the last row");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "page next wraps");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 9, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "page prev wraps to the last page");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 5, 2, 1, 0, 0, 0, KIT_SOUND_MOVE, "page prev keeps the row in view");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "page prev clamps to the first page");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "page prev at the first page goes to the top");
    /* held page next: never wraps on repeat */
    moves = 0;
    for (int h = 0; h < 60; h++)
        moves += mstep(&m, KIT_KEY_PAGE_NEXT).moved;
    CHECK(moves == 3 && m.selected == 9, "held page next stops (%d, %d)", moves, m.selected);
    mstep(&m, 0);

    /* confirm, refuse, cancel */
    kit_menu_select(&m, 2);
    CHECK(m.selected == 2 && m.first == 2, "select scrolls into view (%d %d)", m.selected, m.first);
    kit_menu_select(&m, 0);
    CHECK(m.selected == 0 && m.first == 0, "select back");
    e = tap(&m, KIT_KEY_CONFIRM);
    MENU_IS(e, &m, 0, 0, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "confirm");
    CHECK(e.item == 0, "confirm item");
    m.disabled_bits = 1ull << 0 | 1ull << 3;
    e = tap(&m, KIT_KEY_CONFIRM);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 1, KIT_SOUND_ERROR, "refused by the mask");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "disabled items are not skipped");
    tap(&m, KIT_KEY_DOWN);
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "the cursor lands on a disabled item");
    e = tap(&m, KIT_KEY_CONFIRM);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 1, KIT_SOUND_ERROR, "refused on item 3");
    m.disabled_bits = 0;
    m.disabled = odd_disabled;
    e = tap(&m, KIT_KEY_CONFIRM);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 1, KIT_SOUND_ERROR, "refused by the callback");
    e = tap(&m, KIT_KEY_UP);
    e = tap(&m, KIT_KEY_CONFIRM);
    MENU_IS(e, &m, 2, 0, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "the callback allows even items");
    CHECK(kit_menu_disabled(&m, 1) && !kit_menu_disabled(&m, 2) && !kit_menu_disabled(&m, -1) && !kit_menu_disabled(&m, 10),
          "kit_menu_disabled");
    m.disabled = NULL;
    e = tap(&m, KIT_KEY_CANCEL);
    MENU_IS(e, &m, 2, 0, 0, 0, 1, 0, KIT_SOUND_CANCEL, "cancel");
    e = tap(&m, KIT_KEY_CONFIRM | KIT_KEY_CANCEL | KIT_KEY_DOWN);
    MENU_IS(e, &m, 2, 0, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "confirm outranks cancel and moves");
    e = tap(&m, KIT_KEY_CANCEL | KIT_KEY_DOWN);
    MENU_IS(e, &m, 2, 0, 0, 0, 1, 0, KIT_SOUND_CANCEL, "cancel outranks moves");
    /* a held confirm does not confirm again */
    mstep(&m, KIT_KEY_CONFIRM);
    int again = 0;
    for (int h = 0; h < 40; h++)
        again += mstep(&m, KIT_KEY_CONFIRM).confirmed;
    mstep(&m, 0);
    CHECK(again == 0, "held confirm acts once");

    /* left and right on a list: reported, not moved, no sound */
    e = tap(&m, KIT_KEY_LEFT);
    CHECK(e.side == -1 && !e.moved && e.sound == KIT_UI_NO_SOUND && m.selected == 2, "left on a list");
    e = tap(&m, KIT_KEY_RIGHT);
    CHECK(e.side == 1 && !e.moved && e.sound == KIT_UI_NO_SOUND, "right on a list");
    e = tap(&m, KIT_KEY_DOWN);
    CHECK(e.side == 0, "no side on a move");

    /* no wrap */
    kit_menu_init(&m, 5, 0, 1);
    m.wrap = 0;
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "no wrap at the top");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "no page wrap at the top");
    kit_menu_select(&m, 4);
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 4, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "no wrap at the bottom");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 4, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "no page wrap at the bottom");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "every row in view: page prev to the top");

    /* empty */
    kit_menu_init(&m, 0, 4, 1);
    e = tap(&m, KIT_KEY_DOWN);
    CHECK(!e.moved && e.sound == KIT_UI_NO_SOUND && e.item == -1, "empty: down");
    e = tap(&m, KIT_KEY_CONFIRM);
    CHECK(!e.confirmed && !e.refused && e.sound == KIT_UI_NO_SOUND && e.item == -1, "empty: confirm does nothing");
    e = tap(&m, KIT_KEY_CANCEL);
    CHECK(e.cancelled && e.sound == KIT_SOUND_CANCEL, "empty: cancel");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    CHECK(!e.moved && m.selected == 0 && m.first == 0, "empty: page");
    KitList list = kit_list_default();
    kit_menu_fill_list(&m, &list);
    CHECK(list.selected == -1 && list.first == 0 && list.visible == 0, "empty: fill list");

    /* one item: nothing to move to */
    kit_menu_init(&m, 1, 4, 1);
    e = tap(&m, KIT_KEY_DOWN);
    CHECK(!e.moved && e.sound == KIT_UI_NO_SOUND, "one item: down");
    e = tap(&m, KIT_KEY_UP);
    CHECK(!e.moved && e.sound == KIT_UI_NO_SOUND, "one item: up");

    /* all disabled: navigation works, every confirm is refused */
    kit_menu_init(&m, 4, 0, 1);
    m.disabled_bits = 0xf;
    int refused = 0, confirmed = 0;
    for (int i = 0; i < 4; i++) {
        e = tap(&m, KIT_KEY_CONFIRM);
        refused += e.refused && e.sound == KIT_SOUND_ERROR;
        confirmed += e.confirmed;
        e = tap(&m, KIT_KEY_DOWN);
        CHECK(e.moved, "all disabled: down %d", i);
    }
    CHECK(refused == 4 && confirmed == 0 && m.selected == 0, "all disabled: refused (%d)", refused);
    m.disabled_bits = ~0ull;
    kit_menu_init(&m, 100, 5, 1);
    m.disabled_bits = ~0ull;
    kit_menu_select(&m, 70);
    e = tap(&m, KIT_KEY_CONFIRM);
    CHECK(e.confirmed && m.first == 66, "mask covers items under 64 only");

    /* fill */
    kit_menu_init(&m, 10, 4, 1);
    kit_menu_select(&m, 7);
    list = kit_list_default();
    kit_menu_fill_list(&m, &list);
    CHECK(list.selected == 7 && list.first == 4 && list.visible == 4, "fill list (%d %d %d)", list.selected, list.first, list.visible);
    KitRow rows[10];
    memset(rows, 0, sizeof rows);
    m.disabled_bits = 1ull << 2 | 1ull << 9;
    kit_menu_fill_rows(&m, rows, 10);
    CHECK(rows[2].disabled && rows[9].disabled && !rows[0].disabled && !rows[8].disabled, "fill rows");
}

/* ---- grids ---- */

static void test_menu_grid(void)
{
    /* 10 items, 4 columns: rows [0..3] [4..7] [8 9]; 2 rows in view */
    KitMenu m;
    KitMenuEvent e;
    input_reset(5000);
    kit_menu_init(&m, 10, 2, 4);
    CHECK(kit_menu_rows(&m) == 3, "grid rows");
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid right");
    CHECK(e.side == 0, "no side in a grid");
    tap(&m, KIT_KEY_RIGHT);
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid right to the last column");
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid right wraps in the row");
    e = tap(&m, KIT_KEY_LEFT);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid left wraps in the row");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 7, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid down");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid down with no cell below wraps to the top");
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 7, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid up wraps, backing up past the end");
    kit_menu_select(&m, 1);
    CHECK(m.first == 0, "select row 0");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 5, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid down col 1");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 9, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid down scrolls");
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 8, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid right past a short row's end");
    e = tap(&m, KIT_KEY_LEFT);
    MENU_IS(e, &m, 9, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid left wraps to the short row's last item");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid down wraps from the last row");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 5, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page next");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 9, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page next to the last row");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page next wraps");
    e = tap(&m, KIT_KEY_PAGE_PREV);
    MENU_IS(e, &m, 9, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page prev wraps");
    kit_menu_select(&m, 3);
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 7, 1, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page next keeps the column");
    e = tap(&m, KIT_KEY_PAGE_NEXT);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "grid page next wraps when the column has no last-row cell");

    /* held right: moves, then stops at the row end (no wrap on repeat) */
    kit_menu_select(&m, 4);
    int moves = 0;
    for (int h = 0; h < 60; h++)
        moves += mstep(&m, KIT_KEY_RIGHT).moved;
    mstep(&m, 0);
    CHECK(moves == 3 && m.selected == 7, "held right stops at the row end (%d %d)", moves, m.selected);
    moves = 0;
    for (int h = 0; h < 60; h++)
        moves += mstep(&m, KIT_KEY_LEFT).moved;
    mstep(&m, 0);
    CHECK(moves == 3 && m.selected == 4, "held left stops (%d %d)", moves, m.selected);

    /* no wrap */
    m.wrap = 0;
    kit_menu_select(&m, 3);
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "grid no wrap right");
    kit_menu_select(&m, 9);
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 9, 1, 0, 0, 0, 0, KIT_UI_NO_SOUND, "grid no wrap past the short row");
    e = tap(&m, KIT_KEY_DOWN);
    MENU_IS(e, &m, 9, 1, 0, 0, 0, 0, KIT_UI_NO_SOUND, "grid no wrap down");
    kit_menu_select(&m, 0);
    e = tap(&m, KIT_KEY_LEFT);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "grid no wrap left");
    e = tap(&m, KIT_KEY_UP);
    MENU_IS(e, &m, 0, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "grid no wrap up");

    /* a one-row grid: up and down do nothing, left and right move */
    kit_menu_init(&m, 3, 1, 5);
    e = tap(&m, KIT_KEY_DOWN);
    CHECK(!e.moved && m.selected == 0, "one-row grid down");
    e = tap(&m, KIT_KEY_LEFT);
    MENU_IS(e, &m, 2, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "one-row grid left wraps to the last item");
    e = tap(&m, KIT_KEY_RIGHT);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "one-row grid right wraps");
}

/* ---- pointer ---- */

static UiRect cb_rects[6];
static UiRect rect_of(void *user, int item)
{
    (void)user;
    return item >= 0 && item < 6 ? cb_rects[item] : (UiRect){0, 0, 0, 0};
}

static void test_menu_pointer(void)
{
    KitMenu m;
    KitMenuEvent e;
    input_reset(9000);
    /* fixed rows: 10 items, 4 in view at (400, 250), 16 high, 120 wide (past the DS's 256x192) */
    kit_menu_init(&m, 10, 4, 1);
    m.area = (UiRect){400, 250, 120, 64};
    m.row_h = 16;
    CHECK(kit_menu_item_at(&m, 405, 251) == 0 && kit_menu_item_at(&m, 519, 313) == 3 && kit_menu_item_at(&m, 520, 260) == -1 &&
              kit_menu_item_at(&m, 405, 314) == -1 && kit_menu_item_at(&m, 399, 260) == -1,
          "fixed geometry hit test");
    int y2 = 250 + 2 * 16 + 5;
    e = pstep(&m, 450, y2, 0);
    CHECK(!e.moved && m.hover == 2 && m.selected == 0, "hover records, does not select");
    e = pstep(&m, 450, y2, 1);
    MENU_IS(e, &m, 2, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "a press selects");
    e = pstep(&m, 450, y2, 0);
    MENU_IS(e, &m, 2, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "the release of a selecting press does not confirm");
    e = pstep(&m, 450, y2, 1);
    MENU_IS(e, &m, 2, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "a press on the selected row");
    e = pstep(&m, 450, y2, 0);
    MENU_IS(e, &m, 2, 0, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "its release confirms");
    CHECK(e.item == 2, "confirmed item");
    /* drag: each row passed selects; the release confirms nothing */
    e = pstep(&m, 450, 250 + 16 + 3, 1);
    MENU_IS(e, &m, 1, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "press row 1");
    e = pstep(&m, 450, 250 + 48 + 3, 1);
    MENU_IS(e, &m, 3, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "drag to row 3");
    e = pstep(&m, 450, 250 + 48 + 3, 0);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "release after a drag");
    /* a press on the selected row, dragged off and released: nothing */
    pstep(&m, 450, 250 + 48 + 3, 1);
    pstep(&m, 10, 10, 1);
    e = pstep(&m, 10, 10, 0);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "release off the rows after pressing on one");
    /* outside: nothing, or cancel */
    pstep(&m, 10, 10, 1);
    e = pstep(&m, 10, 10, 0);
    MENU_IS(e, &m, 3, 0, 0, 0, 0, 0, KIT_UI_NO_SOUND, "a click outside does nothing by default");
    CHECK(m.hover == -1, "hover off the rows");
    m.outside_cancel = 1;
    pstep(&m, 10, 10, 1);
    e = pstep(&m, 600, 340, 0);
    MENU_IS(e, &m, 3, 0, 0, 0, 1, 0, KIT_SOUND_CANCEL, "a click outside cancels");
    pstep(&m, 10, 10, 1);
    pstep(&m, 450, 250 + 16 + 3, 1);
    e = pstep(&m, 10, 10, 0);
    CHECK(!e.cancelled && m.selected == 1, "a press outside dragged over a row does not cancel");
    m.outside_cancel = 0;
    /* disabled row: a second tap is refused */
    m.disabled_bits = 1ull << 1;
    pstep(&m, 450, 250 + 16 + 3, 1);
    e = pstep(&m, 450, 250 + 16 + 3, 0);
    MENU_IS(e, &m, 1, 0, 0, 0, 0, 1, KIT_SOUND_ERROR, "a tap on a disabled selected row is refused");
    m.disabled_bits = 0;
    /* a key move then a tap on the new row confirms (the selection did not change during the press) */
    tap(&m, KIT_KEY_DOWN);
    pstep(&m, 450, y2, 1);
    e = pstep(&m, 450, y2, 0);
    MENU_IS(e, &m, 2, 0, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "a tap on the key-selected row confirms");
    /* scrolled: the view's row 0 is item first */
    kit_menu_select(&m, 9);
    CHECK(m.first == 6, "scrolled");
    CHECK(kit_menu_item_at(&m, 450, 251) == 6 && kit_menu_item_at(&m, 450, 250 + 63) == 9, "hit test follows the scroll");
    e = pstep(&m, 450, 251, 1);
    MENU_IS(e, &m, 6, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "press on the scrolled view");
    pstep(&m, 450, 251, 0);
    /* hover selects (mouse) and one click confirms */
    m.hover_selects = 1;
    e = pstep(&m, 450, 250 + 16 + 2, 0);
    MENU_IS(e, &m, 7, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "hover selects");
    e = pstep(&m, 450, 250 + 16 + 2, 0);
    MENU_IS(e, &m, 7, 6, 0, 0, 0, 0, KIT_UI_NO_SOUND, "still pointer does nothing");
    pstep(&m, 450, 250 + 16 + 2, 1);
    e = pstep(&m, 450, 250 + 16 + 2, 0);
    MENU_IS(e, &m, 7, 6, 0, 1, 0, 0, KIT_SOUND_CONFIRM, "one click confirms with hover selection");
    tap(&m, KIT_KEY_UP);
    CHECK(m.selected == 6, "keys still move under a still pointer (%d)", m.selected);
    m.hover_selects = 0;
    /* wheel */
    kit_input_pointer(&in, 10, 10, 0, 2);
    kit_input_step(&in, 0, ++now);
    e = kit_menu_step(&m, &in);
    MENU_IS(e, &m, 8, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "wheel down 2");
    kit_input_pointer(&in, 10, 10, 0, 50);
    kit_input_step(&in, 0, ++now);
    e = kit_menu_step(&m, &in);
    MENU_IS(e, &m, 9, 6, 1, 0, 0, 0, KIT_SOUND_MOVE, "wheel stops at the end");
    kit_input_step(&in, 0, ++now);
    e = kit_menu_step(&m, &in);
    MENU_IS(e, &m, 9, 6, 0, 0, 0, 0, KIT_UI_NO_SOUND, "wheel at the end: no wrap");
    kit_input_pointer(&in, 10, 10, 0, -INT_MAX);
    kit_input_step(&in, 0, ++now);
    e = kit_menu_step(&m, &in);
    MENU_IS(e, &m, 0, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "a huge wheel up stops at the top");
    kit_input_pointer(&in, 10, 10, 0, 0);

    /* hits array (kit_list_window's) and a rect callback */
    UiRect hits[6] = {{0, 0, 0, 0}, {300, 200, 50, 16}, {300, 216, 50, 16}, {0, 0, 0, 0}, {300, 248, 50, 16}, {300, 264, 50, 16}};
    kit_menu_init(&m, 6, 0, 1);
    m.hits = hits;
    m.hit_count = 5; /* item 5's rect is past HIT_COUNT */
    CHECK(kit_menu_item_at(&m, 310, 205) == 1 && kit_menu_item_at(&m, 310, 250) == 4 && kit_menu_item_at(&m, 310, 270) == -1 &&
              kit_menu_item_at(&m, 0, 0) == -1,
          "hits array");
    e = pstep(&m, 310, 220, 1);
    MENU_IS(e, &m, 2, 0, 1, 0, 0, 0, KIT_SOUND_MOVE, "press through hits");
    pstep(&m, 310, 220, 0);
    for (int i = 0; i < 6; i++)
        cb_rects[i] = (UiRect){500, 20 * i, 100, 20};
    m.rect = rect_of;
    CHECK(kit_menu_item_at(&m, 550, 45) == 2 && kit_menu_item_at(&m, 310, 220) == -1, "rect callback wins over hits");
    kit_menu_init(&m, 6, 3, 1);
    m.rect = rect_of;
    CHECK(kit_menu_item_at(&m, 550, 85) == -1, "rect callback: only items in view");
    kit_menu_select(&m, 5);
    CHECK(kit_menu_item_at(&m, 550, 85) == 4, "rect callback after a scroll");
}

/* ---- window state ---- */

static void test_window_state(void)
{
    KitWindowState w = {0};
    static const int opening[7] = {0, 0x300, 0x600, 0x900, 0xc00, 0xf00, 0x1000};
    static const int closing[7] = {0x1000, 0xd00, 0xa00, 0x700, 0x400, 0x100, 0};
    CHECK(w.phase == KIT_WINDOW_CLOSED && kit_window_state_scale(&w, 5) == 0 && !kit_window_state_drawn(&w, 5) &&
              !kit_window_state_content(&w),
          "closed");
    CHECK(kit_window_state_close(&w, 5) == KIT_UI_NO_SOUND && w.phase == KIT_WINDOW_CLOSED, "closing a closed window");
    CHECK(kit_window_state_open(&w, 10) == KIT_SOUND_WINDOW_OPEN && w.phase == KIT_WINDOW_OPENING, "open");
    CHECK(kit_window_state_open(&w, 11) == KIT_UI_NO_SOUND, "open again: no sound");
    int bad = 0, changes = 0;
    for (int e = 0; e <= 6; e++) {
        unsigned int t = 10u + (unsigned int)e;
        KitFrame f = kit_frame_default();
        int drawn = kit_window_state_frame(&w, t, &f);
        if (kit_window_state_scale(&w, t) != opening[e] || f.scale != opening[e] || drawn != (opening[e] > 0) ||
            kit_window_state_drawn(&w, t) != drawn || kit_window_state_content(&w))
            bad++;
        changes += kit_window_state_step(&w, t);
        if (e < 6 && w.phase != KIT_WINDOW_OPENING)
            bad++;
    }
    CHECK(bad == 0 && changes == 1 && w.phase == KIT_WINDOW_OPEN, "opening curve, open at 6 ticks (bad %d)", bad);
    CHECK(kit_window_state_content(&w) && kit_window_state_scale(&w, 1000) == 0x1000, "open: content");
    CHECK(kit_window_state_step(&w, 20) == 0, "open stays");
    CHECK(kit_window_state_close(&w, 20) == KIT_SOUND_WINDOW_CLOSE && w.phase == KIT_WINDOW_CLOSING, "close");
    CHECK(kit_window_state_close(&w, 21) == KIT_UI_NO_SOUND, "close again: no sound (Obj_RequestClose.c:6)");
    CHECK(!kit_window_state_content(&w), "no content while closing");
    bad = changes = 0;
    for (int e = 0; e <= 6; e++) {
        unsigned int t = 20u + (unsigned int)e;
        if (kit_window_state_scale(&w, t) != closing[e] || kit_window_state_drawn(&w, t) != (closing[e] > 0))
            bad++;
        changes += kit_window_state_step(&w, t);
    }
    CHECK(bad == 0 && changes == 1 && w.phase == KIT_WINDOW_CLOSED, "closing curve, closed at 6 ticks (bad %d)", bad);
    CHECK(kit_window_state_step(&w, 30) == 0 && kit_window_state_scale(&w, 30) == 0, "closed stays");

    /* reversals: never a jump the wrong way */
    w = (KitWindowState){0};
    kit_window_state_open(&w, 100);
    int s3 = kit_window_state_scale(&w, 103);
    CHECK(s3 == 0x900, "opening at 3");
    CHECK(kit_window_state_close(&w, 103) == KIT_SOUND_WINDOW_CLOSE, "close while opening");
    int prev = kit_window_state_scale(&w, 103), mono = prev <= s3, t_closed = -1;
    for (unsigned int t = 104; t < 120; t++) {
        int s = kit_window_state_scale(&w, t);
        mono &= s <= prev;
        prev = s;
        if (kit_window_state_step(&w, t) && t_closed < 0)
            t_closed = (int)t;
    }
    CHECK(mono && w.phase == KIT_WINDOW_CLOSED && t_closed == 106, "closing from mid-open shrinks to closed (at %d)", t_closed);
    w = (KitWindowState){0};
    kit_window_state_open(&w, 200);
    kit_window_state_step(&w, 206);
    kit_window_state_close(&w, 210);
    int s2 = kit_window_state_scale(&w, 212);
    CHECK(s2 == 0xa00, "closing at 2");
    CHECK(kit_window_state_open(&w, 212) == KIT_SOUND_WINDOW_OPEN, "open while closing");
    prev = kit_window_state_scale(&w, 212);
    mono = prev <= s2 && prev > 0;
    for (unsigned int t = 213; t < 230; t++) {
        int s = kit_window_state_scale(&w, t);
        mono &= s >= prev;
        prev = s;
        kit_window_state_step(&w, t);
    }
    CHECK(mono && w.phase == KIT_WINDOW_OPEN, "opening from mid-close grows to open");

    /* garbage */
    KitWindowState g = {77, 5};
    CHECK(kit_window_state_scale(&g, 9) == 0 && !kit_window_state_content(&g), "unknown phase draws nothing");
    CHECK(kit_window_state_open(&g, 9) == KIT_SOUND_WINDOW_OPEN && g.phase == KIT_WINDOW_OPENING, "unknown phase opens");
    g = (KitWindowState){KIT_WINDOW_OPENING, 1000};
    CHECK(kit_window_state_scale(&g, 900) == 0, "a tick before the start is 0");
    CHECK(kit_window_state_scale(&g, 1000 + 0x40000000u) == 0x1000, "a long time later");
    CHECK(kit_window_state_open(NULL, 1) == 0 && kit_window_state_close(NULL, 1) == 0 && kit_window_state_step(NULL, 1) == 0 &&
              kit_window_state_scale(NULL, 1) == 0 && !kit_window_state_drawn(NULL, 1) && !kit_window_state_content(NULL) &&
              kit_window_state_frame(NULL, 1, NULL) == 0,
          "NULL window state");
}

/* ---- tweens ---- */

static void test_tween(void)
{
    static const char *names[KIT_EASE_COUNT] = {"linear", "in", "out", "in-out", "back", "game-out", "game-in"};
    for (int ease = 0; ease < KIT_EASE_COUNT; ease++) {
        for (int dir = 0; dir < 2; dir++) {
            int from = dir ? 1000 : -250, to = dir ? -250 : 1000;
            KitTween t;
            kit_tween_start(&t, from, to, 50, 30, ease);
            int ok_mono = 1, over = 0, prev = kit_tween_value(&t, 50);
            for (unsigned int k = 50; k <= 90; k++) {
                int v = kit_tween_value(&t, k);
                if (dir ? v > prev : v < prev)
                    ok_mono = 0;
                if (dir ? v < to : v > to)
                    over = 1;
                prev = v;
            }
            CHECK(kit_tween_value(&t, 50) == from && kit_tween_value(&t, 80) == to && kit_tween_value(&t, 5000) == to,
                  "%s endpoints", names[ease]);
            CHECK(!kit_tween_done(&t, 79) && kit_tween_done(&t, 80), "%s done", names[ease]);
            CHECK(kit_tween_value(&t, 49) == from, "%s before start", names[ease]);
            if (ease == KIT_EASE_BACK)
                CHECK(over && !ok_mono, "back overshoots (dir %d)", dir);
            else
                CHECK(ok_mono && !over, "%s monotonic (dir %d)", names[ease], dir);
        }
        CHECK(kit_ease(ease, 0, 10) == 0 && kit_ease(ease, 10, 10) == 4096 && kit_ease(ease, 99, 10) == 4096 &&
                  kit_ease(ease, -5, 10) == 0 && kit_ease(ease, 3, 0) == 4096,
              "%s ease ends", names[ease]);
    }
    CHECK(kit_ease(KIT_EASE_LINEAR, 5, 10) == 2048 && kit_ease(KIT_EASE_IN, 5, 10) == 1024 && kit_ease(KIT_EASE_OUT, 5, 10) == 3072 &&
              kit_ease(KIT_EASE_IN_OUT, 5, 10) == 2048 && kit_ease(KIT_EASE_IN_OUT, 1, 4) == 512,
          "ease midpoints");
    CHECK(kit_ease(KIT_EASE_GAME_OUT, 5, 10) > 2048 && kit_ease(KIT_EASE_GAME_IN, 5, 10) < 2048, "game curves");
    int x1 = 0, x2 = 0;
    kit_sequence_tween(1, 3, 8, 4096, 0, &x1, NULL, NULL);
    kit_sequence_tween(2, 3, 8, 4096, 0, &x2, NULL, NULL);
    CHECK(kit_ease(KIT_EASE_GAME_OUT, 3, 8) == 4096 - x1 && kit_ease(KIT_EASE_GAME_IN, 3, 8) == x2, "game curves are kit_sequence_tween's");
    CHECK(kit_ease(99, 3, 12) == 1024 && kit_ease(-1, 3, 12) == 1024, "unknown ease is linear");
    int peak = 0;
    for (int k = 0; k <= 100; k++)
        if (kit_ease(KIT_EASE_BACK, k, 100) > peak)
            peak = kit_ease(KIT_EASE_BACK, k, 100);
    CHECK(peak > 4096 + 300 && peak < 4096 + 500, "back peaks about 10%% over (%d)", peak);
    /* duration 0, long durations, extremes */
    KitTween t;
    kit_tween_start(&t, 1, 9, 0, 0, KIT_EASE_OUT);
    CHECK(kit_tween_value(&t, 0) == 9 && kit_tween_done(&t, 0), "duration 0");
    kit_tween_start(&t, 0, 100000, 0, 100000, KIT_EASE_GAME_OUT);
    int mono = 1, prev = 0;
    for (unsigned int k = 0; k <= 100000; k += 997) {
        int v = kit_tween_value(&t, k);
        mono &= v >= prev;
        prev = v;
    }
    CHECK(mono && kit_tween_value(&t, 100000) == 100000, "a long game tween");
    kit_tween_start(&t, INT_MIN, INT_MAX, 0, 7, KIT_EASE_BACK);
    int lo = INT_MAX;
    for (unsigned int k = 0; k <= 7; k++)
        if (kit_tween_value(&t, k) < lo)
            lo = kit_tween_value(&t, k);
    CHECK(lo == INT_MIN && kit_tween_value(&t, 7) == INT_MAX, "extremes clamp");
    /* retarget from the present value */
    kit_tween_start(&t, 0, 100, 0, 10, KIT_EASE_LINEAR);
    kit_tween_retarget(&t, 0, 5);
    CHECK(t.from == 50 && kit_tween_value(&t, 5) == 50 && kit_tween_value(&t, 15) == 0 && kit_tween_value(&t, 10) == 25, "retarget");
    kit_tween_start(NULL, 0, 0, 0, 0, 0);
    kit_tween_retarget(NULL, 0, 0);
    CHECK(kit_tween_value(NULL, 0) == 0 && kit_tween_done(NULL, 0), "NULL tween");
}

/* ---- typewriter ---- */

static KitTypewriterEvent tw_step(KitTypewriter *t, unsigned int keys)
{
    kit_input_step(&in, keys, ++now);
    return kit_typewriter_step(t, &in, now);
}

static void test_typewriter(void)
{
    static const int units[3] = {5, 0, 3};
    KitTypewriter t;
    KitTypewriterEvent e;
    input_reset(20000);
    kit_typewriter_init(&t, units, 3, now);
    CHECK(t.delay == 1 && t.page_gap == 10 && t.auto_ticks == 0 && t.state == KIT_TYPEWRITER_REVEAL && t.page == 0,
          "init: the game's options");
    /* page 0: kit_reveal's 2 ticks a glyph */
    int bad = 0, revealed_at = -1;
    for (int k = 1; k <= 12; k++) {
        e = tw_step(&t, 0);
        int expect = kit_reveal(k, 1) < 5 ? kit_reveal(k, 1) : -1;
        if (kit_typewriter_reveal(&t) != expect || e.advanced || e.finished)
            bad++;
        if (e.revealed)
            revealed_at = k;
    }
    CHECK(bad == 0 && revealed_at == 8, "page 0 reveal (bad %d, shown at %d)", bad, revealed_at);
    KitMessage msg = {0};
    kit_typewriter_fill_message(&t, &msg);
    CHECK(msg.reveal == -1 && msg.more == 1 && msg.page == 0 && msg.tick == now, "waiting: more marker");
    /* waiting without input stays */
    for (int k = 0; k < 100; k++)
        tw_step(&t, 0);
    CHECK(t.state == KIT_TYPEWRITER_WAIT && t.page == 0, "waits for confirm");
    /* holding confirm does not turn the page; a fresh press does */
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(e.advanced && t.page == 1 && t.state == KIT_TYPEWRITER_GAP, "confirm turns the page");
    int held_turns = 0;
    for (int k = 0; k < 30; k++)
        held_turns += tw_step(&t, KIT_KEY_CONFIRM).advanced;
    CHECK(held_turns == 0, "a held confirm turns no page");
    tw_step(&t, 0);
    /* page 1 is empty: shown at once after the gap; check the gap */
    input_reset(30000);
    kit_typewriter_init(&t, units, 3, now);
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(e.revealed && !e.advanced && t.page == 0 && t.state == KIT_TYPEWRITER_WAIT, "a press mid-reveal shows the page, no turn");
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(!e.advanced && t.state == KIT_TYPEWRITER_WAIT, "still held: no turn");
    tw_step(&t, 0);
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(e.advanced && t.page == 1 && kit_typewriter_reveal(&t) == 0, "turn; the gap shows nothing");
    kit_typewriter_fill_message(&t, &msg);
    CHECK(msg.reveal == 0 && msg.more == 0 && msg.page == 1, "gap message");
    int gap = 0;
    while (t.state == KIT_TYPEWRITER_GAP && gap < 100) {
        tw_step(&t, 0);
        gap++;
    }
    CHECK(gap == 10, "the gap is 10 ticks (%d)", gap);
    e = tw_step(&t, 0);
    CHECK(e.revealed && t.state == KIT_TYPEWRITER_WAIT, "an empty page is shown at once");
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(e.advanced && t.page == 2, "to page 2");
    for (int k = 0; k < 10; k++)
        tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(t.state == KIT_TYPEWRITER_REVEAL, "page 2 revealing");
    /* held confirm: 4 reveal ticks a tick */
    int c0 = t.clock;
    tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(t.clock == c0 + 4 || t.state == KIT_TYPEWRITER_WAIT, "held confirm speeds up (%d -> %d)", c0, t.clock);
    int ticks = 0;
    e = (KitTypewriterEvent){0, 0, 0, 0};
    while (t.state == KIT_TYPEWRITER_REVEAL && ticks < 50) {
        e = tw_step(&t, KIT_KEY_CONFIRM);
        ticks++;
    }
    CHECK(t.state == KIT_TYPEWRITER_WAIT && !e.advanced, "held reveal ends waiting, not turned");
    tw_step(&t, 0);
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(e.finished && !e.advanced && t.state == KIT_TYPEWRITER_DONE, "past the last page");
    kit_typewriter_fill_message(&t, &msg);
    CHECK(msg.reveal == -1 && msg.more == 0 && msg.page == 2, "done message");
    tw_step(&t, 0);
    e = tw_step(&t, KIT_KEY_CONFIRM);
    CHECK(!e.finished && !e.advanced && t.state == KIT_TYPEWRITER_DONE, "done stays done");

    /* hold speed-up: page of 12 glyphs held from the start */
    static const int twelve[1] = {12};
    input_reset(40000);
    mstep(NULL, KIT_KEY_CONFIRM); /* confirm already held when the page starts */
    kit_typewriter_init(&t, twelve, 1, now);
    int hold_ticks = 0;
    while (t.state == KIT_TYPEWRITER_REVEAL && hold_ticks < 100) {
        tw_step(&t, KIT_KEY_CONFIRM);
        hold_ticks++;
    }
    input_reset(40000);
    kit_typewriter_init(&t, twelve, 1, now);
    int plain_ticks = 0;
    while (t.state == KIT_TYPEWRITER_REVEAL && plain_ticks < 100) {
        tw_step(&t, 0);
        plain_ticks++;
    }
    CHECK(plain_ticks == 22 && hold_ticks == 6, "held confirm is 4x (plain %d, held %d)", plain_ticks, hold_ticks);

    /* auto advance, glyph sound, pointer, cancel */
    static const int two[2] = {2, 2};
    input_reset(50000);
    kit_typewriter_init(&t, two, 2, now);
    t.auto_ticks = 60;
    t.page_gap = 0;
    t.glyph_sound = 1;
    e = tw_step(&t, 0);
    CHECK(e.sound == KIT_SOUND_GLYPH && !e.revealed && kit_typewriter_reveal(&t) == 1, "glyph sound for the first glyph");
    e = tw_step(&t, 0);
    CHECK(e.sound == KIT_SOUND_GLYPH && e.revealed, "glyph sound for the second glyph");
    kit_typewriter_fill_message(&t, &msg);
    CHECK(msg.more == 0, "auto: no marker");
    int waited = 0;
    do {
        e = tw_step(&t, 0);
        waited++;
    } while (!e.advanced && waited < 200);
    CHECK(waited == 60 && t.page == 1 && t.state == KIT_TYPEWRITER_REVEAL, "auto advance after 60 (%d)", waited);
    kit_input_pointer(&in, 300, 300, 1, 0);
    e = tw_step(&t, 0);
    CHECK(e.revealed && t.state == KIT_TYPEWRITER_WAIT, "a pointer press shows the page");
    kit_input_pointer(&in, 300, 300, 0, 0);
    input_reset(60000);
    kit_typewriter_init(&t, two, 2, now);
    while (t.state == KIT_TYPEWRITER_REVEAL)
        tw_step(&t, 0);
    e = tw_step(&t, KIT_KEY_CANCEL);
    CHECK(!e.advanced, "cancel does not advance by default");
    t.cancel_advances = 1;
    tw_step(&t, 0);
    e = tw_step(&t, KIT_KEY_CANCEL);
    CHECK(e.advanced, "cancel advances when asked");

    /* garbage */
    kit_typewriter_init(&t, NULL, 3, 0);
    CHECK(t.state == KIT_TYPEWRITER_DONE && t.pages == 0, "no units: done");
    e = kit_typewriter_step(&t, NULL, 5);
    CHECK(!e.advanced && !e.finished, "no units: nothing");
    static const int neg[2] = {-5, 1000000000};
    kit_typewriter_init(&t, neg, 2, 0);
    e = kit_typewriter_step(&t, NULL, 0);
    CHECK(e.revealed, "a negative count is an empty page");
    t.page = 1;
    t.state = KIT_TYPEWRITER_REVEAL;
    t.clock = INT_MAX - 3;
    kit_typewriter_step(&t, NULL, 0xffffffffu);
    CHECK(t.clock <= 2000000000, "a huge page and a huge tick do not overflow");
    t.state = 1234;
    kit_typewriter_step(&t, NULL, 1);
    CHECK(t.state == KIT_TYPEWRITER_DONE, "unknown state ends");
    kit_typewriter_init(NULL, units, 3, 0);
    e = kit_typewriter_step(NULL, &in, 0);
    kit_typewriter_fill_message(NULL, &msg);
    kit_typewriter_fill_message(&t, NULL);
    CHECK(kit_typewriter_reveal(NULL) == -1 && !e.advanced, "NULL typewriter");
    CHECK(kit_typewriter_measure(NULL, 4, NULL, 1) == 0, "measure without text");
}

/* ---- counters ---- */

static void test_counter(void)
{
    KitCounter c = {0};
    kit_counter_set(&c, 100);
    CHECK(kit_counter_value(&c, 0) == 100 && kit_counter_done(&c, 0) && kit_counter_step(&c, 0) == KIT_UI_NO_SOUND, "set");
    kit_counter_to(&c, 150, 1000);
    int bad = 0, sounds = 0, landed = -1;
    long prev = 100;
    for (unsigned int k = 1000; k <= 1030; k++) {
        long v = kit_counter_value(&c, k);
        long expect = kit_count_step(100, 150, (int)(k - 1000));
        if (v != expect || v < prev)
            bad++;
        prev = v;
        int s = kit_counter_step(&c, k);
        if (s) {
            sounds++;
            landed = (int)(k - 1000);
            if (s != KIT_SOUND_COUNT_DONE)
                bad++;
        }
    }
    CHECK(bad == 0 && sounds == 1 && landed == 20 && kit_counter_value(&c, 2000) == 150, "count up in 20 steps, one sound");
    /* retarget mid-count from the shown value */
    kit_counter_to(&c, 0, 3000);
    CHECK(!kit_counter_done(&c, 3005), "counting");
    long mid = kit_counter_value(&c, 3010);
    CHECK(mid == 75, "halfway (%ld)", mid);
    kit_counter_to(&c, 10, 3010);
    CHECK(c.from == 75 && kit_counter_value(&c, 3010) == 75, "retarget from the shown value");
    sounds = 0;
    for (unsigned int k = 3010; k <= 3040; k++)
        sounds += kit_counter_step(&c, k) == KIT_SOUND_COUNT_DONE;
    CHECK(sounds == 1 && kit_counter_value(&c, 3040) == 10, "retarget lands");
    /* small change: |delta| steps */
    kit_counter_to(&c, 13, 4000);
    CHECK(kit_counter_value(&c, 4001) == 11 && kit_counter_value(&c, 4002) == 12 && !kit_counter_done(&c, 4002) &&
              kit_counter_done(&c, 4003),
          "3 steps for 3");
    kit_counter_step(&c, 4003);
    kit_counter_to(&c, 13, 4004);
    CHECK(!c.counting && kit_counter_step(&c, 4004) == KIT_UI_NO_SOUND, "no change: no count, no sound");
    /* extremes */
    kit_counter_set(&c, LONG_MIN);
    CHECK(kit_counter_value(&c, 0) == -KIT_COUNTER_LIMIT, "clamped low");
    kit_counter_to(&c, LONG_MAX, 0);
    long v = kit_counter_value(&c, 10);
    CHECK(v > -KIT_COUNTER_LIMIT && v < KIT_COUNTER_LIMIT && kit_counter_value(&c, 20) == KIT_COUNTER_LIMIT, "extreme count");
    c = (KitCounter){LONG_MIN, LONG_MAX, 5, 1};
    v = kit_counter_value(&c, 9);
    CHECK(v >= -KIT_COUNTER_LIMIT && v <= KIT_COUNTER_LIMIT, "garbage counter clamps");
    CHECK(kit_counter_value(&c, 4) == -KIT_COUNTER_LIMIT, "before its start");
    kit_counter_set(NULL, 1);
    kit_counter_to(NULL, 1, 1);
    CHECK(kit_counter_value(NULL, 1) == 0 && kit_counter_done(NULL, 1) && kit_counter_step(NULL, 1) == 0, "NULL counter");
}

/* ---- stack ---- */

static void test_stack(void)
{
    KitStack s = {0};
    int a = 1, b = 2, snd = -1;
    CHECK(kit_stack_top(&s) == NULL && kit_stack_input(&s) == -1 && kit_stack_pop(&s, 0) == KIT_UI_NO_SOUND, "empty stack");
    CHECK(kit_stack_push(&s, &a, 0, &snd) == 0 && snd == KIT_SOUND_WINDOW_OPEN && s.count == 1, "push a");
    int bad = 0;
    for (unsigned int t = 0; t <= 6; t++) {
        kit_stack_step(&s, t);
        if (kit_stack_input(&s) != (t >= 6 ? 0 : -1))
            bad++;
    }
    CHECK(bad == 0, "input waits for the open (bad %d)", bad);
    CHECK(kit_stack_push(&s, &b, 10, NULL) == 1 && kit_stack_top(&s)->user == &b, "push b");
    CHECK(kit_stack_input(&s) == -1, "a opening on top: no input below");
    for (unsigned int t = 10; t <= 16; t++)
        kit_stack_step(&s, t);
    CHECK(kit_stack_input(&s) == 1, "b takes input");
    CHECK(kit_stack_pop(&s, 20) == KIT_SOUND_WINDOW_CLOSE && s.count == 2, "pop b: closing, still there");
    CHECK(kit_stack_input(&s) == -1 && kit_stack_top(&s)->user == &b && kit_window_state_drawn(&kit_stack_top(&s)->window, 21),
          "closing b: drawn, no input");
    int removed_at = -1;
    for (unsigned int t = 20; t <= 30; t++)
        if (kit_stack_step(&s, t) && removed_at < 0)
            removed_at = (int)t;
    CHECK(removed_at == 26 && s.count == 1 && kit_stack_top(&s)->user == &a && kit_stack_input(&s) == 0, "b removed when closed (%d)",
          removed_at);
    /* pop twice: both close, top first */
    kit_stack_push(&s, &b, 40, NULL);
    kit_stack_step(&s, 46);
    CHECK(kit_stack_pop(&s, 50) == KIT_SOUND_WINDOW_CLOSE && kit_stack_pop(&s, 51) == KIT_SOUND_WINDOW_CLOSE &&
              kit_stack_pop(&s, 52) == KIT_UI_NO_SOUND,
          "pop both, a third has nothing");
    CHECK(s.entry[0].popped && s.entry[1].popped && s.count == 2, "both closing");
    kit_stack_step(&s, 56);
    CHECK(s.count == 1 && s.entry[0].user == &a, "the top closes first");
    kit_stack_step(&s, 57);
    CHECK(s.count == 0 && kit_stack_top(&s) == NULL, "then the next");
    /* pop while opening */
    kit_stack_push(&s, &a, 60, NULL);
    CHECK(kit_stack_pop(&s, 62) == KIT_SOUND_WINDOW_CLOSE, "pop while opening");
    for (unsigned int t = 62; t < 80; t++)
        kit_stack_step(&s, t);
    CHECK(s.count == 0, "an opening window popped goes");
    /* full */
    int ok = 1;
    for (int i = 0; i < KIT_STACK_MAX; i++)
        ok &= kit_stack_push(&s, NULL, 100, NULL) == i;
    CHECK(ok && kit_stack_push(&s, NULL, 100, &snd) == -1 && snd == KIT_UI_NO_SOUND, "full");
    /* draw order is push order */
    CHECK(kit_stack_top(&s) == &s.entry[KIT_STACK_MAX - 1], "top is the last pushed");
    /* garbage */
    KitStack g = {0};
    g.count = -5;
    CHECK(kit_stack_top(&g) == NULL && kit_stack_input(&g) == -1 && kit_stack_pop(&g, 0) == 0 && kit_stack_step(&g, 0) == 0,
          "negative count");
    g.count = 99;
    CHECK(kit_stack_push(&g, NULL, 0, NULL) == -1 && kit_stack_top(&g) == &g.entry[KIT_STACK_MAX - 1], "count past the capacity");
    kit_stack_step(&g, 0);
    CHECK(g.count <= KIT_STACK_MAX, "step clamps the count");
    CHECK(kit_stack_push(NULL, NULL, 0, &snd) == -1 && kit_stack_pop(NULL, 0) == 0 && kit_stack_step(NULL, 0) == 0 &&
              kit_stack_top(NULL) == NULL && kit_stack_input(NULL) == -1,
          "NULL stack");
}

/* ---- focus ---- */

static void test_focus(void)
{
    UiRect r[5] = {{10, 10, 50, 20}, {80, 10, 50, 20}, {150, 10, 50, 20}, {80, 60, 50, 20}, {0, 0, 0, 0}};
    CHECK(kit_focus_neighbor(r, 5, 0, KIT_KEY_RIGHT) == 1 && kit_focus_neighbor(r, 5, 1, KIT_KEY_RIGHT) == 2 &&
              kit_focus_neighbor(r, 5, 2, KIT_KEY_RIGHT) == 2,
          "right");
    CHECK(kit_focus_neighbor(r, 5, 2, KIT_KEY_LEFT) == 1 && kit_focus_neighbor(r, 5, 0, KIT_KEY_LEFT) == 0, "left");
    CHECK(kit_focus_neighbor(r, 5, 1, KIT_KEY_DOWN) == 3 && kit_focus_neighbor(r, 5, 0, KIT_KEY_DOWN) == 3 &&
              kit_focus_neighbor(r, 5, 3, KIT_KEY_DOWN) == 3,
          "down");
    CHECK(kit_focus_neighbor(r, 5, 3, KIT_KEY_UP) == 1 && kit_focus_neighbor(r, 5, 3, KIT_KEY_LEFT) == 0, "up, left from below");
    CHECK(kit_focus_neighbor(r, 5, 0, KIT_KEY_CONFIRM) == 0 && kit_focus_neighbor(NULL, 5, 0, KIT_KEY_UP) == 0 &&
              kit_focus_neighbor(r, 5, 9, KIT_KEY_UP) == 9 && kit_focus_neighbor(r, 0, 0, KIT_KEY_UP) == 0,
          "focus garbage");
    /* on the 16:9 canvas, far from the DS screen */
    UiRect wide[3] = {{20, 300, 40, 20}, {560, 300, 40, 20}, {300, 20, 40, 20}};
    CHECK(kit_focus_neighbor(wide, 3, 0, KIT_KEY_RIGHT) == 1 && kit_focus_neighbor(wide, 3, 1, KIT_KEY_UP) == 2, "wide layout");

    KitFocus f = {r, 5, 0, 0};
    KitMenuEvent e;
    input_reset(70000);
    kit_input_step(&in, KIT_KEY_RIGHT, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.moved && f.current == 1 && e.sound == KIT_SOUND_MOVE && e.item == 1, "focus step right");
    kit_input_step(&in, 0, ++now);
    kit_input_step(&in, KIT_KEY_DOWN, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.moved && f.current == 3, "focus step down");
    kit_input_step(&in, 0, ++now);
    kit_input_step(&in, KIT_KEY_DOWN, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(!e.moved && e.sound == KIT_UI_NO_SOUND, "focus: nothing below");
    kit_input_step(&in, KIT_KEY_CONFIRM, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.confirmed && e.sound == KIT_SOUND_CONFIRM && e.item == 3, "focus confirm");
    kit_input_step(&in, KIT_KEY_CANCEL, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.cancelled && e.sound == KIT_SOUND_CANCEL, "focus cancel");
    kit_input_pointer(&in, 160, 15, 1, 0);
    kit_input_step(&in, 0, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.moved && f.current == 2, "focus press");
    kit_input_pointer(&in, 160, 15, 0, 0);
    kit_input_step(&in, 0, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(!e.confirmed, "focus release after a focusing press");
    kit_input_pointer(&in, 160, 15, 1, 0);
    kit_input_step(&in, 0, ++now);
    kit_focus_step(&f, &in);
    kit_input_pointer(&in, 160, 15, 0, 0);
    kit_input_step(&in, 0, ++now);
    e = kit_focus_step(&f, &in);
    CHECK(e.confirmed && e.item == 2, "focus click confirms");
    KitFocus g = {NULL, 4, 7, 0};
    kit_input_step(&in, KIT_KEY_CONFIRM | KIT_KEY_UP, ++now);
    e = kit_focus_step(&g, &in);
    CHECK(!e.confirmed && e.item == -1, "focus without rects");
    e = kit_focus_step(NULL, &in);
    CHECK(e.item == -1 && !e.moved, "NULL focus");
    f.current = 99;
    e = kit_focus_step(&f, NULL);
    CHECK(f.current == 4 && e.item == 4, "focus clamps");
}

/* ---- garbage menus ---- */

static int calls;
static int count_calls(void *user, int item)
{
    (void)user;
    (void)item;
    calls++;
    return 0;
}

static void test_garbage(void)
{
    KitMenuEvent e = kit_menu_step(NULL, &in);
    CHECK(e.item == -1 && !e.moved && e.sound == KIT_UI_NO_SOUND, "NULL menu");
    kit_menu_init(NULL, 1, 1, 1);
    kit_menu_select(NULL, 1);
    kit_menu_fill_list(NULL, NULL);
    kit_menu_fill_rows(NULL, NULL, 5);
    CHECK(kit_menu_rows(NULL) == 0 && kit_menu_item_at(NULL, 0, 0) == -1 && !kit_menu_disabled(NULL, 0), "NULL menu accessors");
    KitMenu m = {0};
    m.count = -5;
    m.columns = -3;
    m.visible = -1;
    m.selected = 1000;
    m.first = -7;
    e = kit_menu_step(&m, NULL);
    CHECK(e.item == -1 && m.selected == 0 && m.first == 0, "negative count");
    m.count = 7;
    m.selected = 1000;
    m.first = 1000;
    e = kit_menu_step(&m, NULL);
    CHECK(e.item == 6 && m.selected == 6 && m.first == 0, "garbage selection clamps (all rows in view)");
    m.visible = 2;
    m.selected = -40;
    m.first = 1000;
    kit_menu_step(&m, NULL);
    CHECK(m.selected == 0 && m.first == 0, "garbage first clamps to the selection");
    m.count = INT_MAX;
    m.columns = INT_MAX;
    m.visible = INT_MAX;
    m.selected = INT_MAX;
    m.first = INT_MAX;
    input_reset(90000);
    for (int i = 0; i < 4; i++) {
        e = mstep(&m, i & 1 ? KIT_KEY_DOWN | KIT_KEY_RIGHT : KIT_KEY_PAGE_NEXT | KIT_KEY_LEFT);
        mstep(&m, KIT_KEY_UP | KIT_KEY_PAGE_PREV);
    }
    CHECK(m.selected >= 0 && m.selected < INT_MAX && m.first >= 0, "huge counts and columns stay in range");
    m.count = INT_MAX;
    m.columns = 1;
    m.visible = 3;
    m.wrap = 1;
    kit_menu_select(&m, INT_MAX - 1);
    tap(&m, KIT_KEY_DOWN);
    CHECK(m.selected == 0 && m.first == 0, "wrap on a huge list");
    tap(&m, KIT_KEY_PAGE_PREV);
    CHECK(m.selected == INT_MAX - 1 && m.first == INT_MAX - 3, "page wrap on a huge list");
    KitList list = kit_list_default();
    kit_menu_fill_list(&m, &list);
    CHECK(list.first == INT_MAX - 3 && list.visible == 3, "fill list on a huge list");
    /* a huge grid: the last row's cells past INT_MAX back up (INT_MAX = 3 x 715827882 + 1) */
    kit_menu_init(&m, INT_MAX, 4, 3);
    kit_menu_select(&m, 2);
    tap(&m, KIT_KEY_UP);
    CHECK(m.selected == INT_MAX - 2 && m.first == 715827883 - 4, "huge grid: up wraps and backs up (%d %d)", m.selected, m.first);
    tap(&m, KIT_KEY_DOWN);
    CHECK(m.selected == 2 && m.first == 0, "huge grid: down wraps (%d)", m.selected);
    kit_menu_select(&m, INT_MAX - 1);
    tap(&m, KIT_KEY_LEFT);
    CHECK(m.selected == INT_MAX - 1, "huge grid: left wrap on a one-item row (%d)", m.selected);
    tap(&m, KIT_KEY_RIGHT);
    CHECK(m.selected == INT_MAX - 1, "huge grid: right wrap on a one-item row");
    kit_menu_select(&m, 5);
    tap(&m, KIT_KEY_PAGE_PREV);
    CHECK(m.selected == 2, "huge grid: page prev to the top row (%d)", m.selected);
    tap(&m, KIT_KEY_PAGE_PREV);
    CHECK(m.selected == INT_MAX - 2, "huge grid: page prev wraps to the last row, backing up (%d)", m.selected);
    kit_input_pointer(&in, 0, 0, 0, -INT_MAX);
    kit_input_step(&in, 0, ++now);
    kit_menu_step(&m, &in);
    kit_input_pointer(&in, 0, 0, 0, INT_MAX);
    kit_input_step(&in, 0, ++now);
    kit_menu_step(&m, &in);
    kit_input_pointer(&in, 0, 0, 0, 0);
    CHECK(m.selected == INT_MAX - 2, "huge grid: wheel to the ends (%d)", m.selected);
    m.columns = INT_MAX;
    m.count = 10;
    kit_menu_select(&m, 0);
    tap(&m, KIT_KEY_LEFT);
    CHECK(m.selected == 9, "columns past the count: left wraps to the last item");
    /* fixed geometry with nonsense */
    kit_menu_init(&m, 4, 4, 1);
    m.area = (UiRect){INT_MAX - 5, INT_MAX - 5, 100, 100};
    m.row_h = 1;
    CHECK(kit_menu_item_at(&m, INT_MAX - 3, INT_MAX - 4) == 1 && kit_menu_item_at(&m, INT_MIN, 0) == -1, "geometry near INT_MAX");
    m.area = (UiRect){0, 0, 3, 100};
    m.columns = 4;
    m.row_h = 10;
    CHECK(kit_menu_item_at(&m, 1, 1) == -1, "columns narrower than a pixel");
    m.row_h = -3;
    m.columns = 1;
    CHECK(kit_menu_item_at(&m, 1, 1) == -1, "negative row height");
    m.hits = NULL;
    m.hit_count = 1000000;
    CHECK(kit_menu_item_at(&m, 1, 1) == -1, "hit count without hits");
    UiRect one = {0, 0, 10, 10};
    m.hits = &one;
    m.hit_count = -4;
    CHECK(kit_menu_item_at(&m, 1, 1) == -1, "negative hit count");
    /* the disabled callback is only asked about real items */
    kit_menu_init(&m, 3, 0, 1);
    m.disabled = count_calls;
    calls = 0;
    CHECK(!kit_menu_disabled(&m, 5) && !kit_menu_disabled(&m, -1) && calls == 0, "callback not called out of range");
    KitRow rows[3];
    memset(rows, 0, sizeof rows);
    kit_menu_fill_rows(&m, rows, 3);
    kit_menu_fill_rows(&m, rows, -2);
    CHECK(calls == 3, "fill rows asks each row (%d)", calls);
    CHECK(kit_ui_play(KIT_UI_NO_SOUND) == 0 && kit_ui_play(-3) == 0, "no sound plays nothing");
}

static int played[8], nplayed;
static void player(void *user, int id)
{
    (void)user;
    if (nplayed < 8)
        played[nplayed++] = id;
}

static void test_sound(void)
{
    kit_sound_set_player(player, NULL);
    nplayed = 0;
    KitMenu m;
    kit_menu_init(&m, 3, 0, 1);
    input_reset(95000);
    kit_ui_play(mstep(&m, 0).sound);
    kit_ui_play(mstep(&m, KIT_KEY_DOWN).sound);
    kit_ui_play(mstep(&m, KIT_KEY_DOWN | KIT_KEY_CONFIRM).sound);
    CHECK(nplayed == 2 && played[0] == KIT_SOUND_MOVE && played[1] == KIT_SOUND_CONFIRM, "played through the host (%d)", nplayed);
    kit_sound_set_player(NULL, NULL);
}

/* ---- drawing (ROM) ---- */

static Canvas ca, cb;

static int painted(const Canvas *x, UiRect r)
{
    int n = 0;
    for (int j = r.y; j < r.y + r.h; j++)
        for (int i = r.x; i < r.x + r.w; i++)
            n += x->px[j][i] != 0;
    return n;
}

static int painted_outside(const Canvas *x, UiRect r)
{
    int n = 0;
    for (int j = 0; j < UI_H; j++)
        for (int i = 0; i < UI_W; i++)
            if ((i < r.x || i >= r.x + r.w || j < r.y || j >= r.y + r.h) && x->px[j][i] != 0)
                n++;
    return n;
}

/* R of X equals the same-sized rect at S of Y. */
static int same_at(const Canvas *x, UiRect r, const Canvas *y, int sx, int sy)
{
    for (int j = 0; j < r.h; j++)
        if (memcmp(&x->px[r.y + j][r.x], &y->px[sy + j][sx], (size_t)r.w * sizeof x->px[0][0]) != 0)
            return 0;
    return 1;
}

static void test_drawing(void)
{
    static const char *labels[12] = {"Potion", "Hi-Potion", "Ether", "Phoenix Down", "Antidote", "Eye Drops",
                                     "Echo Herbs", "Maiden Kiss", "Soft", "Holy Water", "Remedy", "Elixir"};
    KitRow rows[12];
    for (int i = 0; i < 12; i++)
        rows[i] = (KitRow){labels[i], NULL, 0, -1};
    KitMenu m;
    kit_menu_init(&m, 12, 5, 1);
    m.disabled_bits = 1ull << 2 | 1ull << 7;
    kit_menu_fill_rows(&m, rows, 12);
    CHECK(rows[2].disabled && rows[7].disabled && !rows[3].disabled, "rows from the menu");
    input_reset(100000);
    tap(&m, KIT_KEY_DOWN);
    tap(&m, KIT_KEY_DOWN);
    tap(&m, KIT_KEY_DOWN);
    tap(&m, KIT_KEY_PAGE_NEXT);
    tap(&m, KIT_KEY_DOWN);
    CHECK(m.selected == 9 && m.first == 5, "driven (%d %d)", m.selected, m.first);

    UiRect size = kit_list_window_size(rows, 12, 5, KIT_FRAME_LIST);
    UiRect near = {8, 8, size.w, size.h}, far = {300, 230, size.w, size.h};
    CHECK(far.x + far.w <= UI_W && far.y + far.h <= UI_H && far.x > KIT_DS_W && far.y > KIT_DS_H, "the far window fits the canvas past the DS screen");
    UiRect hits_a[12], hits_b[12];
    KitList la = kit_list_default(), lb;
    kit_menu_fill_list(&m, &la);
    lb = la;
    la.hits = hits_a;
    lb.hits = hits_b;
    canvas_clear(&ca, 0);
    canvas_clear(&cb, 0);
    kit_list_window(&ca, KIT_ALL, near, rows, 12, &la);
    kit_list_window(&cb, KIT_ALL, far, rows, 12, &lb);
    int pa = painted(&ca, near);
    CHECK(pa > 1000, "the list painted (%d)", pa);
    CHECK(painted_outside(&ca, near) == 0 && painted_outside(&cb, far) == 0, "nothing outside the window");
    CHECK(same_at(&ca, near, &cb, far.x, far.y), "far equals near, translated (16:9 clean)");
    int hits_ok = 1;
    for (int i = 0; i < 12; i++) {
        int shown = i >= 5 && i < 10;
        if (shown != (hits_a[i].w > 0) || shown != (hits_b[i].w > 0))
            hits_ok = 0;
        if (shown && (hits_b[i].x != hits_a[i].x + far.x - near.x || hits_b[i].y != hits_a[i].y + far.y - near.y ||
                      hits_b[i].w != hits_a[i].w || hits_b[i].h != 16 || hits_a[i].y != near.y + 4 + 16 * (i - 5)))
            hits_ok = 0;
    }
    CHECK(hits_ok, "hits: the rows in view, translated");

    /* another selection and another scroll draw differently */
    KitMenu m2 = m;
    kit_menu_select(&m2, 8);
    KitList l2 = kit_list_default();
    kit_menu_fill_list(&m2, &l2);
    canvas_clear(&cb, 0);
    kit_list_window(&cb, KIT_ALL, near, rows, 12, &l2);
    CHECK(!same_at(&ca, near, &cb, near.x, near.y), "another selection draws differently");
    kit_menu_select(&m2, 0);
    kit_menu_fill_list(&m2, &l2);
    l2.selected = m.selected;
    canvas_clear(&cb, 0);
    kit_list_window(&cb, KIT_ALL, near, rows, 12, &l2);
    CHECK(!same_at(&ca, near, &cb, near.x, near.y), "another scroll draws differently");

    /* the drawing's hits drive the menu; fixed geometry agrees with them */
    KitMenu mh = m;
    mh.hits = hits_b;
    mh.hit_count = 12;
    KitMenu mf = m;
    mf.area = (UiRect){hits_b[5].x, hits_b[5].y, hits_b[5].w, 5 * 16};
    mf.row_h = 16;
    int agree = 1;
    for (int y = far.y; y < far.y + far.h; y++)
        for (int x = far.x; x < far.x + far.w; x += 7)
            if (kit_menu_item_at(&mh, x, y) != kit_menu_item_at(&mf, x, y))
                agree = 0;
    CHECK(agree, "fixed geometry agrees with kit_list_window's hits");
    int cx = hits_b[7].x + hits_b[7].w / 2, cy = hits_b[7].y + 8;
    KitMenuEvent e = pstep(&mh, cx, cy, 1);
    CHECK(e.moved && mh.selected == 7, "a press through the drawn hits");
    e = pstep(&mh, cx, cy, 0);
    CHECK(!e.confirmed, "its release");
    pstep(&mh, cx, cy, 1);
    e = pstep(&mh, cx, cy, 0);
    CHECK(e.refused && e.sound == KIT_SOUND_ERROR, "a tap on the drawn disabled row is refused");

    /* a window state's scale drives the frame: nothing drawn at scale 0 */
    KitWindowState ws = {0};
    kit_window_state_open(&ws, 0);
    KitList lw = la;
    lw.hits = NULL;
    canvas_clear(&cb, 0);
    if (kit_window_state_frame(&ws, 0, &lw.frame))
        kit_list_window(&cb, KIT_ALL, far, rows, 12, &lw);
    CHECK(painted(&cb, KIT_ALL) == 0, "the open tick draws nothing");
    kit_window_state_frame(&ws, 3, &lw.frame);
    canvas_clear(&cb, 0);
    kit_frame(&cb, KIT_ALL, far, KIT_FRAME_LIST, &lw.frame);
    int half = painted(&cb, far);
    kit_window_state_frame(&ws, 6, &lw.frame);
    canvas_clear(&cb, 0);
    kit_frame(&cb, KIT_ALL, far, KIT_FRAME_LIST, &lw.frame);
    int full = painted(&cb, far);
    CHECK(half > 0 && half < full, "the frame grows with the state (%d < %d)", half, full);

    /* the typewriter from real text, into a message window */
    unsigned char text[256];
    int len = kit_text_encode("Kupo!{page}The clan{page}", text, (int)sizeof text);
    int units[8] = {0};
    int pages = kit_typewriter_measure(text, len, units, 8);
    CHECK(len > 0 && pages >= 2 && units[0] == 5 && units[1] == 8, "measured pages (%d: %d %d)", pages, units[0], units[1]);
    CHECK(kit_typewriter_measure(text, len, units, 1) == 1, "measure stops at MAX");
    KitTypewriter t;
    input_reset(110000);
    kit_typewriter_init(&t, units, pages, now);
    KitMessage msg = {0};
    msg.slide = -1;
    UiRect area = {200, 150, 400, 200};
    kit_typewriter_fill_message(&t, &msg);
    canvas_clear(&ca, 0);
    kit_message_window(&ca, KIT_ALL, area, text, len, &msg);
    tw_step(&t, KIT_KEY_CONFIRM);
    kit_typewriter_fill_message(&t, &msg);
    CHECK(msg.reveal == -1 && msg.more == 1, "shown");
    canvas_clear(&cb, 0);
    kit_message_window(&cb, KIT_ALL, area, text, len, &msg);
    CHECK(painted(&cb, KIT_ALL) > painted(&ca, KIT_ALL) && painted_outside(&cb, area) == 0, "the whole page and marker draw more");
}

int main(int argc, char **argv)
{
    /* pure state: no ROM */
    test_input();
    test_menu_list();
    test_menu_grid();
    test_menu_pointer();
    test_window_state();
    test_tween();
    test_typewriter();
    test_counter();
    test_stack();
    test_focus();
    test_garbage();
    test_sound();
    if (argc > 1 && kit_open(argv[1]) == 0) {
        /* the game curves again, now on the ROM's sine table */
        int mono = 1;
        for (int ease = KIT_EASE_GAME_OUT; ease <= KIT_EASE_GAME_IN; ease++)
            for (int k = 1; k <= 64; k++)
                mono &= kit_ease(ease, k, 64) >= kit_ease(ease, k - 1, 64);
        CHECK(mono && kit_ease(KIT_EASE_GAME_OUT, 64, 64) == 4096, "game curves on the ROM table are monotonic");
        test_drawing();
    } else {
        printf("kit_ui_test: drawing checks skipped (no ROM)\n");
    }
    printf("kit_ui_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
