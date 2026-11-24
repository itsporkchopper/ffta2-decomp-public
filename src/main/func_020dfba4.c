#include "types.h"

extern s32 data_02131644[];
extern void func_020dc5e4(void);
extern void UiObj_Create(s32 a, s32 b, void *c, void *d);

void func_020dfba4(s32 s)
{
    struct { s32 a; s32 b; s32 c; } t;

    if (data_02131644[3] != 0) return;
    t.b = s;
    UiObj_Create(0, 0x84, func_020dc5e4, &t);
}
