#include "types.h"
extern u32 func_020b5424(u32 a, u32 b);
extern u32 func_020faea8(u32 a, u32 b, u32 c, u32 d);
extern u8 *func_02075578(u32 a);
extern u32 func_020415a0(u32 a, u8 *b);
typedef struct { u8 pad[0x14]; u32 f14; } T;
void func_020767a0(u8 *a, T *b, u32 c)
{
    u8 x = func_020b5424(c, 0x2e);
    u8 y = func_020b5424(c, 0x2f);
    u8 *e;
    if (func_020faea8((u32)(a + 0x328 + 0xc400), x, y, c) == 0) return;
    e = func_02075578((u32)b);
    *(u32 *)(e + 0x10) = c;
    b->f14 = func_020415a0(b->f14, e);
}
