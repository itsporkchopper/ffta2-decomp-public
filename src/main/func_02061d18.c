#include "types.h"

extern s32 func_020b4e18(s32 a, s32 b);
extern s32 func_020621f8(s32 a);
extern s32 func_020635d0(s32 a, s32 b);
extern s32 func_020b5424(s32 a, s32 b);

static inline s32 chk(s32 id)
{
    return (func_020b4e18(id, 8) & 0x80) != 0;
}

s32 func_02061d18(s32 id)
{
    if (id == 0) return 0;
    if (!chk(id)) return 0;
    if (func_020621f8(id) != 0) return 0;
    if (func_020635d0(id, 9) != 0) return 0;
    if (func_020b5424(id, 0x33) == 0) return 0;
    return 1;
}
