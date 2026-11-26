#include "types.h"

extern s32 UiObj_Create(s32 a, s32 b, void *fn, void *c);
extern void MenuWidget_HandleTextRowMessage(void);

typedef struct { u32 x; void *p; u32 y; } T;

void MenuWidget_CreateTextRow(u8 a, u16 b, u32 c)
{
    T t;
    struct { u8 a; u16 b; u32 c; } args;
    args.c = c;
    args.a = a;
    args.b = b;
    t.p = &args;
    UiObj_Create(0, 0x1cc, MenuWidget_HandleTextRowMessage, &t);
}
