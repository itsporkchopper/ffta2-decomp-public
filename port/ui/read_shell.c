#include "read_shell.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ram.h"

/* Every address and field: docs/native/views/shell.md "RAM anchors". */
enum {
    LOADED_OVERLAY = 0x0211c114,
    CURRENT_SCENE = 0x02126160,
    TITLE_READY = 0x02132e50,     /* gTitleInitialEffectsSkipped */
    TITLE = 0x021357a0,           /* gTitle (ov010) */
    NAME = 0x021375c8,            /* gNameEntryWindow (ov012) */
    NAME_BASES = 0x02137496,      /* gNameEntryFirstKeyboardLayoutMessageBases (ov012), u16[8] per layout */
    SAVE = 0x02134e6c,            /* gSaveMenu (ov009) */
    SAVE_MODE = 0x021325e7,       /* gSaveMenuMode */
    SAVE_HANDLER = 0x0213350c,    /* SaveMenu_HandleWindowMessage */
    HIT_REGISTRY = 0x02131178,    /* gHitRectRegistry, 8 pointers */
    SROLL = 0x02133680,           /* gStaffRoll (ov015) */
    SROLL_HANDLER = 0x02133164,   /* StaffRoll_WindowProc */
    OBJ_MANAGER = 0x021299e8,     /* gObjManager: +4 list */
    REGISTRY = 0x02130fc8,        /* gUiObjectRegistry */
    GLYPH_LIMIT = 0x0212e4b2,     /* gTextEncodedGlyphLimit, u16 (Text_GetEncodedGlyphLimit) */
};

static int visible(uint32_t obj)
{
    return ui_in_main_ram(obj, 0x7c) && (ui_read32(obj + 0x78) & 4);
}

static int overlay(void) { return (int)ui_read32(LOADED_OVERLAY); }

/* ---- title ---- */

int title_read(TitleSnapshot *t)
{
    memset(t, 0, sizeof *t);
    if (ui_read16(CURRENT_SCENE) != 9 || overlay() != 10)
        return 0;
    uint32_t base = ui_read32(TITLE);
    if (!ui_in_main_ram(base, 0x144))
        return 0;
    /* TitleOverlayRuntime.c:702-706: the five windows */
    uint32_t image = ui_read32(base + 0x1c), menu = ui_read32(base + 0x20);
    uint32_t binary = ui_read32(base + 0x28), language = ui_read32(base + 0x2c);
    if (!ui_in_main_ram(image, 0x7c) || !ui_in_main_ram(menu, 0x7c) || !ui_in_main_ram(binary, 0x7c) ||
        !ui_in_main_ram(language, 0x7c))
        return 0;
    if ((ui_read32(image) & ~1u) != 0x02132fc0 || (ui_read32(menu) & ~1u) != 0x02133088 ||
        (ui_read32(binary) & ~1u) != 0x021336d8 || (ui_read32(language) & ~1u) != 0x0213395c)
        return 0;
    t->base = base;
    t->image_visible = visible(image);
    t->menu_visible = visible(menu);
    t->binary_visible = visible(binary);
    t->language_visible = visible(language);
    t->strip_visible = visible(ui_read32(base + 0x24));
    t->image_opacity = (int)ui_read32(base + 0x104);
    t->menu_opacity = (int)ui_read32(base + 0x108);
    t->cursor = (int)ui_read32(base + 0xec);
    t->binary_cursor = (int)ui_read32(base + 0xf0);
    t->language_cursor = (int)ui_read32(base + 0xf4);
    t->available[0] = 1;
    t->available[1] = ui_read32(base + 0xfc) != 0;
    t->available[2] = ui_read32(base + 0xf8) != 0;
    t->available[3] = ui_read32(base + 0x100) != 0;
    t->available[4] = 1;
    if (t->image_opacity < 0 || t->image_opacity > 31 || t->menu_opacity < 0 || t->menu_opacity > 31)
        return 0;
    return 1;
}

int title_effects(void)
{
    if (ui_read16(CURRENT_SCENE) != 9 || overlay() != 10)
        return 0;
    TitleSnapshot t;
    if (!ui_read8(TITLE_READY))
        return 1;
    return title_read(&t) && !t.image_visible && !t.menu_visible && !t.binary_visible && !t.language_visible;
}

/* ---- name entry ---- */

static void read_hits(uint32_t set, UiRect *out, int *count, int max)
{
    /* HitRectSet: 16 x {x0, y0, x1, y1, flags}, then s16 count
     * (TouchHitRectRuntime.c:8-18) */
    int n = (int16_t)ui_read16(set + 16 * 0x14);
    if (n < 0)
        n = 0;
    if (n > max)
        n = max;
    for (int i = 0; i < n; i++) {
        uint32_t r = set + 0x14 * (uint32_t)i;
        int x0 = (int)ui_read32(r), y0 = (int)ui_read32(r + 4), x1 = (int)ui_read32(r + 8), y1 = (int)ui_read32(r + 12);
        out[i] = (UiRect){x0, y0, x1 - x0, y1 - y0};
    }
    *count = n;
}

int name_loading(void)
{
    if (overlay() != 12)
        return 0;
    uint32_t base = ui_read32(NAME);
    /* NameEntry_HandleWindowMessage: message 0 sets state 0 (loading) and
     * leaves the seven children 0 until message 3 makes them
     * (ov012/NameEntryWindowRuntime.c:60-71, :84-93) */
    if (!ui_in_main_ram(base, 0x204) || (ui_read32(base) & ~1u) != 0x02136e48 || ui_read8(base + 0x84) != 0)
        return 0;
    int mode = ui_read8(base + 0x85);
    return mode <= 1 ? 1 + mode : 0;
}

int name_read(NameSnapshot *n)
{
    memset(n, 0, sizeof *n);
    if (overlay() != 12)
        return 0;
    uint32_t base = ui_read32(NAME);
    if (!ui_in_main_ram(base, 0x204) || (ui_read32(base) & ~1u) != 0x02136e48)
        return 0;
    uint32_t kb = ui_read32(base + 0x1e4), sel = ui_read32(base + 0x1ec);
    uint32_t act = ui_read32(base + 0x1f0), slots = ui_read32(base + 0x1f4);
    if (!ui_in_main_ram(kb, 0xb4) || !ui_in_main_ram(sel, 0x94) || !ui_in_main_ram(act, 0x98) ||
        !ui_in_main_ram(slots, 0xbc))
        return 0;
    if ((ui_read32(kb) & ~1u) != 0x02134924 || (ui_read32(sel) & ~1u) != 0x02135218 ||
        (ui_read32(act) & ~1u) != 0x02135828 || (ui_read32(slots) & ~1u) != 0x02135f6c)
        return 0;
    n->base = base;
    n->state = ui_read8(base + 0x84);
    n->mode = ui_read8(base + 0x85);
    n->layout = ui_read8(base + 0x86);
    n->variant = ui_read8(base + 0x87);
    n->focus = ui_read8(base + 0x88);
    uint32_t avail = ui_read32(base + 0x8c);
    n->can_delete = avail & 1;
    n->can_commit = (avail >> 1) & 1;
    n->rows = ui_read8(kb + 0x87);
    n->cols = ui_read8(kb + 0x88);
    n->focus_row = (int)ui_read32(kb + 0x8c);
    n->focus_col = (int)ui_read32(kb + 0x90);
    int grid_layout = ui_read8(kb + 0x85), grid_variant = ui_read8(kb + 0x86);
    if (grid_layout >= NAME_LAYOUTS || grid_variant >= 8 || n->rows < 1 || n->rows > NAME_ROWS_MAX ||
        n->cols < 1 || n->cols > NAME_COLS_MAX || n->mode > 1)
        return 0;
    n->message_base = ui_read16(NAME_BASES + 16 * (uint32_t)grid_layout + 2 * (uint32_t)grid_variant);
    if (n->message_base < 19000 || n->message_base >= 24000)
        return 0;
    n->kb_x0 = (int)ui_read32(kb + 0xa4);
    n->kb_y0 = (int)ui_read32(kb + 0xa8);
    n->kb_x1 = (int)ui_read32(kb + 0xac);
    n->kb_y1 = (int)ui_read32(kb + 0xb0);
    uint32_t list = ui_read32(kb + 0x9c);
    if (ui_in_main_ram(list, 0x98)) {
        n->cell_w = (int16_t)ui_read16(list + 0x94);
        n->cell_h = (int16_t)ui_read16(list + 0x96);
    }
    n->selector_selected = ui_read8(sel + 0x85);
    n->selector_focus = (int)ui_read32(sel + 0x88);
    n->action_focus = (int)ui_read32(act + 0x88);
    n->action_alternate = (int)(ui_read32(act + 0x8c) & 3);
    n->actions_blocked = ui_read32(act + 0x90) & 1;
    n->slot_count = ui_read8(slots + 0x85);
    n->cursor = ui_read8(slots + 0x87);
    n->slot_focus = (int)ui_read32(slots + 0x88);
    for (int i = 0; i < NAME_SLOTS; i++)
        n->slots[i] = ui_read8(slots + 0x90 + 2 * (uint32_t)i);
    read_hits(base + 0x98, n->hits, &n->hit_count, NAME_HITS);
    return 1;
}

/* ---- save / load ---- */

static int registered(uint32_t set)
{
    for (int i = 0; i < 8; i++)
        if (ui_read32(HIT_REGISTRY + 4 * (uint32_t)i) == set)
            return 1;
    return 0;
}

int save_read(SaveSnapshot *s)
{
    memset(s, 0, sizeof *s);
    if (ui_read16(CURRENT_SCENE) != 8 || overlay() != 9)
        return 0;
    uint32_t base = ui_read32(SAVE);
    if (!ui_in_main_ram(base, 0x264))
        return 0;
    uint32_t window = ui_read32(base + 4);
    if (!ui_in_main_ram(window, 0x80 + 0x144) || (ui_read32(window) & ~1u) != SAVE_HANDLER)
        return 0;
    s->base = base;
    s->mode = (int8_t)ui_read8(SAVE_MODE);
    if (s->mode < 0 || s->mode > 3)
        return 0;
    s->rows_enabled = ui_read32(base + 0x1c) == 1;
    s->selected = (int)ui_read32(base + 0x20);
    if (s->selected < 0 || s->selected > 1)
        s->selected = 0;
    s->busy = ui_read32(base + 0x2c) != 0;
    s->shown = visible(window);
    s->slot_select = registered(window + 0x80);
    int n = 0;
    read_hits(window + 0x80, s->hits, &n, 2);
    unsigned int limit = ui_read16(GLYPH_LIMIT);
    for (int i = 0; i < 2; i++) {
        uint32_t r = base + 0x1ec + 0x28 * (uint32_t)i;
        SaveSlot *slot = &s->slots[i];
        slot->present = ui_read32(r) != 0;
        slot->units = (int)ui_read32(r + 4);
        slot->quests = (int)ui_read32(r + 8);
        for (int k = 0; k < 20; k++) {
            unsigned char b = ui_read8(r + 0xc + (uint32_t)k);
            /* SaveMenu_UpdateSlotRow (SaveMenuRuntime.c:168-178) */
            slot->name[k] = b >= limit ? 2 : b;
        }
        slot->name[19] = 0;
        unsigned int h20 = ui_read16(r + 0x20);
        slot->difficulty = (int)(h20 & 0xff);
        slot->complete = (h20 >> 15) & 1;
        slot->level = ui_read8(r + 0x23);
        slot->hours = ui_read16(r + 0x24);
        slot->minutes = ui_read8(r + 0x26);
        slot->seconds = ui_read8(r + 0x27);
    }
    return 1;
}

/* ---- credits ---- */

int credits_read(CreditsSnapshot *c)
{
    memset(c, 0, sizeof *c);
    if (ui_read16(CURRENT_SCENE) != 10 || overlay() != 15)
        return 0;
    uint32_t w = ui_read32(SROLL + 0xc);
    if (!ui_in_main_ram(w, 0x94) || (ui_read32(w) & ~1u) != SROLL_HANDLER)
        return 0;
    c->alpha = (int8_t)ui_read8(w + 0x90);
    c->phase = (int8_t)ui_read8(w + 0x91);
    c->page = (int8_t)ui_read8(w + 0x92);
    c->last = (int8_t)ui_read8(w + 0x93);
    if (c->alpha < 0 || c->alpha > 31 || c->phase < 0 || c->phase > 7 || c->page < 0 || c->page > 60)
        return 0;
    /* StaffRoll_WindowProc (StaffRollWindowRuntime.c:166-205, :270-273): the
     * page on screen is sroll_%03d of the sequence index once it is 1 */
    snprintf(c->back, sizeof c->back, "sroll_back");
    snprintf(c->page_name, sizeof c->page_name, "sroll_%03d", c->page < 1 ? 1 : c->page);
    if (ui_read32(w + 0x7c) == 0)
        c->back[0] = 0;
    if (ui_read32(w + 0x80) == 0)
        c->alpha = 0;
    return 1;
}

/* ---- shared ---- */

static int count_windows(int foreign)
{
    int n = 0;
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (!ui_in_main_ram(list, 4))
        return 0;
    uint32_t w = ui_read32(list);
    for (int guard = 0; ui_in_main_ram(w, 0x1a8) && guard < 64; guard++, w = ui_read32(w + 4)) {
        uint32_t kind = ui_read32(w + 0xc);
        if (ui_read32(w + 0x1a4) == 5)
            continue;
        if (foreign ? kind > 2 : kind <= 2)
            n++;
    }
    return n;
}

int shell_foreign_windows(void) { return count_windows(1); }
int shell_text_windows(void) { return count_windows(0); }

void shell_trace_roots(const char *tag)
{
    static char last[512];
    if (!getenv("FFTA2_SHELL_TRACE"))
        return;
    char line[512];
    int at = snprintf(line, sizeof line, "%s:", tag);
    for (int i = 0; i < 0x1c && at < (int)sizeof line - 16; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * (uint32_t)i);
        if (visible(object))
            at += snprintf(line + at, sizeof line - (size_t)at, " %08x", ui_read32(object) & ~1u);
    }
    snprintf(line + at, sizeof line - (size_t)at, " | text %d foreign %d", shell_text_windows(), shell_foreign_windows());
    if (strcmp(line, last)) {
        strcpy(last, line);
        fprintf(stderr, "shell roots %s\n", line);
    }
}
