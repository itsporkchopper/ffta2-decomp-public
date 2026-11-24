#include "types.h"

extern void Map_SetViewPosition();
extern void Map_MoveViewPosition(s32 a, s32 b, s32 c, s32 d, s32 e);

s32 EventScript_MoveMapView(s32 a, s32 b, u32 c, s32 d)
{
    switch (c) {
    case 0:
    default:
        Map_SetViewPosition(a);
        return 0x10;
    case 1:
        Map_MoveViewPosition(a, b, d, 1, 0);
        break;
    case 2:
        Map_MoveViewPosition(a, b, d, 1, 1);
        break;
    case 3:
        Map_MoveViewPosition(a, b, d, 0, 1);
        break;
    case 4:
        Map_MoveViewPosition(a, b, d, 0, 0);
        break;
    }
    return 0x15;
}
