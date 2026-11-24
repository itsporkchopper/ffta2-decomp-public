#include "types.h"

extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(void *r, s32 id);
extern u32 Unit_GetProperty(void *w, s32 id);
extern u32 Unit_TestFlagSafe(void *w, s32 id);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void func_0208a780(void *buf, void *base, s32 sz, s32 n, void *cmp);
extern s32 Unit_CompareBattleSlotIndices(void *a, void *b);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

static inline BOOL nzb(s32 a)
{
    switch (a) {
    default:
        return 1;
    case 0:
        return 0;
    }
}

static inline BOOL has(void *r, u32 m)
{
    return (Unit_GetProperty(r, 8) & m) != 0;
}

#pragma opt_lifetimes off
#pragma opt_common_subs off
u32 func_020b546c(s32 id)
{
    void *list[18];
    u8 buf[0x64];
    u8 *p;
    void *r;
    s32 i;
    s32 n;
    s32 a;
    s32 b;

    p = BattleSlot_GetArray();
    n = 0;
    MI_CpuFill8(list, 0, 0x48);
    i = 0;
    goto cond;
body:
    r = (void *)BattleSlot_GetProperty(p, 0x4a);
    if (isz(r)) {
        goto next;
    }
    if (id >= 0xfc) {
        a = 1;
        b = 1;
        if (Unit_TestFlagSafe(r, 1) == 0) {
            if (Unit_TestFlagSafe(r, 9) == 0) {
                b = 0;
            }
        }
        if (b == 0) {
            if (Unit_TestFlagSafe(r, 0xb) == 0) {
                a = 0;
            }
        }
        if (nzb(a)) {
            goto next;
        }
    }
    switch (id - 0xf8) {
    case 1:
    case 4:
        if (!has(r, 4)) {
            goto next;
        }
        if (has(r, 1)) {
            goto next;
        }
        if (has(r, 0x20)) {
            goto next;
        }
        return (u32)p;
    case 2:
    case 5:
        if (!has(r, 1)) {
            goto next;
        }
        if (has(r, 0x20)) {
            goto next;
        }
        if (has(r, 4)) {
            goto next;
        }
        list[n] = r;
        n++;
        goto next;
    case 0:
    case 3:
    case 6:
        if (has(r, 1)) {
            goto next;
        }
        if (has(r, 0x20)) {
            goto next;
        }
        if (!has(r, 4)) {
            list[n] = r;
            n++;
        }
        goto next;
    default:
        goto next;
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    if (n == 0) {
        return 0;
    }
    func_0208a780(buf, list, 4, n, Unit_CompareBattleSlotIndices);
    r = 0;
    if (id == 0xfa || id == 0xfd) {
        i = 0;
        goto c1;
    b1:
        if (has(list[i], 2)) {
            r = list[i];
            goto after1;
        }
        i++;
    c1:
        if (i < n) goto b1;
    }
after1:
    if (r == 0 && id == 0xf8) {
        i = 0;
        goto c2;
    b2:
        if (nzb(Unit_GetProperty(list[i], 4))) {
            r = list[i];
            goto after2;
        }
        i++;
    c2:
        if (i < n) goto b2;
    }
after2:
    if (r == 0) {
        r = list[0];
    }
    return Unit_GetProperty(r, 1);
}
