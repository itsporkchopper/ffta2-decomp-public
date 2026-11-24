#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 abilityId;
    u8 b6;
    u8 b7;
    u8 pad8[4];
} ItemAbilityLearningRowView;

typedef struct { u8 v; u8 pad[11]; } B12;
typedef struct { u16 abilityId; u8 pad[10]; } H12;

typedef struct {
    u32 pad : 8;
    u32 flags : 8;
} AbilityListQueryView;

typedef struct {
    u8 pad[8];
    u16 equipmentRequirement;
} AbilityEquipmentRequirementView;

extern s32 ItemAbility_BuildLearningRows(void *o, u32 h, s32 k, void *buf);
extern AbilityEquipmentRequirementView *AbilityData_GetRecord(s32 id);
extern u32 Unit_GetProperty(void *o, s32 k);
extern u8 *Unit_GetAbilityProgressPointer(void *o, s32 id, s32 a, u32 t, void *p, s32 x, s32 y);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 Unit_TestAbilityLearningFilter(u8 *unit, s32 abilityId, s32 a, AbilityListQueryView *query, s32 *out)
{
    u32 pad;
    u32 learningLimit;
    ItemAbilityLearningRowView learningRows[3];
    s32 i, j, n;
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
            u16 equippedItemId = *(u16 *)(unit + 0x44 + i * 2);
            if (equippedItemId != 0) {
                n = ItemAbility_BuildLearningRows(unit, equippedItemId, 3, learningRows);
                j = 0;
                goto jcond;
            jbody:
                if (((B12 *)((u8 *)learningRows + 6))[j].v != 0 || ((B12 *)((u8 *)learningRows + 7))[j].v != 0) {
                    if (abilityId == ((H12 *)((u8 *)learningRows + 4))[j].abilityId) {
                        return 1;
                    }
                }
                j++;
            jcond:
                if (j < n) goto jbody;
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
    progressByte = Unit_GetAbilityProgressPointer(unit, abilityId, a, Unit_GetProperty(unit, 6) & 0xff, &learningLimit, 0, 0);
    if (progressByte == 0) {
        if (out != 0) {
            *out = 1;
        }
        return 0;
    }
    if (query->flags & 8) {
        if (out != 0) {
            if ((progressByte[0] & 0x80) == 0) {
                *out = 1;
            }
        }
        return 1;
    }
    encodedProgress = progressByte[0];
    if (query->flags & 4) {
        if (encodedProgress != 0) {
            if (out != 0) {
                if ((encodedProgress & 0x80) == 0) {
                    *out = 1;
                }
            }
            return 1;
        }
        if (out != 0) {
            *out = 1;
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
