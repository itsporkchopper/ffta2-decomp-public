#pragma opt_propagation off
#include "types.h"
extern s32 abs(s32 a);
extern s32 Map_GetMovementSurfaceHeight(s16 x, s16 y, void *p);
extern s32 Map_GetSurfaceHeightAtWorldPosition(s16 x, s16 y);
BOOL Battle_AreTilesWithinOneStepAndHeightLimit(void *p, s32 x1, s32 y1, s32 x2, u8 y2)
{
    s32 a, b;
    s32 yy = y2;
    s32 d1 = abs(x1 - x2);
    s32 d2 = abs(y1 - yy);
    if (d1 + d2 > 1) return 0;
    a = Map_GetMovementSurfaceHeight(x1 * 32 + 16, y1 * 32 + 16, p);
    b = Map_GetSurfaceHeightAtWorldPosition(x2 * 32 + 16, yy * 32 + 16);
    { s32 fl; fl = abs(b - a) > 0x30 ? 0 : (fl = 0, 1); return fl; }
}
