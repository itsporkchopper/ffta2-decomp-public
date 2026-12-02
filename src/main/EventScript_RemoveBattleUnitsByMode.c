#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty();
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_TestFlagSafe();
extern void Unit_RemoveFromBattleWithActor();
static inline BOOL z6(u32 unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL m8(u32 unit, u32 flagMask) { return (Unit_GetProperty(unit, 8) & flagMask) != 0; }
void EventScript_RemoveBattleUnitsByMode(u32 removalMode)
{
    BattleSlot *battleSlot;
    u32 unit;
    s32 i;
    s32 removeUnit;
    s32 unitFlagsBits0And2And5Clear;
    s32 unitFlagsBits0And2Clear;
    battleSlot = BattleSlot_GetArray();
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (!z6(unit)) {
        if (Unit_TestFlagSafe(unit, 1) == 0) {
            removeUnit = 0;
            switch (removalMode) {
            case 1:
                if (m8(unit, 1)) removeUnit = 1;
                break;
            case 2:
                if (m8(unit, 4)) removeUnit = 1;
                break;
            case 4:
                if (m8(unit, 0x20)) removeUnit = 1;
                break;
            case 0:
                unitFlagsBits0And2And5Clear = 0;
                unitFlagsBits0And2Clear = 0;
                if (!m8(unit, 1)) {
                    if (!m8(unit, 4)) unitFlagsBits0And2Clear = 1;
                }
                if (unitFlagsBits0And2Clear) {
                    if (!m8(unit, 0x20)) unitFlagsBits0And2And5Clear = 1;
                }
                if (unitFlagsBits0And2And5Clear) removeUnit = 1;
                break;
            }
            if (removeUnit) Unit_RemoveFromBattleWithActor(unit);
        }
    }
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
}
