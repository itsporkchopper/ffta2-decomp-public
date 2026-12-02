#include "menu_widget_kinds.h"

extern void *UiObj_Create(s32 existingObject, s32 objectSize, void *messageHandler, void *initialMessage);
extern void MenuWidget_HandleContentPanelMessage(void);

typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

MenuWidgetContentPanel *MenuWidget_CreateContentPanel(u8 menuKind, u16 contentId)
{
    MenuWidgetCreateMessageStorage createMessage;
    struct { u8 menuKind; u16 contentId; } initArgs;
    initArgs.menuKind = menuKind;
    initArgs.contentId = contentId;
    createMessage.initArgs = &initArgs;
    return UiObj_Create(0, sizeof(MenuWidgetContentPanel), MenuWidget_HandleContentPanelMessage, &createMessage);
}
