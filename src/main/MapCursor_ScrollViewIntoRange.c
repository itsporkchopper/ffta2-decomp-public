#include "types.h"
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern void Map_ProjectTileSurfacePosition(s16 *a, s16 *b, s16 *c, u32 tx, u32 ty);
extern void Map_SetViewPosition(s32 x, s32 y);
void MapCursor_ScrollViewIntoRange(u8 *cursor) {
    s16 viewX, viewY, projectedX, projectedY, projectedZ;
    s32 nextViewX, nextViewY, deltaX, deltaY, stepX, stepY;
    u32 tileX = cursor[6];
    u32 tileY = cursor[8];
    Map_GetViewPosition(&viewX, &viewY);
    Map_ProjectTileSurfacePosition(&projectedX, &projectedY, &projectedZ, tileX, tileY);
    nextViewX = viewX;
    nextViewY = viewY;
    if (projectedX < viewX + 0x30) {
        nextViewX = (s16)(projectedX - 0x30);
    } else if (projectedX > viewX + 0xd0) {
        nextViewX = (s16)(projectedX - 0xd0);
    }
    if (projectedY < viewY + 0x38) {
        nextViewY = (s16)(projectedY - 0x38);
    } else if (projectedY > viewY + 0x88) {
        nextViewY = (s16)(projectedY - 0x88);
    }
    deltaY = nextViewY - viewY;
    deltaX = nextViewX - viewX;
    if (deltaX != 0 || deltaY != 0) {
        stepX = deltaX / 8;
        stepY = deltaY / 8;
        if (deltaX != 0 && stepX == 0) stepX = deltaX / (deltaX >= 0 ? deltaX : -deltaX);
        if (deltaY != 0 && stepY == 0) stepY = deltaY / (deltaY >= 0 ? deltaY : -deltaY);
        nextViewX = (s16)(viewX + stepX);
        nextViewY = (s16)(viewY + stepY);
    }
    if (nextViewX == viewX && nextViewY == viewY) return;
    Map_SetViewPosition(nextViewX, nextViewY);
}
