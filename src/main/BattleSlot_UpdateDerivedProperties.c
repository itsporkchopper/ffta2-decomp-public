#include "types.h"

typedef struct U U;

typedef struct {
    u8 p0[0xf];
    u8 ff;
    u16 f10;
    u8 p12[0x44 - 0x12];
    u8 f44, f45, f46, f47;
} BattleSlotDerivedView;

extern u32 Unit_GetProperty(U *u, u32 n);
extern U *BattleSlot_GetProperty(void *p, u32 n);
extern s32 Unit_TestFlagSafe(U *u, u32 n);
extern u16 Unit_CalculateDerivedProperty(U *u, u16 *arr, s32 kind);
extern u32 SaveData_GetByteVariable(u32 n);

static inline BOOL z6(U *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL tm(U *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void BattleSlot_UpdateDerivedProperties(BattleSlotDerivedView *battleSlot)
{
    U *unit;
    u32 a;
    u32 b;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;

    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z6(unit)) return;
    if (tm(unit, 0x40)) return;
    battleSlot->f44 = Unit_CalculateDerivedProperty(unit, 0, 0x5b);
    if (Unit_TestFlagSafe(unit, 0xb) != 0) battleSlot->f44 = 1;
    battleSlot->f45 = Unit_CalculateDerivedProperty(unit, 0, 0x5c);
    a = (u8)Unit_CalculateDerivedProperty(unit, 0, 0x5e);
    b = (u8)Unit_CalculateDerivedProperty(unit, 0, 0x5d);
    r7 = b;
    if (Unit_TestFlagSafe(unit, 0x37) != 0) {
        a = (u8)(a + 1);
        r7 = (u8)(r7 + 1);
    }
    r9 = 0;
    r8 = 1;
    r10 = 0;
    if (!tm(unit, 1)) {
        if (!tm(unit, 4)) r10 = 1;
    }
    if (r10) {
        if (!tm(unit, 0x20)) r9 = 1;
    }
    if (r9 == 0) {
        if (Unit_GetProperty(unit, 4) != 2) r8 = 0;
    }
    if (r8) {
        if (SaveData_GetByteVariable(0x171) == 0x15) {
            r7 = (u8)(r7 + 1);
        } else if (SaveData_GetByteVariable(0x171) == 0x16) {
            r7 = (u8)(r7 + 2);
        }
    }
    battleSlot->f46 = a;
    battleSlot->f47 = a + 1;
    battleSlot->ff = r7;
    battleSlot->f10 = Unit_CalculateDerivedProperty(unit, 0, 0x11);
}
