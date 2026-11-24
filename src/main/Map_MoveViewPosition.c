#include "types.h"
typedef struct { u8 p0[0x20]; s16 f20, f22; u8 p1[0x44]; u8 f68[0x5c]; s32 : 2; s32 f : 1; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern void MapView_InitTimedMove();
extern void MapView_InitMoveBySpeed();
BOOL Map_MoveViewPosition(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    if (Map_IsLoaded() == 0) return 0;
    if (gMapControl->f != 0) return 0;
    if (a == gMapControl->f20 && b == gMapControl->f22) return 1;
    switch (d) {
    case 0:
        MapView_InitTimedMove(gMapControl->f68, gMapControl->f20, gMapControl->f22, a, b, c, e);
        break;
    case 1:
        MapView_InitMoveBySpeed(gMapControl->f68, gMapControl->f20, gMapControl->f22, a, b, c, e);
        break;
    default:
        return 0;
    }
    return 1;
}
