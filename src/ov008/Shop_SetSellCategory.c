#include "types.h"
#include "ui_list.h"

typedef struct {
    u8 pad[4];
    u8 f4[0x198];
    u8 f19c;
    u8 f19d;
    u8 f19e;
    u8 pad1;
    u8 f1a0[8];
    u8 f1a8[8];
} P;
typedef struct { u32 a; P *p; } G;
typedef struct {
    u8 pad[0x80];
    u32 f80;
    u8 pad1[4];
    UiList *f88;
} O;
extern G gShop;
extern u32 Shop_CollectSellCategoryItems(void *out, s32 sel);
extern void ItemMenu_SortItemIds(void *a, u32 b);
extern void UiList_ConfigureGrid(UiList *list, s32 columnCount, u32 itemCount, u32 skipViewRefresh);
extern void UiList_SetScrollAndSelection(UiList *listWidget, u32 firstVisibleIndex, u32 selectedIndex, u32 sendSelectionEvent);
extern void Shop_RequestSellItemHelpRefresh(u32 a);

void Shop_SetSellCategory(O *o, s32 sel)
{
    u32 v;
    gShop.p->f19e = sel;
    gShop.p->f19c = Shop_CollectSellCategoryItems(gShop.p->f4, sel);
    ItemMenu_SortItemIds(gShop.p->f4, gShop.p->f19c);
    gShop.p->f19d = gShop.p->f1a0[sel];
    if (gShop.p->f19d >= gShop.p->f19c) {
        gShop.p->f19d = gShop.p->f19c - 1;
        gShop.p->f1a0[sel] = gShop.p->f19d;
    }
    v = gShop.p->f1a8[sel];
    UiList_ConfigureGrid(o->f88, o->f88->columnCount, gShop.p->f19c, 0);
    UiList_SetScrollAndSelection(o->f88, v, gShop.p->f19d, 0);
    Shop_RequestSellItemHelpRefresh(o->f80);
}
