#include "world_map_state.h"
extern WorldMapState *gWorldMap;
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(u32 self, u32 x, u32 y);
u16 WorldMap_AddAreaMapTouchDirectionKeys(u16 flags)
{
    u8 x;
    u8 y;
    WorldMapEffectSlot *cursor = gWorldMap->cursorEffectSlot;
    if (Touch_GetPos(&x, &y) != 0) {
        if (HitRects_HasOtherHitAt(0, x, y) == 0) {
            s32 cursorAreaX = cursor->positionX + gWorldMap->areaTranslationX;
            s32 cursorAreaY = cursor->positionY + gWorldMap->areaTranslationY;
            s32 cursorScreenX = cursorAreaX / 4096;
            s32 cursorScreenY = cursorAreaY / 4096;
            s32 touchX = x;
            s32 touchY;
            s32 boxLeft = cursorScreenX - 8;
            s32 boxTop = cursorScreenY - 8;
            s32 boxRight = boxLeft + 16;
            s32 boxBottom = boxTop + 16;
            s32 insideCursorBox;
            touchY = y;
            if (touchX < boxLeft || touchX > boxRight) {
                insideCursorBox = 0;
            } else if (touchY < boxTop || touchY > boxBottom) {
                insideCursorBox = 0;
            } else {
                insideCursorBox = 1;
            }
            if (!insideCursorBox) {
                if (touchX > cursorScreenX) {
                    flags |= 0x10;
                } else if (touchX < cursorScreenX) {
                    flags |= 0x20;
                }
                if (touchY > cursorScreenY) {
                    flags |= 0x80;
                } else if (touchY < cursorScreenY) {
                    flags |= 0x40;
                }
            }
        }
    }
    return flags;
}
