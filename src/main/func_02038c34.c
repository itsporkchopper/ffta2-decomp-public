#include "types.h"

typedef struct { u32 f0; u8 *e[128]; } TT;
extern TT *data_02128f34;
extern void func_02009594(void *, s32, s32);

u8 *func_02038c34(u8 *p, s32 n)
{
    u8 *q = p + 4;
    s32 c;
    *(u8 **)(data_02128f34->e[p[0]] + p[1] * 4 + 0x2c) = q;
    c = q[3];
    if (c == 0) c = 0x10;
    func_02009594(q + 0x14, 0, c * 4);
    return p + n;
}
