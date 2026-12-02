/* The game's own hand-written assembly (not the SDK's): two list builders
 * that sort with MATH_QSort through a work buffer from the heap, translated
 * load for load and store for store from src/main/ItemMenu_SortItemIds.s
 * and src/ov008/Shop_BuildRecipeGroupList.s. Game memory is read and
 * written through references; the game functions they call are declared
 * with the native signatures the rewrite gives their definitions, and
 * function references and globals are the DS addresses in
 * config/usa/arm9/symbols.txt and overlays/ov008/symbols.txt. Both return
 * void: the asm's r0 is the result of a final call that is void natively. */
#include "hal.h"
#include "hal_arm.h"

extern u32 MATH_QSort(khdays_ref base, u32 n, u32 width, khdays_ref cmp, khdays_ref work);
extern u32 MI_CpuFill8(khdays_ref dst, u32 v, u32 n);
extern khdays_ref Mem_AllocSigned(s32 heapId, s32 signedSize);
extern void Mem_FreeThunk(khdays_ref p);

/* the asm's work-buffer size for n elements: 8 * (floor(log2 n) + 1), or 4
 * when 31 - clz(n) <= 0 (n < 2) */
static s32 sort_work_size(u32 n)
{
    s32 log2 = 31 - (s32)arm_clz(n);
    if (log2 <= 0)
        return 4;
    return (s32)((u32)(log2 + 1) << 2 << 1);
}

/* ---- src/main/ItemMenu_SortItemIds.s ---- */

#define ItemMenu_CompareItemRowIndicatorCodeAndId_REF 0x0210ac5cu

/* sort n u16 item ids at items with ItemMenu_CompareItemRowIndicatorCodeAndId */
void ItemMenu_SortItemIds(khdays_ref items, u32 n)
{
    khdays_ref work = Mem_AllocSigned(5, sort_work_size(n));
    MATH_QSort(items, n, 2, ItemMenu_CompareItemRowIndicatorCodeAndId_REF, work);
    Mem_FreeThunk(work);
}

/* ---- src/ov008/Shop_BuildRecipeGroupList.s ---- */

extern u32 EventScript_GetSavedEventState(void);
extern khdays_ref Inventory_FindEntry(u32 itemId);
extern khdays_ref Shop_GetRecipeGroupData(s32 idx);
extern khdays_ref ItemRecipe_GetData(s32 idx);
extern u32 SaveData_GetFlag(u32 flag);
extern u32 ItemMenu_GetItemListingFlag(u32 itemId);
extern void UiList_ConfigureGrid(khdays_ref list, s32 columnCount, s32 itemCount, s32 skipViewRefresh);
extern u32 UiList_GetVisibleRowCount(khdays_ref list);
extern void UiList_SetScrollAndSelection(khdays_ref list, s32 firstVisibleIndex, s32 selectedIndex,
                                         s32 sendSelectionEvent);
extern void Shop_RequestRecipeGroupHelpRefresh(khdays_ref s);

#define gShop 0x02139b40u                       /* ov008 bss: the shop state's pointer */
#define Shop_CompareRecipeGroupsForDisplay_REF 0x02134284u

/* The shop state's fields the asm uses (offsets from the pointer at gShop):
 *   +0x004 + 4*i   inventory entry of item 0x1af + i (i < 0xcc)
 *   +0x334 + 0x30*k  group record k (0x13e0 bytes cleared): u16 group id,
 *                  +4 the group's data, +8 + 4*j item j's status
 *   +0x1714 u8 record count, +0x1715 u8 selection, +0x1716 u8 scroll,
 *   +0x1718 u16 the group id to reselect, +0x18bc u16 a group kept even
 *   when none of its items qualifies */
#define SHOP() rd32(gShop)
#define FIRST_ITEM 0x1af
#define RECORDS 0x334
#define RECORD_SIZE 0x30
#define COUNT 0x1714
#define SELECTION 0x1715
#define SCROLL 0x1716
#define RESELECT 0x1718
#define KEEP_GROUP 0x18bc

/* the inventory entry the shop cached for item id (biased by -0x1af) */
static khdays_ref cached_entry(u32 id)
{
    return rd32(SHOP() + ((id + (u32)-FIRST_ITEM) << 2) + 4);
}

/* an entry with a positive count byte (+3, signed) */
static int entry_held(khdays_ref e) { return e != 0 && (signed char)rd8(e + 3) > 0; }

/* groupWindow: r0, kept at sp+4; +0x88 its list widget, +0x80 the help
 * target */
void Shop_BuildRecipeGroupList(khdays_ref groupWindow)
{
    u16 ids[10] = {0}; /* sp+0xc: zeroed halfword by halfword, a local */
    u32 savedState = EventScript_GetSavedEventState();

    for (s32 i = 0; i < 0xcc; i++) {
        khdays_ref e = Inventory_FindEntry((u32)(i + FIRST_ITEM) & 0xffff);
        wr32(SHOP() + ((u32)i << 2) + 4, e);
    }
    MI_CpuFill8(SHOP() + RECORDS, 0, 0x13e0);
    wr8(SHOP() + COUNT, 0);

    for (s32 group = 0; group < 0x6a; group++) {
        u32 pending = 1; /* r6: no record made for this group yet */
        khdays_ref data = Shop_GetRecipeGroupData(group);
        if (data == 0)
            continue;
        u32 needState = rd16(data);
        if (needState != 0 && needState > savedState)
            continue;
        u32 flag = rd16(data + 2);
        if (flag != 0 && SaveData_GetFlag(flag) == 0)
            continue;
        for (u32 j = 0; j < 10; j++)
            ids[j] = rd16(data + 4 + 4 * j);

        /* the first item whose recipe has a held ingredient makes the record */
        for (u32 j = 0; j < 10; j++) {
            if (ids[j] == 0)
                continue;
            khdays_ref recipe = ItemRecipe_GetData(ids[j]);
            if (recipe == 0)
                continue;
            u32 a = rd16(recipe), b = rd16(recipe + 2), c = rd16(recipe + 4);
            int held = (a != 0 && entry_held(cached_entry(a))) || (b != 0 && entry_held(cached_entry(b))) ||
                       (c != 0 && entry_held(cached_entry(c)));
            if (!held || pending == 0)
                continue;
            khdays_ref s = SHOP();
            pending = 0;
            wr16(s + rd8(s + COUNT) * RECORD_SIZE + 0x334, (u16)group);
            s = SHOP();
            wr32(s + rd8(s + COUNT) * RECORD_SIZE + 0x338, data);
            s = SHOP();
            wr8(s + COUNT, (u8)(rd8(s + COUNT) + 1));
            break;
        }
        if (pending != 0)
            continue;

        /* each item's status: 1 has a recipe, 2 every ingredient held,
         * 3 the listing flag set */
        for (u32 j = 0; j < 10; j++) {
            khdays_ref s = SHOP();
            khdays_ref record = (u32)(rd8(s + COUNT) - 1) * RECORD_SIZE + (s + RECORDS);
            if (ids[j] == 0)
                continue;
            khdays_ref recipe = ItemRecipe_GetData(ids[j]);
            if (recipe == 0)
                continue;
            wr32(record + (j << 2) + 8, 1);
            u32 a = rd16(recipe), b = rd16(recipe + 2), c = rd16(recipe + 4);
            if ((a == 0 || entry_held(cached_entry(a))) && (b == 0 || entry_held(cached_entry(b))) &&
                (c == 0 || entry_held(cached_entry(c))))
                wr32(record + (j << 2) + 8, 2);
            if (ItemMenu_GetItemListingFlag(ids[j]) != 0)
                wr32(record + (j << 2) + 8, 3);
        }

        /* a record whose items are all 0 or 3 is dropped, unless it is the
         * kept group; a record that stays clears a matching kept group */
        khdays_ref s = SHOP();
        u32 j = 0;
        for (; j < 10; j++) {
            u32 status = rd32((u32)(rd8(s + COUNT) - 1) * RECORD_SIZE + s + (j << 2) + 0x33c);
            if (status != 0 && status != 3)
                break;
        }
        if (j == 10) {
            s = SHOP();
            if ((u32)group == rd16(s + KEEP_GROUP))
                continue;
            wr8(s + COUNT, (u8)(rd8(s + COUNT) - 1));
            s = SHOP();
            MI_CpuFill8(s + RECORDS + rd8(s + COUNT) * RECORD_SIZE, 0, RECORD_SIZE);
        } else {
            s = SHOP();
            if ((u32)group == rd16(s + KEEP_GROUP))
                wr16(s + KEEP_GROUP, 0);
        }
    }

    khdays_ref work = Mem_AllocSigned(5, sort_work_size(rd8(SHOP() + COUNT)));
    {
        khdays_ref s = SHOP();
        MATH_QSort(s + RECORDS, rd8(s + COUNT), RECORD_SIZE, Shop_CompareRecipeGroupsForDisplay_REF, work);
    }
    Mem_FreeThunk(work);
    {
        khdays_ref s = SHOP();
        khdays_ref list = rd32(groupWindow + 0x88);
        UiList_ConfigureGrid(list, (short)rd16(list + 0x9e), rd8(s + COUNT), 0);
    }

    khdays_ref s = SHOP();
    if (rd16(s + RESELECT) != 0) {
        u32 k = 0;
        for (; (s32)k < (s32)rd8(s + COUNT); k++) {
            if (rd16(s + RESELECT) == rd16(s + k * RECORD_SIZE + 0x334)) {
                wr8(s + SELECTION, (u8)k);
                break;
            }
        }
        s = SHOP();
        if (k == rd8(s + COUNT)) {
            wr8(s + SELECTION, 0);
            wr8(SHOP() + SCROLL, 0);
            wr16(SHOP() + RESELECT, 0);
        }
    } else {
        wr8(s + SELECTION, 0);
        wr8(SHOP() + SCROLL, 0);
    }

    u32 visible = UiList_GetVisibleRowCount(rd32(groupWindow + 0x88));
    s = SHOP();
    if ((s32)rd8(s + SCROLL) > (s32)(rd8(s + COUNT) - visible)) {
        visible = UiList_GetVisibleRowCount(rd32(groupWindow + 0x88));
        s = SHOP();
        wr8(s + SCROLL, (u8)(rd8(s + COUNT) - visible));
    }
    s = SHOP();
    UiList_SetScrollAndSelection(rd32(groupWindow + 0x88), rd8(s + SCROLL), rd8(s + SELECTION), 0);
    Shop_RequestRecipeGroupHelpRefresh(rd32(groupWindow + 0x80));
}
