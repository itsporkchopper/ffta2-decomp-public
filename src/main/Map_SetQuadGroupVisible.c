#include "types.h"
typedef struct { u32 p0[3]; u32 stateFlags; u8 p1[0x20]; u8 p2[0x96]; u8 p3[0x20]; u8 quadGroupHiddenBits[8]; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
void Map_SetQuadGroupVisible(s32 quadGroupIndex, s32 visible)
{
    if (Map_IsLoaded() == 0) return;
    if ((u32)quadGroupIndex >= 0x40) return;
    if (visible != 0) {
        gMapControl->quadGroupHiddenBits[(u32)quadGroupIndex >> 3] &= ~(1 << (quadGroupIndex % 8));
    } else {
        gMapControl->quadGroupHiddenBits[(u32)quadGroupIndex >> 3] |= (1 << (quadGroupIndex % 8));
    }
    gMapControl->stateFlags |= 0x80;
}
