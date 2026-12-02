/* Story scenes, designed for one screen: the event's 3D scene full-bleed
 * (its windows left out of the 3D), the game's message, choice and list
 * windows redrawn natively (port/ui/textwin.h): dialogue bottom-centre
 * with the speaker's portrait, choices over it, notices centred. The
 * other DS screen holds decorative art in these scenes and is left out.
 *
 * Events without a map (scene 7: the prologue's narration, still pictures
 * and illustrations; scene 2's blank frames before its map loads) are a
 * picture instead: the DS screen that carries the event, 1:1 and centred,
 * the canvas around it filled from its own edges. The game draws these
 * pictures and its windows alike through the UI layer of the 3D, so a
 * window is redrawn natively only where the picture is one flat colour
 * around it (the window's DS pixels are then covered with that colour);
 * over real picture the DS's own window stays in the picture, 1:1.
 *
 * Events over the travel map (scene 4: the map tutorials, a script running
 * with the map's button hidden, port/ui/scene.c map_sub) keep the travel
 * view's picture of the map, so the map does not change under the event:
 * the travel view (view_travel.c, read only from here) draws the map, its
 * status and the event's windows, which it shows as modals; its bottom
 * band (the map's controls; whether the map reads them while a script
 * runs is not established) gives way to the event's own hints. When the travel view declines, the map's
 * DS screen is the picture, as above. */
#include <stdio.h>
#include <stdlib.h>

#include <string.h>

#include "gpu2d.h"
#include "input.h"
#include "io.h"
#include "lift.h"
#include "ram.h"
#include "shell_kit.h"
#include "strings.h"
#include "textwin.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum { KEY_A = 1, KEY_UP = 0x40, WORLD_MAP = 0x0213f0a0 /* gWorldMap (ov003) */ };

extern const View view_travel;

static TextWindows windows;
static UiRect drawn[TEXTWIN_MAX];
static int drawn_window[TEXTWIN_MAX], ndrawn;
static UiHint hints[3];
static UiRect hint_hits[3];
static int nhints;
static int picture; /* this frame is an event without a map */
static int map_event; /* an event over the travel map (scene 4) */
static int travel_drawn; /* ... drawn by the travel view */
static SceneState travel_scene;

/* Both DS screens show one colour (black between scenes), as
 * gpu2d_screens_rgb shows them. */
static int screens_flat(void)
{
    unsigned int a, b;
    return shell_screen_flat(0, &a) && shell_screen_flat(1, &b) && a == b;
}

static int match(const SceneState *scene)
{
    if (scene->sub != UI_SUB_EVENT || !ui_kit_ready())
        return 0;
    map_event = travel_drawn = 0;
    if (scene->scene == 4) {
        /* the map the script runs over, as the travel view shows it: the
         * area view while the map's area flag (+0x839c) is set, as
         * port/ui/scene.c map_sub tells them apart */
        map_event = picture = 1;
        travel_scene = *scene;
        uint32_t map = ui_read32(WORLD_MAP);
        travel_scene.sub = ui_in_main_ram(map, 0x83a0) && ui_read32(map + 0x839c) ? UI_SUB_AREA : UI_SUB_WORLD;
        travel_scene.family = UI_FAMILY_TRAVEL;
        travel_drawn = view_travel.match(&travel_scene);
        return 1;
    }
    picture = !scene_map_loaded(scene);
    /* scene 2 without its map: only the blank frames between an event and
     * its map loading (other states there, a shop's item sheets, are not
     * events) */
    return !picture || scene->scene == 7 || (scene->scene == 2 && screens_flat());
}

static int style_for(const TextWindow *w)
{
    if (w->kind == TEXTWIN_MESSAGE && (w->face || w->placement >= 0))
        return TEXTWIN_DIALOGUE;
    return TEXTWIN_MODAL;
}

/* The engine whose picture carries the event: A (its 3D holds the
 * picture and the windows) unless A draws nothing and B does. */
static int picture_engine(const ComposeFrame *f)
{
    int drawn[2] = {0, 0};
    for (int e = 0; e < 2; e++)
        for (int y = 0; y < COMPOSE_HEIGHT && !drawn[e]; y++) {
            if (f->scanlines[e][y].display != COMPOSE_BGOBJ)
                continue;
            for (int x = 0; x < COMPOSE_WIDTH && !drawn[e]; x++) {
                ComposePixel p = f->pixels[e][y][x];
                unsigned int window = (p.object >> 24) & 31;
                drawn[e] = ((window & 16) && (p.object & 0x8000)) ||
                    ((window & 1) && (p.layers01 & 0x8000)) || ((window & 2) && (p.layers01 & 0x80000000u)) ||
                    ((window & 4) && (p.layers23 & 0x8000)) || ((window & 8) && (p.layers23 & 0x80000000u));
            }
        }
    return !drawn[0] && drawn[1];
}

/* A window's DS pixels on the picture: its rectangle and its rows, with a
 * margin for the glyphs' outline. */
static UiRect window_extent(const TextWindow *w, int x, int y)
{
    int x0 = w->rect.x, y0 = w->rect.y, x1 = w->rect.x + w->rect.w, y1 = w->rect.y + w->rect.h;
    for (int i = 0; i < w->row_count; i++) {
        const TextRow *r = &w->rows[i];
        if (r->x < x0) x0 = r->x;
        if (r->y < y0) y0 = r->y;
        if (r->x + r->width > x1) x1 = r->x + r->width;
        if (r->y + 16 > y1) y1 = r->y + 16;
    }
    return (UiRect){x + x0 - 4, y + y0 - 4, x1 - x0 + 8, y1 - y0 + 8};
}

/* The one colour of PIC outside every rectangle in HOLES, or 0 when the
 * picture there is not flat. */
static int flat_around(const Canvas *c, UiRect pic, const UiRect *holes, int nholes, unsigned int *colour)
{
    int seen = 0;
    for (int y = pic.y; y < pic.y + pic.h; y++)
        for (int x = pic.x; x < pic.x + pic.w; x++) {
            int hole = 0;
            for (int i = 0; i < nholes && !hole; i++)
                hole = ui_hit(holes[i], (float)x, (float)y);
            if (hole)
                continue;
            if (!seen) {
                *colour = c->px[y][x];
                seen = 1;
            } else if (c->px[y][x] != *colour)
                return 0;
        }
    return seen;
}

static int build_picture(Canvas *c, ViewFrame *frame)
{
    frame->backdrop = UI_RGBA(0, 0, 0, 255);
    const ComposeFrame *f = &gpu2d_compose_frame;
    int engine = picture_engine(f);
    UiRect pic = {(UI_W - COMPOSE_WIDTH) / 2, (UI_H - COMPOSE_HEIGHT) / 2, COMPOSE_WIDTH, COMPOSE_HEIGHT};
    /* the DS backdrop under the layers, then the layers 1:1 */
    for (int y = 0; y < COMPOSE_HEIGHT; y++)
        canvas_fill(c, (UiRect){pic.x, pic.y + y, pic.w, 1}, lift_backdrop(f, engine, y));
    lift_layers(c, f, engine, (UiRect){0, 0, COMPOSE_WIDTH, COMPOSE_HEIGHT}, pic.x, pic.y, LIFT_ALL);
    /* the windows (engine A's 3D): redrawn only over a flat picture */
    UiRect holes[TEXTWIN_MAX];
    int shown[TEXTWIN_MAX], nshown = 0;
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        holes[nshown] = window_extent(w, pic.x, pic.y);
        shown[nshown++] = i;
    }
    unsigned int flat;
    int redraw = nshown && (engine != 0 || flat_around(c, pic, holes, nshown, &flat));
    if (redraw && engine == 0)
        for (int i = 0; i < nshown; i++)
            canvas_fill(c, ui_rect_intersect(holes[i], pic), flat);
    shell_extend_around(c, pic);
    if (!redraw)
        return 0;
    UiRect area = {0, 0, UI_W, UI_H - 16};
    for (int k = 0; k < nshown; k++) {
        const TextWindow *w = &windows.w[shown[k]];
        if (w->kind == TEXTWIN_FRAMED && w->frame_style == 1) {
            /* frameless text stays where the DS draws it on the picture,
             * faded with it */
            UiRect at = ui_rect_intersect(holes[k], pic);
            textwin_draw_at(c, w, pic.x, pic.y, at);
            if (engine == 0)
                shell_brightness(c, at, 0, w->rect.y + w->rect.h / 2);
            drawn[ndrawn] = at;
        } else {
            int style = style_for(w);
            textwin_draw(c, w, area, style);
            drawn[ndrawn] = textwin_layout(w, area, style);
        }
        drawn_window[ndrawn++] = shown[k];
    }
    return 1;
}

/* The hints of the windows on screen: A on a page that waits, the d-pad
 * and A in a choice. */
static void window_hints(Canvas *c)
{
    int waiting = 0, choosing = 0;
    for (int i = 0; i < windows.count; i++)
        if (windows.w[i].draw_enabled) {
            waiting |= windows.w[i].waits_a;
            choosing |= windows.w[i].choosing;
        }
    nhints = 0;
    if (choosing)
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE)};
    if (waiting || choosing)
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    if (nhints)
        ui_hint_bar(c, hints, nhints, hint_hits);
}

/* An event over the travel map, in the travel view's picture. */
static void build_map_event(Canvas *c, ViewFrame *frame)
{
    view_travel.build(&travel_scene, c, frame);
    /* the travel view's hint band: the row above it carried down */
    for (int y = UI_H - 17; y < UI_H; y++)
        memcpy(c->px[y], c->px[UI_H - 18], sizeof c->px[y]);
    /* the windows it drew, where it drew them (view_travel.c draw_windows:
     * modals over the canvas between its status strip and hint band) */
    textwin_read(&windows);
    ndrawn = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        drawn[ndrawn] = textwin_layout(w, area, TEXTWIN_MODAL);
        drawn_window[ndrawn++] = i;
    }
    window_hints(c);
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    if (travel_drawn) {
        build_map_event(c, frame);
        return;
    }
    if (picture) {
        textwin_read(&windows);
        textwin_steer(&windows);
        ndrawn = 0;
        build_picture(c, frame);
        window_hints(c);
        (void)scene;
        return;
    }
    frame->backdrop_3d = 1;
    frame->keep_2d = 1;
    frame->backdrop = UI_RGBA(8, 8, 12, 255);
    textwin_read(&windows);
    textwin_steer(&windows);
    (void)scene;
    ndrawn = 0;
    int waiting = 0, choosing = 0;
    UiRect area = {0, 0, UI_W, UI_H - 16};
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        int style = style_for(w);
        textwin_draw(c, w, area, style);
        drawn[ndrawn] = textwin_layout(w, area, style);
        drawn_window[ndrawn++] = i;
        waiting |= w->waits_a;
        choosing |= w->choosing;
    }
    /* FFTA2_UI_TRACE: log when the windows drawn change (finding fixture frames) */
    static int traced = -1;
    if (getenv("FFTA2_UI_TRACE") && ndrawn != traced) {
        traced = ndrawn;
        fprintf(stderr, "story: %d windows at frame %llu\n", ndrawn, ui_frame());
    }
    nhints = 0;
    if (choosing)
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, KEY_UP, 0, ui_string(S_CHOOSE)};
    if (waiting || choosing)
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
    if (nhints)
        ui_hint_bar(c, hints, nhints, hint_hits);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN)
        return 0;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            ui_inject_buttons(hints[i].keys, 1);
            return 1;
        }
    for (int i = ndrawn - 1; i >= 0; i--)
        if (textwin_pointer(&windows.w[drawn_window[i]], drawn[i], e->x, e->y))
            return 1;
    /* a click anywhere advances a page that waits for A, as a tap does
     * (over a picture, also a window left in it) */
    for (int i = 0; i < windows.count; i++)
        if (windows.w[i].draw_enabled && windows.w[i].row_count && windows.w[i].waits_a) {
            ui_inject_buttons(KEY_A, 1);
            return 1;
        }
    return 0;
}

const View view_story = {"story", match, build, input};
