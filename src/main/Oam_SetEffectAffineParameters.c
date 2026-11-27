#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4[2];
    u8 fc;
    u8 fd;
    u8 fe;
    u8 pad2;
    u32 f10;
    u8 f14;
    u8 pad3[3];
    u32 f18;
} G;

extern G *gOamEffectStagingPointerStorage;

u8 Oam_SetEffectAffineParameters(s32 *p)
{
    u16 *t = (u16 *)gOamEffectStagingPointerStorage->f4[gOamEffectStagingPointerStorage->fc];
    t[3] = p[0] >> 4;
    t[7] = p[1] >> 4;
    t[11] = p[2] >> 4;
    t[15] = p[3] >> 4;
    return gOamEffectStagingPointerStorage->f0 >> 2;
}
