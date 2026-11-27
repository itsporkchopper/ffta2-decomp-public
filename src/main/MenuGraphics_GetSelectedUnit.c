#include "types.h"
extern struct { u8 pad[0x14]; s32 f14; u8 pad2[0x3c]; s32 f54; } data_02130174;
extern struct { u8 pad0[0xc0]; s32 fc0; u8 pad1[0x1b0 - 0xc4]; s32 f1b0; } data_02130510;
extern void Battle_CopyCachedUnitOrder(void *, s32, s32);
s32 MenuGraphics_GetSelectedUnit(void) {
    if (data_02130174.f14 == 0) {
        s32 v;
        Battle_CopyCachedUnitOrder(&v, 0, 1);
        return v;
    }
    if (data_02130510.f1b0 == 2) return data_02130174.f54;
    return data_02130510.fc0;
}
