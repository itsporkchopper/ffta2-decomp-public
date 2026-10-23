#include "types.h"
extern struct { u8 p[0x40]; u16 f40; u8 f42; } data_02131bec;
void func_020f9ae8(u32 r, u32 g, u32 b, u32 a)
{
    if (r > 0x1f) r = 0x1f;
    if (g > 0x1f) g = 0x1f;
    if (b > 0x1f) b = 0x1f;
    data_02131bec.f40 = r | (g << 5) | (b << 10);
    if (a < 1) a = 1;
    else if (a > 0x1f) a = 0x1f;
    data_02131bec.f42 = a;
}
