#include "types.h"
typedef struct { u8 a, b, c, d; } E;
extern u8 *data_02131168;
extern s32 func_020c08a0(u16 *a, u16 *b);
s32 func_020c04d8(u16 *a, u16 *b)
{
    E *t = (E *)(data_02131168 + 0xc + 0x11000);
    u32 x = *a;
    u32 y = *b;
    u8 p = t[y].b;
    u8 q = t[x].b;
    if (q > p) return -1;
    if (q < p) return 1;
    return func_020c08a0(a, b);
}
