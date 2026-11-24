#include "types.h"
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern u32 Unit_TestFlagSafe(u8 *o, u32 k);
extern s32 Unit_CompareAssignedNumbers(u32 *a, u32 *b);
extern void MI_CpuFill8(void *, u32, u32);
extern void func_0208a780(void *buf, void *base, s32 size, s32 n, s32 (*cmp)(u32 *, u32 *));
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL nz4(u8 *o) {
    return Unit_GetProperty(o, 4) != 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 func_020bb50c(u32 *out, s32 max, s32 mode) {
    u32 arr[24];
    u8 buf[100];
    u8 *o;
    s32 i;
    s32 n;
    s32 a;
    s32 b;
    o = UnitRoster_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    if (z(o)) goto next;
    a = 0;
    b = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) b = 1;
    }
    if (b != 0) {
        if (!has(o, 0x20)) a = 1;
    }
    if (a == 0) goto next;
    if (mode == 0) {
        if (has(o, 0x200)) goto next;
        if (Unit_TestFlagSafe(o, 1) != 0) goto next;
    } else if (mode == 2) {
        if (nz4(o)) goto next;
        if (has(o, 0x200)) goto next;
    }
    if (out != 0) out[n] = (u32)o;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    o += 0x11c;
cond:
    if (i < max) goto body;
end:
    if (out != 0 && mode != 1) {
        if (n > 2) {
            MI_CpuFill8(arr, 0, 0x60);
            if (n > 0x18) n = 0x18;
            i = 0;
            goto c1;
b1:
            arr[i] = out[i];
            i++;
c1:
            if (i < n) goto b1;
            func_0208a780(buf, arr, 4, n, Unit_CompareAssignedNumbers);
            i = 0;
            goto c2;
b2:
            out[i] = arr[i];
            i++;
c2:
            if (i < n) goto b2;
        }
    }
    return n;
}
