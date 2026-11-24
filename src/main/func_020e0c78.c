#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
typedef struct { u8 pad[0x88]; u32 pad0 : 21; u32 f : 1; } P;
extern G data_02131644;
extern P *UiTextPanel_FindById(s32);
void func_020e0c78(s32 a, u32 b)
{
    P *p;
    if (data_02131644.f14 == 0 || a == -1) return;
    p = UiTextPanel_FindById(a);
    if (p == 0) return;
    p->f = b;
}
