#include "types.h"

#pragma opt_strength_reduction off

extern s32 *func_020bca88(void);
extern s32 func_02060c64(s32 a, s32 b, s32 c);
extern s32 func_02060bcc(s32 a);
extern void func_02060c90(void *o, s32 id);

s32 func_02060d38(u8 *out, s32 unused, s32 b, s32 c)
{
    s32 i, n;
    i = n = 0;
    goto cond;
body:
    if (func_020bca88()[i] == 0) goto next;
    if (func_02060c64(func_020bca88()[i], b, c) != 0) goto next;
    if (func_02060bcc(func_020bca88()[i]) == 0) goto next;
    func_02060c90(out + n * 12, func_020bca88()[i]);
    n++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return n;
}
