#include "types.h"
typedef struct { u8 pad0[4]; s32 x; s32 y; } WorldMapCursorPositionAccess;
typedef struct {
    u8 pad0[0x118]; s32 areaOffsetX; s32 areaOffsetY;
    u8 pad1[0x1bc - 0x120]; WorldMapCursorPositionAccess *cursor;
} WorldMapAreaTouchAccess;
extern WorldMapAreaTouchAccess *gWorldMap;
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(u32 a, u32 x, u32 y);
u16 WorldMap_AddAreaMapTouchDirectionKeys(u16 flags)
{
    u8 x;
    u8 y;
    WorldMapCursorPositionAccess *cursor = gWorldMap->cursor;
    if (Touch_GetPos(&x, &y) != 0) {
        if (HitRects_HasOtherHitAt(0, x, y) == 0) {
            s32 ax = cursor->x + gWorldMap->areaOffsetX;
            s32 ay = cursor->y + gWorldMap->areaOffsetY;
            s32 cx = ax / 4096;
            s32 cy = ay / 4096;
            s32 touchX = x;
            s32 touchY;
            s32 l = cx - 8;
            s32 t = cy - 8;
            s32 boxRight = l + 16;
            s32 boxBottom = t + 16;
            s32 insideCursorBox;
            touchY = y;
            if (touchX < l || touchX > boxRight) {
                insideCursorBox = 0;
            } else if (touchY < t || touchY > boxBottom) {
                insideCursorBox = 0;
            } else {
                insideCursorBox = 1;
            }
            if (!insideCursorBox) {
                if (touchX > cx) {
                    flags |= 0x10;
                } else if (touchX < cx) {
                    flags |= 0x20;
                }
                if (touchY > cy) {
                    flags |= 0x80;
                } else if (touchY < cy) {
                    flags |= 0x40;
                }
            }
        }
    }
    return flags;
}
