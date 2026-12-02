#include "read_bazaar.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"

/* docs/native/views/remaining.md section 1 "RAM anchors"; ov008 symbols
 * are valid only while ov008 is loaded (the scene classifier's bazaar
 * test checks overlay 8 before this runs). */
enum {
    SHOP = 0x02139b40,             /* gShop: +0 R (heap 0x18c0) */
    PREVIEW = 0x02139b60,          /* gShopRecipePreviewSelection */
    ITEM_INFO = 0x02132634,        /* gItemInfoState */
    REGISTRY = 0x02130fc8, ROOTS = 0x1c,
    SYSTEM_TABLES = 0x02131458, EXTENDED_ITEM = 18,
    R_SIZE = 0x18c0,
    SELECTOR = 0x0210c2d0,         /* ItemSelect_HandleWindowEvent */
    RECEIPT_HELP = 0x021078a0,     /* ItemMenu_HandleHelpPanelEvent */
};

/* Every root the bazaar shows (registry dumps of the bazaar fixture). */
static const uint32_t bazaar_roots[] = {
    0x02133c58, /* recipe-group list */
    0x02133794, /* group help */
    0x021348f0, /* remove-button host */
    SELECTOR,
    0x0210b2c0, /* selector category panel */
    0x0210ba24, /* selector list panel */
    0x0210beac, /* selector help panel */
    RECEIPT_HELP,
    0x02108378, /* ItemMenu_HandleItemListMessageHost (Item Info button) */
};

static uint32_t visible_root(uint32_t handler)
{
    for (int i = 0; i < ROOTS; i++) {
        uint32_t o = ui_read32(REGISTRY + 4 * i);
        if (ui_in_main_ram(o, 0x7c) && (ui_read32(o + 0x78) & 4) && (ui_read32(o) & ~1u) == handler)
            return o;
    }
    return 0;
}

/* Shop_DrawRecipeGroupRow (ShopRecipeGroupMenus.c:370-425): each grade
 * starts at 1; a recipe that exists but lacks loot makes it 2, one whose
 * loot is all owned 3, one already listed (state 3) turns an untouched 1
 * into 0. The state picks the indicator element. */
static void grades(uint32_t group, int out[BAZAAR_GRADES])
{
    for (int g = 0; g < BAZAAR_GRADES; g++)
        out[g] = 1;
    uint32_t record = ui_read32(group + 4);
    if (!ui_in_main_ram(record, 0x2c))
        return;
    for (int i = 0; i < 10; i++) {
        int state = (int)ui_read32(group + 8 + 4 * i);
        int g = ui_read8(record + 6 + 4 * i) - 1;    /* Shop_GetRecipeSlotIndicatorGroup */
        if (state == 0 || g < 0 || g >= BAZAAR_GRADES)
            continue;
        if (state == 1 && out[g] <= 1)
            out[g] = 2;
        else if (state == 2)
            out[g] = 3;
        else if (state == 3 && out[g] == 1)
            out[g] = 0;
    }
}

/* Owned count of loot ITEM (R+4: inventory entry pointers of loot
 * 0x1af + i, +3 owned, s8). */
static int owned(uint32_t r, int item)
{
    if (item < 0x1af || item >= 0x1af + 0xcc)
        return 0;
    uint32_t entry = ui_read32(r + 4 + 4 * (uint32_t)(item - 0x1af));
    return ui_in_main_ram(entry, 4) ? (signed char)ui_read8(entry + 3) : 0;
}

/* Rank marks of a selector row (ItemSelect_DrawItemListRow.c:22-27, :71-77):
 * extended item record +5, rank 2 or less none, then 1-3. */
static int rank_marks(int item)
{
    uint32_t table = ui_read32(SYSTEM_TABLES + 8 * EXTENDED_ITEM);
    if (!ui_in_main_ram(table, 8 * 204))
        return 0;
    int i = item < 431 ? 431 : item > 634 ? 634 : item;
    int rank = ui_read8(table + 8 * (uint32_t)(i - 431) + 5);
    int row = rank >= 2 ? rank - 2 : 0;
    return row > 3 ? 3 : row;
}

static void read_selector(BazaarSnapshot *s, uint32_t r, uint32_t sel)
{
    s->input_off = ui_read8(sel + 0x80) >> 5 & 1;
    s->category_count = ui_read16(sel + 0x374);
    if (s->category_count > BAZAAR_CATEGORIES)
        s->category_count = BAZAAR_CATEGORIES;
    s->category = ui_read16(sel + 0x376);
    for (int c = 0; c < s->category_count; c++)
        s->category_code[c] = ui_read8(sel + 0x378 + 0x10 * (uint32_t)c);
    if (s->category >= s->category_count)
        return;
    /* ItemSelectCategoryList: +2 count, +6 selected, +8 ids, +0xc flags */
    uint32_t list = sel + 0x378 + 0x10 * (uint32_t)s->category;
    int n = ui_read16(list + 2);
    uint32_t ids = ui_read32(list + 8), flags = ui_read32(list + 0xc);
    if (n > BAZAAR_LOOT_MAX)
        n = BAZAAR_LOOT_MAX;
    if (!ui_in_main_ram(ids, 2 * (unsigned)n) || !ui_in_main_ram(flags, (unsigned)n))
        return;
    s->loot_count = n;
    s->loot_selected = ui_read16(list + 6);
    for (int i = 0; i < n; i++) {
        BazaarLoot *l = &s->loot[i];
        l->item = ui_read16(ids + 2 * (uint32_t)i);
        int f = ui_read8(flags + (uint32_t)i);
        l->dimmed = f & 1;
        l->chosen = f >> 1 & 1;
        l->owned = owned(r, l->item);
        l->rank_marks = rank_marks(l->item);
    }
}

int bazaar_read(BazaarSnapshot *s)
{
    memset(s, 0, sizeof *s);
    uint32_t r = ui_read32(SHOP);
    if (!ui_in_main_ram(r, R_SIZE))
        return 0;
    if (!ui_roots_only(bazaar_roots, sizeof bazaar_roots / sizeof *bazaar_roots, 0))
        return 0;
    int state = (int)ui_read32(r);
    if (state != 0 && state != 1)
        return 0;
    s->count = ui_read8(r + 0x1714);
    if (s->count > BAZAAR_GROUPS_MAX)
        s->count = BAZAAR_GROUPS_MAX;
    s->selected = ui_read8(r + 0x1715);
    int last = ui_read16(r + 0x18bc);
    for (int i = 0; i < s->count; i++) {
        uint32_t g = r + 0x334 + 0x30 * (uint32_t)i;
        BazaarGroup *out = &s->groups[i];
        out->group = ui_read16(g);
        out->dimmed = out->group == last;
        grades(g, out->grade);
    }
    s->may_leave = ui_read8(r + 0x18b2);
    s->slot_count = ui_read8(PREVIEW + 0x11);
    if (s->slot_count > BAZAAR_SLOTS)
        s->slot_count = BAZAAR_SLOTS;
    s->slot = (signed char)ui_read8(PREVIEW + 0x12);
    for (int i = 0; i < BAZAAR_SLOTS; i++) {
        s->slot_label[i] = ui_read16(PREVIEW + 0x34 + 2 * i);
        s->chosen[i] = ui_read16(PREVIEW + 2 * i);
        s->slot_mask[i] = ui_read8(PREVIEW + 0xd + i);
    }
    s->matched_item = ui_read16(PREVIEW + 8);
    s->matched_grade = s->matched_item ? ui_read8(PREVIEW + 0x13) : 0;
    s->result_message = ui_read16(PREVIEW + 0x40);
    uint32_t sel = visible_root(SELECTOR);
    if (sel && state == 1) {
        s->sub = BAZAAR_PICK;
        read_selector(s, r, sel);
    } else if (visible_root(RECEIPT_HELP) && ui_read16(r + 0x18ba) != 0) {
        s->sub = BAZAAR_RECEIPT;
        s->receipt_item = (int)ui_read32(ITEM_INFO + 4);
        s->receipt_page = ui_read32(ITEM_INFO + 0x28) == 1;
    } else {
        s->sub = state == 1 ? BAZAAR_PICK : BAZAAR_LIST;
    }
    return 1;
}
