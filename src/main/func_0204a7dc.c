#include "types.h"
typedef struct { u32 a, b, c, d, e, f, g, h, i; } G;
extern G data_02129960;
extern u32 func_ov000_01ffeff4(u8 *p, u32 a);
void func_0204a7dc(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x10);
    *(u32 *)(p + 0x1f8) = func_ov000_01ffeff4(q + 0x50, *(u32 *)(p + 0x28));
    *(u32 *)(p + 0x1fc) = func_ov000_01ffeff4(q + 0x60, *(u32 *)(p + 0x28));
    *(u32 *)(p + 0x200) = func_ov000_01ffeff4(q + 0x70, *(u32 *)(p + 0x28));
    data_02129960.f = *(u32 *)(p + 0x1f8);
    data_02129960.e = *(u32 *)(p + 0x1fc);
    data_02129960.d = *(u32 *)(p + 0x200);
}
