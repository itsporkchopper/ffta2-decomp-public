#include "types.h"

typedef struct {
    u8 pad[10];
    u8 conditionCode;
} AbilityConditionView;

extern AbilityConditionView *AbilityData_GetRecord(s32 id);
extern u32 Map_GetMaskedTileFlags(void *a, void *b);

BOOL Ability_CheckTileRequirement(void *unused, s32 abilityId, void *tileX, void *tileY)
{
    u32 tileMask = -1;

    if (abilityId < 1 || abilityId > 0x335) {
        return 1;
    }
    switch (AbilityData_GetRecord(abilityId)->conditionCode) {
    case 1: tileMask = 2; break;
    case 2: tileMask = 0x10000; break;
    case 3: tileMask = 0x20000; break;
    case 4: tileMask = 0x40000; break;
    case 5: tileMask = 0x80000; break;
    }
    if (tileMask != -1) {
        return (tileMask & Map_GetMaskedTileFlags(tileX, tileY)) != 0;
    }
    return 1;
}
