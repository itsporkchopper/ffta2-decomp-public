#include "types.h"

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 UnitActor_FindUnitAtTile(u8 *, u32, u32);

s32 Battle_CollectContiguousUnitsAlongTileStep(u8 *a, s32 key, s32 *arr, s32 unused, s32 pdx, s32 pdy)
{
    s8 x = Unit_GetBattleSlotProperty(key, 0x2e) + *(s8 *)&pdx;
    s8 y = Unit_GetBattleSlotProperty(key, 0x2f) + *(s8 *)&pdy;
    s32 n = 0;
    s32 r;
    s32 i;
    s32 add;
    s32 t;
    for (;;) {
        r = UnitActor_FindUnitAtTile(a + 0x1b8 + 0x9c00, (u8)x, (u8)y);
        if (r == 0) break;
        if (r != key) {
            add = 1;
            i = 0;
            goto cond;
        body:
            t = arr[i];
            if (t == r) {
                add = 0;
                goto done;
            }
            i++;
        cond:
            if (i < n) goto body;
        done:
            if (add) {
                arr[n] = r;
                n++;
            }
        }
        x += *(s8 *)&pdx;
        y += *(s8 *)&pdy;
    }
    return n;
}
