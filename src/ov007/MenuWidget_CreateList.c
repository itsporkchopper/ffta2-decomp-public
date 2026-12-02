#include "menu_widget_kinds.h"

extern void MenuWidget_HandleListMessage();
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);

typedef struct { u8 presetIndex; u8 cancelTextPanelId; u32 selectionRecord; } MenuWidgetListInitStorage;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

MenuWidgetList *MenuWidget_CreateList(u8 textPanelId, u8 presetIndex, u32 selectionRecord)
{
    MenuWidgetListInitStorage initStorage;
    MenuWidgetCreateMessageStorage createMessage;
    initStorage.presetIndex = presetIndex;
    initStorage.cancelTextPanelId = textPanelId;
    initStorage.selectionRecord = selectionRecord;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetList), MenuWidget_HandleListMessage, &createMessage);
}
