#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern void *UiTextPanel_FindById(s32);
extern s32 func_020deaac(void *);
s32 func_020e0cf0(s32 a)
{
    void *p;
    if (data_02131644.f14 == 0) return 0;
    p = UiTextPanel_FindById(a);
    if (p == 0) return 0;
    return func_020deaac(p);
}
