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
    u16 pad6;
    u32 f8;
    u32 fc;
    u8 f10;
    u8 pad11[3];
    u32 f14;
    u32 f18;
    u32 f1c;
} Msg;

void MenuWidget_CreateContentLists(u8 a, u8 b, u16 c, u32 d, u32 e, u8 f, u32 g, u32 h, u32 i)
{
    struct { u32 x; Msg *p; u32 y; } w;
    Msg m;
    MI_CpuFill8(&m, 0, 0x20);
    m.f0 = 0;
    m.f1 = a;
    m.f2 = b;
    m.f4 = c;
    m.f8 = d;
    m.fc = e;
    m.f10 = f;
    m.f14 = g;
    m.f18 = h;
    m.f1c = i;
    w.p = &m;
    UiObj_Create(0, 0x408, MenuWidget_HandleContentListsMessage, &w);
}
