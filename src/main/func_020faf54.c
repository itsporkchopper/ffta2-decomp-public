#include "types.h"
extern s32 func_02064bb4(void *);
extern s32 func_020621f8(void *);
extern s32 func_020634a4(void *);
extern s32 func_020b4e18(void *, s32);
s32 func_020faf54(void *o)
{
    if (func_02064bb4(o) != 0) return 0;
    if (func_020621f8(o) != 0) return 0;
    if (func_020634a4(o) != 0) return 0;
    switch (func_020b4e18(o, 0x29)) {
    default: return 1;
    case 0x372: return 0;
    }
}
