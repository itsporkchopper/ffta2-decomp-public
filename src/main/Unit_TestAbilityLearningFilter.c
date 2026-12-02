#include "ability_data.h"
#include "unit.h"

typedef struct {
    u8 pad0[4];
    u16 abilityId;
    u8 b6;
    u8 b7;
    u8 pad8[4];
} ItemAbilityLearningRowView;

typedef struct { u8 v; u8 pad[11]; } LearningRowByteView;
typedef struct { u16 abilityId; u8 pad[10]; } LearningRowAbilityIdView;

typedef struct {
    u32 pad : 8;
    u32 flags : 8;
} AbilityListQueryView;


extern s32 ItemAbility_BuildLearningRows(void *unit, u32 itemId, s32 clearRowCount, void *rows);
extern u32 Unit_GetProperty(void *unit, s32 propertyId);
extern u8 *Unit_GetAbilityProgressPointer(void *unit, s32 abilityId, s32 entryIndex, u32 unitType, void *learningLimitOutput, s32 x, s32 y);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Unit_TestAbilityLearningFilter(Unit *unit, s32 abilityId, s32 abilityEntryIndex, AbilityListQueryView *query, s32 *notLearnedOut)
{
    u32 pad;
    u32 learningLimit;
    ItemAbilityLearningRowView learningRows[3];
    s32 i, j, learningRowCount;
    u8 *progressByte;
    u8 encodedProgress;

    if (query->flags == 0) {
        return 1;
    }
    if (query->flags & 1) {
        i = 0;
        goto icond;
    ibody:
        {
            u16 equippedItemId = unit->equippedItemIds[i];
            if (equippedItemId != 0) {
                learningRowCount = ItemAbility_BuildLearningRows(unit, equippedItemId, 3, learningRows);
                j = 0;
                goto jcond;
            jbody:
                if (((LearningRowByteView *)((u8 *)learningRows + 6))[j].v != 0 || ((LearningRowByteView *)((u8 *)learningRows + 7))[j].v != 0) {
                    if (abilityId == ((LearningRowAbilityIdView *)((u8 *)learningRows + 4))[j].abilityId) {
                        return 1;
                    }
                }
                j++;
            jcond:
                if (j < learningRowCount) goto jbody;
            }
        }
        i++;
    icond:
        if (i < 5) goto ibody;
    }
    if (abilityId >= 1 && abilityId <= 0x335) {
        if (AbilityData_GetRecord(abilityId)->equipmentRequirement == 0x87) {
            return 0;
        }
    }
    if ((query->flags & 0xe) == 0) goto z;
    progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, abilityEntryIndex, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 0);
    if (progressByte == 0) {
        if (notLearnedOut != 0) {
            *notLearnedOut = 1;
        }
        return 0;
    }
    if (query->flags & 8) {
        if (notLearnedOut != 0) {
            if ((progressByte[0] & 0x80) == 0) {
                *notLearnedOut = 1;
            }
        }
        return 1;
    }
    encodedProgress = progressByte[0];
    if (query->flags & 4) {
        if (encodedProgress != 0) {
            if (notLearnedOut != 0) {
                if ((encodedProgress & 0x80) == 0) {
                    *notLearnedOut = 1;
                }
            }
            return 1;
        }
        if (notLearnedOut != 0) {
            *notLearnedOut = 1;
        }
        return 0;
    }
    if (encodedProgress & 0x80) {
        return 1;
    }
    return 0;
z:
    return 0;
}
