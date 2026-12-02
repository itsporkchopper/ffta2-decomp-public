/* Travel, designed for one screen (docs/native/views/clan-travel.md):
 *   backdrop  the world map from the ROM at one canvas pixel per DS pixel,
 *             full-bleed over the map's own sea (World_gra layout 0, with
 *             the palettes the game loads for it);
 *   Navigate  the L/R shortcut areas (world) or the area's places (area),
 *             left;
 *   Detail    the place card, right: name and description, with the
 *             place's illustration in an area;
 *   Subject   in an area, the area's own picture at 1:1 over the dimmed
 *             world map, where the area lies;
 *   modals    the X main menu, system menu and place menus (Obj windows)
 *             as native text windows. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "art.h"
#include "efx_art.h"
#include "clan_card.h"
#include "dsl.h"
#include "font.h"
#include "input.h"
#include "read_mapfx.h"
#include "read_travel.h"
#include "romfs.h"
#include "shell_kit.h"
#include "strings.h"
#include "text.h"
#include "textwin.h"
#include "view.h"
#include "widgets.h"

enum {
    KEY_A = 1, KEY_B = 2, KEY_RIGHT = 0x10, KEY_LEFT = 0x20, KEY_UP = 0x40, KEY_DOWN = 0x80,
    KEY_R = 0x100, KEY_L = 0x200, KEY_X = 0x400,
    ROW_H = 16,
    MSG_MOVE = 9013, MSG_MAIN_MENU = 9161, MSG_ENTER = 16004, MSG_AREAS = 16005,
    MSG_OF = 9000, MSG_DAY = 9184, MSG_CP = 16002,
};

/* the frame: shortcut list left, place card right, the map between */
static const UiRect nav = {8, 24, 112, 312}, card = {368, 24, 264, 104};
static const UiRect map_view = {124, 24, 240, 312};
/* the world map layout's top-left (element 1, the sea under the map, sits
 * at -40,-47 of it) */
enum { UNDER_X = 40, UNDER_Y = 47, UNDER_W = 468, UNDER_H = 348, MAP_Y = 30 };

static TravelSnapshot snap;
static const Dsl *world;
static TextWindows windows;
static UiRect window_drawn[TEXTWIN_MAX];
static int window_index[TEXTWIN_MAX], nwindows, modal;
static UiHint hints[6];
static UiRect hint_hits[6];
static int nhints;
static int map_x, map_y;          /* canvas position of the map layout's origin */
static int pic_x, pic_y;          /* canvas position of the area picture's origin */
static UiRect rows[32];
static int row_target[32], nrows;

/* a clicked area or place: steered to one input at a time */
static int target = -1, target_confirm, steps;

static int match(const SceneState *scene)
{
    /* the quest result sequence over the map (scene 4 only; the battle's
     * results are other views') */
    int result = scene->sub == UI_SUB_RESULTS && scene->scene == 4;
    if ((scene->sub != UI_SUB_WORLD && scene->sub != UI_SUB_AREA && scene->sub != UI_SUB_MAP_MENU && !result) ||
        !ui_kit_ready())
        return 0;
    if (!travel_read(&snap))
        return 0;
    if (dsl_open("World_gra", &world) != 0)
        return 0;
    return 1;
}

/* ------------------------------------------------------------ the map */

/* The sea under the map: element 1 (Map_under rect 5, an 8x8 tile the
 * game stretches to 468x348) stretched over the whole canvas, in the
 * palette the map shows (Wolrd_back.plt; Wolrd_back_2.plt in an area,
 * WorldMap_EnterAreaView.c:117-121). Cached per palette. */
static Canvas sea[2];
static int sea_ready[2];
static const char *const under_palettes[2] = {"worldmap/Wolrd_back.plt", "worldmap/Wolrd_back_2.plt"};

static const Canvas *sea_canvas(int dim)
{
    if (!sea_ready[dim]) {
        canvas_clear(&sea[dim], 0);
        const DslElement *e = dsl_find(world, 0, 1);
        if (e)
            dsl_draw_image_as(&sea[dim], (UiRect){0, 0, UI_W, UI_H}, 0, 0, UI_W, UI_H, world, e, under_palettes[dim]);
        sea_ready[dim] = 1;
    }
    return &sea[dim];
}

/* Layout 0 composed once per (enabled areas, selected area, dim): the
 * banner and map pieces (elements 2-6) in the under palette, each enabled
 * area in s_01.plt, the cursor's area in s_select.plt, or every area in
 * s_loca.plt in an area view (WorldMap_HandleMapViewMessage.c:99-160,
 * WorldMap_EnterAreaView.c:113-121). The areas' pulse
 * (intensity weight) is not drawn. */
static Canvas map;
static unsigned int map_key = ~0u;

static const Canvas *map_canvas(int selected, int dim)
{
    unsigned int key = (unsigned int)dim << 31 | (unsigned int)(selected & 31) << 24;
    for (int a = 1; a < TRAVEL_AREAS; a++)
        key |= (unsigned int)snap.area_enabled[a] << a;
    if (key == map_key)
        return &map;
    map_key = key;
    canvas_clear(&map, 0);
    UiRect all = {0, 0, UI_W, UI_H};
    for (int id = 2; id <= 6; id++) {
        const DslElement *e = dsl_find(world, 0, id);
        if (e)
            dsl_draw_image_as(&map, all, UNDER_X + e->x, UNDER_Y + e->y, 0, 0, world, e, under_palettes[dim]);
    }
    for (int a = 1; a < TRAVEL_AREAS; a++) {
        int id = travel_area_element(a);
        const DslElement *e = id >= 0 ? dsl_find(world, 0, id) : NULL;
        if (!e || !snap.area_enabled[a])
            continue;
        const char *plt = dim ? "worldmap/s_loca.plt" : a == selected ? "worldmap/s_select.plt" : "worldmap/s_01.plt";
        dsl_draw_image_as(&map, all, UNDER_X + e->x, UNDER_Y + e->y, 0, 0, world, e, plt);
    }
    return &map;
}

static void blit_canvas(Canvas *c, UiRect clip, const Canvas *from, UiRect src, int x, int y)
{
    UiImage img = {UI_W, UI_H, &from->px[0][0]};
    canvas_blit(c, clip, x, y, &img, src);
}

/* The game's map cursor (com_swordcursor, MapCursorTextureKey.c: a sword
 * pointing down), its tip at X, Y. */
static void cursor(Canvas *c, int x, int y)
{
    UiImage tex;
    UiRect r;
    if (art_ui_texture("com_swordcursor", &tex) == 0 && art_ui_texture_rect("com_swordcursor", 0, &r) == 0)
        canvas_blit(c, (UiRect){0, 16, UI_W, UI_H - 32}, x - 5, y - r.h + 1, &tex, r);
}

/* The map's effect sprites (read_mapfx.h, efx_art.h): the cursor (the
 * crystal, sprite 5), the party marker (sprite 1, walking frames by its
 * sequence), the world map's place markers and the area view's node
 * markers, at their slots' positions (map or area-picture pixels from
 * ORIGIN) plus each element's local draw position, one texel per pixel
 * (1 effect unit = 100 pixels: a slot's matrix translation is its screen
 * position / 100, travel fixture frame 3400). Returns 1 when the cursor
 * was drawn. */
static int draw_effects(Canvas *c, UiRect clip, int ox, int oy, int area)
{
    static MapSprite sprites[MAPFX_MAX];
    int n = mapfx_read(area, sprites, MAPFX_MAX), cursor_drawn = 0;
    for (int i = 0; i < n; i++) {
        const MapSprite *s = &sprites[i];
        int frame = s->frame, fx = 0, fy = 0;
        if (s->sequence && efx_worldmap_sequence(s->sequence, s->playback, &frame, &fx, &fy) != 0)
            continue;
        EfxFrame f;
        if (efx_worldmap_frame(s->sprite, frame, s->loop, s->mirror, &f) != 0)
            continue;
        int x = ox + s->x + (s->dx + fx) * 100 / 4096, y = oy + s->y - (s->dy + fy) * 100 / 4096;
        for (int k = 0; k < f.count; k++)
            canvas_blit(c, clip, x - f.parts[k].ax, y - f.parts[k].ay, f.parts[k].image, f.parts[k].src);
        cursor_drawn |= s->kind == MAPFX_CURSOR;
    }
    return cursor_drawn;
}

/* ---------------------------------------------------- the area picture */

/* worldmap/%02d.tex (WorldMap_LoadAreaMap.c:120-168: u16 w, h, format,
 * palette bytes, u32 palette offset from the texels; texels at 0x10, GX
 * 4-bit), with each revealed hidden place's kakusi/node%03d.bin picture
 * copied into the texels (WorldMap_BlitNodeImages.c:23-58: s16 x (bytes),
 * y, width (bytes), height, then the rows). Cached per (area, revealed). */
static unsigned int *picture;
static int picture_w, picture_h;
static unsigned int picture_key = ~0u;

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }

static int area_picture(int area)
{
    unsigned int key = (unsigned int)area;
    for (int i = 0; i < snap.node_count; i++)
        key |= (unsigned int)snap.hidden_revealed[i] << (8 + i);
    if (key == picture_key)
        return picture != NULL;
    picture_key = key;
    free(picture);
    picture = NULL;
    char path[48];
    snprintf(path, sizeof path, "worldmap/%02d.tex", area);
    unsigned int size = 0;
    unsigned char *d = romfs_read(path, &size);
    if (!d || size < 0x10) {
        free(d);
        return 0;
    }
    int w = (int)rd16(d), h = (int)rd16(d + 2), pal_bytes = (int)rd16(d + 6);
    unsigned int pal_off = d[8] | d[9] << 8 | d[10] << 16 | (unsigned int)d[11] << 24;
    unsigned int texels = (unsigned int)(w * h / 2);
    if (w <= 0 || h <= 0 || w > 512 || h > 512 || rd16(d + 4) != 1 || pal_bytes < 2 ||
        0x10 + texels > size || 0x10 + pal_off + (unsigned int)pal_bytes > size) {
        free(d);
        return 0;
    }
    unsigned char *tx = malloc(texels);
    if (!tx) {
        free(d);
        return 0;
    }
    memcpy(tx, d + 0x10, texels);
    for (int i = 0; i < snap.node_count; i++) {
        if (!snap.hidden_revealed[i])
            continue;
        snprintf(path, sizeof path, "worldmap/kakusi/node%03d.bin", snap.first_node + i);
        unsigned int ksize = 0;
        unsigned char *k = romfs_read(path, &ksize);
        if (k && ksize >= 8) {
            int kx = (short)rd16(k), ky = (short)rd16(k + 2), kw = (short)rd16(k + 4), kh = (short)rd16(k + 6);
            const unsigned char *src = k + 8;
            for (int y = 0; y < kh; y++)
                for (int x = 0; x < kw; x++, src++) {
                    long at = (long)(w / 2) * (y + ky) + kx + x;
                    if (src < k + ksize && at >= 0 && at < (long)texels)
                        tx[at] = *src;
                }
        }
        free(k);
    }
    picture = malloc((size_t)w * h * sizeof *picture);
    if (picture) {
        const unsigned char *pal = d + 0x10 + pal_off;
        for (int i = 0; i < w * h; i++) {
            unsigned int v = (tx[i >> 1] >> ((i & 1) * 4)) & 15;
            unsigned int rgb = 2 * (int)v + 2 <= pal_bytes ? ui_rgb555(rd16(pal + 2 * v)) : 0;
            picture[i] = v ? rgb : 0;
        }
        picture_w = w, picture_h = h;
    }
    free(tx);
    free(d);
    return picture != NULL;
}

/* ------------------------------------------------------------- panels */

static void draw_date(Canvas *c)
{
    /* SUB:415-430: "20th " "of " "Goldsun" (calendar byte, save_data.h:85-87) */
    int v = snap.calendar;
    if (v < 1 || v > 240)
        return;
    int month = (v - 1) / 20 + 1, day = v % 20 ? v % 20 : 20;
    int w = ui_message_width(MSG_DAY + day) + ui_message_width(MSG_OF) + ui_message_width(MSG_OF + month);
    int x = (UI_W - w) / 2;
    x += ui_message(c, (UiRect){x, 0, 120, 16}, MSG_DAY + day, UI_LEFT, UI_INK);
    x += ui_message(c, (UiRect){x, 0, 60, 16}, MSG_OF, UI_LEFT, UI_INK_SOFT);
    ui_message(c, (UiRect){x, 0, 120, 16}, MSG_OF + month, UI_LEFT, UI_INK);
}

static void draw_status(Canvas *c)
{
    int area = snap.mode == TRAVEL_WORLD ? snap.cursor_area : snap.current_area;
    UiStatus status = {area > 0 && area < TRAVEL_AREAS ? 4000 + area : 0, NULL, snap.gil};
    ui_status_strip(c, &status);
    draw_date(c);
    /* CP left of the gil (SUB:354-357) */
    UiRect cp = {UI_W - 228, 0, 100, 16};
    int w = ui_message(c, cp, MSG_CP, UI_RIGHT, UI_INK_HEADER);
    ui_number(c, (UiRect){cp.x, 0, cp.w - w - 4, 16}, snap.cp, UI_RIGHT, UI_INK);
}

static int node_name(int node)
{
    /* WorldMap_UpdateNodeInfoPanel.c:34-39 */
    return node == 0x29 && snap.story < 0x14a ? 5138 : 5000 + node;
}

static void draw_list(Canvas *c)
{
    nrows = 0;
    int n = snap.mode == TRAVEL_AREA ? snap.node_count : snap.jump_count;
    int h = 24 + n * ROW_H + 8;
    UiRect box = {nav.x, nav.y, nav.w, h < nav.h ? h : nav.h};
    ui_panel(c, box, UI_PANEL_DARK);
    /* the header: L and R step through the areas (WorldMap_HandleCursorInput.c:7-26) */
    if (snap.mode == TRAVEL_WORLD) {
        ui_glyph(c, box.x + 4, box.y + 4, UI_GLYPH_L);
        ui_glyph(c, box.x + box.w - 20, box.y + 4, UI_GLYPH_R);
        ui_message(c, (UiRect){box.x + 20, box.y + 4, box.w - 40, 16}, MSG_AREAS, UI_CENTER, UI_INK_HEADER);
    } else
        ui_message(c, (UiRect){box.x + 20, box.y + 4, box.w - 40, 16}, 4000 + snap.current_area, UI_CENTER, UI_INK_HEADER);
    for (int i = 0; i < n && nrows < 32 && box.y + 24 + (i + 1) * ROW_H <= nav.y + nav.h; i++) {
        UiRect r = {box.x + 4, box.y + 24 + i * ROW_H, box.w - 8, ROW_H};
        int id, selected, here, message;
        if (snap.mode == TRAVEL_AREA) {
            id = snap.first_node + i;
            selected = id == snap.cursor_node;
            here = id == snap.current_node;
            message = node_name(id);
        } else {
            id = snap.jump[i];
            selected = id == snap.cursor_area;
            here = id == snap.current_area;
            message = 4000 + id;
        }
        if (selected)
            ui_select_bar(c, 0x5330, r, UI_RGBA(236, 120, 64, 220)); /* motion.h key: the place list */
        if (here)
            canvas_fill(c, (UiRect){r.x + 1, r.y + 5, 4, 6}, UI_RGBA(255, 220, 120, 255));
        ui_message(c, (UiRect){r.x + 8, r.y, r.w - 10, ROW_H}, message, UI_LEFT, selected ? UI_INK : UI_INK_SOFT);
        rows[nrows] = r;
        row_target[nrows++] = id;
    }
}

static void draw_lines(Canvas *c, UiRect r, const TravelLine *lines, int n)
{
    for (int i = 0; i < n; i++)
        if (lines[i].length)
            font_draw(c, r, r.x, r.y + i * ROW_H, lines[i].bytes, lines[i].length, UI_INK_SOFT);
}

static void draw_card(Canvas *c)
{
    if (snap.mode == TRAVEL_WORLD) {
        if (snap.cursor_area <= 0 || snap.cursor_area >= TRAVEL_AREAS || !snap.area_enabled[snap.cursor_area] ||
            !snap.area_panel_shown)
            return;
        UiRect box = {card.x, card.y, card.w, 8 + 16 + 6 + 3 * ROW_H + 8};
        ui_panel(c, box, UI_PANEL_INFO);
        ui_message(c, (UiRect){box.x + 8, box.y + 6, box.w - 16, 16}, 4000 + snap.cursor_area, UI_LEFT, UI_INK_HEADER);
        canvas_fill(c, (UiRect){box.x + 8, box.y + 24, box.w - 16, 1}, UI_RGBA(255, 230, 180, 64));
        draw_lines(c, (UiRect){box.x + 8, box.y + 28, box.w - 16, 3 * ROW_H}, snap.area_text, 3);
        return;
    }
    if (snap.info_node < 0 || !snap.node_panel_shown)
        return;
    UiRect box = {card.x, card.y, card.w, 8 + 16 + 6 + 4 * ROW_H + 8};
    ui_panel(c, box, UI_PANEL_INFO);
    ui_message(c, (UiRect){box.x + 8, box.y + 6, box.w - 16, 16}, node_name(snap.info_node), UI_LEFT, UI_INK_HEADER);
    canvas_fill(c, (UiRect){box.x + 8, box.y + 24, box.w - 16, 1}, UI_RGBA(255, 230, 180, 64));
    int x = box.x + 8;
    /* the place's 32x48 illustration (worldmap/node_gra.bin record node *
     * 0x810, WorldMap_LoadNodeGraTexture.c:42-78) */
    static unsigned int illustration[32 * 48];
    static int illustration_node = -1, illustration_ok;
    if (illustration_node != snap.info_node) {
        illustration_node = snap.info_node;
        illustration_ok = 0;
        unsigned int size = 0;
        unsigned char *d = romfs_read("worldmap/node_gra.bin", &size);
        unsigned int at = (unsigned int)snap.info_node * 0x810;
        /* u16 32, u16 48, u8 format 2 (8-bit index), s32 palette offset
         * at +8 from the texels at +0x10; 0x600 texel bytes, 0x200 of
         * palette (WorldMap_LoadNodeGraTexture.c:8-13, :42-66) */
        if (d && at + 0x810 <= size) {
            const unsigned char *rec = d + at, *tx = rec + 0x10;
            unsigned int pal = rec[8] | rec[9] << 8 | rec[10] << 16 | (unsigned int)rec[11] << 24;
            if (rd16(rec) == 32 && rd16(rec + 2) == 48 && pal + 0x200 <= 0x800) {
                for (int i = 0; i < 32 * 48; i++)
                    illustration[i] = tx[i] ? ui_rgb555(rd16(tx + pal + 2 * tx[i])) : 0;
                illustration_ok = 1;
            }
        }
        free(d);
    }
    if (illustration_ok) {
        canvas_blit(c, box, x, box.y + 30, &(UiImage){32, 48, illustration}, (UiRect){0, 0, 32, 48});
        x += 32 + 4;
    }
    draw_lines(c, (UiRect){x, box.y + 28, box.x + box.w - 4 - x, 4 * ROW_H}, snap.node_text, 4);
}

/* Every open game text window as a modal (the X main menu, the system
 * menu, a place's menu, notices). */
/* ------------------------------------------------------ the result popup */

/* The quest result popup (UiWindowEntryResults.c:81-188, quest_result
 * layout 1) as a modal: the quest, its rewards (gil 45050, items with
 * their icons), clan points (17062), ability points (17063, x10 capped
 * 999, AbilityProgress_GetDisplayValue.c:3-11), the talents it raised
 * and the mastered notice (45049). */
static UiRect result_box;

static void draw_result(Canvas *c)
{
    const TravelResult *r = &snap.result;
    result_box = (UiRect){0, 0, 0, 0};
    if (!r->shown)
        return;
    enum { W = 288 };
    int deltas = 0;
    for (int i = 0; i < 4; i++)
        deltas += r->talent_delta[i] != 0;
    int h = 8 + 20 + ROW_H + (1 + r->item_count) * ROW_H + 2 * ROW_H + (deltas ? 4 + deltas * 18 : 0) +
        (r->mastered ? ROW_H : 0) + 10;
    canvas_dim(c, (UiRect){0, 16, UI_W, UI_H - 32}, 96);
    UiRect box = {(UI_W - W) / 2, 16 + (UI_H - 32 - h) / 2, W, h};
    result_box = box;
    ui_panel(c, box, UI_PANEL_MODAL);
    int x = box.x + 10, w = box.w - 20, y = box.y + 8;
    ui_bar(c, (UiRect){box.x + 4, y, box.w - 8, 18}, UI_RGBA(0, 0, 0, 80));
    ui_message(c, (UiRect){x, y + 1, w, ROW_H}, 6000 + r->quest, UI_CENTER, UI_INK);
    y += 22;
    ui_message(c, (UiRect){x, y, w, ROW_H}, 17061, UI_LEFT, UI_INK_HEADER);
    y += ROW_H;
    int gw = ui_message(c, (UiRect){x + 24, y, w - 24, ROW_H}, M_GIL, UI_RIGHT, UI_INK_SOFT);
    ui_number(c, (UiRect){x + 24, y, w - 28 - gw, ROW_H}, r->gil, UI_RIGHT, UI_INK);
    y += ROW_H;
    for (int i = 0; i < r->item_count; i++, y += ROW_H) {
        UiImage icon;
        if (art_item_icon(r->item[i], &icon) == 0)
            canvas_blit(c, box, x + 4, y, &icon, (UiRect){0, 0, icon.w, icon.h});
        ui_message(c, (UiRect){x + 24, y, w - 60, ROW_H}, 11000 + r->item[i], UI_LEFT, UI_INK);
        ui_number(c, (UiRect){x + 24, y, w - 28, ROW_H}, r->quantity[i], UI_RIGHT, UI_INK);
    }
    ui_message(c, (UiRect){x, y, w, ROW_H}, 17062, UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){x, y, w - 4, ROW_H}, r->cp, UI_RIGHT, UI_INK);
    y += ROW_H;
    ui_message(c, (UiRect){x, y, w, ROW_H}, 17063, UI_LEFT, UI_INK_HEADER);
    ui_number(c, (UiRect){x, y, w - 4, ROW_H}, r->ap * 10 > 999 ? 999 : r->ap * 10, UI_RIGHT, UI_INK);
    y += ROW_H;
    if (deltas) {
        /* the talents, as the clan card shows them (pub_clan layout 2) */
        const Dsl *pub = NULL;
        dsl_open("pub_clan", &pub);
        y += 4;
        for (int i = 0; i < 4; i++) {
            if (!r->talent_delta[i])
                continue;
            DslElement named;
            const DslElement *icon = clan_talent_icon(pub, i), *name = clan_talent_name(pub, i, 0, &named);
            if (icon)
                dsl_draw_image(c, box, x + 2, y, pub, icon);
            if (name)
                dsl_draw_image(c, box, x + 22, y + 1, pub, name);
            char delta[8];
            snprintf(delta, sizeof delta, "%+d", r->talent_delta[i]);
            ui_ascii(c, (UiRect){x, y + 1, w - 4, ROW_H}, delta, UI_RIGHT, UI_INK);
            y += 18;
        }
    }
    if (r->mastered)
        ui_message(c, (UiRect){x, y, w, ROW_H}, 45049, UI_CENTER, UI_INK_HOT);
}

static void draw_windows(Canvas *c)
{
    textwin_read(&windows);
    textwin_steer(&windows);
    nwindows = 0;
    modal = 0;
    UiRect area = {0, 16, UI_W, UI_H - 32};
    for (int i = 0; i < windows.count; i++) {
        const TextWindow *w = &windows.w[i];
        if (!w->draw_enabled || w->row_count == 0)
            continue;
        textwin_draw(c, w, area, TEXTWIN_MODAL);
        window_drawn[nwindows] = textwin_layout(w, area, TEXTWIN_MODAL);
        window_index[nwindows++] = i;
        modal = 1;
    }
}

/* ------------------------------------------------------------- steering */

static void press(unsigned int keys, int frames) { ui_inject_buttons(keys, frames); }

static unsigned int toward(int dx, int dy)
{
    unsigned int k = 0;
    if (dx > 2) k |= KEY_RIGHT;
    if (dx < -2) k |= KEY_LEFT;
    if (dy > 2) k |= KEY_DOWN;
    if (dy < -2) k |= KEY_UP;
    return k;
}

static void steer(void)
{
    if (target < 0 || ui_input_pending() || modal)
        return;
    if (++steps > 48) {
        target = -1;
        return;
    }
    if (snap.mode == TRAVEL_WORLD) {
        if (snap.cursor_area == target) {
            if (target_confirm)
                press(KEY_A, 1);
            target = -1;
            return;
        }
        /* a shortcut: R / L, whichever is fewer presses */
        int at = -1, to = -1;
        for (int i = 0; i < snap.jump_count; i++) {
            if (snap.jump[i] == snap.cursor_area) at = i;
            if (snap.jump[i] == target) to = i;
        }
        if (to >= 0) {
            int n = snap.jump_count, from = at >= 0 ? at : snap.jump_index;
            int forward = (to - from + n) % n;
            press(forward <= n - forward ? KEY_R : KEY_L, 1);
            return;
        }
        /* else the d-pad toward the area's middle (3 px a frame,
         * WorldMap_HandleCursorInput.c:34-59) */
        TravelRect r = snap.area_rect[target];
        int dx = r.x + r.w / 2 - snap.cursor_x, dy = r.y + r.h / 2 - snap.cursor_y;
        unsigned int k = toward(dx, dy);
        int frames = (abs(dx) > abs(dy) ? abs(dx) : abs(dy)) / 3;
        if (!k) {
            target = -1;
            return;
        }
        press(k, frames < 1 ? 1 : frames > 8 ? 8 : frames);
        return;
    }
    if (snap.cursor_node == target) {
        if (target_confirm)
            press(KEY_A, 1);
        target = -1;
        return;
    }
    int i = target - snap.first_node;
    if (i < 0 || i >= snap.node_count) {
        target = -1;
        return;
    }
    int dx = snap.nodes[i].x - snap.cursor_x, dy = snap.nodes[i].y - snap.cursor_y;
    unsigned int k = toward(dx, dy);
    if (!k) {
        target = -1;
        return;
    }
    int frames = (abs(dx) > abs(dy) ? abs(dx) : abs(dy)) / 3;
    press(k, frames < 1 ? 1 : frames > 6 ? 6 : frames);
}

static void aim(int id)
{
    int current = snap.mode == TRAVEL_AREA ? snap.cursor_node : snap.cursor_area;
    target = id;
    target_confirm = id == current;
    steps = 0;
    steer();
}

/* ---------------------------------------------------------------- build */

static void build(const SceneState *scene, Canvas *c, ViewFrame *frame)
{
    (void)scene;
    if (snap.mode == TRAVEL_HIDDEN) {
        /* the DS screens are black here: the frame keeps its status strip */
        frame->backdrop = UI_RGBA(0, 0, 0, 255);
        canvas_fill(c, (UiRect){0, 0, UI_W, UI_H}, UI_RGBA(0, 0, 0, 255));
        draw_status(c);
        nhints = nrows = nwindows = 0;
        modal = 0;
        target = -1;
        return;
    }
    int dim = snap.mode == TRAVEL_AREA && snap.opacity >= 16;
    const Canvas *s = sea_canvas(dim);
    frame->backdrop = s->px[UI_H / 2][UI_W / 2] | 0xff000000u;
    UiRect all = {0, 0, UI_W, UI_H};
    blit_canvas(c, all, s, all, 0, 0);
    /* the map follows the game's scroll across the gap between the panels
     * (the DS shows 256 of its 408 pixels); all 300 rows fit */
    /* no area is selected while an area loads or shows
     * (WorldMap_HandleMapViewMessage.c:139-140) */
    int selected = snap.mode == TRAVEL_WORLD && !snap.loading ? snap.cursor_area : -1;
    map_x = map_view.x + (map_view.w - 256) / 2 - (snap.mode == TRAVEL_AREA ? 76 : snap.scroll_x);
    map_y = MAP_Y;
    blit_canvas(c, all, map_canvas(selected, dim), (UiRect){0, 0, UNDER_W, UNDER_H}, map_x - UNDER_X, map_y - UNDER_Y);
    UiRect stage = {0, 16, UI_W, UI_H - 32};
    if (snap.mode == TRAVEL_WORLD) {
        if (!draw_effects(c, stage, map_x, map_y, 0) && snap.cursor_drawn)
            cursor(c, map_x + snap.cursor_x, map_y + snap.cursor_y);
    } else if (snap.current_area > 0 && snap.current_area < TRAVEL_AREAS && area_picture(snap.current_area)) {
        /* the picture is the area at twice the map's scale
         * (WorldMap_EnterAreaView.c:53-62): centred on the area */
        TravelRect r = snap.area_rect[snap.current_area];
        pic_x = map_x + r.x - r.w / 2;
        pic_y = map_y + r.y - r.h / 2;
        if (pic_x + 2 * r.w > map_view.x + map_view.w) pic_x = map_view.x + map_view.w - 2 * r.w;
        if (pic_x < map_view.x) pic_x = map_view.x;
        if (pic_y + 2 * r.h > map_view.y + map_view.h) pic_y = map_view.y + map_view.h - 2 * r.h;
        if (pic_y < map_view.y) pic_y = map_view.y;
        canvas_dim(c, (UiRect){0, 16, UI_W, UI_H - 32}, 64 * snap.opacity / 31);
        canvas_blit(c, all, pic_x, pic_y, &(UiImage){picture_w, picture_h, picture}, (UiRect){0, 0, picture_w, picture_h});
        if (!draw_effects(c, stage, pic_x, pic_y, 1) && snap.cursor_drawn)
            cursor(c, pic_x + snap.cursor_x, pic_y + snap.cursor_y);
    }
    /* the area's weather badge (World_gra layouts 0xc-0xf by MAP+0x8398,
     * shown in the area view: WorldMap_HandleAreaViewLayoutCMessage.c),
     * at the map view's top-left as the DS shows it at the screen's */
    if (snap.mode == TRAVEL_AREA && snap.weather >= 0 && snap.opacity >= 16)
        shell_draw_group(c, map_view, map_view.x + 8, map_view.y + 8, world, 0xc + snap.weather, 0);
    draw_status(c);
    draw_list(c);
    draw_card(c);
    draw_windows(c);
    draw_result(c);
    if (snap.result.shown)
        modal = 1;
    if (snap.exp.shown) {
        /* the dispatch's EXP cards, as the battle view shows them */
        battle_draw_results(c, &snap.exp, &result_box);
        modal = 1;
    }
    steer();
    nhints = 0;
    if (modal) {
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, 0, ui_string(S_OK)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, 9182, NULL};
    } else {
        hints[nhints++] = (UiHint){UI_GLYPH_DPAD_UP, 0, MSG_MOVE, NULL};
        /* R: the next area (world) or the next place with a menu (area,
         * WorldMap_UpdateAreaCursor.c:43-71) */
        if (snap.mode == TRAVEL_WORLD)
            hints[nhints++] = (UiHint){UI_GLYPH_R, KEY_R, MSG_AREAS, NULL};
        else
            hints[nhints++] = (UiHint){UI_GLYPH_R, KEY_R, 0, ui_string(S_PLACES)};
        hints[nhints++] = (UiHint){UI_GLYPH_B, KEY_B, snap.mode == TRAVEL_WORLD ? 4000 + snap.current_area : node_name(snap.current_node), NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_X, KEY_X, MSG_MAIN_MENU, NULL};
        hints[nhints++] = (UiHint){UI_GLYPH_A, KEY_A, MSG_ENTER, NULL};
    }
    ui_hint_bar(c, hints, nhints, hint_hits);
}

static int input(const SceneState *scene, const UiEvent *e)
{
    (void)scene;
    if (e->kind != UI_POINTER_DOWN || ui_input_pending() || snap.mode == TRAVEL_HIDDEN)
        return e->kind == UI_POINTER_DOWN;
    for (int i = 0; i < nhints; i++)
        if (ui_hit(hint_hits[i], e->x, e->y)) {
            if (hints[i].keys)
                press(hints[i].keys, 1);
            return 1;
        }
    if (modal) {
        for (int i = nwindows - 1; i >= 0; i--)
            if (textwin_pointer(&windows.w[window_index[i]], window_drawn[i], e->x, e->y))
                return 1;
        /* the result popup closes on A (UiWindowEntryResultsList.c:112-141) */
        if (snap.result.shown && snap.result.state == 4 && ui_hit(result_box, e->x, e->y))
            press(KEY_A, 1);
        /* the EXP cards close on A once live (HandleEntryUnitGrowthResultsMessage.c:132-177) */
        if (snap.exp.live && ui_hit(result_box, e->x, e->y))
            press(KEY_A, 1);
        return 1;
    }
    for (int i = 0; i < nrows; i++)
        if (ui_hit(rows[i], e->x, e->y)) {
            aim(row_target[i]);
            return 1;
        }
    if (snap.mode == TRAVEL_WORLD) {
        /* the enabled area whose shape is opaque under the point (its
         * World_gra texels; rectangles overlap), else the smallest whose
         * rectangle holds it */
        int mx = (int)e->x - map_x, my = (int)e->y - map_y, best = -1, best_size = 1 << 30;
        UiImage tex;
        int have_tex = art_ui_texture("World_gra", &tex) == 0;
        for (int a = 1; a < TRAVEL_AREAS; a++) {
            TravelRect r = snap.area_rect[a];
            if (!snap.area_enabled[a] || mx < r.x || my < r.y || mx >= r.x + r.w || my >= r.y + r.h)
                continue;
            int id = travel_area_element(a);
            const DslElement *el = id >= 0 ? dsl_find(world, 0, id) : NULL;
            UiRect tr;
            if (have_tex && el && art_ui_texture_rect("World_gra", el->rect, &tr) == 0 && tr.w == r.w && tr.h == r.h) {
                int tx = tr.x + mx - r.x, ty = tr.y + my - r.y;
                if (tx >= 0 && ty >= 0 && tx < tex.w && ty < tex.h && (tex.px[(size_t)ty * tex.w + tx] >> 24)) {
                    best = a;
                    break;
                }
                continue;
            }
            if (r.w * r.h < best_size)
                best = a, best_size = r.w * r.h;
        }
        if (best > 0)
            aim(best);
        return 1;
    }
    /* the nearest place within 12 pixels */
    int px = (int)e->x - pic_x, py = (int)e->y - pic_y, best = -1, best_d = 12 * 12 + 1;
    for (int i = 0; i < snap.node_count; i++) {
        int dx = snap.nodes[i].x - px, dy = snap.nodes[i].y - py;
        if (dx * dx + dy * dy < best_d)
            best = snap.first_node + i, best_d = dx * dx + dy * dy;
    }
    if (best >= 0)
        aim(best);
    return 1;
}

const View view_travel = {"travel", match, build, input};
