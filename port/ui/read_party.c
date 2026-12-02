#include "read_party.h"

#include <string.h>

#include "ram.h"
#include "read_item_info.h"

/* Every address and field: docs/native/views/party.md "RAM anchors",
 * include/party_menu.h, include/ui_list.h, include/unit.h. */
enum {
    ENTRY = 0x0212ee9c,        /* gPartyMenuEntryModeAndInitialUnitStorage: +0 entry mode */
    CTX_PTR = 0x02143ca0,      /* gPartyMenu (ov011) */
    ITEM_INFO = 0x02132634,    /* gItemInfoState: +4 item, +0x14 unit */
    CMP = 0x021326d4,          /* gItemInfoStatComparison */
    CMP_STATS = 0x021326d8,    /* gItemInfoComparisonStats s16[8] */
    DETAIL = 0x02132bc4,       /* gItemInfoDetailPanel: +0 detail view */
    HELP_WINDOW = 0x0211e0f4,  /* gHelpWindowObjectId (HelpWindowRuntime.c:30) */
    SAVE = 0x0212b0a0,         /* gMainSaveBlock: SaveMetadata at +0 */
    GIL = SAVE + 0x265c,
    OBJ_MANAGER = 0x021299e8,  /* gObjManager: +4 the window list */
    REGISTRY = 0x02130fc8,     /* gUiObjectRegistry, 0x1c roots */
    CURSOR = 0x0212f014,       /* gMapCursorCoreState: +6 / +8 tile x / y */

    /* PartyMenuContext */
    C_TASK = 0, C_ENTRIES = 8, C_SLOTS = 0x88, C_MENU = 0xcc, C_MESSAGE = 0xd0,
    C_VIEW = 0x5ec, C_REQUESTED = 0x5ee, C_COUNT = 0x608, C_SELECTED = 0x609, C_FLAGS = 0x620,
    /* PartyMenuListWindow */
    W_LIST = 0x7c, W_MESSAGE = 0x1f4, W_ARGS = 0x204, W_ROWS = 0x218, W_FLAGS = 0x21c,
    /* UiList */
    L_COLUMNS = 0x9e, L_ITEMS = 0xa0, L_CURSOR_COL = 0xa2, L_CURSOR_ROW = 0xa4, L_SCROLL_ROW = 0xa6, L_SCROLL_COL = 0xa8,
};

/* Root handlers the view accounts for (symbols.txt, ov011 symbols.txt). */
static const uint32_t party_roots[] = {
    0x020dd464, /* UiWindow_HandleSharedTextureHostMessage */
    0x020de3a4, /* UiWindow_HandleAlternatingTextRequestHostMessage */
    0x020ddc10, /* UiWindow_HandleUnitFaceTextMessage: the unit card */
    0x02132fc0, /* PartyMenu_HandleUnitEntryOverlayMessage: slot 15, the lineup's marks */
    0x021367e4, /* PartyMenu_HandleListMessage */
    0x021385e8, /* PartyMenu_HandlePreviewListMessage: slot 6, view 13's preview */
    0x02139d68, /* PartyMenu_HandleBankedListMessage */
    0x0213ae54, /* PartyMenu_HandleBankedPanelMessage */
    0x0213c79c, /* PartyMenu_HandleUnitTypeListMessage */
};

static int s8v(uint8_t v) { return (int)(signed char)v; }
static int s16v(uint16_t v) { return (int)(int16_t)v; }

/* Visible roots are all known handlers, and the CTX slot windows among them
 * are in ALLOWED (a mask of slots) and include REQUIRED (a slot, or -1). */
static int roots_ok(uint32_t ctx, unsigned int allowed, int required)
{
    if (!ui_roots_only(party_roots, sizeof party_roots / sizeof *party_roots, 0))
        return 0;
    int found = required < 0;
    for (int i = 0; i < 0x1c; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * i);
        if (!ui_in_main_ram(object, 0x7c) || !(ui_read32(object + 0x78) & 4))
            continue;
        for (int slot = 0; slot < 16; slot++)
            if (object == ui_read32(ctx + C_SLOTS + 4 * slot)) {
                if (!(allowed & 1u << slot))
                    return 0;
                if (slot == required)
                    found = 1;
            }
    }
    return found;
}

/* An Obj window with ID is open (status not closed). */
static int window_open(int id)
{
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (id < 0 || !ui_in_main_ram(list, 4))
        return 0;
    uint32_t w = ui_read32(list);
    for (int guard = 0; ui_in_main_ram(w, 0x1a8) && guard < 64; guard++, w = ui_read32(w + 4))
        if ((int)ui_read32(w + 8) == id && ui_read32(w + 0xc) <= 2 && ui_read32(w + 0x1a4) != 5)
            return 1;
    return 0;
}

/* Every open Obj text window (kinds 0-2, status not closed) is one the view
 * draws: the help window, the unit menu, or MESSAGE. */
static int windows_ok(int help, int menu, int message)
{
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (!ui_in_main_ram(list, 4))
        return 1;
    uint32_t w = ui_read32(list);
    for (int guard = 0; ui_in_main_ram(w, 0x1a8) && guard < 64; guard++, w = ui_read32(w + 4)) {
        uint32_t kind = ui_read32(w + 0xc);
        if (kind > 2 || ui_read32(w + 0x1a4) == 5)
            continue;
        int id = (int)ui_read32(w + 8);
        if (id < 0 || (id != help && id != menu && id != message))
            return 0;
    }
    return 1;
}

static void read_unit(PartyUnit *u, uint32_t unit)
{
    memset(u, 0, sizeof *u);
    u->address = unit;
    u->name_message = -1;
    if (!ui_in_main_ram(unit, 0x11c))
        return;
    u->job = ui_read8(unit + 0x06);
    u->race = ui_read8(unit + 0x07);
    u->number = ui_read8(unit + 0x09);
    u->flags = ui_read16(unit + 0x0a);
    u->dispatched = (u->flags & 0x200) != 0;
    u->sets[0] = ui_read8(unit + 0x0e);
    u->sets[1] = ui_read8(unit + 0x0f);
    u->label_message = ui_read16(unit + 0x10);
    u->help_message = ui_read16(unit + 0x12);
    /* property 9 (Unit_GetProperty.c:21); ids 1 and 0x32e8 are the name
     * entry texts (Msg_GetString, MsgGroupEventMessageRuntime.c:409-426;
     * Text_ResolveSubstitution.c:22-26) */
    int name = ui_read16(unit + 0x0c) & 0x7fff;
    if (name == 1 || name == 0x32e8) {
        uint32_t text = SAVE + (name == 1 ? 0x2c : 0x18);
        int n = 0;
        while (n < PARTY_NAME && ui_read8(text + n))
            n++;
        for (int i = 0; i < n; i++)
            u->name[i] = ui_read8(text + i);
        u->name_length = n;
    } else {
        u->name_message = name;
    }
    if (u->flags & 0x40)       /* a compact record: no fields past +0x14 (Unit_GetProperty.c:14-18) */
        return;
    u->level = ui_read8(unit + 0x1a);
    u->exp = ui_read8(unit + 0x1b);
    u->hp = ui_read16(unit + 0x34);
    u->hp_max = ui_read16(unit + 0x36);
    u->mp = ui_read16(unit + 0x38);
    u->mp_max = ui_read16(unit + 0x3a);
    for (int i = 0; i < PARTY_SLOTS; i++)
        u->equipment[i] = ui_read16(unit + 0x44 + 2 * i);
    u->r_ability = ui_read16(unit + 0x4e);
    u->p_ability = ui_read16(unit + 0x50);
    /* Unit_GetFaceTextureId: data property 0x50 for the enemy side, else 0x4f */
    u->face = (int)Unit_GetDataProperty(unit, (u->flags & 1) ? 0x50 : 0x4f);
}

/* Unit_CalculateEquipmentStats(out, unit, 0) without its out buffer (a
 * game-RAM write): the same early returns, then the same eight
 * Unit_CalculateDerivedProperty calls, each guarded against an item whose
 * record is not loaded (Unit_CalculateDerivedProperty.c:56-59 does not
 * check). */
static int read_stats(const PartyUnit *u, int out[STAT_COUNT])
{
    static const int kinds[STAT_COUNT] = {0x21, 0x22, 0x23, 0x24, 0x5d, 0x5e, 0x75, 0x11};
    memset(out, 0, sizeof(int) * STAT_COUNT);
    if (!u->address || u->job == 0 || (u->flags & 0x20) || (u->flags & 0x40))
        return 1;
    for (int i = 0; i < PARTY_SLOTS; i++)
        if (u->equipment[i] && !ItemData_GetRecord(u->equipment[i]))
            return 0;
    for (int i = 0; i < STAT_COUNT; i++)
        out[i] = (int)(uint16_t)Unit_CalculateDerivedProperty(u->address, 0, kinds[i]);
    return 1;
}

static void read_item_bonus(int item, int out[STAT_COUNT])
{
    memset(out, 0, sizeof(int) * STAT_COUNT);
    uint32_t record = item ? ItemData_GetRecord(item) : 0;
    if (!ui_in_main_ram(record, 0x28))
        return;
    /* ItemDataRecord (include/item_data.h; read_shop.c) */
    out[STAT_ATTACK] = ui_read8(record + 0x13);
    out[STAT_DEFENSE] = ui_read8(record + 0x14);
    out[STAT_MAGICK] = ui_read8(record + 0x15);
    out[STAT_RESISTANCE] = ui_read8(record + 0x16);
    out[STAT_SPEED] = s8v(ui_read8(record + 0x17));
    out[STAT_EVASION] = s8v(ui_read8(record + 0x18));
    out[STAT_MOVE] = s8v(ui_read8(record + 0x19));
    out[STAT_JUMP] = s8v(ui_read8(record + 0x1a));
}

/* The list window's UiList: count, selection (ui_list.h). */
static int read_list(PartySnapshot *s, uint32_t window)
{
    uint32_t list = ui_read32(window + W_LIST);
    if (!ui_in_main_ram(list, 0xcc))
        return 0;
    int columns = s16v(ui_read16(list + L_COLUMNS));
    if (columns < 1)
        columns = 1;
    s->list_columns = columns;
    s->list_count = s16v(ui_read16(list + L_ITEMS));
    s->list_selected = columns * (s16v(ui_read16(list + L_SCROLL_ROW)) + s16v(ui_read16(list + L_CURSOR_ROW))) +
                       s16v(ui_read16(list + L_SCROLL_COL)) + s16v(ui_read16(list + L_CURSOR_COL));
    s->list_first = columns * s16v(ui_read16(list + L_SCROLL_ROW)) + s16v(ui_read16(list + L_SCROLL_COL));
    return s->list_count >= 0;
}

static int read_slots(PartySnapshot *s, uint32_t window)
{
    uint32_t rows = ui_read32(window + W_ROWS);
    if (!read_list(s, window) || s->list_count > 6 || !ui_in_main_ram(rows, 6 * 0x94))
        return 0;
    /* rows 0-4 (PartyMenu_BuildEquipmentSlotRows.c; party.md Equip: slot list) */
    for (int i = 0; i < s->list_count; i++) {
        s->slots[i].item = ui_read16(rows + i * 0x94 + 0x8c);
        s->slots[i].dimmed = ui_read32(rows + i * 0x94 + 0x90) & 1;
    }
    uint32_t entry = ui_read32(ui_read32(CTX_PTR) + 0x6c);
    int changed = ui_in_main_ram(entry, 0x70) ? ui_read16(entry + 0x66) : 0;
    for (int i = 0; i < PARTY_SLOTS && i < s->list_count; i++)
        s->slots[i].changed = (changed >> i) & 1;
    /* row 5: Optimize (view 3) / Original Equipment (view 20) */
    s->slot_last_message = s->list_count > 5 ? (s->view == 20 ? 9158 : 9173) : 0;
    return 1;
}

static int read_candidates(PartySnapshot *s, uint32_t window)
{
    uint32_t state = ui_read32(window + W_ROWS);
    if (!ui_in_main_ram(state, 8 + PARTY_BANKS * 0x998))
        return 0;
    /* PartyMenuBankedItemBuildBank (PartyMenu_BuildBankedItemRows.c:4-27) */
    int bank = s8v(ui_read8(state));
    if (bank < 0 || bank >= PARTY_BANKS || ui_read8(state + 3) != 0)
        return 0;
    s->bank = bank;
    s->equip_slot = ui_read8(state + 2);
    for (int b = 0; b < PARTY_BANKS; b++)
        s->bank_present[b] = s16v(ui_read16(state + 8 + b * 0x998 + 0x990)) > 0;
    uint32_t base = state + 8 + bank * 0x998;
    int count = s16v(ui_read16(base + 0x990));
    if (count < 0 || count > PARTY_LIST_ROWS)
        return 0;
    /* the selection is the list's (UiList cursor and scroll; the bank keeps
     * +0x994 / +0x996 for when it is switched back to) */
    if (!read_list(s, window) || s->list_count != count)
        return 0;
    for (int i = 0; i < count; i++) {
        int row = ui_read8(base + 0x900 + i);
        if (row >= PARTY_LIST_ROWS)
            return 0;
        uint32_t r = base + row * 0x10;
        uint32_t entry = ui_read32(r);
        PartyCandidate *c = &s->candidates[i];
        c->allowed = ui_read32(r + 0xc) & 1;
        if (ui_in_main_ram(entry, 4)) {
            /* SaveInventoryEntry (save_data.h:103-107) */
            c->item = ui_read16(entry);
            c->equipped = s8v(ui_read8(entry + 2));
            c->owned = s8v(ui_read8(entry + 3));
        }
    }
    return 1;
}

static int read_jobs(PartySnapshot *s, uint32_t window)
{
    uint32_t rows = ui_read32(window + W_ROWS);
    if (!read_list(s, window) || s->list_count > PARTY_JOB_ROWS || !ui_in_main_ram(rows, s->list_count * 0x10))
        return 0;
    /* PartyMenuUnitTypeRowAccess (PartyMenu_BuildUnitTypeRows.c:5-24) */
    for (int i = 0; i < s->list_count; i++) {
        uint32_t r = rows + i * 0x10;
        uint32_t bits = ui_read32(r + 0xc);
        PartyJobRow *j = &s->jobs[i];
        j->type = ui_read16(r + 4);
        j->help = ui_read16(r + 6);
        for (int k = 0; k < 3; k++)
            j->delta[k] = s8v(ui_read8(r + 8 + k));
        j->percent = bits & 0xff;
        j->mastered = (bits >> 8) & 1;
        j->selectable = (bits >> 9) & 1;
        j->current = (bits >> 10) & 1;
        j->bar = (bits >> 11) & 1;
        j->hidden = (bits >> 14) & 1;
    }
    return 1;
}

static int read_categories(PartySnapshot *s, uint32_t window)
{
    uint32_t rows = ui_read32(window + W_ROWS);
    if (!read_list(s, window) || s->list_count > 5 || !ui_in_main_ram(rows, 5 * 0x94))
        return 0;
    /* PartyMenuAbilityCategoryEntryAccess (PartyMenu_BuildAbilityCategoryRows.c:4-11) */
    for (int i = 0; i < s->list_count; i++) {
        uint32_t r = rows + i * 0x94;
        s->categories[i].id = ui_read16(r + 0x8c);
        s->categories[i].category = ui_read16(r + 0x8e);
        s->categories[i].disabled = ui_read32(r + 0x90) & 1;
        s->categories[i].fixed = (ui_read32(r + 0x90) >> 1) & 1;
    }
    return 1;
}

/* The preview window (slot 6) of view 13: PartyMenu_RefreshItemLearningPreview
 * (PartyMenu_RefreshItemLearningPreview.c) builds its rows in the window's
 * storage (+0x218): ItemAbility_BuildLearningRows' rows at +0x6d4 (12 each:
 * +0 ability, +3 no job, +5 job label, +6 max AP), the shown rows at +0x6ac
 * (12 each: +8 bits 0-7 max AP, 8-15 percent, 16 learned, 18 progress
 * shown). The item is window +0x208. */
static int read_preview(PartySnapshot *s, uint32_t window)
{
    uint32_t rows = ui_read32(window + W_ROWS);
    if (!read_list(s, window) || s->list_count > 3 || !ui_in_main_ram(rows, 0x6f4))
        return 0;
    s->info_item = (int)ui_read32(window + 0x208);
    ItemPreview *p = &s->abilities;
    p->count = s->list_count;
    p->selected = s->list_selected;
    for (int i = 0; i < p->count; i++) {
        uint32_t raw = rows + 0x6d4 + (uint32_t)i * 12, shown = rows + 0x6ac + (uint32_t)i * 12;
        ItemPreviewRow *r = &p->rows[i];
        uint32_t bits = ui_read32(shown + 8);
        r->ability = ui_read16(raw);
        r->ap = ui_read8(raw + 6) * 10;
        r->shows_job = ui_read8(raw + 3) == 0;
        r->job_type = 0;
        if (r->shows_job) {
            uint32_t types = JobLabel_GetUnitTypes(ui_read8(raw + 5));
            if (ui_in_main_ram(types, 4))
                r->job_type = ui_read8(types);
        }
        r->shows_progress = (bits >> 18) & 1;
        r->percent = (bits >> 8) & 0xff;
        r->learned = (bits >> 16) & 1;
    }
    return 1;
}

int party_read(PartySnapshot *s)
{
    memset(s, 0, sizeof *s);
    s->help_window = s->menu_window = s->message_window = -1;
    uint32_t ctx = ui_read32(CTX_PTR);
    if (!ui_in_main_ram(ctx, 0x624))
        return 0;
    uint32_t task = ui_read32(ctx + C_TASK);
    if (!ui_in_main_ram(task, 12))
        return 0;
    s->mode = ui_read8(ENTRY);
    /* the clan menu's Party (modes 0 and 4); recruiting, dismissing for
     * room, the battle unit menu and the Fitting Room are not designed */
    if (s->mode != 0 && s->mode != 4)
        return 0;
    s->task_state = (int)ui_read32(task + 8);
    s->view = ui_read16(ctx + C_VIEW);
    s->flags = (int)ui_read32(ctx + C_FLAGS);
    s->count = s8v(ui_read8(ctx + C_COUNT));
    s->selected = s8v(ui_read8(ctx + C_SELECTED));
    if (s->count <= 0 || s->count > PARTY_UNITS || s->selected < 0 || s->selected >= s->count)
        return 0;
    for (int i = 0; i < s->count; i++) {
        uint32_t entry = ui_read32(ctx + C_ENTRIES + 4 * i);
        if (!ui_in_main_ram(entry, 0x70))
            return 0;
        read_unit(&s->units[i], ui_read32(entry));
        if (!s->units[i].address)
            return 0;
    }
    s->gil = (long)ui_read32(GIL);
    s->help_window = (int)ui_read32(HELP_WINDOW);
    if (s->help_window < 0)
        s->help_window = -1;

    /* the state and the windows it owns */
    uint32_t window = 0;
    unsigned int slots = 1u << 15;
    int primary = -1;
    if (s->task_state == 53) {
        s->sub = PARTY_ROSTER;
        /* the map cursor can leave the units for an empty tile (D-pad):
         * the card hides and A does nothing (ProcessTask.c:500-510) */
        uint32_t entry = ui_read32(ctx + C_ENTRIES + 4 * s->selected);
        s->cursor_on_unit = ui_read16(CURSOR + 6) == ui_read8(entry + 0x6e) && ui_read16(CURSOR + 8) == ui_read8(entry + 0x6f);
    } else if (s->task_state == 11) {
        s->sub = PARTY_COMMANDS;
        s->menu_window = (int)ui_read32(ctx + C_MENU);
        if (!window_open(s->menu_window))
            return 0;
    } else if (s->task_state >= 24 && s->task_state <= 26) {
        /* PartyMenu_CreateMessageWindow's window: entry notices and
         * tutorials (TS 25/26, ProcessTask.c:182-199, :254-260) and the
         * action confirmations (TS 24, OpenActionMessageWindow.c:41-111),
         * over the roster or the unit menu */
        s->sub = PARTY_NOTICE;
        /* CTX +0xcc keeps the unit menu's id after it closes */
        s->menu_window = (int)ui_read32(ctx + C_MENU);
        if (!window_open(s->menu_window))
            s->menu_window = -1;
        s->message_window = (int)ui_read32(ctx + C_MESSAGE);
        if (s->message_window < 0)
            return 0;
        s->list_message = 1;
    } else if (s->task_state == 16 && (s->flags & 2) && s->view == ui_read16(ctx + C_REQUESTED)) {
        switch (s->view) {
        case 2: case 3: s->sub = PARTY_SLOTS_VIEW; primary = 0; break;
        case 14: s->sub = PARTY_CANDIDATES; primary = 7; slots |= 1u << 8 | 1u << 9; break;
        case 6: s->sub = PARTY_JOBS; primary = 5; break;
        case 4: case 5: s->sub = PARTY_ABILITY_SLOTS; primary = 1; break;
        case 13: s->sub = PARTY_PREVIEW; primary = 6; break;
        default: return 0;
        }
        slots |= 1u << primary;
        window = ui_read32(ctx + C_SLOTS + 4 * primary);
        if (!ui_in_main_ram(window, 0x220))
            return 0;
    } else {
        return 0;
    }
    if (!roots_ok(ctx, slots, primary))
        return 0;
    if (window) {
        uint32_t flags = ui_read32(window + W_FLAGS);
        if (flags & 0xc000) {
            s->list_message = 1;
            s->message_window = (int)ui_read32(window + W_MESSAGE);
        }
    }
    if (!windows_ok(s->help_window, s->menu_window, s->message_window))
        return 0;

    /* Item Info's permission page (L, from the candidates or the preview)
     * clears the sheet's unit and shows detail view 0 (permissions fixture,
     * physical frames 7300 and 8000); the page replaces the sheet */
    s->permissions = item_info_permission_page();
    if (s->permissions) {
        if (s->sub != PARTY_CANDIDATES && s->sub != PARTY_PREVIEW)
            return 0;
        s->info_item = item_info_item();
        s->nequippers = item_info_read_jobs(s->info_item, s->equippers, ITEM_JOBS_MAX);
        return s->sub == PARTY_PREVIEW ? read_preview(s, window) : read_candidates(s, window);
    }
    /* the sheet follows the selected unit (ItemInfo_SetUnit) */
    const PartyUnit *unit = &s->units[s->selected];
    if (ui_read32(ITEM_INFO + 0x14) != unit->address)
        return 0;
    /* detail views 1 equipment, 2 item comparison, 4 an ability set (set
     * abilities); 3 (item stats) and 0 (mid-transition, or the permission
     * page) are not designed */
    s->detail_view = (int)ui_read32(DETAIL);
    if (s->detail_view != 1 && s->detail_view != 2 && !(s->detail_view == 4 && s->sub == PARTY_ABILITY_SLOTS))
        return 0;
    s->sheet_item = ui_read16(ITEM_INFO + 4);
    s->comparison = (int)ui_read32(CMP);
    if (s->comparison < 0 || s->comparison > 3)
        return 0;
    for (int i = 0; i < STAT_COUNT; i++)
        s->compare[i] = s16v(ui_read16(CMP_STATS + 2 * i));
    s->stats_valid = read_stats(unit, s->stats);
    if (s->comparison == 2)
        read_item_bonus(s->sheet_item, s->item_bonus);

    switch (s->sub) {
    case PARTY_SLOTS_VIEW: return read_slots(s, window);
    case PARTY_CANDIDATES: return read_candidates(s, window);
    case PARTY_JOBS: return read_jobs(s, window);
    case PARTY_ABILITY_SLOTS: return read_categories(s, window);
    case PARTY_PREVIEW: return read_preview(s, window);
    default: return 1;
    }
}
