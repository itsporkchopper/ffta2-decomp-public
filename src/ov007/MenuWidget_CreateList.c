#include "types.h"

extern void MenuWidget_HandleListMessage();
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; u32 c; } MenuWidgetListInitStorage;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

u32 MenuWidget_CreateList(u8 a, u8 b, u32 c)
{
    MenuWidgetListInitStorage initStorage;
    MenuWidgetCreateMessageStorage createMessage;
    initStorage.a = b;
    initStorage.b = a;
    initStorage.c = c;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, 0x1dc, MenuWidget_HandleListMessage, &createMessage);
}
