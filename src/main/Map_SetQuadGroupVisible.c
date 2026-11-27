#include "types.h"
typedef struct { u32 p0[3]; u32 f0c; u8 p1[0x20]; u8 p2[0x96]; u8 p3[0x20]; u8 bits[8]; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
void Map_SetQuadGroupVisible(s32 a, s32 b)
{
    if (Map_IsLoaded() == 0) return;
    if ((u32)a >= 0x40) return;
    if (b != 0) {
        gMapControl->bits[(u32)a >> 3] &= ~(1 << (a % 8));
    } else {
        gMapControl->bits[(u32)a >> 3] |= (1 << (a % 8));
    }
    gMapControl->f0c |= 0x80;
}
