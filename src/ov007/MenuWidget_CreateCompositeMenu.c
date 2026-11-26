#include "types.h"
typedef struct { s32 b0 : 1; s32 b1 : 1; } MenuWidgetCompositeInputFlags;
typedef struct { u32 b0 : 1; u32 b1 : 1; } MenuWidgetCompositeInitFlags;
typedef struct { u8 a; u8 pad; u16 b; MenuWidgetCompositeInitFlags flags; } MenuWidgetCompositeInitStorage;
typedef struct { u32 x; MenuWidgetCompositeInitStorage *initArgs; u32 c; } MenuWidgetCompositeCreateMessage;
extern void MenuWidget_HandleCompositeMenuMessage(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
void MenuWidget_CreateCompositeMenu(u8 a, u16 b, MenuWidgetCompositeInputFlags *inputFlags, u32 c)
{
    MenuWidgetCompositeInitStorage initStorage;
    MenuWidgetCompositeCreateMessage createMessage;
    MI_CpuFill8(&initStorage, 0, 8);
    initStorage.a = a;
    initStorage.b = b;
    if (inputFlags != 0) {
        initStorage.flags.b0 = inputFlags->b0;
        initStorage.flags.b1 = inputFlags->b1;
    }
    createMessage.initArgs = &initStorage;
    createMessage.c = c;
    UiObj_Create(0, 0x104, MenuWidget_HandleCompositeMenuMessage, &createMessage);
}
