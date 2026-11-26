#include "types.h"

extern void MenuWidget_HandleTextChoiceMessage();
extern u32 UiObj_Create(u32 a, u32 b, void *c, void *d);

typedef struct { u8 a; u8 b; } MenuWidgetTextChoiceInitStorage;
typedef struct { u32 x; void *initArgs; u32 y; } MenuWidgetCreateMessageStorage;

u32 MenuWidget_CreateTextChoice(u8 a, u8 b)
{
    MenuWidgetTextChoiceInitStorage initStorage;
    MenuWidgetCreateMessageStorage createMessage;
    initStorage.a = a;
    initStorage.b = b;
    createMessage.initArgs = &initStorage;
    return UiObj_Create(0, 0x1cc, MenuWidget_HandleTextChoiceMessage, &createMessage);
}
