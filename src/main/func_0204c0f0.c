#include "types.h"

extern s32 func_0204aa60(void);
extern s32 func_020a19f0(s32 a);
extern void func_0204d4f8(s32 r, s32 a, s32 c, s32 z);

void func_0204c0f0(s32 a, s32 *out, s32 c)
{
    s32 n = func_0204aa60();
    func_0204d4f8(*out = func_020a19f0(n << 6), a, c, 0);
}
