#include "types.h"

typedef struct { u8 pad[8]; s32 shuffleKey; u8 pad2[4]; u16 abilityId; } AiAbilityRecordView;

s32 Battle_CompareAiAbilityLimitPriority(AiAbilityRecordView *leftRecord, AiAbilityRecordView *rightRecord)
{
    if (leftRecord->abilityId == 0x31f) return -1;
    if (rightRecord->abilityId == 0x31f) return 1;
    if (leftRecord->shuffleKey < rightRecord->shuffleKey) return -1;
    if (leftRecord->shuffleKey > rightRecord->shuffleKey) return 1;
    return 0;
}
