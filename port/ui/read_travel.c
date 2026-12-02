#include "read_travel.h"

#include <string.h>

#include "ram.h"

/* Every address and offset: docs/native/views/clan-travel.md "RAM anchors"
 * and include/world_map_state.h. */
enum {
    LOADED_OVERLAY = 0x0211c114,
    WORLD_MAP = 0x0213f0a0,       /* gWorldMap (ov003) */
    AREA_ELEMENT_IDS = 0x0213ee44, /* gWorldMapAreaElementIds (ov003), s8[21] */
    SAVE = 0x0212b0a0,            /* gMainSaveBlock */
    SHIP_MODE = 0x0212ef09,       /* gEventScriptState + 0x39 */
    RESULT_SEQUENCE = 0x02131ce4, /* gUiWindowEntryResultSequenceObject */
    MAP_SIZE = 0x8dc4,
};

/* The world map's root UiObj handlers (ov003; registry dumps of the
 * stock-map-quests clan-menu fixture at frames 3000-4400). Any other
 * visible root (a quest result sequence, an auction notice host) is a
 * state the view does not draw. */
static const uint32_t map_roots[] = {
    0x02136850, /* WorldMap_HandleMapViewMessage */
    0x02136254, /* WorldMap_HandleAreaTextureMessage */
    0x02135b84, /* WorldMap_HandleLayoutBMessage */
    0x02135c48, /* WorldMap_HandleAreaViewLayoutCMessage */
    0x02135d80, /* WorldMap_HandleAreaViewLayoutDMessage */
    0x02135eb8, /* WorldMap_HandleAreaViewLayoutEMessage */
    0x02135ff0, /* WorldMap_HandleAreaViewLayoutFMessage */
    0x02135888, /* WorldMap_HandleAreaInfoPanelMessage */
    0x0213599c, /* WorldMap_HandleNodeInfoPanelMessage */
    0x0213673c, /* WorldMap_HandleAreaViewOverlayMessage */
    0x021365d4, /* WorldMap_HandleMenuButtonMessage */
    0x02136128, /* WorldMap_HandleAreaLabelMessage */
    /* the quest result sequence and its popup (quest movie dumps, physical
     * frames 39900-40090) */
    0x02100734, /* UiWindow_HandleEntryResultSequenceMessage */
    0x020ffa54, /* UiWindow_HandleEntryResultsListMessage */
    /* its dispatch EXP panel and cards (the battle's, read_battle.c) */
    0x020fe260, /* UiWindow_HandleEntryUnitGrowthResultsMessage */
    0x020fddb8, /* UiWindow_HandleUnitGrowthResultMessage */
    0x020fd828, /* the panel's layout child (read_battle.c H_EXP_LAYOUT) */
};

static int flag(int f)
{
    /* SaveData_GetFlag.c:4-8 */
    return (ui_read8(SAVE + 0x2694 + (uint32_t)f / 8) >> (f & 7)) & 1;
}

static int byte_var(int n) { return ui_read8(SAVE + 0x2794 + (uint32_t)n); }

int travel_area_element(int area)
{
    if (area < 1 || area >= TRAVEL_AREAS)
        return -1;
    return (signed char)ui_read8(AREA_ELEMENT_IDS + (uint32_t)area);
}

/* Up to the first line end (control codes 0, 1, 8: font.h) of the encoded
 * text at TEXT in RAM. */
static void read_line(uint32_t text, TravelLine *line)
{
    line->length = 0;
    if (!ui_in_main_ram(text, TRAVEL_TEXT))
        return;
    int n = 0;
    while (n < TRAVEL_TEXT - 2) {
        unsigned int b = ui_read8(text + (uint32_t)n);
        if (b == 0)
            break;
        if ((b & 0xc0) == 0xc0) {
            unsigned int code = b & 0x1f;
            if (code == 0 || code == 1 || code == 8)
                break;
            line->bytes[n] = (unsigned char)b;
            line->bytes[n + 1] = ui_read8(text + (uint32_t)n + 1);
            n += 2;
            continue;
        }
        line->bytes[n++] = (unsigned char)b;
    }
    line->length = n;
}

/* Text element ID of UiObj OBJ: its string when the element is visible
 * (UiElementStorage at +0x24: elements +4, count +8; UiElement +0
 * descriptor (+0 id), +8 bit 22 visible; UiTextElement +0x20 text;
 * include/ui_element.h). Returns 1 when found and visible. */
static int text_element(uint32_t obj, int id, TravelLine *line)
{
    line->length = 0;
    if (!ui_in_main_ram(obj, 0x30))
        return 0;
    uint32_t elements = ui_read32(obj + 0x24 + 4), count = ui_read32(obj + 0x24 + 8);
    if (count > 64 || !ui_in_main_ram(elements, 4 * count))
        return 0;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t e = ui_read32(elements + 4 * i);
        if (!ui_in_main_ram(e, 0x28))
            continue;
        uint32_t descriptor = ui_read32(e);
        if (!ui_in_main_ram(descriptor, 2) || ui_read16(descriptor) != id)
            continue;
        if (!(ui_read32(e + 8) & (1u << 22)))
            return 0;
        read_line(ui_read32(e + 0x20), line);
        return line->length > 0;
    }
    return 0;
}

static int obj_visible(uint32_t obj)
{
    return ui_in_main_ram(obj, 0x7c) && (ui_read32(obj + 0x78) & 4);
}

static void slot(uint32_t s, int *x, int *y, int *drawn)
{
    *x = *y = *drawn = 0;
    if (!ui_in_main_ram(s, 0x58))
        return;
    *x = (int)ui_read32(s + 4) >> 12;
    *y = (int)ui_read32(s + 8) >> 12;
    *drawn = ui_read32(s + 0x50) != 0;
}

int travel_read(TravelSnapshot *s)
{
    memset(s, 0, sizeof *s);
    s->info_node = s->cursor_node = -1;
    if (ui_read32(LOADED_OVERLAY) != 3)
        return 0;
    uint32_t map = ui_read32(WORLD_MAP);
    if (!ui_in_main_ram(map, MAP_SIZE))
        return 0;
    if (!ui_roots_only(map_roots, sizeof map_roots / sizeof *map_roots, map_roots[0])) {
        /* no root up at all (only the common hosts): the DS shows black
         * while the map is built and while it fades out (smoke movie,
         * physical frames 39766-39796 and 40618-40632; the receipt
         * fixture's route into the pub, 3727-3744) */
        if (!ui_roots_only(NULL, 0, 0))
            return 0;
        s->mode = TRAVEL_HIDDEN;
        s->current_area = byte_var(0x16);
        s->calendar = ui_read8(SAVE + 0x40);
        s->gil = (long)ui_read32(SAVE + 0x265c);
        s->cp = ui_read16(SAVE + 0x2660);
        return 1;
    }
    /* the result sequence: its popup, and its dispatch EXP cards (SEQ+0xb0,
     * the battle's EXP panel: battle_exp_panel_read) */
    uint32_t seq = ui_read32(RESULT_SEQUENCE);
    if (seq) {
        if (!ui_in_main_ram(seq, 0xb4))
            return 0;
        uint32_t panel = ui_read32(seq + 0xb0);
        if (panel && !battle_exp_panel_read(panel, &s->exp))
            return 0;
        s->result_sequence = 1;
        uint32_t p = ui_read32(seq + 0xac);
        /* filled at state 3 (the jingle), input at 4, closing at 5
         * (UiWindowEntryResults.c:81-140) */
        if (ui_in_main_ram(p, 0xe8) && ui_read8(p + 0x7c) >= 3 && ui_read8(p + 0x7c) <= 5) {
            TravelResult *r = &s->result;
            r->shown = 1;
            r->state = ui_read8(p + 0x7c);
            r->quest = ui_read16(p + 0x84);
            r->gil = ui_read16(p + 0x9c);
            r->ap = ui_read16(p + 0x9e);
            r->cp = ui_read8(p + 0xa0);
            r->item_count = ui_read8(p + 0xa1);
            if (r->item_count > TRAVEL_RESULT_ITEMS)
                r->item_count = TRAVEL_RESULT_ITEMS;
            for (int i = 0; i < r->item_count; i++) {
                r->item[i] = ui_read16(p + 0xa2 + 4 * (uint32_t)i);
                r->quantity[i] = ui_read8(p + 0xa4 + 4 * (uint32_t)i);
            }
            for (int i = 0; i < 4; i++)
                r->talent_delta[i] = (short)ui_read16(p + 0xb2 + 2 * (uint32_t)i);
            r->mastered = ui_read8(p + 0xd8) & 1;
        }
    }
    s->ship = ui_read8(SHIP_MODE) != 0;
    /* airship line travel draws an air line and hides the button
     * (WorldMap_Init.c:173, :250): not designed */
    if (s->ship)
        return 0;
    int area_view = ui_read32(map + 0x839c) != 0;
    s->opacity = (int)ui_read32(map + 0x8378);
    if (s->opacity > 31)
        s->opacity = 31;
    /* the area view (zooming in, shown, or zooming out with v(0x14)
     * already cleared: WorldMap_RunAreaMap.c:302-303); while the area
     * loads (v(0x14) set, no area view yet, :109-150) the world map stays
     * up, its cursor hidden */
    s->mode = area_view ? TRAVEL_AREA : TRAVEL_WORLD;
    s->loading = byte_var(0x14) == 1;
    s->scroll_x = (int)ui_read32(map + 0xec) >> 12;
    s->scroll_y = (int)ui_read32(map + 0xf0) >> 12;
    s->cursor_area = (short)ui_read16(map + 0x100);
    s->current_area = byte_var(0x16);
    s->current_node = byte_var(0x15);
    s->story = ui_read16(SAVE + 0x2674);
    slot(ui_read32(map + 0x1bc), &s->cursor_x, &s->cursor_y, &s->cursor_drawn);
    slot(ui_read32(map + 0x1c0), &s->marker_x, &s->marker_y, &s->marker_drawn);
    for (int a = 1; a < TRAVEL_AREAS; a++) {
        s->area_enabled[a] = flag(0x50 + a);   /* WorldMap_IsAreaEntryEnabled.c:5 */
        uint32_t r = map + 0x83a0 + 8 * (uint32_t)a;
        s->area_rect[a] = (TravelRect){(short)ui_read16(r), (short)ui_read16(r + 2), ui_read16(r + 4), ui_read16(r + 6)};
    }
    s->jump_count = (int)ui_read32(map + 0x8874);
    s->jump_index = (int)ui_read32(map + 0x8878);
    if (s->jump_count < 0 || s->jump_count > TRAVEL_JUMPS)
        s->jump_count = 0;
    for (int i = 0; i < s->jump_count; i++)
        s->jump[i] = (signed char)ui_read8(map + 0x8474 + (uint32_t)i);
    s->button_visible = obj_visible(ui_read32(map + 0x174));
    s->weather = (int)ui_read32(map + 0x8398);
    if (s->weather < 0 || s->weather > 3)
        s->weather = -1;
    if (s->mode == TRAVEL_AREA) {
        uint32_t ranges = ui_read32(map + 0x13c), defs = ui_read32(map + 0x140);
        int area = s->current_area;
        if (ui_in_main_ram(ranges, 8 * TRAVEL_AREAS) && area >= 0 && area < TRAVEL_AREAS)
            s->first_node = ui_read8(ranges + 8 * (uint32_t)area + 1);
        uint32_t entries = ui_read32(map + 0x8360);
        s->node_count = (int)ui_read32(map + 0x8364);
        if (s->node_count < 0 || s->node_count > TRAVEL_NODES || !ui_in_main_ram(entries, 0x30 * TRAVEL_NODES))
            s->node_count = 0;
        for (int i = 0; i < s->node_count; i++) {
            uint32_t e = entries + 0x30 * (uint32_t)i;
            s->nodes[i] = (TravelNode){(int)ui_read32(e + 4), (int)ui_read32(e + 8), (int)ui_read32(e + 0x18)};
            int node = s->first_node + i;
            /* WorldMap_BlitNodeImages.c:23 */
            if (ui_in_main_ram(defs, 24 * 0x8a) && node < 0x8a)
                s->hidden_revealed[i] = ui_read8(defs + 24 * (uint32_t)node + 0x12) && flag(node + 0x6a);
        }
        int info = (short)ui_read16(map + 0x108), cursor = (short)ui_read16(map + 0x106);
        s->info_node = info >= 0 && info < s->node_count ? s->first_node + info : -1;
        s->cursor_node = cursor >= 0 && cursor < s->node_count ? s->first_node + cursor : -1;
        uint32_t panel = ui_read32(map + 0x164);
        s->node_panel_shown = obj_visible(panel) && ui_read8(map + 0x8392);
        static const int ids[4] = {0xb, 0xe, 0xf, 0x10};
        for (int i = 0; i < 4 && s->node_panel_shown; i++)
            text_element(panel, ids[i], &s->node_text[i]);
    } else {
        uint32_t panel = ui_read32(map + 0x168);
        s->area_panel_shown = obj_visible(panel);
        for (int i = 0; i < 3 && s->area_panel_shown; i++)
            text_element(panel, 4 + i, &s->area_text[i]);
    }
    s->calendar = ui_read8(SAVE + 0x40);
    s->gil = (long)ui_read32(SAVE + 0x265c);
    s->cp = ui_read16(SAVE + 0x2660);
    return 1;
}
