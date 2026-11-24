#include "types.h"
#pragma opt_propagation off
#pragma opt_lifetimes off

typedef struct U U;

typedef struct {
    u32 pad : 14;
    s32 f : 1;
} W;

extern u32 Unit_GetProperty(U *u, u32 n);
extern s32 Unit_TestFlagSafe(U *u, u32 n);
extern U *BattleSlot_GetProperty(void *p, u32 n);
extern u8 *BattleSlot_GetArray(void);
extern W *func_020bca7c(void);

static inline BOOL z6(U *u)
{
    return Unit_GetProperty(u, 6) == 0;
}

static inline BOOL nzb(u32 v)
{
    return v != 0;
}

static inline BOOL tm(U *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

static inline BOOL nz4(U *u)
{
    return Unit_GetProperty(u, 4) != 0;
}

s32 func_020ba3b4(u32 arg, s32 a1, s32 a2, s32 a3)
{
    u32 m10;
    u32 m1;
    u32 m4;
    u32 m2;
    u32 m8;
    u8 *p;
    U *u;
    s32 cnt;
    s32 i;
    u32 r9;
    u32 r10;
    p = BattleSlot_GetArray();
    m4 = arg & 4;
    i = cnt = 0;
    m8 = arg & 8;
    m2 = arg & 2;
    m1 = arg & 1;
    m10 = arg & 0x10;
    goto cond;
body:
    u = BattleSlot_GetProperty(p, 0x4a);
    if (z6(u)) goto next;
    if (tm(u, 0x40)) goto next;
    if (a1 != 0) {
        if (Unit_TestFlagSafe(u, 1)) goto next;
    }
    if (a2 != 0) {
        r10 = r9 = 1;
        if (!Unit_TestFlagSafe(u, 1)) {
            if (!Unit_TestFlagSafe(u, 9)) r10 = 0;
        }
        if (!r10) {
            if (!Unit_TestFlagSafe(u, 0xb)) r9 = 0;
        }
        if (nzb(r9)) goto next;
    }
    if (a3 != 0) {
        if (Unit_TestFlagSafe(u, 2)) goto next;
    }
    if (m8 != 0) {
        if (tm(u, 1)) {
            if (tm(u, 2)) cnt++;
        }
    } else if (m2 != 0) {
        if (tm(u, 1)) cnt++;
    }
    if (m4 != 0) {
        if (tm(u, 4)) cnt++;
    }
    if (m1 != 0) {
        if (func_020bca7c()->f) {
            if (nz4(u)) goto s10;
            {
            r9 = 0;
            r10 = 0;
            if (!tm(u, 1)) {
                if (!tm(u, 4)) r10 = 1;
            }
            if (r10) {
                if (!tm(u, 0x20)) r9 = 1;
            }
            if (r9 != 0) cnt++;
            }
        } else {
            {
            r9 = 0;
            r10 = 0;
            if (!tm(u, 1)) {
                if (!tm(u, 4)) r10 = 1;
            }
            if (r10) {
                if (!tm(u, 0x20)) r9 = 1;
            }
            if (r9 != 0) cnt++;
            }
        }
    }
s10:
    if (m10 != 0) {
        r9 = 0;
        if (tm(u, 0x20)) {
            if (tm(u, 0x80)) r9 = 1;
        }
        if (r9 != 0) cnt++;
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    return cnt;
}
