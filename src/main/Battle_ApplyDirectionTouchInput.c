#include "types.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *, u8 *);
extern u32 HitRects_HasOtherHitAt(u32, u32, u32);
extern void UnitActor_GetTilePosition(u32, u8 *, u8 *);
extern void Map_GetTileInputScreenPosition(u32, u32, s16 *, s16 *);
extern void MapCursor_GetScreenPosition(s16 *, s16 *);
extern u32 UiTextPanel_GetTouchStateById(u32);
u32 Battle_ApplyDirectionTouchInput(u32 r7, u32 r8, u8 *r6, u8 *r5)
{
    u32 r4;
    u8 s3, s2, s1, s0;
    s16 s6, s4;
    r4 = Touch_GetFlags();
    if ((r4 & 7) == 0) goto end;
    if (Touch_GetPos(&s3, &s2) == 0) goto end;
    if (HitRects_HasOtherHitAt(0, s3, s2) != 0) goto hi;
    if (r8 != 0) {
        UnitActor_GetTilePosition(r8, &s1, &s0);
        Map_GetTileInputScreenPosition(s1, s0, &s6, &s4);
    } else {
        MapCursor_GetScreenPosition(&s6, &s4);
    }
    if (s3 > s6) {
        if (s2 > s4) {
            *r6 = 2;
            r7 = 0x10;
        } else {
            *r6 = 3;
            r7 = 0x40;
        }
    } else {
        if (s2 > s4) {
            *r6 = 0;
            r7 = 0x80;
        } else {
            *r6 = 1;
            r7 = 0x20;
        }
    }
    if ((r4 & 4) != 0) {
        *r5 = *r6;
        goto end;
    }
    if ((r4 & 2) != 0) {
        if (*r5 == *r6) r7 = 1;
    }
    goto end;
hi:
    if ((r4 & 2) != 0) {
        if (UiTextPanel_GetTouchStateById(3) == 3) r7 = 2;
    }
end:
    return r7;
}
