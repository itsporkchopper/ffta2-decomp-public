#include "types.h"

extern void UiObj_Create(u32 a, u32 b, void *c, void *d);
extern s32 MenuWidget_HandleItemIconTextListMessage(u8 *a, u32 *b);

void func_ov007_0213f7c8(u16 a, u32 b)
{
    struct { u16 a; u32 b; u32 d; void *e; u32 f; } s;
    s.a = a;
    s.b = b;
    s.e = &s;
    UiObj_Create(0, 0xb4, MenuWidget_HandleItemIconTextListMessage, &s.d);
}
