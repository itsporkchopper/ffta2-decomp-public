#include "types.h"

extern void MI_CpuFill8(void *, int, int);
extern void UiObj_Create(int, int, void *, void *);
extern void MenuWidget_HandleContentListsMessage(void);

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3;
    u16 f4;
    u8 pad6[0xb];
    u8 f11;
    u8 pad12[0xe];
} MenuWidgetPresetContentInitStorage;

void MenuWidget_CreatePresetContentLists(u16 a, u8 b)
{
    struct { u32 x; MenuWidgetPresetContentInitStorage *initArgs; u32 y; } createMessage;
    MenuWidgetPresetContentInitStorage initStorage;
    MI_CpuFill8(&initStorage, 0, 0x20);
    initStorage.f0 = 1;
    initStorage.f1 = 5;
    initStorage.f2 = 3;
    initStorage.f4 = a;
    initStorage.f11 = b;
    createMessage.initArgs = &initStorage;
    UiObj_Create(0, 0x408, MenuWidget_HandleContentListsMessage, &createMessage);
}
