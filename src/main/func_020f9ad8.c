#include "types.h"
extern struct { u8 p[0x44]; u32 f44; } gDualScreen3DRenderState;
void func_020f9ad8(u32 a)
{
    gDualScreen3DRenderState.f44 = a;
}
