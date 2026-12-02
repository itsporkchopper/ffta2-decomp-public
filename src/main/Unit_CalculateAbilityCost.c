#include "ability_data.h"
#include "unit.h"


extern s32 Unit_GetProperty(s32 unit, s32 n);
extern s32 SaveData_GetByteVariable(s32 x);

static inline BOOL t1(s32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(s32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
static inline BOOL t8(s32 unit) { return (Unit_GetProperty(unit, 8) & 8) != 0; }
static inline BOOL t20(s32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }

s32 Unit_CalculateAbilityCost(s32 unit, s32 abilityId)
{
    AbilityDataRecord *abilityRecord;
    u32 equippedAbilityId;
    s32 cost;
    s32 baseCost;
    s32 s6, s7, s8;

    abilityRecord = AbilityData_GetRecord(abilityId);
    equippedAbilityId = (u16)Unit_GetProperty(unit, 0x29);
    cost = 0;
    if (abilityRecord != 0 && (baseCost = abilityRecord->baseCost) != 0) {
        cost = baseCost;
        if (equippedAbilityId == 0x357) {
            cost = baseCost << 1;
        } else if (equippedAbilityId == 0x35e) {
            cost = baseCost >> 1;
        } else if (equippedAbilityId == 0x36a) {
            cost = baseCost << 1;
        }
        if (t8(unit)) {
            s7 = 0;
            s6 = 1;
            s8 = 0;
            if (!t1(unit)) {
                if (!t4(unit)) {
                    s8 = 1;
                }
            }
            if (s8 != 0) {
                if (!t20(unit)) {
                    s7 = 1;
                }
            }
            if (s7 == 0) {
                if (Unit_GetProperty(unit, 4) != 2) {
                    s6 = 0;
                }
            }
            if (s6 != 0) {
                if (SaveData_GetByteVariable(0x171) == 0x22) {
                    cost = cost >> 1;
                }
            }
        }
        if (cost < 1) {
            cost = 1;
        }
    }
    return cost;
}
