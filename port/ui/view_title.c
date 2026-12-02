/* The title, designed for one screen (docs/native/views/shell.md, Title):
 * composed across 16:9. On the left, the DS's two title pictures as one
 * tall picture (the upper screen lifted 1:1 above the lower screen's
 * `title` texture) with the logo band over it, lifted from the DS (the
 * logo is an effect's 3D); on the right, the menu (New Game, Load,
 * Continue, Trade, Language, each available or not), the difficulty and
 * language choices drawn natively 1:1 from the game's `title` layouts,
 * centred beside the logo, the copyright strip below them; the canvas
 * around the picture extended from the art's own edges. The game's
 * notices and prompts as modals. The logo and intro effect
 * sequences (3D effects the kit cannot draw), boot and the moments
 * between scenes are shown as the DS screen that carries them (the lower),
 * 1:1 and centred. */
#include <stdio.h>
#include <stdlib.h>

#include "dsl.h"
#include "gpu2d.h"
#include "input.h"
#include "lift.h"
#include "ram.h"
#include "read_shell.h"
#include "shell_kit.h"
#include "ui.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_UP = 0x40, KEY_DOWN = 0x80,
    /* the column: the DS pictures, upper above lower, 24 rows of the upper
     * screen's top cut so the pair fits 360, on the left */
    COL_X = 48, UPPER_Y = -24, LOWER_Y = UPPER_Y + 192,
    STRIP_Y = UI_H - 16,
    /* the menu's side: right of the column, its block centred a little
     * below the logo band's middle row */
    SIDE_X = COL_X + 256, SIDE_W = UI_W - SIDE_X, MENU_CY = LOWER_Y + 88 / 2 + 16,
    LOGO_H = 88,   /* lower-screen rows above every menu and choice row */
    L_IMAGE = 0, L_MENU = 1, L_STRIP = 2, L_BINARY = 3, L_LANGUAGE = 4,
};

static const UiRect column = {COL_X, 0, 256, UI_H};
static const Dsl *art;
static TitleSnapshot snap;
static int effects;
static int between; /* a loading moment between two other scenes */
static ShellWindows windows;

/* Each menu row's state groups (Title_HandleMenuWindowMessage,
 * TitleOverlayRuntime.c:120-206): normal, disabled, selected,
 * selected-disabled; row 0 and row 4 have no disabled variants. */
static const int row_groups[TITLE_ROWS][4] = {
    {0x01, 0x01, 0x03, 0x03}, {0x0b, 0x11, 0x0d, 0x29}, {0x14, 0x1a, 0x16, 0x2d},
    {0x1d, 0x23, 0x1f, 0x31}, {0x3e, 0x3e, 0x40, 0x40},
};
/* The row groups' parents (gTitleMenuChoiceElementIds): their rectangles
 * are the rows' hit areas. */
static const int row_ids[TITLE_ROWS] = {0x00, 0x0a, 0x13, 0x1c, 0x3d};
/* Difficulty (layout 3) and language (layout 4) rows: normal, selected
 * groups (TitleOverlayRuntime.c:265-297, :328-375). */
static const int binary_groups[TITLE_BINARY][2] = {{0x01, 0x03}, {0x08, 0x0a}};
static const int binary_ids[TITLE_BINARY] = {0x00, 0x07};
static const int language_groups[3][2] = {{0x01, 0x03}, {0x1b, 0x1d}, {0x28, 0x2a}};
static const int language_ids[3] = {0x00, 0x1a, 0x27};

/* Where the DS screen's origin goes so that LAYOUT's images sit centred
 * on the menu's side: their bounding box, all variants (so the cursor's
 * moves do not shift it). */
static void menu_origin(int layout, int *ox, int *oy)
{
    const DslLayout *l = dsl_layout(art, layout);
    int x0 = 0x7fff, y0 = 0x7fff, x1 = -0x7fff, y1 = -0x7fff;
    for (int i = 0; l && i < l->count; i++) {
        const DslElement *e = &l->elements[i];
        if (e->kind != DSL_IMAGE || e->w <= 0 || e->h <= 0)
            continue;
        if (e->x < x0) x0 = e->x;
        if (e->y < y0) y0 = e->y;
        if (e->x + e->w > x1) x1 = e->x + e->w;
        if (e->y + e->h > y1) y1 = e->y + e->h;
    }
    if (x1 < x0) {
        *ox = COL_X;
        *oy = LOWER_Y;
        return;
    }
    *ox = SIDE_X + (SIDE_W - (x1 - x0)) / 2 - x0;
    *oy = MENU_CY - (y1 - y0) / 2 - y0;
}

static UiRect hits[TITLE_ROWS];
static int nhits, hit_kind; /* 0 menu, 1 difficulty, 2 language */
static int target = -1, presses;

static int match(const SceneState *scene)
{
    if (scene->family != UI_FAMILY_SHELL || !ui_kit_ready())
        return 0;
    effects = between = 0;
    /* the moments between two scenes after boot: the classifier's loading
     * state (port/ui/scene.c: a requested scene with no task yet, or scene
     * 4 before its map exists), shown as the DS shows them */
    if (scene->sub == UI_SUB_LOADING && scene->scene != 1) {
        between = 1;
        return 1;
    }
    if (shell_foreign_windows())
        return 0;
    /* boot, the setup scene and the title scene after its overlay is gone:
     * no UI of their own, the DS screens are blank or fading */
    if (scene->scene == 0 || scene->scene == 1 || (scene->scene == 9 && scene->overlay != 10)) {
        if (!ui_roots_only(NULL, 0, 0) || shell_text_windows())
            return 0;
        effects = 1;
        return 1;
    }
    if (scene->scene != 9)
        return 0;
    shell_trace_roots("title");
    static const uint32_t roots[] = {
        0x02132fc0, /* Title_HandleImageGroupWindowMessage */
        0x02133088, /* Title_HandleMenuWindowMessage */
        0x021336d8, /* Title_HandleBinaryChoiceWindowMessage */
        0x0213395c, /* Title_HandleLanguageChoiceWindowMessage */
        0x02133cb8, /* Title_HandleImageControlWindowMessage */
        0x020e2588, /* UiWindow_HandleMessageRequest: a notice's or prompt's host */
    };
    if (title_effects()) {
        /* the logos and the intro effect, or a notice or prompt over the
         * faded title (Hard mode, Quick Save, backup errors): nothing but
         * the title's roots and a message's host */
        if (!ui_roots_only(roots, 6, 0))
            return 0;
        effects = 1;
        return 1;
    }
    if (!title_read(&snap) || !snap.image_visible || !ui_roots_only(roots, 6, 0x02132fc0))
        return 0;
    if (!art && dsl_open("title", &art) != 0)
        return 0;
    return 1;
}

static const UiRect side = {SIDE_X, 0, SIDE_W, UI_H};

static void draw_rows(Canvas *c, int layout, const int (*groups)[2], const int *ids, int count, int cursor)
{
    int ox, oy;
    menu_origin(layout, &ox, &oy);
    nhits = 0;
    for (int i = 0; i < count; i++) {
        shell_draw_group(c, side, ox, oy, art, layout, groups[i][i == cursor]);
        const DslElement *g = dsl_find(art, layout, ids[i]);
        if (g)
            hits[nhits++] = (UiRect){ox + g->x, oy + g->y, g->w, g->h};
    }
}

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    frame->backdrop = UI_RGBA(0, 0, 0, 255);
    nhits = 0;
    if (between) {
        windows.count = 0;
        shell_transition(c, frame, 1 - scene->top_engine);
        return;
    }
    if (effects) {
        /* a notice over the faded title: the game's window as a modal (not
         * the DS's own, which a lift would show as well) */
        if (shell_text_windows()) {
            shell_windows_draw(c, &windows, (UiRect){0, 0, UI_W, UI_H});
            return;
        }
        windows.count = 0;
        /* the DS screen that shows the effect (engine A, the lower one), 1:1
         * and centred */
        lift_layers(c, &gpu2d_compose_frame, 0, (UiRect){0, 0, 256, 192}, (UI_W - 256) / 2, (UI_H - 192) / 2,
                    LIFT_ALL);
        return;
    }
    /* lower picture: the image group (layout 0) at its opacity; the DS
     * fades it with engine A's brightness */
    Canvas *layer = shell_layer();
    shell_draw_group(layer, column, COL_X, LOWER_Y, art, L_IMAGE, 0x00);
    shell_layer_composite(c, column, snap.image_opacity);
    shell_brightness(c, (UiRect){COL_X, LOWER_Y, 256, UI_H - LOWER_Y}, 0, 96);
    /* upper picture: the sub screen as the DS shows it */
    lift_layers(c, &gpu2d_compose_frame, 1, (UiRect){0, -UPPER_Y, 256, 192 + UPPER_Y}, COL_X, 0, LIFT_ALL);
    shell_extend_sides(c, column); /* from the art alone, not the effects */
    /* the logo above the DS's menu is an effect sequence's 3D: the DS's
     * own pixels for that band of the lower screen (its menu starts below) */
    lift_layers(c, &gpu2d_compose_frame, 0, (UiRect){0, 0, 256, LOGO_H}, COL_X, LOWER_Y, LIFT_BG0);
    /* the menu beside the logo, at its own opacity, faded with engine A */
    layer = shell_layer();
    if (snap.menu_visible) {
        int ox, oy;
        menu_origin(L_MENU, &ox, &oy);
        for (int r = 0; r < TITLE_ROWS; r++) {
            int state = (r == snap.cursor ? 2 : 0) + !snap.available[r];
            shell_draw_group(layer, side, ox, oy, art, L_MENU, row_groups[r][state]);
        }
        shell_layer_composite(c, side, snap.menu_opacity);
        hit_kind = 0;
        nhits = 0;
        for (int r = 0; r < TITLE_ROWS; r++) {
            const DslElement *g = dsl_find(art, L_MENU, row_ids[r]);
            if (g)
                hits[nhits++] = (UiRect){ox + g->x, oy + g->y, g->w, g->h};
        }
    } else if (snap.binary_visible) {
        int ox, oy;
        menu_origin(L_BINARY, &ox, &oy);
        shell_draw_element(c, side, ox, oy, art, L_BINARY, 0x0f); /* "Difficulty" */
        draw_rows(c, L_BINARY, binary_groups, binary_ids, TITLE_BINARY, snap.binary_cursor);
        hit_kind = 1;
    } else if (snap.language_visible) {
        draw_rows(c, L_LANGUAGE, language_groups, language_ids, 3, snap.language_cursor);
        hit_kind = 2;
    }
    if (snap.menu_visible && snap.menu_opacity < 31)
        nhits = 0;
    /* the copyright strip (layout 2), at the bottom of the menu's side */
    layer = shell_layer();
    const DslElement *strip = dsl_find(art, L_STRIP, 0x00);
    if (strip && snap.strip_visible)
        dsl_draw_image(layer, side, SIDE_X + (SIDE_W - strip->w) / 2, STRIP_Y, art, strip);
    shell_layer_composite(c, (UiRect){SIDE_X, STRIP_Y, SIDE_W, 16}, snap.menu_opacity);
    shell_brightness(c, side, 0, 96);
    if (shell_windows_draw(c, &windows, (UiRect){0, 0, UI_W, UI_H})) {
        nhits = 0;
        return;
    }
    /* steer a clicked row: one press per frame until the cursor is there */
    if (target >= 0 && !ui_input_pending()) {
        int at = hit_kind == 0 ? snap.cursor : hit_kind == 1 ? snap.binary_cursor : snap.language_cursor;
        if (!nhits || target >= nhits || presses > 2 * TITLE_ROWS) {
            target = -1;
        } else if (at != target) {
            /* the menu wraps 0..4; the choices step without wrapping */
            int down = target > at;
            if (hit_kind == 0) {
                int forward = (target - at + TITLE_ROWS) % TITLE_ROWS;
                down = forward <= TITLE_ROWS - forward;
            }
            ui_inject_buttons(down ? KEY_DOWN : KEY_UP, 1);
            presses++;
        } else {
            ui_inject_buttons(KEY_A, 1);
            target = -1;
        }
    }
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || between)
        return 0;
    if (effects)
        return windows.count && !ui_input_pending() && shell_windows_pointer(&windows, e);
    if (ui_input_pending())
        return 1;
    if (windows.count)
        return shell_windows_pointer(&windows, e);
    for (int i = 0; i < nhits; i++)
        if (ui_hit(hits[i], e->x, e->y)) {
            target = i;
            presses = 0;
            return 1;
        }
    return 0;
}

const View view_title = {"title", match, build, input};
