#include "types.h"
#pragma opt_propagation off
typedef struct {
    u8 pad[0x3dd4];
    u8 *f3dd4;
} C;
extern s32 func_0203cba8(u8 *p);
BOOL func_0203cbb4(C *p, s32 a, s32 b, s32 c, s32 d)
{
    s32 n = func_0203cba8(p->f3dd4);
    u8 *base = p->f3dd4 + 4;
    u8 *q = base + a * n + b;
    s32 sh = d + c * 4;
    return (q[1] & (1 << sh)) != 0;
}
