#include "battle_action.h"

AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext)
{
    return &aiContext->actionLists[aiContext->workingListBank];
}
