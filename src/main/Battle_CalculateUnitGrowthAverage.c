#include "battle_slot.h"
#include "unit.h"

extern s32 Unit_GetProperty(void *unit, s32 propertyId);
extern BattleSlot *BattleSlot_GetArray(void);
extern void *BattleSlot_GetProperty(void *battleSlot, s32 propertyId);
extern s32 _s32_div_f(s32 dividend, s32 divisor);

static inline BOOL z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline BOOL t1(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(void *unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
static inline BOOL t20(void *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

u8 Battle_CalculateUnitGrowthAverage(void)
{
    BattleSlot *battleSlot;
    void *unit;
    s32 i;
    s32 sum;
    s32 eligibleUnitCount;
    s32 eligible;
    s32 unitFlagsBits0And2Clear;

    battleSlot = BattleSlot_GetArray();
    sum = 0;
    eligibleUnitCount = 0;
    i = 0;

    goto cond;
body:

        unit = BattleSlot_GetProperty(battleSlot, 0x4a);
        if (!z6(unit)) {
            eligible = 0;
            unitFlagsBits0And2Clear = 0;
            if (!t1(unit)) {
                if (!t4(unit)) {
                    unitFlagsBits0And2Clear = 1;
                }
            }
            if (unitFlagsBits0And2Clear != 0) {
                if (!t20(unit)) {
                    eligible = 1;
                }
            }
            if (eligible != 0) {
                sum += Unit_GetProperty(unit, 0xe);
                eligibleUnitCount++;
            }
        }
    
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
    if (eligibleUnitCount == 0) {
        sum = 1;
    } else {
        sum = sum / eligibleUnitCount;
    }
    if (sum > 99) sum = 99;
    return sum;
}
