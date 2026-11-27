#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL one(u8 *o) {
    return Unit_GetProperty(o, 4) == 1;
}
#pragma opt_strength_reduction off
u32 UnitRoster_GetSaveSummaryGrowthStage(void) {
    u8 *o = UnitRoster_GetArray();
    s32 i = 0;
    goto cond;
body:
    if (!z(o) && one(o)) return Unit_GetProperty(o, 0xe) & 0xff;
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
    return 1;
}
