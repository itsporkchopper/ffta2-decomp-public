#include "types.h"
typedef struct { u16 a, b; } Pr;
typedef struct { u8 pad[0x7c]; Pr t[1]; } P;
typedef struct { u32 pad[5]; P *f14; } G;
extern G data_02131644;
void func_020e0efc(u32 i, u32 a, u32 b)
{
    if (data_02131644.f14 == 0) return;
    data_02131644.f14->t[i].a = a;
    data_02131644.f14->t[i].b = b;
}
