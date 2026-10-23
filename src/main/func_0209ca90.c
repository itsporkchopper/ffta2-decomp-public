#include "types.h"
extern const u32 data_0211a33c[][2];
extern void func_0209922c(void *a, u32 b, u32 c);
s32 func_0209ca90(void *s, u8 *p)
{
    func_0209922c(s, (p[3] | (p[4] << 8) | (p[5] << 16) | (p[6] << 24)) + data_0211a33c[p[0] | (p[1] << 8)][0], p[2]);
    return 0x10;
}
