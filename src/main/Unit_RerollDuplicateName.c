#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 p0[0xc];
    u16 nameMessageAndFlag;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern U *UnitRoster_GetArray(void);
extern U *BattleSlot_GetArray(void);
extern U *BattleSlot_GetProperty(U *q, u32 n);
extern s32 Unit_CheckGeneratedNameCollision(U *a, U *b);
extern u16 Unit_GenerateNameMessageId(U *u);

static inline BOOL z6(U *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nz4(U *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

void Unit_RerollDuplicateName(U *unit, s32 includeBattleUnits)
{
    u16 otherNameMessages[0x2a];
    s32 comparisonResult;
    U *battleUnit;
    s32 k;
    U *rosterUnit;
    s32 i;
    u8 *battleSlotCursor;
    s32 cnt;
    s32 found;
    u16 candidateNameMessageId;

    cnt = 0;
    found = 0;
    if (z6(unit)) return;
    if (nz4(unit)) return;
    if (unit->nameMessageAndFlag & 0x8000) return;
    MI_CpuFill8(otherNameMessages, 0, 0x54);
    rosterUnit = UnitRoster_GetArray();
    i = 0;
    goto c1;
b1:
    comparisonResult = Unit_CheckGeneratedNameCollision(unit, rosterUnit);
    if (comparisonResult == 1) {
        found = 1;
    } else if (comparisonResult == 0) {
        otherNameMessages[cnt] = Unit_GetProperty(rosterUnit, 9);
        cnt++;
    }
    i++;
    rosterUnit = (U *)((u8 *)rosterUnit + 0x11c);
c1:
    if (i < 0x18) goto b1;
    if (includeBattleUnits != 0) {
        battleSlotCursor = (u8 *)BattleSlot_GetArray();
        i = 0;
        goto c2;
    b2:
        battleUnit = BattleSlot_GetProperty((U *)battleSlotCursor, 0x4a);
        comparisonResult = Unit_CheckGeneratedNameCollision(unit, battleUnit);
        if (comparisonResult == 1) {
            found = 1;
        } else if (comparisonResult == 0) {
            otherNameMessages[cnt] = Unit_GetProperty(battleUnit, 9);
            cnt++;
        }
        i++;
        battleSlotCursor += 0x48;
    c2:
        if (i < 0x12) goto b2;
    }
    if (found == 0) return;
    k = 0;
    goto c3;
b3:
    candidateNameMessageId = Unit_GenerateNameMessageId(unit);
    found = 0;
    i = 0;
    goto c4;
b4:
    if (candidateNameMessageId == otherNameMessages[i]) {
        found = 1;
        goto e4;
    }
    i++;
c4:
    if (i < cnt) goto b4;
e4:
    if (found == 0) {
        unit->nameMessageAndFlag = candidateNameMessageId;
        return;
    }
    k++;
c3:
    if (k < 0x2a) goto b3;
    unit->nameMessageAndFlag = Unit_GenerateNameMessageId(unit);
}
