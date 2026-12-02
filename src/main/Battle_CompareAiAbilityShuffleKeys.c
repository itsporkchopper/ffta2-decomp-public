#include "types.h"
typedef struct { u16 abilityId; u16 shuffleKey; } AiPlacementAbilityShuffleRecord;
s32 Battle_CompareAiAbilityShuffleKeys(AiPlacementAbilityShuffleRecord *leftRecord, AiPlacementAbilityShuffleRecord *rightRecord)
{
    u32 rightShuffleKey = rightRecord->shuffleKey;
    u32 leftShuffleKey = leftRecord->shuffleKey;
    if (leftShuffleKey < rightShuffleKey) return -1;
    if (leftShuffleKey > rightShuffleKey) return 1;
    return 0;
}
