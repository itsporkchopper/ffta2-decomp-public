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
u32 BattleResult_CalculateOutcomeFlags(E *effectResults, s32 effectResultCount, s32 z)
{
    s32 i, k;
    u32 outcomeFlags;
    s32 sum;
    s16 t;
    E *effectResult;
    s16 x, y;
    u32 effectResultFlags;
    BattleResult_SumTargetValueChanges(effectResults, effectResultCount, &x, &y);
    t = 0;
    if (x > 0) t = t + x;
    sum = 0;
    if (y > 0) t = t + y;
    outcomeFlags = sum;
    i = sum;
    goto cond;
body:
    effectResult = (E *)((u8 *)effectResults + i * 0x2c);
    sum += effectResult->f4;
    if (*(u32 *)((u8 *)effectResults + i * 0x2c) & 0x4000) {
        outcomeFlags = 2;
        goto next;
    }
    if (*(u32 *)((u8 *)effectResults + i * 0x2c) & 1) {
        if (*(s32 *)((u8 *)effectResults + 8 + i * 0x2c) > 0) outcomeFlags = (outcomeFlags & ~7) | 9;
        else if (*(s32 *)((u8 *)effectResults + 8 + i * 0x2c) < 0) outcomeFlags = (outcomeFlags & ~7) | 2;
        outcomeFlags |= 8;
    }
    if (*(u32 *)((u8 *)effectResults + i * 0x2c) & 2) {
        if (*(s32 *)((u8 *)effectResults + 8 + i * 0x2c) < 0) outcomeFlags = (outcomeFlags & ~7) | 1;
        else if (*(s32 *)((u8 *)effectResults + 8 + i * 0x2c) > 0) outcomeFlags = (outcomeFlags & ~7) | 2;
    }
    if (*(u32 *)((u8 *)effectResults + i * 0x2c) & 4) outcomeFlags |= 0x100;
    if (*(u32 *)((u8 *)effectResults + i * 0x2c) & 8) outcomeFlags |= 0x200;
    if ((*(u32 *)((u8 *)effectResults + i * 0x2c) & 4) && (*(u32 *)((u8 *)effectResults + i * 0x2c) & 8)) outcomeFlags |= 0x1000;
    if (BitArray_Test((u8 *)effectResult + 0x1c, 0x3b)) outcomeFlags |= 0x400;
    if (effectResult->on) outcomeFlags |= 0x20;
    effectResultFlags = effectResult->flags;
    if ((effectResultFlags & 0x8000) || (effectResultFlags & 0x20000) || (effectResultFlags & 0x10000) || (effectResultFlags & 0x1000) || (effectResultFlags & 0x40)) outcomeFlags |= 0x40;
    if (BattleResult_HasUnitFlagAdditionBits(effectResult)) {
        k = 0;
        goto c1;
b1:
        if (BitArray_Test((u8 *)effectResult + 0x1c, k)) {
            if (SystemData_TestTable20Record204EvenBit(k) || k == 0x35) outcomeFlags |= 0x40;
            else outcomeFlags |= 0x80;
            goto d1;
        }
        k++;
c1:
        if (k < 0x49) goto b1;
d1:;
    }
    if (t <= 0 && !(outcomeFlags & 0xc0) && BattleResult_HasUnitFlagRemovalBits(effectResult)) {
        k = 0;
        goto c2;
b2:
        if (BitArray_Test((u8 *)effectResult + 0x10, k)) {
            if (SystemData_TestTable20Record204EvenBit(k)) outcomeFlags |= 0x880;
            else outcomeFlags |= 0x40;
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
    if (i < effectResultCount) goto body;
    if (z == 0 && sum == 0) return 0;
    return outcomeFlags;
}
