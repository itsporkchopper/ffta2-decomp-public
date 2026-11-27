#include "types.h"
#pragma opt_lifetimes off
typedef struct { u8 pad0[0x1e0]; s32 f1e0; u8 pad1[0x1ec - 0x1e4]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 pad2[0x1f8 - 0x1ed]; s32 f1f8; } G;
typedef struct { u8 pad[0x1e8]; s32 f1e8; } A;
extern G *gEfxCurrentInstance;
void EfxElement_InitColorModulation(A *a, s32 unused, u8 *out)
{
    s32 v;
    *(u32 *)out = 0x10101010;
    if (gEfxCurrentInstance->b2 && a->f1e8 != gEfxCurrentInstance->f1f8) {
        v = (out[3] * gEfxCurrentInstance->f1e0) >> 12;
        if (v < 0) v = 0;
        if (v > 0x1f) v = 0x1f;
        out[3] = v;
    }
    if (gEfxCurrentInstance->b3 && a->f1e8 == gEfxCurrentInstance->f1f8) {
        v = (out[3] * gEfxCurrentInstance->f1e0) >> 12;
        if (v < 0) v = 0;
        if (v > 0x1f) v = 0x1f;
        out[3] = v;
    }
}
