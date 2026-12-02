#include "ui_list.h"

extern UiList *UiObj_Create(void *objectStorage, s32 size, void *messageHandler, s32 initMessageAddress);
extern void UiObj_AttachChild(UiList *parentObject, void *childObject);
extern void UiList_ConfigureGrid(UiList *listWidget, s32 columnCount, s32 itemCount, s32 skipViewRefresh);
extern s32 UiList_NoopMessageHandler();
extern s32 UiList_RenderHandler();

UiList *UiList_Create(UiListCreateInfo *info)
{
    UiList *list;
    UiObj *renderObject;
    s32 rowCount;
    list = UiObj_Create(0, sizeof(UiList), UiList_NoopMessageHandler, 0);
    list->renderObject = (UiObj *)UiObj_Create(0, sizeof(UiObj), UiList_RenderHandler, 0);
    renderObject = list->renderObject;
    list->drawCallbackContext = info->drawCallbackContext;
    list->owner = info->owner;
    list->cursorColumn = list->scrollColumn = 0;
    list->cursorRow = list->scrollRow = 0;
    list->cellLayout = info->cellLayout;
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
    list->confirmNonzeroResultSoundId = 0xa;
    list->navigationSoundId = 8;
    list->hitTestEnabled = 1;
    list->inputEnabled = 1;
    list->actionSoundsSuppressed = 0;
    list->hitElementId = 0xffff;
    UiObj_AttachChild(list, renderObject);
    UiList_ConfigureGrid(list, list->columnCount, list->itemCount, 1);
    return list;
}
