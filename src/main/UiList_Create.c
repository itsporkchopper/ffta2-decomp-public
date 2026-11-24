#include "types.h"

typedef struct UiListCreateInfo {
    u32 parent;
    u32 drawContext;
    u32 f8;
    s16 columnCount;
    s16 rowCount;
    s16 cellWidth;
    s16 cellHeight;
    u8 pad14[4];
    u32 drawCallback;
} UiListCreateInfo;

typedef struct UiListControllerView {
    u8 pad0[0x7c];
    void *child;
    u32 parent;
    u32 drawContext;
    u32 f88;
    u8 pad8c[8];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    s16 fa2;
    s16 fa4;
    s16 fa6;
    s16 fa8;
    u8 padaa[10];
    s16 fb4;
    s16 fb6;
    u8 fb8;
    u8 fb9;
    u8 fba;
    u8 fbb;
    u16 fbc;
    u8 padbe[6];
    u32 fc4_0 : 4;
    u32 fc4_4 : 1;
    u32 fc4_5 : 1;
    u32 fc4_6 : 1;
    u32 fc4_7 : 1;
    u32 drawCallback;
} UiListControllerView;

extern UiListControllerView *UiObj_Create(void *p, s32 size, void *fn, s32 z);
extern void UiObj_AttachChild(UiListControllerView *o, void *c);
extern void UiList_ConfigureGrid(UiListControllerView *o, s32 a, s32 b, s32 c);
extern s32 func_020b31e8();
extern s32 UiList_RenderHandler();

UiListControllerView *UiList_Create(UiListCreateInfo *info)
{
    UiListControllerView *list;
    void *child;
    s32 rowCount;
    list = UiObj_Create(0, 0xcc, func_020b31e8, 0);
    list->child = UiObj_Create(0, 0x7c, UiList_RenderHandler, 0);
    child = list->child;
    list->drawContext = info->drawContext;
    list->parent = info->parent;
    list->fa2 = list->fa8 = 0;
    list->fa4 = list->fa6 = 0;
    list->f88 = info->f8;
    list->cellWidth = info->cellWidth;
    list->cellHeight = info->cellHeight;
    list->columnCount = info->columnCount;
    rowCount = info->rowCount;
    list->rowCount = rowCount;
    list->itemCount = list->columnCount * rowCount;
    list->drawCallback = info->drawCallback;
    list->fb4 = 1;
    list->fb6 = 2;
    list->fb9 = 1;
    list->fb8 = 4;
    list->fba = 0xa;
    list->fbb = 8;
    list->fc4_4 = 1;
    list->fc4_5 = 1;
    list->fc4_6 = 0;
    list->fbc = 0xffff;
    UiObj_AttachChild(list, child);
    UiList_ConfigureGrid(list, list->columnCount, list->itemCount, 1);
    return list;
}
