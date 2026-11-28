#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u32 o, u32 m);
extern s32 Unit_GetBattleSlotProperty(u32 o, u32 k);
extern void MI_CpuFill8(void *, u32, u32);
static inline BOOL z(u32 o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 UnitList_CollectUnitsWithHighestSlotPercentAtLeastFifty(u32 *out, s32 max) {
    u32 arr[12];
    s32 f;
    u8 *p;
    u32 o;
    s32 n;
    s32 n2;
    s32 i;
    s32 best;
    s32 b;
    p = BattleSlot_GetArray();
    n = 0;
    n2 = 0;
    best = -1;
    MI_CpuFill8(arr, 0, 0x30);
    if (max > 12) max = 12;
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto next;
    f = 0;
    b = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(o, 0x20)) f = 1;
    }
    if (f == 0) goto next;
    arr[n] = o;
    n++;
    if (n > 12) {
        n = max;
        goto end;
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
end:
    i = 0;
    goto c1;
b1:
    {
        s32 v = Unit_GetBattleSlotProperty(arr[i], 0x35);
        if (best < v) best = v;
    }
    i++;
c1:
    if (i < n) goto b1;
    if (best < 0x32) goto done;
    i = 0;
    goto c2;
b2:
    o = arr[i];
    if (Unit_GetBattleSlotProperty(o, 0x35) < best) goto n2;
    if (out != 0) out[n2] = o;
    n2++;
    if (n2 > max) {
        n2 = max;
        goto done;
    }
n2:
    i++;
c2:
    if (i < n) goto b2;
done:
    return n2;
}
