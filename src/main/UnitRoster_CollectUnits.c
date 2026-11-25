#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u32 Unit_TestFlagSafe(u8 *o, u32 k);
extern s32 Unit_CompareAssignedNumbers(u32 *a, u32 *b);
extern void MI_CpuFill8(void *, u32, u32);
extern void Array_SortRecordsWithWorkspace(void *buf, void *base, s32 size, s32 n, s32 (*cmp)(u32 *, u32 *));
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL nz4(u8 *unit) {
    return Unit_GetProperty(unit, 4) != 0;
}
static inline BOOL has(u8 *unit, u32 m) {
    return (Unit_GetProperty(unit, 8) & m) != 0;
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 UnitRoster_CollectUnits(u32 *out, s32 max, s32 mode) {
    u32 sortableUnits[24];
    u8 sortScratch[100];
    u8 *unit;
    s32 i;
    s32 n;
    s32 a;
    s32 b;
    unit = UnitRoster_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    if (z(unit)) goto next;
    a = 0;
    b = 0;
    if (!has(unit, 1)) {
        if (!has(unit, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(unit, 0x20)) a = 1;
    }
    if (a == 0) goto next;
    if (mode == 0) {
        if (has(unit, 0x200)) goto next;
        if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    } else if (mode == 2) {
        if (nz4(unit)) goto next;
        if (has(unit, 0x200)) goto next;
    }
    if (out != 0) out[n] = (u32)unit;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    unit += 0x11c;
cond:
    if (i < max) goto body;
end:
    if (out != 0 && mode != 1) {
        if (n > 2) {
            MI_CpuFill8(sortableUnits, 0, 0x60);
            if (n > 0x18) n = 0x18;
            i = 0;
            goto c1;
b1:
            sortableUnits[i] = out[i];
            i++;
c1:
            if (i < n) goto b1;
            Array_SortRecordsWithWorkspace(sortScratch, sortableUnits, 4, n, Unit_CompareAssignedNumbers);
            i = 0;
            goto c2;
b2:
            out[i] = sortableUnits[i];
            i++;
c2:
            if (i < n) goto b2;
        }
    }
    return n;
}
