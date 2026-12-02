#include "menu_widget_kinds.h"
typedef struct { u8 presetIndex; u32 selectionWorkspace; } MenuWidgetListSelectionInitArgs;
typedef struct { u32 x; MenuWidgetListSelectionInitArgs *initArgs; u32 initialSelectionState; } MenuWidgetListSelectionCreateMessage;
extern void MenuWidget_HandleListSelectionMessage(void);
extern void *UiObj_Create(u32 existingObject, u32 objectSize, void *messageHandler, void *initialMessage);
MenuWidgetListSelectionHost *MenuWidget_CreateListSelectionHost(u8 presetIndex, u32 selectionWorkspace, u32 initialSelectionState)
{
    MenuWidgetListSelectionInitArgs initArgs;
    MenuWidgetListSelectionCreateMessage createMessage;
    initArgs.presetIndex = presetIndex;
    initArgs.selectionWorkspace = selectionWorkspace;
    createMessage.initArgs = &initArgs;
    createMessage.initialSelectionState = initialSelectionState;
    return UiObj_Create(0, sizeof(MenuWidgetListSelectionHost), MenuWidget_HandleListSelectionMessage, &createMessage);
}
