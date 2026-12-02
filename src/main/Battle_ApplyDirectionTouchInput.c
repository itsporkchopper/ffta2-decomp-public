#include "types.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *, u8 *);
extern u32 HitRects_HasOtherHitAt(u32, u32, u32);
extern void UnitActor_GetTilePosition(u32, u8 *, u8 *);
extern void Map_GetTileInputScreenPosition(u32, u32, s16 *, s16 *);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern u32 UiTextPanel_GetTouchStateById(u32);
u32 Battle_ApplyDirectionTouchInput(u32 fallbackInputMask, u32 unitActor, u8 *requestedDirectionOut, u8 *touchAnchorDirectionInOut)
{
    u32 touchFlags;
    u8 touchX, touchY, actorTileX, actorTileY;
    s16 referenceScreenX, referenceScreenY;
    touchFlags = Touch_GetFlags();
    if ((touchFlags & 7) == 0) goto end;
    if (Touch_GetPos(&touchX, &touchY) == 0) goto end;
    if (HitRects_HasOtherHitAt(0, touchX, touchY) != 0) goto hi;
    if (unitActor != 0) {
        UnitActor_GetTilePosition(unitActor, &actorTileX, &actorTileY);
        Map_GetTileInputScreenPosition(actorTileX, actorTileY, &referenceScreenX, &referenceScreenY);
    } else {
        MapCursor_GetScreenPosition(&referenceScreenX, &referenceScreenY);
    }
    if (touchX > referenceScreenX) {
        if (touchY > referenceScreenY) {
            *requestedDirectionOut = 2;
            fallbackInputMask = 0x10;
        } else {
            *requestedDirectionOut = 3;
            fallbackInputMask = 0x40;
        }
    } else {
        if (touchY > referenceScreenY) {
            *requestedDirectionOut = 0;
            fallbackInputMask = 0x80;
        } else {
            *requestedDirectionOut = 1;
            fallbackInputMask = 0x20;
        }
    }
    if ((touchFlags & 4) != 0) {
        *touchAnchorDirectionInOut = *requestedDirectionOut;
        goto end;
    }
    if ((touchFlags & 2) != 0) {
        if (*touchAnchorDirectionInOut == *requestedDirectionOut) fallbackInputMask = 1;
    }
    goto end;
hi:
    if ((touchFlags & 2) != 0) {
        if (UiTextPanel_GetTouchStateById(3) == 3) fallbackInputMask = 2;
    }
end:
    return fallbackInputMask;
}
