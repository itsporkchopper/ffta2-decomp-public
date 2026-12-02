#include "types.h"
typedef struct { u8 p0[0x20]; s16 viewX, viewY; u8 p1[0x44]; u8 viewMoveState[0x5c]; s32 : 2; s32 f : 1; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern void MapView_InitTimedMove();
extern void MapView_InitMoveBySpeed();
BOOL Map_MoveViewPosition(s32 targetViewX, s32 targetViewY, s32 stepCountOrSpeed, s32 moveBySpeed, s32 interpolationMode)
{
    if (Map_IsLoaded() == 0) return 0;
    if (gMapControl->f != 0) return 0;
    if (targetViewX == gMapControl->viewX && targetViewY == gMapControl->viewY) return 1;
    switch (moveBySpeed) {
    case 0:
        MapView_InitTimedMove(gMapControl->viewMoveState, gMapControl->viewX, gMapControl->viewY, targetViewX, targetViewY, stepCountOrSpeed, interpolationMode);
        break;
    case 1:
        MapView_InitMoveBySpeed(gMapControl->viewMoveState, gMapControl->viewX, gMapControl->viewY, targetViewX, targetViewY, stepCountOrSpeed, interpolationMode);
        break;
    default:
        return 0;
    }
    return 1;
}
