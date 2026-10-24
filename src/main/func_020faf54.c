#include "types.h"
#pragma opt_propagation off
extern s32 func_02064bb4(void *);
extern s32 func_020621f8(void *);
extern s32 func_020634a4(void *);
extern s32 func_020b4e18(void *, s32);

s32 func_020faf54(void *o)
{
    s32 fl;
    if (func_02064bb4(o) != 0) return 0;
    if (func_020621f8(o) != 0) return 0;
    if (func_020634a4(o) != 0) return 0;
    fl = func_020b4e18(o, 0x29) == 0x372 ? 0 : (fl = 0, 1);
    return fl;
}
