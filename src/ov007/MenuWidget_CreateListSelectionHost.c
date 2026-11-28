#include "types.h"
typedef struct { u8 presetIndex; u32 selectionWorkspace; } MenuWidgetListSelectionInitArgs;
typedef struct { u32 x; MenuWidgetListSelectionInitArgs *initArgs; u32 initialSelectionState; } MenuWidgetListSelectionCreateMessage;
extern void MenuWidget_HandleListSelectionMessage(void);
extern void UiObj_Create(u32 existingObject, u32 objectSize, void *messageHandler, void *initialMessage);
void MenuWidget_CreateListSelectionHost(u8 presetIndex, u32 selectionWorkspace, u32 initialSelectionState)
{
    MenuWidgetListSelectionInitArgs initArgs;
    MenuWidgetListSelectionCreateMessage createMessage;
    initArgs.presetIndex = presetIndex;
    initArgs.selectionWorkspace = selectionWorkspace;
    createMessage.initArgs = &initArgs;
    createMessage.initialSelectionState = initialSelectionState;
    UiObj_Create(0, 0xbc, MenuWidget_HandleListSelectionMessage, &createMessage);
}
