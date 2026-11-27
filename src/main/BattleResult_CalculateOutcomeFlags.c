#include "types.h"
typedef struct {
    u32 flags;
    s32 f4;
    s32 f8;
    u8 pad[0x1c];
    u32 f28_0 : 4;
    u32 on : 1;
} E;
extern void BattleResult_SumTargetValueChanges(E *, s32, s16 *, s16 *);
extern s32 BitArray_Test(void *, s32);
extern s32 BattleResult_HasUnitFlagAdditionBits(E *);
extern s32 BattleResult_HasUnitFlagRemovalBits(E *);
extern s32 SystemData_TestTable20Record204EvenBit(s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
u32 BattleResult_CalculateOutcomeFlags(E *e, s32 n, s32 z)
{
    s32 i, k;
    u32 r;
    s32 sum;
    s16 t;
    E *p;
    s16 x, y;
    u32 fl;
    BattleResult_SumTargetValueChanges(e, n, &x, &y);
    t = 0;
    if (x > 0) t = t + x;
    sum = 0;
    if (y > 0) t = t + y;
    r = sum;
    i = sum;
    goto cond;
body:
    p = (E *)((u8 *)e + i * 0x2c);
    sum += p->f4;
    if (*(u32 *)((u8 *)e + i * 0x2c) & 0x4000) {
        r = 2;
        goto next;
    }
    if (*(u32 *)((u8 *)e + i * 0x2c) & 1) {
        if (*(s32 *)((u8 *)e + 8 + i * 0x2c) > 0) r = (r & ~7) | 9;
        else if (*(s32 *)((u8 *)e + 8 + i * 0x2c) < 0) r = (r & ~7) | 2;
        r |= 8;
    }
    if (*(u32 *)((u8 *)e + i * 0x2c) & 2) {
        if (*(s32 *)((u8 *)e + 8 + i * 0x2c) < 0) r = (r & ~7) | 1;
        else if (*(s32 *)((u8 *)e + 8 + i * 0x2c) > 0) r = (r & ~7) | 2;
    }
    if (*(u32 *)((u8 *)e + i * 0x2c) & 4) r |= 0x100;
    if (*(u32 *)((u8 *)e + i * 0x2c) & 8) r |= 0x200;
    if ((*(u32 *)((u8 *)e + i * 0x2c) & 4) && (*(u32 *)((u8 *)e + i * 0x2c) & 8)) r |= 0x1000;
    if (BitArray_Test((u8 *)p + 0x1c, 0x3b)) r |= 0x400;
    if (p->on) r |= 0x20;
    fl = p->flags;
    if ((fl & 0x8000) || (fl & 0x20000) || (fl & 0x10000) || (fl & 0x1000) || (fl & 0x40)) r |= 0x40;
    if (BattleResult_HasUnitFlagAdditionBits(p)) {
        k = 0;
        goto c1;
b1:
        if (BitArray_Test((u8 *)p + 0x1c, k)) {
            if (SystemData_TestTable20Record204EvenBit(k) || k == 0x35) r |= 0x40;
            else r |= 0x80;
            goto d1;
        }
        k++;
c1:
        if (k < 0x49) goto b1;
d1:;
    }
    if (t <= 0 && !(r & 0xc0) && BattleResult_HasUnitFlagRemovalBits(p)) {
        k = 0;
        goto c2;
b2:
        if (BitArray_Test((u8 *)p + 0x10, k)) {
            if (SystemData_TestTable20Record204EvenBit(k)) r |= 0x880;
            else r |= 0x40;
            goto d2;
        }
        k++;
c2:
        if (k < 0x49) goto b2;
d2:;
    }
next:
    i++;
cond:
    if (i < n) goto body;
    if (z == 0 && sum == 0) return 0;
    return r;
}
