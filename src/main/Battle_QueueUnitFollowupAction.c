#include "types.h"
#pragma opt_lifetimes off
typedef struct UnitFollowupAction {
    struct UnitFollowupAction *next;
    struct UnitFollowupAction *prev;
    u8 pad8[8];
    u32 reactingUnit;
    u32 originalActingUnit;
    u16 reactionAbilityId;
    u16 originalAbilityId;
    u16 originalAbilityArgument;
    s16 accumulatedValue;
} UnitFollowupAction;
typedef struct { u8 pad[8]; UnitFollowupAction *followupActionHead; } StateChangeAndFollowupContextPrefixView;
extern UnitFollowupAction *Battle_FindUnitFollowupAction(StateChangeAndFollowupContextPrefixView *stateChangeAndFollowupContext, u32 unit);
extern UnitFollowupAction *Battle_FindNextFollowupActionForSameUnit(UnitFollowupAction *followupAction);
extern UnitFollowupAction *Battle_ReserveUnitFollowupActionRecord(StateChangeAndFollowupContextPrefixView *stateChangeAndFollowupContext);
extern UnitFollowupAction *List_Append(UnitFollowupAction *head, UnitFollowupAction *node);
UnitFollowupAction *Battle_QueueUnitFollowupAction(StateChangeAndFollowupContextPrefixView *stateChangeAndFollowupContext, u32 actingUnit, u32 reactingUnit, u32 reactionAbilityId, u16 abilityId, u16 abilityArgument, s16 valueChange)
{
    UnitFollowupAction *followupAction;
    UnitFollowupAction *nextSameUnitAction;
    UnitFollowupAction *lastSameUnitAction = 0;
    followupAction = Battle_FindUnitFollowupAction(stateChangeAndFollowupContext, reactingUnit);
    switch (reactionAbilityId - 0x33c) {
    case 8:
    case 10:
    case 14:
    case 16:
        if (followupAction != 0) followupAction->accumulatedValue += valueChange;
        break;
    case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7:
    case 9: case 11: case 12: case 13: case 15:
    default:
        break;
    }
    if (reactionAbilityId == 0x340) {
        if (followupAction != 0) {
            lastSameUnitAction = followupAction;
            nextSameUnitAction = Battle_FindNextFollowupActionForSameUnit(followupAction);
            goto cond;
        body:
            lastSameUnitAction = nextSameUnitAction;
            nextSameUnitAction = Battle_FindNextFollowupActionForSameUnit(nextSameUnitAction);
        cond:
            if (nextSameUnitAction != 0) goto body;
        }
    } else {
        if (followupAction != 0) return 0;
    }
    followupAction = Battle_ReserveUnitFollowupActionRecord(stateChangeAndFollowupContext);
    followupAction->originalActingUnit = actingUnit;
    followupAction->reactingUnit = reactingUnit;
    followupAction->reactionAbilityId = reactionAbilityId;
    followupAction->originalAbilityId = abilityId;
    followupAction->originalAbilityArgument = abilityArgument;
    followupAction->accumulatedValue = valueChange;
    if (lastSameUnitAction == 0) {
        stateChangeAndFollowupContext->followupActionHead = List_Append(stateChangeAndFollowupContext->followupActionHead, followupAction);
    } else {
        followupAction->prev = lastSameUnitAction;
        followupAction->next = lastSameUnitAction->next;
        lastSameUnitAction->next = followupAction;
        if (followupAction->next != 0) followupAction->next->prev = followupAction;
    }
    return followupAction;
}
