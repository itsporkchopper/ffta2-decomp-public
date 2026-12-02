#include "types.h"

extern void Map_SetViewPosition(s32 viewX, s32 viewY);
extern void Map_MoveViewPosition(s32 targetViewX, s32 targetViewY, s32 stepCountOrSpeed, s32 moveBySpeed, s32 interpolationMode);

s32 EventScript_MoveMapView(s32 viewX, s32 viewY, u32 viewMoveMode, s32 stepCountOrSpeed)
{
    switch (viewMoveMode) {
    case 0:
    default:
        Map_SetViewPosition(viewX, viewY);
        return 0x10;
    case 1:
        Map_MoveViewPosition(viewX, viewY, stepCountOrSpeed, 1, 0);
        break;
    case 2:
        Map_MoveViewPosition(viewX, viewY, stepCountOrSpeed, 1, 1);
        break;
    case 3:
        Map_MoveViewPosition(viewX, viewY, stepCountOrSpeed, 0, 1);
        break;
    case 4:
        Map_MoveViewPosition(viewX, viewY, stepCountOrSpeed, 0, 0);
        break;
    }
    return 0x15;
}
