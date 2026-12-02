#include "read_pub.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"
#include "read_clan.h"

/* docs/native/views/clan-travel.md "RAM anchors" (Clan) and
 * include/menu_widget_flow.h, include/entry_data.h, include/entry_state.h. */
enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c,
    PUB_WIN = 0x02131b7c,          /* gMenuWidgetTimedEntryFlowState: WIN, then DATA */
    PUB_DATA = 0x02131b80,
    SYSTEM_TABLES = 0x02131458,    /* gSystemDataTables {value, pending} x 0x2e */
    QUEST_TABLE = 11, QUEST_SIZE = 100, QUESTS = 512,
    SAVE = 0x0212b0a0,
};

/* The pub list's roots (registry dumps of the quest-journal library
 * fixtures, list state 9), and the lines the pub puts over it (the
 * clan-trial tutorial, state 0x14: the receipt fixture's pub). */
static const uint32_t pub_roots[] = {
    0x020f8434, /* MenuWidget_HandleTimedEntryFlowMessage */
    0x021383fc, /* MenuWidget_HandleListSelectionMessage */
    0x02136af8, /* MenuWidget_HandleTextChoiceMessage */
    0x02136e9c, /* MenuWidget_HandleIndexedTextPanelMessage */
    0x021378ac, /* MenuWidget_HandleListMessage */
    0x0213d3dc, /* MenuWidget_HandleMessageRequestHostMessage */
    0x020e2588, /* UiWindow_HandleMessageRequest */
};
/* the clan menu's lists: its flow instead of the pub's */
static const uint32_t clan_list_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x021383fc, 0x02136af8, 0x02136e9c, 0x021378ac, 0x0213d3dc, 0x020e2588,
    /* the menu's own choice host and request, still up on the list's first
     * frames (the camoa fixture, physical frame 8155: CTRL+0x7c 7) */
    0x02104da0, /* MenuWidget_HandleValueChoiceHostMessage */
    0x020e21d8, /* UiWindow_HandleChoiceRequest */
};
enum { LIST_SELECTION = 0x021383fc, CLAN = 0x02132400 };

static int flag(int f) { return (ui_read8(SAVE + 0x2694 + (uint32_t)f / 8) >> (f & 7)) & 1; }

/* Flow states (TEF:220-319): 9 list, 10 list closing, 11-13 detail. */
static const uint32_t talk_roots[] = {
    0x020f8434, /* MenuWidget_HandleTimedEntryFlowMessage */
    0x020f68b4, /* MenuWidget_HandleTimedMessageHostMessage */
    0x020e2ae4, /* UiWindow_HandleLoadedMessageRequest */
    0x020f6d58, /* MenuWidget_HandlePackedChoiceHostMessage (the pub menu) */
    0x020e21d8, /* UiWindow_HandleChoiceRequest */
    0x020e2588, /* UiWindow_HandleMessageRequest */
    0x0213d3dc, /* MenuWidget_HandleMessageRequestHostMessage (the clan-trial
                 * tutorial's lines, state 0x14, TEF:225-238) */
};
/* the detail pages (registry dumps of the quest movie's pub, states
 * 11-13; the hit region is up for a trial, the receipt fixture's pub) */
static const uint32_t sheet_roots[] = {
    0x020f8434, /* MenuWidget_HandleTimedEntryFlowMessage */
    0x0213cc28, /* MenuWidget_HandleCompositeMenuMessage */
    0x0213921c, /* MenuWidget_HandleContentPanelMessage */
    0x0213be30, /* MenuWidget_HandleNumberRowMessage */
    0x0213b45c, /* MenuWidget_HandleContentListsMessage */
    0x020e2588, /* UiWindow_HandleMessageRequest (the accept question) */
    0x0213c0d4, /* MenuWidget_HandleHitRegionMessage (L / R) */
};
static const uint32_t clan_sheet_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x0213cc28, 0x0213921c, 0x0213be30, 0x0213b45c, 0x020e2588, 0x0213c0d4,
    /* a Quest Report quest's sheet: the grid stays up under it, its icons
     * hidden (CLF:309-325; MenuWidget_HandleEntryGridMessage.c:182-183;
     * clan-report fixture, frame 5720) */
    0x0214116c, 0x02140258, 0x0213fdc8, 0x0213f09c, 0x0213ee54, 0x0213e9b8, 0x0213ecf0, 0x0213f578,
};

static int in_pub(void)
{
    return ui_read16(CURRENT_SCENE) == 2 && ui_read16(SCENE_SUBMODE) == 4;
}

unsigned int pub_fee(int quest, int apply)
{
    uint32_t table = ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE);
    if (quest < 0 || quest >= QUESTS || ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE + 4) ||
        !ui_in_main_ram(table, QUEST_SIZE * QUESTS))
        return 0;
    uint32_t def = table + QUEST_SIZE * (uint32_t)quest;
    unsigned int type = ui_read8(def), fee = ui_read8(def + 0x13) * (type == 4 ? 10u : 100u);
    if (fee > 9999)
        fee = 9999;
    if (type == 4 || fee == 0 || !apply)
        return fee;
    float m = 1.0f;
    uint32_t adjust = ui_read32(SYSTEM_TABLES + 8 * 12);   /* table 12, 20-byte records */
    if (!ui_read32(SYSTEM_TABLES + 8 * 12 + 4) && ui_in_main_ram(adjust, 20 * 128)) {
        unsigned int id = ui_read8(SAVE + 0x2668);
        unsigned int discount = ui_read8(adjust + 20 * (id > 127 ? 127 : id) + 9);
        if (discount)
            m = (float)(100 - discount) / 100.0f;
    }
    if (clan_area_holder(ui_read8(SAVE + 0x2794 + 0x16)) == 0x20)
        m *= 0.5f;
    if (m != 1.0f) {
        fee = (unsigned int)((float)fee * m);
        if (fee == 0)
            fee = 1;
    }
    return fee;
}

PubMode pub_mode(void)
{
    if (!in_pub())
        return PUB_NONE;
    uint32_t win = ui_read32(PUB_WIN);
    if (!win)
        /* an event in the room before or after the flow: its windows only */
        return ui_roots_only(NULL, 0, 0) ? PUB_TALK : PUB_NONE;
    if (!ui_in_main_ram(win, 0xe4))
        return PUB_NONE;
    int state = ui_read8(win + 0x7c);
    if (state == 9 || state == 10)
        return PUB_LIST;
    /* the list host made (state 8, its first frame, the receipt fixture's
     * pub at 5112 and 5476) or a line over the list (TEF:225-238,
     * messageResumeMode 2) */
    if ((state == 8 || state == 19 || state == 20) && ui_in_main_ram(ui_read32(win + 0xd0), 0xbc) &&
        ui_roots_only(pub_roots, sizeof pub_roots / sizeof *pub_roots, LIST_SELECTION))
        return PUB_LIST;
    if (state >= 11 && state <= 13) {
        if (ui_in_main_ram(ui_read32(win + 0xd4), 0x104) &&
            ui_roots_only(sheet_roots, sizeof sheet_roots / sizeof *sheet_roots, sheet_roots[1]))
            return PUB_SHEET;
        /* state 11 with the composite made but not shown yet, 13 with it
         * hidden while it closes: only the flow's root up (the receipt
         * fixture's pub, 5012, 5111, 5612) */
        if (ui_roots_only(sheet_roots, sizeof sheet_roots / sizeof *sheet_roots, 0))
            return PUB_HOLD;
        return PUB_NONE;
    }
    return ui_roots_only(talk_roots, sizeof talk_roots / sizeof *talk_roots, 0) ? PUB_TALK : PUB_NONE;
}

/* Up to the first line end (control codes 0, 1, 8) of the text at TEXT. */
static int read_line(uint32_t text, unsigned char *out, int capacity)
{
    if (!ui_in_main_ram(text, (unsigned int)capacity))
        return 0;
    int n = 0;
    while (n < capacity - 2) {
        unsigned int b = ui_read8(text + (uint32_t)n);
        if (b == 0)
            break;
        if ((b & 0xc0) == 0xc0) {
            unsigned int code = b & 0x1f;
            if (code == 0 || code == 1 || code == 8)
                break;
            out[n] = (unsigned char)b;
            out[n + 1] = ui_read8(text + (uint32_t)n + 1);
            n += 2;
            continue;
        }
        out[n++] = (unsigned char)b;
    }
    return n;
}

int pub_tab_message(int type)
{
    /* gMenuWidgetThresholdFailureResultCodes.textChoiceMessageIds */
    static const unsigned short ids[10] = {17055, 17006, 17007, 17008, 17009, 17010, 17004, 17056, 17006, 17006};
    return type >= 0 && type < 10 ? ids[type] : 0;
}

int pub_sort_message(int view)
{
    /* gMenuWidgetOptionalTextSuffixMessageIds; view 0 has no suffix */
    static const unsigned short ids[7] = {0, 17013, 17017, 17016, 17015, 17014, 17018};
    return view >= 0 && view < 7 ? ids[view] : 0;
}


/* gMenuWidgetListPresetVisibleRowCountBase (ov007/MenuWidgetListPresets.c:8-15):
 * the sort views per preset (MenuWidget_GetListPresetView) */
static const unsigned char preset_views[6][4] = {
    {2, 1, 6, 0}, {1, 5, 4, 3}, {1, 4, 3, 0}, {0, 0, 0, 0}, {2, 1, 6, 0}, {2, 1, 6, 0},
};

/* gMenuWidgetImageStyleMappings {category, rect, palette}
 * (ov007/MenuWidgetVisibilityPresets.c:26-36), applied to a notice row's
 * element 0x16 by MenuWidget_ApplyImageStyle */
static const unsigned char image_styles[9][3] = {
    {1, 0x33, 5}, {2, 0x34, 4}, {3, 0x35, 5}, {4, 0x36, 4}, {5, 0x37, 6},
    {6, 0x38, 6}, {7, 0x39, 4}, {8, 0x3a, 7}, {9, 0x3b, 4},
};

int pub_fee_header_rect(int type)
{
    /* listImagePresets[type][3] (element 0x0e): 12, 0x46, or 0xff hidden */
    static const unsigned char rect[10] = {0xff, 12, 12, 12, 0xff, 0xff, 0x46, 0xff, 12, 12};
    return type >= 0 && type < 10 && rect[type] != 0xff ? rect[type] : -1;
}

int pub_has_columns(int type)
{
    /* listImagePresets[type][1..2]: 0xfe shown, 0xff hidden */
    return type >= 1 && type <= 9 && type != 7;
}

/* A list selection host (MenuWidgetListSelectionHost, menu_widget_kinds.h:
 * +0x84 preset, +0x85 view, +0x86 view count, +0xa8 workspace) and its
 * workspace's selected record. */
static int read_list(uint32_t host, PubSnapshot *s)
{
    if (!ui_in_main_ram(host, 0xbc) || (ui_read32(host) & ~1u) != LIST_SELECTION)
        return 0;
    s->preset = ui_read8(host + 0x84);
    if (s->preset > 5)
        return 0;
    int view = ui_read8(host + 0x85), views = ui_read8(host + 0x86);
    s->sort_view = views && view < 4 ? preset_views[s->preset][view] : 0;
    uint32_t ws = ui_read32(host + 0xa8);
    if (!ui_in_main_ram(ws, 0x404 + 0xc * PUB_TABS))
        return 0;
    s->tab_count = ui_read8(ws);
    s->tab = ui_read8(ws + 1);
    if (s->tab_count < 1 || s->tab_count > PUB_TABS || s->tab >= s->tab_count)
        return 0;
    for (int i = 0; i < s->tab_count; i++)
        s->tab_type[i] = ui_read8(ws + 0x404 + 0xc * (uint32_t)i);
    uint32_t rec = ws + 0x404 + 0xc * (uint32_t)s->tab;
    s->count = ui_read16(rec + 2);
    s->first = ui_read16(rec + 4);
    s->selected = ui_read16(rec + 6);
    uint32_t ids = ui_read32(rec + 8);
    if (s->count > PUB_ROWS)
        s->count = PUB_ROWS;
    /* presets 1-3 hold u16 quest ids, 0, 4 and 5 u8 rumor / notice ids
     * (ov007/MenuWidget_CopyListSelectionSnapshot.c:23-32) */
    int wide = s->preset >= 1 && s->preset <= 3, type = s->tab_type[s->tab];
    if (s->count && !ui_in_main_ram(ids, (wide ? 2u : 1u) * (unsigned int)s->count))
        return 0;
    uint32_t table = ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE);
    int quests = !ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE + 4) && ui_in_main_ram(table, QUEST_SIZE * QUESTS);
    if (wide && !quests)
        return 0;
    /* table 14: message-image records, 16 bytes (include/entry_data.h:105-126) */
    uint32_t images = ui_read32(SYSTEM_TABLES + 8 * 14);
    int have_images = !ui_read32(SYSTEM_TABLES + 8 * 14 + 4) && ui_in_main_ram(images, 16 * 128);
    for (int i = 0; i < s->count; i++) {
        PubRow *row = &s->rows[i];
        row->image_rect = row->image_palette = -1;
        if (!wide) {
            int id = ui_read8(ids + (uint32_t)i);
            row->quest = id;
            if (type == 7) {
                /* ov007/MenuWidget_DrawIndexedMessageImageRow.c:15-25 */
                row->message = 10000 + id;
                row->unread = id < 0x80 && !flag(0x204 + id);
                int category = have_images ? ui_read8(images + 16 * (uint32_t)(id > 127 ? 127 : id) + 4) : -1;
                for (int k = 0; k < 9; k++)
                    if (image_styles[k][0] == category)
                        row->image_rect = image_styles[k][1], row->image_palette = image_styles[k][2];
            } else
                row->message = 8000 + id;   /* ov007/MenuWidget_DrawIndexedMessageRow.c:12 */
            continue;
        }
        int q = ui_read16(ids + 2 * (uint32_t)i);
        if (q >= QUESTS)
            return 0;
        uint32_t def = table + QUEST_SIZE * (uint32_t)q, saved = SAVE + 0x2a90 + 4 * (uint32_t)q;
        row->quest = q;
        row->message = 6000 + q;
        row->rank = ui_read8(def + 2);
        /* ov007/MenuWidget_DrawEntryValueListItem.c:36-56 */
        row->days = (ui_read8(saved) & 15) == 2 ? ui_read8(def + 0x10) : ui_read8(saved + 1);
        row->is_new = flag(0x2e0 + q);
    }
    s->calendar = ui_read8(SAVE + 0x40);
    s->gil = (long)ui_read32(SAVE + 0x265c);
    s->cp = ui_read16(SAVE + 0x2660);
    return 1;
}

int pub_read(PubSnapshot *s)
{
    memset(s, 0, sizeof *s);
    if (pub_mode() != PUB_LIST)
        return 0;
    uint32_t win = ui_read32(PUB_WIN), data = ui_read32(PUB_DATA);
    if (!ui_in_main_ram(data, 0x67c) || !ui_roots_only(pub_roots, sizeof pub_roots / sizeof *pub_roots, pub_roots[0]))
        return 0;
    s->choice = ui_read8(data);
    return read_list(ui_read32(win + 0xd0), s);
}

/* The clan menu's flow (CLF; menu_widget_flow.h): CTRL +0x7c state,
 * +0x98 selection host, +0x9c composite; MODEL +0 row code. */
static uint32_t clan_ctrl(int *state)
{
    if (ui_read16(CURRENT_SCENE) != 2 || ui_read16(SCENE_SUBMODE) != 6)
        return 0;
    uint32_t ctrl = ui_read32(CLAN);
    if (!ui_in_main_ram(ctrl, 0xa8) || !ui_in_main_ram(ui_read32(CLAN + 8), 0x10))
        return 0;
    *state = ui_read8(ctrl + 0x7c);
    return ctrl;
}

int clan_list_read(PubSnapshot *s)
{
    memset(s, 0, sizeof *s);
    int state = 0;
    uint32_t ctrl = clan_ctrl(&state);
    if (!ctrl || state < 6 || state > 8)
        return 0;
    if (!ui_roots_only(clan_list_roots, sizeof clan_list_roots / sizeof *clan_list_roots, LIST_SELECTION))
        return 0;
    s->clan = 1;
    s->choice = ui_read8(ui_read32(CLAN + 8));
    return read_list(ui_read32(ctrl + 0x98), s);
}

/* The detail pages of composite COMP (MenuWidgetCompositeMenu,
 * menu_widget_kinds.h:763-819). */
static int read_sheet(uint32_t comp, PubSheet *s)
{
    if (!ui_in_main_ram(comp, 0x104))
        return 0;
    s->kind = ui_read8(comp + 0x84);
    s->quest = ui_read16(comp + 0x86);
    s->page = ui_read8(comp + 0x88);
    s->page_count = ui_read8(comp + 0x89);
    /* the content lists (composite +0xec) */
    uint32_t lists = ui_read32(comp + 0xec);
    if (!ui_in_main_ram(lists, 0x408))
        return 0;
    int segments = ui_read8(lists + 0x1d6);
    for (int i = 0; i < segments && s->segment_count < PUB_SEGMENTS; i++) {
        PubText *t = &s->segments[s->segment_count];
        t->length = read_line(ui_read32(lists + 0x1e0 + 4 * (uint32_t)i), t->bytes, PUB_TEXT);
        s->segment_count++;
    }
    /* the briefing's string list (+0x3e4, a UiList: +0xa6 first row shown)
     * and the rows the DS shows (+0x3f4; MenuWidget_SetupStringList.c:11-17) */
    uint32_t list = ui_read32(lists + 0x3e4);
    s->scroll = ui_in_main_ram(list, 0xcc) ? (short)ui_read16(list + 0xa6) : 0;
    s->visible = ui_read8(lists + 0x3f4);
    if (s->scroll < 0 || s->scroll >= s->segment_count)
        s->scroll = 0;
    if (s->kind == 0 || s->kind == 7) {
        /* rumors and notices: one page, the title as their list row's
         * (8000 / 10000 + id) */
        s->title = (s->kind == 7 ? 10000 : 8000) + s->quest;
        return 1;
    }
    uint32_t table = ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE);
    if (s->quest >= QUESTS || ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE + 4) || !ui_in_main_ram(table, QUEST_SIZE * QUESTS))
        return 0;
    uint32_t def = table + QUEST_SIZE * (uint32_t)s->quest, saved = SAVE + 0x2a90 + 4 * (uint32_t)s->quest;
    s->rank = ui_read8(def + 2);
    s->days = (ui_read8(saved) & 15) == 2 ? ui_read8(def + 0x10) : ui_read8(saved + 1);
    s->is_new = flag(0x2e0 + s->quest);
    s->cp = ui_read8(def) == 4;
    for (int i = 0; i < 4; i++)
        s->talents[i] = ui_read8(def + 0x1c + (uint32_t)i);
    s->dispatch = ui_read8(def) == 2 && ui_read8(def + 0x2a);
    /* the rewards: {u16 message, u8 kind, u8 value} rows (MenuWidget_SetupIconTextList.c:39-52) */
    s->reward_count = ui_read8(lists + 0x308);
    if (s->reward_count > 5)
        s->reward_count = 5;
    for (int i = 0; i < s->reward_count; i++) {
        uint32_t r = lists + 0x2f4 + 4 * (uint32_t)i;
        s->reward_message[i] = ui_read16(r);
        s->reward_kind[i] = ui_read8(r + 2);
        s->reward_value[i] = ui_read8(r + 3);
    }
    s->reward_gil = ui_read16(def + 0x4c);
    /* the dispatch previews (MenuWidget_DrawUnitPreviewListRow.c:38-138) */
    s->preview_count = ui_read8(lists + 0x309);
    if (s->preview_count > 4)
        s->preview_count = 4;
    for (int i = 0; i < s->preview_count; i++) {
        uint32_t e = lists + 0x314 + 0x20 * (uint32_t)i;
        s->preview_area[i] = 4000 + ui_read8(e + 2);
        s->preview_slots[i] = ui_read8(e + 3);
        s->preview_units[i] = ui_read8(e + 4);
    }
    /* every visible text element of the content lists (UiElementStorage
     * at +0x24: elements +4, count +8; element +0 descriptor: +0 id,
     * +8/+0xa x, y; +8 bit 22 visible; text +0x20) */
    uint32_t elements = ui_read32(lists + 0x24 + 4), count = ui_read32(lists + 0x24 + 8);
    if (count > 200 || !ui_in_main_ram(elements, 4 * count))
        return 1;
    for (uint32_t i = 0; i < count && s->text_count < PUB_TEXTS; i++) {
        uint32_t e = ui_read32(elements + 4 * i);
        if (!ui_in_main_ram(e, 0x28))
            continue;
        uint32_t d = ui_read32(e);
        if (!ui_in_main_ram(d, 0x10) || ui_read8(d + 5) != 3 || !(ui_read32(e + 8) & (1u << 22)))
            continue;
        PubText *t = &s->texts[s->text_count];
        t->length = read_line(ui_read32(e + 0x20), t->bytes, PUB_TEXT);
        if (!t->length)
            continue;
        t->id = ui_read16(d);
        t->x = (short)ui_read16(d + 8);
        t->y = (short)ui_read16(d + 10);
        s->text_count++;
    }
    return 1;
}

int pub_sheet_read(PubSheet *s)
{
    memset(s, 0, sizeof *s);
    s->row = -1;
    if (pub_mode() != PUB_SHEET)
        return 0;
    return read_sheet(ui_read32(ui_read32(PUB_WIN) + 0xd4), s);
}

int clan_sheet_read(PubSheet *s)
{
    memset(s, 0, sizeof *s);
    int state = 0;
    uint32_t ctrl = clan_ctrl(&state);
    /* 9-10 / 18-19 open, 11 / 20 closing (CLF:308-340) */
    if (!ctrl || !((state >= 9 && state <= 11) || (state >= 18 && state <= 20)))
        return 0;
    if (!ui_roots_only(clan_sheet_roots, sizeof clan_sheet_roots / sizeof *clan_sheet_roots, clan_sheet_roots[1]))
        return 0;
    if (!read_sheet(ui_read32(ctrl + 0x9c), s))
        return 0;
    s->row = ui_read8(ui_read32(CLAN + 8));
    return 1;
}

int clan_hold(void)
{
    if (ui_read16(CURRENT_SCENE) != 2 || ui_read16(SCENE_SUBMODE) != 6)
        return 0;
    uint32_t ctrl = ui_read32(CLAN);
    /* the menu not made yet (entering) or freed (leaving): nothing up
     * (the camoa fixture, physical frames 7760-7835) */
    if (!ctrl)
        return ui_roots_only(NULL, 0, 0);
    if (!ui_in_main_ram(ctrl, 0xa8))
        return 0;
    /* the flow made but nothing shown yet (7836-7839 state 1), its choice
     * host closing (8153, 8923 state 5), or a list or a sheet being made
     * or closed with only the flow's and the lists' and sheets' own roots
     * up (8312 state 9, 8611 / 9161 / 9411 state 8) */
    int state = ui_read8(ctrl + 0x7c);
    if (!((state >= 1 && state <= 11) || (state >= 18 && state <= 20)))
        return 0;
    static const uint32_t allowed[] = {
        0x0210624c, 0x021383fc, 0x02136af8, 0x02136e9c, 0x021378ac, 0x0213d3dc, 0x020e2588, 0x02104da0,
        0x020e21d8, 0x0213cc28, 0x0213921c, 0x0213be30, 0x0213b45c, 0x0213c0d4,
    };
    return ui_roots_only(allowed, sizeof allowed / sizeof *allowed, 0);
}

int pub_choice(void)
{
    /* DATA outlives the flow (the quest movie's pub at 50200: WIN 0, DATA
     * still set): only while WIN is up */
    uint32_t data = ui_read32(PUB_DATA);
    return in_pub() && ui_in_main_ram(ui_read32(PUB_WIN), 0xe4) && ui_in_main_ram(data, 0x67c) ? ui_read8(data) : -1;
}
