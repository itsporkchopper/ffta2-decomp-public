#include "types.h"
#pragma opt_propagation off

typedef struct Nd {
    struct Nd *next;
    u8 pad4[0xc];
    s32 reactingUnit;
    s32 originalActingUnit;
    u16 reactionAbilityId;
    u16 originalAbilityId;
    u16 originalAbilityArgument;
    s16 accumulatedValue;
} Nd;

typedef struct F {
    u8 pad0[8];
    Nd *head;
} F;

typedef struct R {
    u8 targetTileX;
    u8 targetTileY;
    union { u16 raw; struct { u16 f0 : 1; } bits; } flags;
    u32 pad4[2];
    u32 abilityId;
    u32 abilityArgument;
    u32 pad14[2];
} R;

typedef struct RB {
    u16 f0 : 1;
} RB;

typedef struct Tk {
    u8 pad0[0x2c];
    u16 resultFlags;
    u16 pad2e;
    u16 reactionAbilityId;
    u8 pad32[6];
    u32 actingUnit;
} Tk;

typedef struct Ek {
    u8 pad0[0x10];
    s32 unit;
    u8 pad14[6];
    u8 presentationCount : 4;
    u8 hi : 4;
    u8 pad1b[0x49];
    u16 firstPresentationFlags;
    u8 pad66[2];
    u16 firstPresentationValueCount : 8;
    u16 hi8 : 8;
    u8 pad6a[4];
    s16 firstPresentationValue;
} Ek;

typedef struct Pl {
    u8 pad0[0x34];
    u16 currentPrimaryResource;
    u16 maximumPrimaryResource;
    u16 currentSecondaryResource;
    u16 maximumSecondaryResource;
} Pl;

typedef struct Z {
    u8 pad0[0x10];
    s16 counterIncrement;
    u8 pad12[10];
    u8 notificationKind;
} Z;

extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Battle_CheckReactionAbilityFromUnitFlags(s32, s32, s32, s32, s32, s32, u32, void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void Unit_ClearFlagsBlockedByReactionAbility(s32, u32);
extern void Unit_GetNearestFootprintTiles(s32, s32, void *, void *, void *, void *);
extern u32 Unit_GetNthWeapon(s32, s32);
extern s32 ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(u32);
extern void Unit_RecordAiOutcomeAdjustmentRequest(s32);
extern void Unit_RecordReactionAbilityActivation(s32);
extern s32 Battle_ResolveActionWithWeaponOverride(void *, void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32, s32);
extern u32 UnitType_FindAbilityEntryIndex(u32, u32);
extern u8 *Unit_GetProperty(s32, s32);
extern void AbilityData_GetRecord(u32);
extern u8 *Battle_AppendActionResultNode(void *);
extern Ek *Battle_AppendUnitResultNode(void *, s32, s32);
extern s32 abs(s32);
extern void *Mem_AllocHeap5Tail(u32);
extern u32 List_Append(u32, void *);
extern void SaveData_AdjustBoundedIntCounter(u32);
extern s32 BattleScript_CallUnitOutcomeHook(void *, s32);

void Battle_ResolveQueuedFollowupActions(u8 *resultListOwner, u8 *battleContext, u8 originalActorTileX, u8 originalActorTileY, s32 e, F *followupQueue)
{
    Nd *followupNode;
    s32 effectValueScaleFx12;
    Nd *previousFollowupNode;
    s32 followupHandled;
    s32 reactingUnitTileX;
    s32 reactingUnitTileY;
    struct {
        u8 nearestOriginalActorTile[2];
        u8 nearestReactingUnitTile[2];
        u8 originalActorTile[2];
        u8 reactingUnitTile[2];
        u32 o7c;
        R actionDescriptor;
    } followupWorkspace;

    followupNode = followupQueue->head;
    previousFollowupNode = 0;
    goto cond;
body:
    effectValueScaleFx12 = 0x1000;
    followupHandled = 0;
    if (e == 0) {
        originalActorTileX = (u8)Unit_GetBattleSlotProperty(followupNode->originalActingUnit, 0x2e);
        originalActorTileY = (u8)Unit_GetBattleSlotProperty(followupNode->originalActingUnit, 0x2f);
    }
    reactingUnitTileX = (u8)Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x2e);
    reactingUnitTileY = (u8)Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x2f);
    if (Battle_CheckReactionAbilityFromUnitFlags(followupNode->originalActingUnit, followupNode->reactingUnit, originalActorTileX, originalActorTileY, (s8)reactingUnitTileX, (s8)reactingUnitTileY, followupNode->originalAbilityId, &followupWorkspace.o7c) == 0) goto next;
    MI_CpuFill8(&followupWorkspace.actionDescriptor, 0, 0x1c);
    if (e == 0) Unit_ClearFlagsBlockedByReactionAbility(followupNode->reactingUnit, followupNode->reactionAbilityId);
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
        if (ItemData_IsTypeFifteenToSeventeenNineteenTwentyOrTwentyFour(Unit_GetNthWeapon(followupNode->reactingUnit, 0)) != 0) followupWorkspace.actionDescriptor.flags.raw |= 0x1000;
        if (e == 0) {
            if (followupNode->originalActingUnit != 0) Unit_RecordAiOutcomeAdjustmentRequest(followupNode->originalActingUnit);
            Unit_RecordReactionAbilityActivation(followupNode->reactingUnit);
        }
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, e, (s32)followupQueue, 1, 0, followupNode->reactionAbilityId != 0x33c, effectValueScaleFx12, 0);
        followupHandled = 1;
        break;
    case 0x340: {
        s32 startsReactingUnitGroup;
        followupWorkspace.actionDescriptor.abilityId = followupNode->originalAbilityId;
        followupWorkspace.actionDescriptor.abilityArgument = followupNode->originalAbilityArgument;
        followupWorkspace.actionDescriptor.targetTileX = originalActorTileX;
        followupWorkspace.actionDescriptor.targetTileY = originalActorTileY;
        followupWorkspace.actionDescriptor.flags.bits.f0 = 1;
        if (e == 0) {
            if (followupNode->originalActingUnit != 0) Unit_RecordAiOutcomeAdjustmentRequest(followupNode->originalActingUnit);
            Unit_RecordReactionAbilityActivation(followupNode->reactingUnit);
        }
        if (previousFollowupNode == 0 || (previousFollowupNode != 0 && followupNode->reactingUnit != previousFollowupNode->reactingUnit)) startsReactingUnitGroup = 1; else startsReactingUnitGroup = 0;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, e, (s32)followupQueue, 1, 1, startsReactingUnitGroup, 0x1000, 0);
        followupHandled = 1;
        break;
    }
    case 0x341:
    case 0x343:
    case 0x34b:
        followupWorkspace.actionDescriptor.flags.raw |= 0x8000;
        switch (followupNode->reactionAbilityId) {
        case 0x341:
            followupWorkspace.actionDescriptor.abilityId = 0x3d;
            followupWorkspace.actionDescriptor.abilityArgument = (u16)UnitType_FindAbilityEntryIndex(0x3d, 3);
            *(u32 *)(Unit_GetProperty(followupNode->reactingUnit, 1) + 0x14) |= 0x2000;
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
        followupWorkspace.actionDescriptor.flags.raw |= 2;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, e, (s32)followupQueue, 1, 1, 1, 0x1000, 0);
        followupHandled = 1;
        break;
    case 0x336:
    case 0x337:
    case 0x338:
    case 0x348:
        followupWorkspace.actionDescriptor.flags.raw |= 0x100;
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
        followupWorkspace.actionDescriptor.flags.raw |= 2;
        followupWorkspace.actionDescriptor.flags.raw &= ~1;
        Battle_ResolveActionWithWeaponOverride(resultListOwner, battleContext, &followupWorkspace.actionDescriptor, followupNode->reactingUnit, reactingUnitTileX, reactingUnitTileY, followupNode->reactionAbilityId, e, (s32)followupQueue, 1, 1, 1, 0x1000, 0);
        followupHandled = 1;
        break;
    case 0x344:
    case 0x346:
    case 0x34a:
    case 0x34c: {
        Tk *actionResultNode;
        Ek *unitResultNode;
        followupWorkspace.actionDescriptor.flags.raw |= 0x100;
        AbilityData_GetRecord(followupNode->originalAbilityId);
        actionResultNode = (Tk *)Battle_AppendActionResultNode(resultListOwner);
        actionResultNode->reactionAbilityId = followupNode->reactionAbilityId;
        actionResultNode->resultFlags = 5;
        actionResultNode->actingUnit = followupNode->reactingUnit;
        unitResultNode = Battle_AppendUnitResultNode(actionResultNode, 0, 0);
        unitResultNode->unit = followupNode->reactingUnit;
        unitResultNode->presentationCount = 1;
        unitResultNode->firstPresentationFlags = 1;
        unitResultNode->firstPresentationValue = followupNode->accumulatedValue;
        unitResultNode->firstPresentationValueCount++;
        ((u8 *)actionResultNode)[0x34] = Unit_GetBattleSlotProperty(followupNode->reactingUnit, 0x30);
        switch (followupNode->reactionAbilityId) {
        case 0x344:
            if (e == 0) {
                Pl *reactingUnitResources = (Pl *)followupNode->reactingUnit;
                s32 updatedSecondaryResource = reactingUnitResources->currentSecondaryResource + followupNode->accumulatedValue;
                if (updatedSecondaryResource > reactingUnitResources->maximumSecondaryResource) updatedSecondaryResource = reactingUnitResources->maximumSecondaryResource;
                reactingUnitResources->currentSecondaryResource = updatedSecondaryResource;
            }
            ((u8 *)unitResultNode)[0x6d] = 2;
            ((u8 *)unitResultNode)[0x6c] = 2;
            break;
        case 0x346:
            unitResultNode->firstPresentationValue = (s32)(((s64)(followupNode->accumulatedValue * 4096) * 0x19a + 0x800) >> 12) >> 12;
            if (unitResultNode->firstPresentationValue <= 0) unitResultNode->firstPresentationValue = 1;
            if (e == 0) {
                Pl *reactingUnitResources = (Pl *)followupNode->reactingUnit;
                s32 updatedPrimaryResource = reactingUnitResources->currentPrimaryResource + unitResultNode->firstPresentationValue;
                if (updatedPrimaryResource > reactingUnitResources->maximumPrimaryResource) updatedPrimaryResource = reactingUnitResources->maximumPrimaryResource;
                reactingUnitResources->currentPrimaryResource = updatedPrimaryResource;
            }
            ((u8 *)unitResultNode)[0x6d] = 2;
            ((u8 *)unitResultNode)[0x6c] = 1;
            break;
        case 0x34c: {
            s32 secondaryResourceGain;
            unitResultNode->firstPresentationValue = (s32)(((s64)(followupNode->accumulatedValue * 4096) * 0x333 + 0x800) >> 12) >> 12;
            secondaryResourceGain = unitResultNode->firstPresentationValue;
            if (secondaryResourceGain < -999) secondaryResourceGain = -999;
            else if (secondaryResourceGain > 999) secondaryResourceGain = 999;
            unitResultNode->firstPresentationValue = secondaryResourceGain;
            if (unitResultNode->firstPresentationValue <= 0) unitResultNode->firstPresentationValue = 1;
            if (e == 0) {
                Pl *reactingUnitResources = (Pl *)followupNode->reactingUnit;
                s32 updatedSecondaryResource = reactingUnitResources->currentSecondaryResource + unitResultNode->firstPresentationValue;
                if (updatedSecondaryResource > reactingUnitResources->maximumSecondaryResource) updatedSecondaryResource = reactingUnitResources->maximumSecondaryResource;
                reactingUnitResources->currentSecondaryResource = updatedSecondaryResource;
            }
            ((u8 *)unitResultNode)[0x6d] = 2;
            ((u8 *)unitResultNode)[0x6c] = 2;
            break;
        }
        case 0x34a: {
            s32 counterIncrement;
            Z *counterNotification;
            actionResultNode->resultFlags &= ~4;
            ((u8 *)unitResultNode)[0x6d] = 2;
            ((u8 *)unitResultNode)[0x6c] = 0;
            unitResultNode->firstPresentationValue = abs(followupNode->accumulatedValue * 10);
            counterIncrement = unitResultNode->firstPresentationValue;
            if (counterIncrement < -999) counterIncrement = -999;
            else if (counterIncrement > 999) counterIncrement = 999;
            unitResultNode->firstPresentationValue = counterIncrement;
            counterNotification = Mem_AllocHeap5Tail(0x20);
            MI_CpuFill8(counterNotification, 0, 0x20);
            counterNotification->counterIncrement = unitResultNode->firstPresentationValue;
            counterNotification->notificationKind = 1;
            *(u32 *)(resultListOwner + 0x18) = List_Append(*(u32 *)(resultListOwner + 0x18), counterNotification);
            SaveData_AdjustBoundedIntCounter((u16)counterNotification->counterIncrement);
            break;
        }
        }
        followupHandled = 1;
        break;
    }
    }
    if (followupHandled != 0) {
        if (BattleScript_CallUnitOutcomeHook(battleContext + 0x94 + 0xc400, followupNode->reactingUnit) != 0) {
            *(u32 *)(battleContext + 0x930 + 0xc000) |= 8;
        }
    }
next:
    previousFollowupNode = followupNode;
    followupNode = followupNode->next;
cond:
    if (followupNode != 0) goto body;
}
