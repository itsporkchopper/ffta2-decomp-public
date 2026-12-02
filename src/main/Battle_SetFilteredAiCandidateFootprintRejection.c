#include "battle_action.h"
#include "unit.h"
extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern s32 Unit_GetProperty(u32 unit, s32 propertyId);
static inline BOOL chk(u32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }
void Battle_SetFilteredAiCandidateFootprintRejection(UnitAiRuntime *aiContext, s32 mode, s32 rejectionEnabled)
{
    AiActionCandidate *actionCandidate;
    if (mode != 1) return;
    actionCandidate = Battle_GetCurrentAiActionList(aiContext)->head;
    goto c;
b:
    if (chk(actionCandidate->targetUnit)) {
        if (rejectionEnabled != 0) actionCandidate->candidateFlags |= 2;
        else actionCandidate->candidateFlags &= ~2;
    }
    actionCandidate = actionCandidate->next;
c:
    if (actionCandidate != 0) goto b;
}
