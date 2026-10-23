#include "types.h"
extern const u32 data_0211a33c[][2];
extern void func_0209922c(void *a, u32 b, u32 c);
s32 func_0209cadc(void *s, u8 *p)
{
    func_0209922c(s, (p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24)) + data_0211a33c[p[0] | (p[1] << 8)][0], 0x80);
    return 0x10;
}
