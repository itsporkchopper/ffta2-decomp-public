#include "menu_widget_kinds.h"

extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);
extern s32 MenuWidget_HandleItemIconTextListMessage(MenuWidgetItemIconTextList *list, u32 *message);

MenuWidgetItemIconTextList *MenuWidget_CreateItemIconTextList(u16 entryId, u32 layoutResource)
{
    struct { u16 entryId; u32 layoutResource; u32 d; void *initArgs; u32 f; } initStorage;
    initStorage.entryId = entryId;
    initStorage.layoutResource = layoutResource;
    initStorage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetItemIconTextList), MenuWidget_HandleItemIconTextListMessage, &initStorage.d);
}
