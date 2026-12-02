#include "save_data.h"

extern u8 EventScript_GetEntryDataHeaderValue(s32);
extern BattleSlot *BattleSlot_GetArray(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void *BattleSlot_GetProperty(void *, s32);
extern u32 Unit_GetProperty(void *, s32);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t40(void *unit) { return (Unit_GetProperty(unit, 8) & 0x40) != 0; }
static inline BOOL nz4(void *unit) { return Unit_GetProperty(unit, 4) != 0; }
static inline BOOL t1(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

u32 Battle_GetEntryUnitPlacementLimit(void)
{
    u32 placementLimit = EventScript_GetEntryDataHeaderValue(1) & 0xff;
    BattleSlot *battleSlot = BattleSlot_GetArray();
    s32 i;
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.bit14) {
        i = 0;
        goto cond;
    body:
        {
            void *unit = BattleSlot_GetProperty(battleSlot, 0x4a);
            s32 unitFlagsBits0And2And5Clear, unitFlagsBits0And2Clear;
            if (z6(unit)) goto next;
            if (t40(unit)) goto next;
            if (!nz4(unit)) goto next;
            unitFlagsBits0And2And5Clear = 0;
            unitFlagsBits0And2Clear = 0;
            if (!t1(unit)) {
                if (!t4(unit)) unitFlagsBits0And2Clear = 1;
            }
            if (unitFlagsBits0And2Clear) {
                if (!t20(unit)) unitFlagsBits0And2And5Clear = 1;
            }
            if (unitFlagsBits0And2And5Clear) {
                if (placementLimit > 1) placementLimit = (placementLimit - 1) & 0xff;
            }
        }
    next:
        i++;
        battleSlot++;
    cond:
        if (i < 0x12) goto body;
    }
    return placementLimit;
}
