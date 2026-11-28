#include "types.h"

typedef struct UiListCreateInfo {
    u32 parent;
    u32 drawContext;
    u32 cellLayoutAddress;
    s16 columnCount;
    s16 rowCount;
    s16 cellWidth;
    s16 cellHeight;
    u8 pad14[4];
    u32 drawCallback;
} UiListCreateInfo;

typedef struct UiListControllerView {
    u8 pad0[0x7c];
    void *rowRenderObject;
    u32 parent;
    u32 drawContext;
    u32 cellLayoutAddress;
    u8 pad8c[8];
    s16 cellWidth;
    s16 cellHeight;
    u8 pad98[4];
    s16 rowCount;
    s16 columnCount;
    s16 itemCount;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    u8 padaa[10];
    s16 confirmKeyMask;
    s16 cancelKeyMask;
    u8 cancelSoundId;
    u8 confirmSoundId;
    u8 nonzeroConfirmResultSoundId;
    u8 navigationSoundId;
    u16 hitElementId;
    u8 padbe[6];
    u32 fc4_0 : 4;
    u32 fc4_4 : 1;
    u32 fc4_5 : 1;
    u32 actionSoundsSuppressed : 1;
    u32 scrollbarEnabled : 1;
    u32 drawCallback;
} UiListControllerView;

extern UiListControllerView *UiObj_Create(void *objectStorage, s32 size, void *messageHandler, s32 initMessageAddress);
extern void UiObj_AttachChild(UiListControllerView *parentObject, void *childObject);
extern void UiList_ConfigureGrid(UiListControllerView *listWidget, s32 columnCount, s32 itemCount, s32 skipViewRefresh);
extern s32 UiList_NoopMessageHandler();
extern s32 UiList_RenderHandler();

UiListControllerView *UiList_Create(UiListCreateInfo *info)
{
    UiListControllerView *list;
    void *rowRenderObject;
    s32 rowCount;
    list = UiObj_Create(0, 0xcc, UiList_NoopMessageHandler, 0);
    list->rowRenderObject = UiObj_Create(0, 0x7c, UiList_RenderHandler, 0);
    rowRenderObject = list->rowRenderObject;
    list->drawContext = info->drawContext;
    list->parent = info->parent;
    list->cursorColumn = list->scrollColumn = 0;
    list->cursorRow = list->scrollRow = 0;
    list->cellLayoutAddress = info->cellLayoutAddress;
    list->cellWidth = info->cellWidth;
    list->cellHeight = info->cellHeight;
    list->columnCount = info->columnCount;
    rowCount = info->rowCount;
    list->rowCount = rowCount;
    list->itemCount = list->columnCount * rowCount;
    list->drawCallback = info->drawCallback;
    list->confirmKeyMask = 1;
    list->cancelKeyMask = 2;
    list->confirmSoundId = 1;
    list->cancelSoundId = 4;
    list->nonzeroConfirmResultSoundId = 0xa;
    list->navigationSoundId = 8;
    list->fc4_4 = 1;
    list->fc4_5 = 1;
    list->actionSoundsSuppressed = 0;
    list->hitElementId = 0xffff;
    UiObj_AttachChild(list, rowRenderObject);
    UiList_ConfigureGrid(list, list->columnCount, list->itemCount, 1);
    return list;
}
