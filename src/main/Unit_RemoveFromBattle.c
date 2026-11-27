#include "types.h"
#pragma opt_propagation off

typedef struct {
    void *battleSlot;
    u8 battleSlotIndexPlusOne;
    u8 p5[3];
    u8 f8;
    u8 p9;
    u16 fa;
    u8 pc[0x28 - 0xc];
    u8 f28[12];
    u16 f34;
    u16 f36;
    u16 f38;
} UnitBattleRemovalView;

typedef struct {
    u32 pad : 9;
    s32 f : 1;
} W;

extern u32 Unit_GetProperty(void *u, u32 n);
extern s32 Unit_TestFlagSafe(void *u, u32 n);
extern W *SaveData_GetSecondaryBlockThunk(void);
extern void Battle_RemoveUnitPointer(UnitBattleRemovalView *a);
extern void Unit_ClearBattleRelations(UnitBattleRemovalView *a);
extern void Unit_ClearAdjacentTileFlagCodes(UnitBattleRemovalView *a);
extern void BattleSlot_ClearRecord(void *t);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 EventScript_GetSceneCheckResult(void);
extern void Unit_ClearRecord(UnitBattleRemovalView *a);

static inline BOOL nzb(u32 v)
{
    return v != 0;
}

static inline BOOL tm(void *u, u32 m)
{
    return (Unit_GetProperty(u, 8) & m) != 0;
}

void Unit_RemoveFromBattle(UnitBattleRemovalView *unit)
{
    void *battleSlot;
    u32 savedBattleSlotIndexPlusOne;
    u32 x;
    u32 r6;
    u32 r7;

    if (unit == 0) return;
    battleSlot = (void *)Unit_GetProperty(unit, 1);
    if (SaveData_GetSecondaryBlockThunk()->f) {
        Battle_RemoveUnitPointer(unit);
        return;
    }
    Unit_ClearBattleRelations(unit);
    x = 0;
    if (tm(unit, 0x20)) {
        if (tm(unit, 0x1000)) x = 1;
    }
    if (x) Unit_ClearAdjacentTileFlagCodes(unit);
    if (battleSlot != 0) {
        BattleSlot_ClearRecord(battleSlot);
        unit->battleSlot = 0;
    }
    savedBattleSlotIndexPlusOne = unit->battleSlotIndexPlusOne;
    r6 = 0;
    unit->battleSlotIndexPlusOne = 0;
    unit->f8 = 0;
    unit->fa &= ~0x508;
    r7 = r6;
    if (!tm(unit, 1)) {
        if (!tm(unit, 4)) r7 = 1;
    }
    if (r7) {
        if (!tm(unit, 0x20)) r6 = 1;
    }
    if (r6) {
        if (!tm(unit, 0x10)) {
            if (EventScript_GetSceneCheckResult() == 2) unit->fa &= ~0x800;
            if (tm(unit, 0x800)) {
                r7 = r6 = 1;
                if (!Unit_TestFlagSafe(unit, 1)) {
                    if (!Unit_TestFlagSafe(unit, 9)) r7 = 0;
                }
                if (!r7) {
                    if (!Unit_TestFlagSafe(unit, 0xb)) r6 = 0;
                }
                if (nzb(r6)) unit->f34 = 1;
                unit->battleSlotIndexPlusOne = savedBattleSlotIndexPlusOne;
            } else {
                unit->f34 = unit->f36;
                unit->f38 = 0;
            }
            MI_CpuFill8(unit->f28, 0, 12);
        }
    }
    Battle_RemoveUnitPointer(unit);
    if (tm(unit, 0x10) || tm(unit, 0x40)) Unit_ClearRecord(unit);
}
