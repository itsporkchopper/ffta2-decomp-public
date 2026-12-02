#include "menu_widget_kinds.h"

extern void *UiObj_Create(s32 objectStorage, s32 size, void *handlerAddress, void *initMessage);
extern void MenuWidget_HandleTextRowMessage(void);

typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetTextRowCreateMessage;

MenuWidgetTextRow *MenuWidget_CreateTextRow(u8 rowIndex, u16 messageId, u32 childVisible)
{
    MenuWidgetTextRowCreateMessage createMessage;
    struct { u8 rowIndex; u16 messageId; u32 childVisible; } args;
    args.childVisible = childVisible;
    args.rowIndex = rowIndex;
    args.messageId = messageId;
    createMessage.initArgs = &args;
    return UiObj_Create(0, sizeof(MenuWidgetTextRow), MenuWidget_HandleTextRowMessage, &createMessage);
}
