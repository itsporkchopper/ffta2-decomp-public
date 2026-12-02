#include "read_shop.h"

#include <string.h>

#include "ram.h"
#include "read_item_info.h"

/* Every address and field: docs/native/views/shop.md "RAM anchors". */
enum {
    CTRL = 0x02132410,       /* gItemMenuControlStateStorage */
    GIL = 0x0212d6fc,        /* gMainSaveBlock + 0x265c */
    QTY_HANDLER = 0x0210899c, /* ItemMenu_HandleQuantitySelectorEvent */
    OBJ_MANAGER = 0x021299e8, /* gObjManager */
};

extern int ItemMenu_GetBuyPrice(unsigned int item);
extern unsigned int ItemMenu_GetSellPrice(unsigned int item);
extern int Inventory_GetOwnedCount(unsigned int item);
extern int Inventory_GetEquippedCount(unsigned int item);
extern unsigned int ItemMenu_CheckPurchase(unsigned int item, unsigned int price, unsigned int owned);
extern unsigned int ItemMenu_CheckSale(unsigned int item, unsigned int equipped, unsigned int owned);
/* the ability preview: shop.md section 1 "Ability preview (R)" and
 * ItemMenuAbilityPreviewRuntime.c (APR). ov008 symbols: valid because the
 * view runs only for UI_SUB_SHOP, which needs overlay 8 (scene.c:74-75). */
enum {
    PREVIEW_CONTEXT = 0x02139d10,  /* gItemMenuAbilityPreviewContext (ov008) */
    CTX_TASK = 0xc, CTX_PANEL = 0x10,
    PANEL_LIST = 0x7c, PANEL_STORAGE = 0x80, PANEL_LIFECYCLE = 0x1d2,
    STORE_ROWS = 0x6d4, ROW_SIZE = 12, /* APR:396-399: +0 ability, +3 no-job flag, +5 job label, +6 max AP */
    UL_COLUMNS = 0x9e, UL_ITEMS = 0xa0, UL_CURSOR_COL = 0xa2, UL_CURSOR_ROW = 0xa4, UL_SCROLL_ROW = 0xa6, UL_SCROLL_COL = 0xa8,
};

static int s16v(unsigned int v) { return (short)v; }

/* APR:108-135, :568-594; ItemMenu_IsAbilityPreviewBusy (APR:164-180):
 * lifecycle message 3 or 5 is the preview up and settled. */
static void read_preview(ShopSnapshot *s)
{
    s->preview = 0;
    uint32_t ctx = ui_read32(PREVIEW_CONTEXT);
    if (!ui_in_main_ram(ctx, 0x18) || !ui_read32(ctx + CTX_TASK))
        return;
    uint32_t panel = ui_read32(ctx + CTX_PANEL);
    if (!ui_in_main_ram(panel, 0x1dc))
        return;
    int life = ui_read16(panel + PANEL_LIFECYCLE);
    uint32_t store = ui_read32(panel + PANEL_STORAGE), list = ui_read32(panel + PANEL_LIST);
    if ((life != 3 && life != 5) || !ui_in_main_ram(store, 0x6f4) || !ui_in_main_ram(list, 0xcc))
        return;
    int count = s16v(ui_read16(list + UL_ITEMS));
    if (count < 0 || count > 3)
        return;
    int columns = s16v(ui_read16(list + UL_COLUMNS));
    if (columns < 1)
        columns = 1;
    s->preview = 1;
    s->preview_abilities.count = count;
    s->preview_abilities.selected = columns * (s16v(ui_read16(list + UL_SCROLL_ROW)) + s16v(ui_read16(list + UL_CURSOR_ROW))) +
                          s16v(ui_read16(list + UL_SCROLL_COL)) + s16v(ui_read16(list + UL_CURSOR_COL));
    for (int i = 0; i < count; i++) {
        uint32_t row = store + STORE_ROWS + (uint32_t)i * ROW_SIZE;
        s->preview_abilities.rows[i].ability = ui_read16(row);
        s->preview_abilities.rows[i].ap = ui_read8(row + 6) * 10;
        s->preview_abilities.rows[i].shows_job = ui_read8(row + 3) == 0;
        s->preview_abilities.rows[i].job_type = 0;
        if (s->preview_abilities.rows[i].shows_job) {
            uint32_t types = JobLabel_GetUnitTypes(ui_read8(row + 5));
            if (ui_in_main_ram(types, 4))
                s->preview_abilities.rows[i].job_type = ui_read8(types);
        }
    }
}

/* The open Obj windows (include/obj_window.h kinds 0-2; the shop keeps a
 * tile-text window, kind 3, under its list): 2 when a list window is open
 * (a choice the list view does not own), 1 for a message or framed window
 * (an error or notice, drawn as a modal), 0 for none. */
int shop_open_windows(void)
{
    int found = 0;
    uint32_t list = ui_read32(OBJ_MANAGER + 4);
    if (!ui_in_main_ram(list, 4))
        return 0;
    uint32_t w = ui_read32(list);
    for (int guard = 0; ui_in_main_ram(w, 0x1a8) && guard < 64; guard++, w = ui_read32(w + 4)) {
        uint32_t kind = ui_read32(w + 0xc);
        if (kind <= 2 && ui_read32(w + 0x1a4) != 5)
            found = kind == 2 ? 2 : found ? found : 1;
    }
    return found;
}

static int max_quantity(const ShopSnapshot *s, const ShopRow *row)
{
    /* ItemMenu_RunItemList.c:640-661 */
    if (s->selling)
        return row->held - row->equipped;
    if (row->limited)
        return 1;
    int n = 0;
    while (n < 99 && n + 1 + row->held <= 99 && (long)(n + 1) * row->price <= s->gil)
        n++;
    return n;
}

/* Sell Loot (shop.md "Sell Loot", ov008/Shop_RunSellItemList.c = SRS):
 * gShop+4, a 0x1d4 heap block that is set only while it runs. */
enum {
    GSHOP = 0x02139b40,               /* gShop (ov008) */
    SELL_MODE = 0, SELL_IDS = 4, SELL_COUNT = 0x19c, SELL_SELECTED = 0x19d, SELL_CATEGORY = 0x19e,
    SELL_QUANTITY = 0x19f, SELL_EMPTY = 0x1b0,
    LOOT_CATEGORIES = 8,
};
extern int ItemMenu_CanSellItem(unsigned int item);         /* reads only: ItemMenu_CanSellItem.c */
extern uint32_t SystemData_GetExtendedItemRecord(int item); /* reads only: SystemData_GetExtendedItemRecord.c */

static int read_loot(ShopSnapshot *s)
{
    uint32_t sell = ui_read32(GSHOP + 4);
    if (!ui_in_main_ram(sell, 0x1d4))
        return 0;
    int windows = shop_open_windows();
    if (windows == 2)
        return 0;
    s->modal = windows == 1;
    static const uint32_t drawn[] = {
        0x02135ca8, /* Shop_HandleSellCategoryPanelMessage (ov008) */
        0x02136318, /* Shop_HandleSellItemHelpMessage (ov008) */
        0x0213671c, /* Shop_HandleSellItemListMessage (ov008) */
        0x021071ac, /* ItemMenu_HandleCategoryPanelEvent */
        0x021078a0, /* ItemMenu_HandleHelpPanelEvent */
        0x02108378, /* ItemMenu_HandleItemListMessageHost */
        0x0210899c, /* ItemMenu_HandleQuantitySelectorEvent */
    };
    if (!ui_roots_only(drawn, sizeof drawn / sizeof *drawn, 0x0213671c))
        return 0;
    s->loot = 1;
    s->selling = 1;
    s->loot_mode = (int)ui_read32(sell + SELL_MODE);
    s->count = ui_read8(sell + SELL_COUNT);
    s->selected = ui_read8(sell + SELL_SELECTED);
    if (s->selected == 0xff)
        s->selected = 0;
    s->category = ui_read8(sell + SELL_CATEGORY);
    if (s->category >= LOOT_CATEGORIES || s->count > 0xcc)
        return 0;
    for (int i = 0; i < LOOT_CATEGORIES; i++)
        s->category_hidden[i] = ui_read8(sell + SELL_EMPTY + (uint32_t)i);
    s->gil = (long)ui_read32(GIL);
    if (s->count > SHOP_ROWS_MAX)
        s->count = SHOP_ROWS_MAX;
    for (int i = 0; i < s->count; i++) {
        ShopRow *row = &s->rows[i];
        row->item = ui_read16(sell + SELL_IDS + 2 * (uint32_t)i);
        row->held = Inventory_GetOwnedCount(row->item) & 0xff;
        row->price = (int)ItemMenu_GetSellPrice(row->item);
        row->dimmed = ItemMenu_CanSellItem(row->item) == 0;
        uint32_t ext = SystemData_GetExtendedItemRecord(row->item);
        int rank = ui_in_main_ram(ext, 8) ? ui_read8(ext + 5) : 0;
        row->rank_marks = rank >= 3 && rank <= 5 ? rank - 2 : 0; /* Shop_DrawSellItemRow.c:85-110 */
    }
    s->sub = SHOP_LIST;
    /* the editor: the same QTY object as Buy/Sell (shop.md "Sell Loot") */
    uint32_t qty = ui_read32(CTRL + 0x18);
    if (s->loot_mode != 0 && ui_in_main_ram(qty, 0x1c4) && ui_read32(qty) == QTY_HANDLER) {
        s->sub = SHOP_QUANTITY;
        s->quantity = (signed char)ui_read8(qty + 0x1c1);
        if (s->selected < s->count)
            s->quantity_max = s->rows[s->selected].held; /* SRS:280-324 */
    }
    return 1;
}

int shop_read(ShopSnapshot *s)
{
    memset(s, 0, sizeof *s);
    uint32_t list = ui_read32(CTRL + 8);
    if (!list)
        return read_loot(s);
    if (!ui_in_main_ram(list, 0xa30))
        return 0;
    s->selling = (int)ui_read32(list + 4);
    int state = (int)ui_read32(list);
    if (s->selling > 1 || (state != 1 && state != 2 && state != 3 && state != 4))
        return 0;
    int windows = shop_open_windows();
    if (windows == 2)
        return 0;
    s->modal = windows == 1;
    /* only the roots this view draws (registry dump in docs/native/views/shop.md) */
    static const uint32_t drawn[] = {
        0x021071ac, /* ItemMenu_HandleCategoryPanelEvent */
        0x02107e68, /* ItemMenu_HandleItemListEvent */
        0x021078a0, /* ItemMenu_HandleHelpPanelEvent */
        0x02108378, /* ItemMenu_HandleItemListMessageHost */
        0x0210899c, /* ItemMenu_HandleQuantitySelectorEvent */
        0x02139680, /* ItemMenu_HandleAbilityPreviewMessage (ov008) */
        /* the preview's button labels (text panels 0x48, 0x49: APR:419-420,
         * root registry at physical frame 4900 of the shop-details fixture);
         * the hint bar takes their place, so they count only with the
         * preview up */
        0x020def9c, /* UiTextPanel_HandleGroupMessage */
        0x020deb14, /* UiTextPanel_HandleMessage */
    };
    read_preview(s);
    int ndrawn = sizeof drawn / sizeof *drawn - (s->preview ? 0 : 2);
    /* the list panels are hidden under the preview (shop.md section 1) */
    if (!ui_roots_only(drawn, ndrawn, s->preview ? 0x02139680 : 0x02107e68))
        return 0;
    s->count = ui_read8(list + 0xa08);
    s->selected = ui_read8(list + 0xa09);
    s->category = (int)ui_read32(list + 0xa10);
    for (int i = 0; i < SHOP_CATEGORIES; i++)
        s->category_hidden[i] = ui_read8(list + 0xa24 + i);
    s->gil = (long)ui_read32(GIL);
    if (s->count > SHOP_ROWS_MAX)
        s->count = SHOP_ROWS_MAX;
    for (int i = 0; i < s->count; i++) {
        ShopRow *row = &s->rows[i];
        row->item = ui_read16(list + 8 + 2 * i);
        row->held = Inventory_GetOwnedCount(row->item) & 0xff;
        row->equipped = Inventory_GetEquippedCount(row->item) & 0xff;
        if (s->selling) {
            row->price = (int)ItemMenu_GetSellPrice(row->item);
            row->dimmed = ItemMenu_CheckSale(row->item, row->equipped, row->held) != 0;
        } else {
            row->price = ItemMenu_GetBuyPrice(row->item);
            row->dimmed = ItemMenu_CheckPurchase(row->item, row->price, row->held) != 0;
        }
        uint32_t record = ItemData_GetRecord(row->item);
        row->limited = ui_in_main_ram(record, 0x28) && (ui_read8(record + 0x24) & 0x20);
    }
    s->sub = SHOP_LIST;
    if (s->selected < s->count) {
        const ShopRow *row = &s->rows[s->selected];
        uint32_t record = ItemData_GetRecord(row->item);
        if (ui_in_main_ram(record, 0x28)) {
            static const unsigned char offsets[8] = {0x19, 0x1a, 0x18, 0x17, 0x13, 0x14, 0x15, 0x16};
            s->type = ui_read16(record);
            s->element = ui_read8(record + 4);
            s->two_handed = ui_read8(record + 0x24) & 1;
            for (int i = 0; i < 8; i++)
                s->stat[i] = ui_read8(record + offsets[i]);
            for (int i = 0; i < 3; i++)
                s->abilities[i] = ui_read16(record + 0x1e + 2 * i);
        }
    }
    uint32_t qty = ui_read32(CTRL + 0x18);
    if (state != 1 && ui_in_main_ram(qty, 0x1c4) && ui_read32(qty) == QTY_HANDLER) {
        s->sub = SHOP_QUANTITY;
        s->quantity = (signed char)ui_read8(qty + 0x1c1);
        if (s->selected < s->count)
            s->quantity_max = max_quantity(s, &s->rows[s->selected]);
    }
    /* the unit-type permission page (shop.md section 1), coloured for Item
     * Info's item (+4) */
    s->permissions = item_info_permission_page();
    s->njobs = s->permissions ? item_info_read_jobs(item_info_item(), s->jobs, ITEM_JOBS_MAX) : 0;
    return 1;
}
