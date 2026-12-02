#include "menu_widget_kinds.h"

extern void MenuWidget_HandleTextChoiceMessage();
extern void *UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, void *initMessage);

typedef struct { u8 presetIndex; u8 selectedRecordIndex; } MenuWidgetTextChoiceInitStorage;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

MenuWidgetTextChoice *MenuWidget_CreateTextChoice(u8 presetIndex, u8 selectedRecordIndex)
{
    MenuWidgetTextChoiceInitStorage initStorage;
    MenuWidgetCreateMessageStorage createMessage;
    initStorage.presetIndex = presetIndex;
    initStorage.selectedRecordIndex = selectedRecordIndex;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, sizeof(MenuWidgetTextChoice), MenuWidget_HandleTextChoiceMessage, &createMessage);
}
