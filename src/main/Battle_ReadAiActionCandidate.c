#include "battle_action.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
s32 Battle_ReadAiActionCandidate(UnitAiRuntime *aiContext, s32 candidateIndex, u32 *targetUnitOut, u16 *abilityIdOut)
{
    AiActionCandidate *actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    s32 i = 0;
    goto c;
b:
    if (i == candidateIndex) {
        *targetUnitOut = actionCandidate->targetUnit;
        *abilityIdOut = actionCandidate->abilityId;
        if (actionCandidate->candidateFlags & 0x108) return -1;
        return actionCandidate->score;
    }
    actionCandidate = actionCandidate->next;
    i++;
c:
    if (actionCandidate != 0) goto b;
    return -1;
}
