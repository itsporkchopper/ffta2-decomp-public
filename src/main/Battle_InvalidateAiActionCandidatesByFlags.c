#include "battle_action.h"

extern AiActionList *Battle_GetCurrentAiActionList(UnitAiRuntime *aiContext);
extern void Rand_GenerateScaledSignedOffsetPair(AiActionCandidate *candidate, s32 *primaryValueRollOut, s32 *secondaryValueRollOut);

#pragma opt_lifetimes off
s32 Battle_InvalidateAiActionCandidatesByFlags(UnitAiRuntime *aiContext, u32 filterFlags)
{
    u32 f40, fl, f2, f8, f4, f1;
    s32 rolledPrimaryValue, rolledSecondaryValue;
    AiActionCandidate *candidate;
    Battle_GetCurrentAiActionList(aiContext);
    fl = filterFlags;
    f4 = fl & 4;
    f8 = fl & 8;
    f1 = fl & 1;
    f2 = fl & 2;
    f40 = fl & 0x40;
    fl &= 0x10;
    goto cond;
body:
    Rand_GenerateScaledSignedOffsetPair(candidate, &rolledPrimaryValue, &rolledSecondaryValue);
    if (f1 != 0) {
        if (f4 != 0 && rolledPrimaryValue < 0) goto next;
        if (f8 != 0 && rolledSecondaryValue < 0) goto next;
    }
    if (f2 != 0) {
        if (f4 != 0 && rolledPrimaryValue > 0) goto next;
        if (f8 != 0 && rolledSecondaryValue > 0) goto next;
    }
    if ((candidate->evaluatedOutcomeFlags & 0x40) != 0 && fl != 0) goto next;
    if ((candidate->evaluatedOutcomeFlags & 0x80) != 0 && fl != 0) goto next;
    if ((candidate->evaluatedOutcomeFlags & 0x20) != 0 && f40 == 0) goto next;
    candidate->score = -1;
next:
    candidate = candidate->next;
cond:
    if (candidate != 0) goto body;
    return Battle_GetCurrentAiActionList(aiContext)->linkedCandidateCount;
}
