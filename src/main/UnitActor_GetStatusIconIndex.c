#pragma opt_strength_reduction off
#include "types.h"
extern u8 gUnitActorFirstStatusIconFlag[];
extern u8 gUnitActorFirstStatusIconIndex[];
extern u8 *SystemData_GetUnitFlagRecord(s32 idx);
extern u8 *Unit_GetBattleSlotProperty(void *w, s32 id);
s32 UnitActor_GetStatusIconIndex(u32 id, void *w)
{
    s32 i = 0;
    goto cond;
body:
    if (id == gUnitActorFirstStatusIconFlag[i * 3]) {
        if (id == 0x15) {
            u8 *a = SystemData_GetUnitFlagRecord(0x15);
            u8 *b = Unit_GetBattleSlotProperty(w, 0x40);
            u32 v;
            if (b == 0) {
                return -1;
            }
            v = b[a[7]];
            if (v <= 1) {
                return (s8)(u8)(gUnitActorFirstStatusIconIndex[i * 3] + 2);
            }
            if (v != 2) {
                return (s8)gUnitActorFirstStatusIconIndex[i * 3];
            }
            return (s8)(u8)(gUnitActorFirstStatusIconIndex[i * 3] + 1);
        }
        return (s8)gUnitActorFirstStatusIconIndex[i * 3];
    }
    i++;
cond:
    if (gUnitActorFirstStatusIconFlag[i * 3] != 0x49) {
        goto body;
    }
    return -1;
}
