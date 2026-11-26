#include "types.h"

extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);
extern void MenuWidget_HandleContentPanelMessage(void);

typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

void MenuWidget_CreateContentPanel(u8 a, u16 b)
{
    MenuWidgetCreateMessageStorage createMessage;
    struct { u8 a; u16 b; } args;
    args.a = a;
    args.b = b;
    createMessage.initArgs = &args;
    UiObj_Create(0, 0x88, MenuWidget_HandleContentPanelMessage, &createMessage);
}
