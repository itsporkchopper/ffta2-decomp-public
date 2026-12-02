#include "ability_data.h"
#include "battle_slot.h"
#include "battle_context.h"
#pragma opt_propagation off

typedef struct UnitFollowupAction {
    struct UnitFollowupAction *next;
    u8 pad4[0xc];
    s32 reactingUnit;
    s32 originalActingUnit;
    u16 reactionAbilityId;
    u16 originalAbilityId;
    u16 originalAbilityArgument;
    s16 accumulatedValue;
} UnitFollowupAction;

typedef struct StateChangeAndFollowupContextPrefixView {
    u8 pad0[8];
    UnitFollowupAction *head;
} StateChangeAndFollowupContextPrefixView;

#include "battle_action.h"

/* BattleUnitResultStep.valueCountAndFlags, incremented as an 8-bit field */
typedef struct StepValueCountBits {
    u16 valueCount : 8;
    u16 flags : 8;
} StepValueCountBits;

typedef struct UnitResourcePrefixView {
    u8 pad0[0x34];
    u16 currentPrimaryResource;
    u16 maximumPrimaryResource;
    u16 currentSecondaryResource;
    u16 maximumSecondaryResource;
} UnitResourcePrefixView;

typedef struct ActionNotificationNode {
    u8 pad0[0x10];
    s16 counterIncrement;
    u8 pad12[10];
    u8 notificationKind;
} ActionNotificationNode;

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(s32, s32, s32, s32, s32, s32, u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void Unit_ClearFlagsBlockedByReactionAbility(s32, u32);
extern void Unit_GetNearestFootprintTiles(s32, s32, void *, void *, void *, void *);
extern u32 Unit_GetNthWeapon(s32, s32);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32);
extern void Unit_RecordAiOutcomeAdjustmentRequest(s32);
extern void Unit_RecordReactionAbilityActivation(s32);
extern s32 Battle_ResolveActionWithWeaponOverride(BattleActionList *, void *, BattleActionDescriptor *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32, s32);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern u8 *Unit_GetProperty(s32, s32);
extern BattleActionResult *Battle_AppendActionResultNode(BattleActionList *);
extern BattleUnitResult *Battle_AppendUnitResultNode(BattleActionResult *, s32, s32);
extern s32 abs(s32);
extern void *Mem_AllocHeap5Tail(u32);
extern void *List_Append(void *, void *);
extern void SaveData_AdjustBoundedIntCounter(u32);
extern s32 BattleScript_CallUnitOutcomeHook(void *, s32);

void Battle_ResolveQueuedFollowupActions(BattleActionList *resultListOwner, BattleContext *battleContext, u8 originalActorTileX, u8 originalActorTileY, s32 previewMode, StateChangeAndFollowupContextPrefixView *followupQueue)
{
    UnitFollowupAction *followupNode;
    s32 effectValueScaleFx12;
    UnitFollowupAction *previousFollowupNode;
    s32 followupHandled;
    s32 reactingUnitTileX;
    s32 reactingUnitTileY;
    struct {
        u8 nearestOriginalActorTile[2];
        u8 nearestReactingUnitTile[2];
        u8 originalActorTile[2];
        u8 reactingUnitTile[2];
        u32 checkedReactionAbilityId;
        BattleActionDescriptor actionDescriptor;
    } followupWorkspace;

    followupNode = followupQueue->head;
    previousFollowupNode = 0;
    goto cond;
body:
    effectValueScaleFx12 = 0x1000;
    followupHandled = 0;
    if (previewMode == 0) {
        originalActorTileX = (u8)Unit_GetBattleSlotProperty(followupNode->originalActingUnit, 0x2e);
        originalActorTileY = (u8)Unit_GetBattleSlotProperty(followupNode->originalActingUnit, 0x2f);
    }
    reactingUnitTileX = (u8)Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x2e);
    reactingUnitTileY = (u8)Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x2f);
    if (Battle_CheckReactionAbilityFromUnitFlags(followupNode->originalActingUnit, followupNode->reactingUnit, originalActorTileX, originalActorTileY, (s8)reactingUnitTileX, (s8)reactingUnitTileY, followupNode->originalAbilityId, &followupWorkspace.checkedReactionAbilityId) == 0) goto next;
    MI_CpuFill8(&followupWorkspace.actionDescriptor, 0, 0x1c);
    if (previewMode == 0) Unit_ClearFlagsBlockedByReactionAbility(followupNode->reactingUnit, followupNode->reactionAbilityId);
    switch (followupNode->reactionAbilityId) {
    case 0x33f:
        effectValueScaleFx12 = 0x1800;
    case 0x33c:
    case 0x33d:
    case 0x349:
        followupWorkspace.actionDescriptor.abilityArgument = 0;
        followupWorkspace.reactingUnitTile[0] = reactingUnitTileX;
        followupWorkspace.reactingUnitTile[1] = reactingUnitTileY;
        followupWorkspace.actionDescriptor.abilityId = 0x31f;
        followupWorkspace.originalActorTile[0] = originalActorTileX;
        followupWorkspace.originalActorTile[1] = originalActorTileY;
        Unit_GetNearestFootprintTiles(followupNode->reactingUnit, followupNode->originalActingUnit, followupWorkspace.reactingUnitTile, followupWorkspace.originalActorTile, followupWorkspace.nearestReactingUnitTile, followupWorkspace.nearestOriginalActorTile);
        followupWorkspace.actionDescriptor.targetTileX = followupWorkspace.nearestOriginalActorTile[0];
        followupWorkspace.actionDescriptor.targetTileY = followupWorkspace.nearestOriginalActorTile[1];
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(Unit_GetNthWeapon(followupNode->reactingUnit, 0)) != 0) followupWorkspace.actionDescriptor.equippedWeaponsCleared = 1;
        if (previewMode == 0) {
            if (followupNode->originalActingUnit != 0) Unit_RecordAiOutcomeAdjustmentRequest(followupNode->originalActingUnit);
            Unit_RecordReactionAbilityActivation(followupNode->reactingUnit);
        }
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, previewMode, (s32)followupQueue, 1, 0, followupNode->reactionAbilityId != 0x33c, effectValueScaleFx12, 0);
        followupHandled = 1;
        break;
    case 0x340: {
        s32 startsReactingUnitGroup;
        followupWorkspace.actionDescriptor.abilityId = followupNode->originalAbilityId;
        followupWorkspace.actionDescriptor.abilityArgument = followupNode->originalAbilityArgument;
        followupWorkspace.actionDescriptor.targetTileX = originalActorTileX;
        followupWorkspace.actionDescriptor.targetTileY = originalActorTileY;
        followupWorkspace.actionDescriptor.unk_02_bit0 = 1;
        if (previewMode == 0) {
            if (followupNode->originalActingUnit != 0) Unit_RecordAiOutcomeAdjustmentRequest(followupNode->originalActingUnit);
            Unit_RecordReactionAbilityActivation(followupNode->reactingUnit);
        }
        if (previousFollowupNode == 0 || (previousFollowupNode != 0 && followupNode->reactingUnit != previousFollowupNode->reactingUnit)) startsReactingUnitGroup = 1; else startsReactingUnitGroup = 0;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, previewMode, (s32)followupQueue, 1, 1, startsReactingUnitGroup, 0x1000, 0);
        followupHandled = 1;
        break;
    }
    case 0x341:
    case 0x343:
    case 0x34b:
        followupWorkspace.actionDescriptor.unk_02_bit15 = 1;
        switch (followupNode->reactionAbilityId) {
        case 0x341:
            followupWorkspace.actionDescriptor.abilityId = 0x3d;
            followupWorkspace.actionDescriptor.abilityArgument = (u16)UnitType_FindAbilityEntryIndex(0x3d, 3);
            ((BattleSlot *)Unit_GetProperty(followupNode->reactingUnit, 1))->flags |= 0x2000;
            break;
        case 0x343:
            followupWorkspace.actionDescriptor.abilityId = 0x1d5;
            followupWorkspace.actionDescriptor.abilityArgument = (u16)UnitType_FindAbilityEntryIndex(0x1d5, 0x8f);
            break;
        case 0x34b:
            followupWorkspace.actionDescriptor.abilityId = 0x154;
            followupWorkspace.actionDescriptor.abilityArgument = (u16)UnitType_FindAbilityEntryIndex(0x154, 0x2b);
            break;
        }
        followupWorkspace.actionDescriptor.targetTileX = reactingUnitTileX;
        followupWorkspace.actionDescriptor.targetTileY = reactingUnitTileY;
        followupWorkspace.actionDescriptor.reflectionDisabled = 1;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, previewMode, (s32)followupQueue, 1, 1, 1, 0x1000, 0);
        followupHandled = 1;
        break;
    case 0x336:
    case 0x337:
    case 0x338:
    case 0x348:
        followupWorkspace.actionDescriptor.eligibilityOverride = 1;
        followupWorkspace.actionDescriptor.abilityArgument = followupNode->originalAbilityArgument;
        switch (followupNode->reactionAbilityId) {
        case 0x336:
            followupWorkspace.actionDescriptor.abilityId = 0xda;
            break;
        case 0x337:
            followupWorkspace.actionDescriptor.abilityId = 0xc7;
            break;
        case 0x338:
            followupWorkspace.actionDescriptor.abilityId = 0x22d;
            break;
        case 0x348:
            followupWorkspace.actionDescriptor.abilityId = 0x195;
            break;
        }
        followupWorkspace.actionDescriptor.targetTileX = reactingUnitTileX;
        followupWorkspace.actionDescriptor.targetTileY = reactingUnitTileY;
        followupWorkspace.actionDescriptor.reflectionDisabled = 1;
        followupWorkspace.actionDescriptor.unk_02_bit0 = 0;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, previewMode, (s32)followupQueue, 1, 1, 1, 0x1000, 0);
        followupHandled = 1;
        break;
    case 0x344:
    case 0x346:
    case 0x34a:
    case 0x34c: {
        BattleActionResult *actionResultNode;
        BattleUnitResult *unitResultNode;
        followupWorkspace.actionDescriptor.eligibilityOverride = 1;
        AbilityData_GetRecord(followupNode->originalAbilityId);
        actionResultNode = Battle_AppendActionResultNode(resultListOwner);
        actionResultNode->reactionAbilityId = followupNode->reactionAbilityId;
        actionResultNode->actionResultFlags = 5;
        actionResultNode->actingUnit = followupNode->reactingUnit;
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
        unitResultNode->unit = followupNode->reactingUnit;
        unitResultNode->presentationCount = 1;
        unitResultNode->steps[0].presentationFlags = 1;
        unitResultNode->steps[0].values[0].valueMagnitude = followupNode->accumulatedValue;
        ((StepValueCountBits *)&unitResultNode->steps[0].valueCountAndFlags)->valueCount++;
        actionResultNode->facingDirection = Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x30);
        switch (followupNode->reactionAbilityId) {
        case 0x344:
            if (previewMode == 0) {
                UnitResourcePrefixView *reactingUnitResources = (UnitResourcePrefixView *)followupNode->reactingUnit;
                s32 updatedSecondaryResource = reactingUnitResources->currentSecondaryResource + followupNode->accumulatedValue;
                if (updatedSecondaryResource > reactingUnitResources->maximumSecondaryResource) updatedSecondaryResource = reactingUnitResources->maximumSecondaryResource;
                reactingUnitResources->currentSecondaryResource = updatedSecondaryResource;
            }
            unitResultNode->steps[0].values[0].valueOperation = 2;
            unitResultNode->steps[0].values[0].valueChannel = 2;
            break;
        case 0x346:
            unitResultNode->steps[0].values[0].valueMagnitude = (s32)(((s64)(followupNode->accumulatedValue * 4096) * 0x19a + 0x800) >> 12) >> 12;
            if (unitResultNode->steps[0].values[0].valueMagnitude <= 0) unitResultNode->steps[0].values[0].valueMagnitude = 1;
            if (previewMode == 0) {
                UnitResourcePrefixView *reactingUnitResources = (UnitResourcePrefixView *)followupNode->reactingUnit;
                s32 updatedPrimaryResource = reactingUnitResources->currentPrimaryResource + unitResultNode->steps[0].values[0].valueMagnitude;
                if (updatedPrimaryResource > reactingUnitResources->maximumPrimaryResource) updatedPrimaryResource = reactingUnitResources->maximumPrimaryResource;
                reactingUnitResources->currentPrimaryResource = updatedPrimaryResource;
            }
            unitResultNode->steps[0].values[0].valueOperation = 2;
            unitResultNode->steps[0].values[0].valueChannel = 1;
            break;
        case 0x34c: {
            s32 secondaryResourceGain;
            unitResultNode->steps[0].values[0].valueMagnitude = (s32)(((s64)(followupNode->accumulatedValue * 4096) * 0x333 + 0x800) >> 12) >> 12;
            secondaryResourceGain = unitResultNode->steps[0].values[0].valueMagnitude;
            if (secondaryResourceGain < -999) secondaryResourceGain = -999;
            else if (secondaryResourceGain > 999) secondaryResourceGain = 999;
            unitResultNode->steps[0].values[0].valueMagnitude = secondaryResourceGain;
            if (unitResultNode->steps[0].values[0].valueMagnitude <= 0) unitResultNode->steps[0].values[0].valueMagnitude = 1;
            if (previewMode == 0) {
                UnitResourcePrefixView *reactingUnitResources = (UnitResourcePrefixView *)followupNode->reactingUnit;
                s32 updatedSecondaryResource = reactingUnitResources->currentSecondaryResource + unitResultNode->steps[0].values[0].valueMagnitude;
                if (updatedSecondaryResource > reactingUnitResources->maximumSecondaryResource) updatedSecondaryResource = reactingUnitResources->maximumSecondaryResource;
                reactingUnitResources->currentSecondaryResource = updatedSecondaryResource;
            }
            unitResultNode->steps[0].values[0].valueOperation = 2;
            unitResultNode->steps[0].values[0].valueChannel = 2;
            break;
        }
        case 0x34a: {
            s32 counterIncrement;
            ActionNotificationNode *counterNotification;
            actionResultNode->actionResultFlags &= ~4;
            unitResultNode->steps[0].values[0].valueOperation = 2;
            unitResultNode->steps[0].values[0].valueChannel = 0;
            unitResultNode->steps[0].values[0].valueMagnitude = abs(followupNode->accumulatedValue * 10);
            counterIncrement = unitResultNode->steps[0].values[0].valueMagnitude;
            if (counterIncrement < -999) counterIncrement = -999;
            else if (counterIncrement > 999) counterIncrement = 999;
            unitResultNode->steps[0].values[0].valueMagnitude = counterIncrement;
            counterNotification = Mem_AllocHeap5Tail(0x20);
            MI_CpuFill8(counterNotification, 0, 0x20);
            counterNotification->counterIncrement = unitResultNode->steps[0].values[0].valueMagnitude;
            counterNotification->notificationKind = 1;
            resultListOwner->notifications = List_Append(resultListOwner->notifications, counterNotification);
            SaveData_AdjustBoundedIntCounter((u16)counterNotification->counterIncrement);
            break;
        }
        }
        followupHandled = 1;
        break;
    }
    }
    if (followupHandled != 0) {
        if (BattleScript_CallUnitOutcomeHook(&battleContext->calcRuntime.lawRuntime, followupNode->reactingUnit) != 0) {
            battleContext->battleFlags |= 8;
        }
    }
next:
    previousFollowupNode = followupNode;
    followupNode = followupNode->next;
cond:
    if (followupNode != 0) goto body;
}
