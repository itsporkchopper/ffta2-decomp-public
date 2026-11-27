#include "types.h"
extern u32 Battle_GetCurrentAiActionList(u32 a);
extern u32 Battle_FindAiAbilityUnitRecordInList(u32 a, u32 b, u32 c);
u32 Battle_FindAiAbilityUnitRecord(u32 a, u32 b, u32 c)
{
    return Battle_FindAiAbilityUnitRecordInList(Battle_GetCurrentAiActionList(a), b, c);
}
