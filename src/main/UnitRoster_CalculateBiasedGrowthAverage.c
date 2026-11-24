#pragma opt_lifetimes off
#include "types.h"

extern s32 Unit_GetProperty(void *o, s32 n);
extern u8 *UnitRoster_GetArray(void);
extern s32 _s32_div_f(s32 a, s32 b);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

u8 UnitRoster_CalculateBiasedGrowthAverage(u32 flags)
{
    u8 *rosterUnit;
    s32 i;
    s32 sum;
    s32 cnt;

    rosterUnit = UnitRoster_GetArray();
    sum = 0;
    cnt = 0;
    i = 0;

    goto cond;
body:

        if (!z6(rosterUnit)) {
            if (!t20(rosterUnit)) {
                sum += Unit_GetProperty(rosterUnit, 0xe);
                cnt++;
            }
        }
    
    i++;
    rosterUnit += 0x11c;
cond:
    if (i < 0x18) goto body;
    if (cnt == 0) {
        sum = 1;
    } else {
        sum = _s32_div_f(sum, cnt);
    }
    if (flags & 4) {
        sum += 2;
    } else if (flags & 2) {
        sum += 3;
    } else if (flags & 1) {
        sum += 1;
    }
    if (sum > 99) {
        sum = 99;
    }
    return sum;
}
