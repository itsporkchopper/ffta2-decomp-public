#include "unit.h"
#include "battle_slot.h"

extern BattleSlot *BattleSlot_GetArray(void);
extern Unit *BattleSlot_GetProperty(void *, s32);
extern u32 Unit_GetProperty(void *, s32);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL t1(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }

void Battle_MarkEligibleUnitsForEntryPlacement(void)
{
    BattleSlot *battleSlot;
    Unit *unit;
    s32 i;
    s32 eligible;
    s32 unitFlagsBits0And2Clear;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    {
        unit = BattleSlot_GetProperty(battleSlot, 0x4a);
        if (z6(unit)) goto next;
        if (t20(unit)) goto next;
        eligible = 0;
        unitFlagsBits0And2Clear = 0;
        if (!t1(unit)) {
            if (!t4(unit)) unitFlagsBits0And2Clear = 1;
        }
        if (unitFlagsBits0And2Clear) {
            if (!t20(unit)) eligible = 1;
        }
        if (eligible) {
            unit->flags |= 0x800;
        }
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
