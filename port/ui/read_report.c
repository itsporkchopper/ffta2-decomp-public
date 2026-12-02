#include "read_report.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"

/* docs/native/views/clan-travel.md "Quest-result grid";
 * include/menu_widget_grid.h:119-171 (GRID, 0x734 bytes):
 * +0x7c kind (10), +0x80 bit 0 ready, +0x88 cells {u16 quest, u8 neighbour
 * mask, u8 flags} x 400, +0x704 selected cell, +0x706 / +0x708 scroll,
 * +0x710 the item list (ITEM: +0x84 quest, +0x86 rows, +0x88 rows of
 * {u16 message, u16 item, u8, u8}; MenuWidget_PopulateItemIconTextList.c:68-79),
 * +0x728 the Help window. */
enum {
    CURRENT_SCENE = 0x02126160, SCENE_SUBMODE = 0x0212615c,
    CLAN = 0x02132400, CLAN_MODEL = 0x02132408,
    SYSTEM_TABLES = 0x02131458, QUEST_TABLE = 11, QUEST_SIZE = 100, QUESTS = 512,
    GRID_SIZE = 0x734,
};

/* the grid's roots (registry walk of the clan-menu fixture's Quest Report,
 * frames 5250 and 5350): the flow, its hidden choice host, the grid and
 * its children, and the Help window's message request */
static const uint32_t report_roots[] = {
    0x0210624c, /* MenuWidget_HandleGridContentFlowMessage */
    0x02104da0, /* MenuWidget_HandleValueChoiceHostMessage */
    0x0214116c, /* MenuWidget_HandleEntryGridMessage */
    0x02140258, /* MenuWidget_HandleListHostMessage */
    0x0213fdc8, /* MenuWidget_HandleMaskedIconListMessage */
    0x0213f09c, /* MenuWidget_HandleTextPanelHostMessage */
    0x0213ee54, /* MenuWidget_HandleScrollIndicatorMessage */
    0x0213e9b8, /* MenuWidget_HandleOscillatingCellOverlayMessage */
    0x0213ecf0, /* MenuWidget_HandleCellOverlayMessage */
    0x0213f578, /* MenuWidget_HandleItemIconTextListMessage */
    0x020e2588, /* UiWindow_HandleMessageRequest (the Help window) */
};

int report_variant(int code)
{
    /* gMenuWidgetEntryDisplayVariantGridNibbleCodes {8, 4, 5, 3, 9} */
    static const int codes[5] = {8, 4, 5, 3, 9};
    for (int i = 0; i < 5; i++)
        if (codes[i] == code)
            return i + 1;
    return 0;
}

int report_read(ReportSnapshot *s)
{
    memset(s, 0, sizeof *s);
    if (ui_read16(CURRENT_SCENE) != 2 || ui_read16(SCENE_SUBMODE) != 6)
        return 0;
    uint32_t ctrl = ui_read32(CLAN), model = ui_read32(CLAN_MODEL);
    if (!ui_in_main_ram(ctrl, 0xa8) || !ui_in_main_ram(model, 0x10))
        return 0;
    /* the report: model +0 row 1, +1 flow kind 3 (CLF:468;
     * MenuWidgetGridContentFlowSelectors.c:11) */
    if (ui_read8(model) != 1 || ui_read8(model + 1) != 3)
        return 0;
    s->state = ui_read8(ctrl + 0x7c);
    if (s->state < 12 || s->state > 17)
        return 0;
    uint32_t grid = ui_read32(ctrl + 0xa0);
    if (!ui_in_main_ram(grid, GRID_SIZE) || ui_read8(grid + 0x7c) != 10)
        return 0;
    /* while the grid is being made (not ready) its roots are not up yet
     * and the DS still shows the clan menu's wallpaper (clan-report
     * fixture, frame 5205): a frame with the grid's place empty */
    s->ready = ui_read8(grid + 0x80) & 1;
    if (!ui_roots_only(report_roots, sizeof report_roots / sizeof *report_roots, s->ready ? report_roots[2] : 0))
        return 0;
    for (int i = 0; i < REPORT_CELLS; i++) {
        uint32_t cell = grid + 0x88 + 4 * (uint32_t)i;
        s->quest[i] = ui_read16(cell);
        s->mask[i] = ui_read8(cell + 2);
        s->flags[i] = ui_read8(cell + 3);
    }
    s->selected = ui_read16(grid + 0x704);
    if (s->selected >= REPORT_CELLS)
        s->selected = 0;
    s->scroll_x = (short)ui_read16(grid + 0x706);
    s->scroll_y = (short)ui_read16(grid + 0x708);
    s->help_open = ui_read32(grid + 0x728) != 0;
    int quest = s->quest[s->selected];
    uint32_t table = ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE);
    if (quest < QUESTS && !ui_read32(SYSTEM_TABLES + 8 * QUEST_TABLE + 4) && ui_in_main_ram(table, QUEST_SIZE * QUESTS))
        s->rank = ui_read8(table + QUEST_SIZE * (uint32_t)quest + 2);
    s->strip_quest = REPORT_EMPTY;
    uint32_t item = ui_read32(grid + 0x710);
    if (ui_in_main_ram(item, 0x88 + 6 * REPORT_REWARDS)) {
        s->strip_quest = ui_read16(item + 0x84);
        s->reward_count = ui_read8(item + 0x86);
        if (s->reward_count > REPORT_REWARDS)
            s->reward_count = REPORT_REWARDS;
        for (int i = 0; i < s->reward_count; i++) {
            s->reward_message[i] = ui_read16(item + 0x88 + 6 * (uint32_t)i);
            s->reward_item[i] = ui_read16(item + 0x8a + 6 * (uint32_t)i);
        }
    }
    return 1;
}
