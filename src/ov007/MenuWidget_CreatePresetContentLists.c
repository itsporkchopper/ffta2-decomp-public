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
} Msg;

void MenuWidget_CreatePresetContentLists(u16 a, u8 b)
{
    struct { u32 x; Msg *p; u32 y; } w;
    Msg m;
    MI_CpuFill8(&m, 0, 0x20);
    m.f0 = 1;
    m.f1 = 5;
    m.f2 = 3;
    m.f4 = a;
    m.f11 = b;
    w.p = &m;
    UiObj_Create(0, 0x408, MenuWidget_HandleContentListsMessage, &w);
}
