#include "types.h"
typedef struct { u32 pad[5]; void *f14; } G;
extern G data_02131644;
extern u8 *func_020df128(u32, u32);
s32 func_020e0e70(u32 a, u32 b)
{
    u8 *p;
    if (data_02131644.f14 == 0) return -1;
    p = func_020df128(a, b);
    if (p != 0) return *(s32 *)(p + 0x7c);
    return -1;
}
