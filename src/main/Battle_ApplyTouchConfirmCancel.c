#include "types.h"

extern s32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *x, u8 *y);
extern s32 HitRects_HasOtherHitAt(s32 self, s32 x, s32 y);
extern void MapCursor_GetScreenPosition(s16 *x, s16 *y);
extern s32 UiTextPanel_GetTouchStateById(s32 panelId);

typedef struct TouchConfirmPositions { u8 touchY, touchX; s16 cursorScreenY, cursorScreenX; } TouchConfirmPositions;

static inline s32 inb(s32 cursorScreenX, s32 cursorScreenY, TouchConfirmPositions *positions)
{
    s32 left = cursorScreenX - 0x10;
    s32 top = cursorScreenY - 8;
    s32 right = left + 0x20;
    s32 bottom = top + 0x10;
    s32 touchY = positions->touchY;
    s32 touchX = positions->touchX;
    if (touchX < left || touchX > right) return 0;
    if (touchY < top || touchY > bottom) return 0;
    return 1;
}

s32 Battle_ApplyTouchConfirmCancel(s32 pressedKeys)
{
    TouchConfirmPositions positions;

    if (Touch_GetFlags() & 2) {
        if (Touch_GetPos(&positions.touchX, &positions.touchY) != 0) {
            if (HitRects_HasOtherHitAt(0, positions.touchX, positions.touchY) == 0) {
                MapCursor_GetScreenPosition(&positions.cursorScreenX, &positions.cursorScreenY);
                if (inb(positions.cursorScreenX, positions.cursorScreenY, &positions) != 0) pressedKeys = 1;
            } else {
                if (UiTextPanel_GetTouchStateById(3) == 3) pressedKeys = 2;
            }
        }
    }
    return pressedKeys;
}
