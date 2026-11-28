#include "types.h"

extern s32 UiObj_Create(s32 existingObject, s32 objectSize, void *messageHandler, void *initialMessage);
extern void MenuWidget_HandleContentPanelMessage(void);

typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

void MenuWidget_CreateContentPanel(u8 menuKind, u16 contentId)
{
    MenuWidgetCreateMessageStorage createMessage;
    struct { u8 menuKind; u16 contentId; } initArgs;
    initArgs.menuKind = menuKind;
    initArgs.contentId = contentId;
    createMessage.initArgs = &initArgs;
    UiObj_Create(0, 0x88, MenuWidget_HandleContentPanelMessage, &createMessage);
}
