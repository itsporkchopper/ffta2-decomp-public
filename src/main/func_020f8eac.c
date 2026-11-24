#include "types.h"
extern struct { u16 h0; u16 p2; u32 f4; u32 f8; } gDualScreen3D;
extern s32 func_02027de8(u32);
BOOL func_020f8eac(void)
{
    if (gDualScreen3D.f8 == 0) return 0;
    return func_02027de8(gDualScreen3D.f8) == 3;
}
