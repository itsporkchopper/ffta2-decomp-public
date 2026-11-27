#include "types.h"
extern s32 EventScript_IsEntryResultRosterFallbackRequested(void);
extern void EventScript_SetEntryResultRosterFallbackRequested(s32);
extern s32 UnitList_CollectUnits(u32, u32, void *, u32);
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(void *, u32);
static inline s32 z6(void *p) { return Unit_GetProperty(p, 6) == 0; }
static inline s32 f2(void *p) { return (Unit_GetProperty(p, 8) & 2) != 0; }
#pragma opt_lifetimes off
#pragma opt_common_subs off
void *UiWindow_SelectEntryResultUnit(s32 a0, s32 b)
{
    s32 a = a0;
    u32 s[6];
    s32 r5 = -1;
    u8 *r6 = 0;
    if (b == 0) {
        if (EventScript_IsEntryResultRosterFallbackRequested() != 0) {
            r5 = 0;
            EventScript_SetEntryResultRosterFallbackRequested(r5);
        }
    }
    if (r5 == -1) {
        r5 = UnitList_CollectUnits(1, a, s, 6);
    }
    a = 0;
    if (r5 == 0) {
        r6 = UnitRoster_GetArray();
        goto c1;
b1:
        if (z6(r6) != 0) goto nx;
        if (Unit_GetProperty(r6, 4) == 1) goto done;
nx:
        a++;
        r6 += 0x11c;
c1:
        if (a < 0x18) goto b1;
done:
        if (a < 0x18) return r6;
        return 0;
    }
    goto c2;
b2:
    if (f2((void *)s[a]) != 0) {
        r6 = (u8 *)s[a];
        goto fin;
    }
    a++;
c2:
    if (a < r5) goto b2;
fin:
    if (r6 == 0) r6 = (u8 *)s[0];
    return r6;
}
