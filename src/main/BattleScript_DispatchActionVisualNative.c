#include "types.h"

typedef struct { u32 f28_0 : 1; u32 f28_1 : 1; u32 f28_2 : 1; u32 f28_3 : 1; u32 f28_4 : 1; u32 f28_5 : 1; u32 f28_6 : 1; u32 f28_7 : 1; u32 f28_8 : 1; u32 f28_9 : 1; } ActionVisualFlagsAccess;
typedef struct { u8 pad[0x2c]; u16 h2c; } ActionFlagAccess;
typedef struct { u8 pad[4]; u16 animationId; } ActionAnimationAccess;
typedef struct { ActionAnimationAccess *f8; } Dummy;
typedef struct {
    u32 f0;
    u32 pad4;
    ActionFlagAccess *f8;
    u16 h0c;
    u8 pad0e;
    u8 pad0f[0x2];
} Pd;
typedef struct { u8 pad[0x2e]; u16 itemId; u8 pad30[4]; u8 b34; u8 b35; u8 pad36[2]; u32 unit; } ActionUnitAccess;
typedef struct { u8 pad[0x64]; u16 h64; u16 itemId; } UnitStepItemAccess;
typedef struct { u32 f0; u32 f4; } G;
typedef struct {
    u32 f0;
    u32 pad4;
    ActionAnimationAccess *preparedResources;
    u8 pad_c[0x12];
    u8 pad_1e[2];
    u16 itemId;
    u8 stepIndex;
    u8 pad23;
    s16 unitStepAttemptCount;
    u8 pad26[2];
    ActionVisualFlagsAccess a28;
} UnitActionStepStateAccess;
typedef struct { ActionUnitAccess *actionContext; u8 pad[0x118]; u32 itemEffectTable; u8 pad2[0x100]; UnitActionStepStateAccess *unitStepState; } ActionScriptOwnerAccess;
typedef struct ActionScriptTaskAccess { u32 f0; u32 f4; ActionScriptOwnerAccess *visualOwner; void (*yield)(u32); } ActionScriptTaskAccess;
typedef struct { ActionScriptTaskAccess *task; u8 pad4[4]; ActionFlagAccess *actionContext; u8 padc[2]; u8 nib : 4; u8 hi : 4; u8 pad0f[0x101]; u32 effectHandle; } ActionScriptContextAccess;
typedef struct { u8 pad[8]; u8 pad2[0x200]; u32 nativeResult; u8 pad3[0xc4]; ActionScriptContextAccess *scriptContext; } ActionScriptVmAccess;

extern const char gBattleScriptPresentUnitActionStepArgumentFormat[], gBattleScriptSetActionStepIndexArgumentFormat[], gBattleScriptStartItemEffectSequenceArgumentFormat[], gBattleScriptActionVisualFlagFiveArgumentFormat[], gBattleScriptTestActionUnitStepFlagsArgumentFormat[], gBattleScriptActionVisualFlagEightArgumentFormat[], gBattleScriptActionVisualFlagNineArgumentFormat[];
extern s32 ScriptVm_ReadArguments();
extern u8 *Battle_GetContext(void);
extern void BattleVisual_PresentUnitActionStep(UnitActionStepStateAccess *a, u32 b, u32 c, u32 d);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 BattleVisual_FindActionUnitAtTileNative(ActionScriptVmAccess *s, ActionUnitAccess *w);
extern u32 BattleVisual_IsItemEffectSequenceWaitComplete(u32 a);
extern u32 Battle_GetPrimaryActionUnitList(ActionUnitAccess *w);
extern UnitStepItemAccess *Battle_GetActionUnitEntryByIndex(ActionFlagAccess *a, u32 b);
extern u32 *BattleVisual_FindItemEffectResourceEntry(u32 a, u32 b);
extern s32 ItemData_IsTypeSeventeen(u32 a);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 a);
extern s32 ItemData_IsTypeNineteenOrTwenty(u32 a);
extern s32 ItemData_IsTypeTwentyFour(u32 a);
extern s32 func_02048a3c(u32 a);
extern void EfxPool_StartMappedSequenceWithInitialData(u32 a, u32 b, u32 c, u8 *d, u32 e, u32 f);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *a, u32 b);
extern s32 BattleScript_DispatchNative(ActionScriptVmAccess *s, u32 m);

s32 BattleScript_DispatchActionVisualNative(ActionScriptVmAccess *self, u32 msg)
{
    ActionScriptOwnerAccess *visualOwner;
    ActionScriptContextAccess *scriptContext;
    scriptContext = self->scriptContext;
    visualOwner = scriptContext->task->visualOwner;
    switch (msg) {
    case 0x72d: goto L72d;
    case 0x753: goto L753;
    case 0x759: goto L759;
    case 0x76f: goto L76f;
    case 0x770: goto L770;
    case 0x771: goto L771;
    case 0x772: goto L772;
    case 0x773: goto L773;
    case 0x774: goto L774;
    case 0x775: goto L775;
    case 0x776: goto L776;
    case 0x777: goto L777;
    case 0x787: goto L787;
    case 0x78e: goto L78e;
    case 0x778: goto Ldef;
    }
    goto Ldef;
    L753:;
        scriptContext->nib = (u8)visualOwner->unitStepState->unitStepAttemptCount;
        goto Ldef;
    L759:; {
        s32 unit, nextUnit, startIndex;
        u8 nextUnitSlot, unitSlot;
        ScriptVm_ReadArguments(self, gBattleScriptPresentUnitActionStepArgumentFormat, &unit, &nextUnit, &startIndex);
        if (nextUnit == 0) nextUnitSlot = 0; else nextUnitSlot = Unit_GetProperty(nextUnit, 2);
        if (unit == 0) unitSlot = 0; else unitSlot = Unit_GetProperty(unit, 2);
        BattleVisual_PresentUnitActionStep(visualOwner->unitStepState, unitSlot, nextUnitSlot, startIndex);
        return 2;
    }
    L771:;
        self->nativeResult = (scriptContext->actionContext->h2c & 8) != 0;
        return 2;
    L76f:;
        if (scriptContext->effectHandle == 0) {
            self->nativeResult = BattleVisual_IsItemEffectSequenceWaitComplete(visualOwner->itemEffectTable);
            return 2;
        }
        goto Ldef;
    L772:; {
        u32 v = visualOwner->actionContext->b35;
        u32 f = 1;
        if (v != 8 && v != 1) f = 0;
        self->nativeResult = f;
        return 2;
    }
    L72d:;
        self->nativeResult = BattleVisual_FindActionUnitAtTileNative(self, visualOwner->actionContext);
        if (self->nativeResult != 0) return 2;
        goto Ldef;
    L773:; {
        s32 stepIndex;
        ScriptVm_ReadArguments(self, gBattleScriptSetActionStepIndexArgumentFormat, &stepIndex);
        visualOwner->unitStepState->stepIndex = stepIndex;
        if (stepIndex != 0) {
            UnitStepItemAccess *unitLink = (UnitStepItemAccess *)Battle_GetPrimaryActionUnitList(visualOwner->actionContext);
            if (unitLink == 0) {
                visualOwner->unitStepState->itemId = visualOwner->actionContext->itemId;
            } else {
                visualOwner->unitStepState->itemId = ((UnitStepItemAccess *)((u8 *)unitLink + stepIndex * 0x38))->itemId;
            }
        } else {
            visualOwner->unitStepState->itemId = visualOwner->actionContext->itemId;
        }
        return 2;
    }
    L770:;
    {
        u32 *itemEffectEntry;
        s32 b, a, c;
        if (scriptContext->effectHandle != 0) goto Ldef;
        itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualOwner->unitStepState->itemId, visualOwner->itemEffectTable);
        if (itemEffectEntry != 0) {
            ScriptVm_ReadArguments(self, gBattleScriptStartItemEffectSequenceArgumentFormat, &b, &a, &c);
            if ((u32)(c - 1) <= 2) {
                if (ItemData_IsTypeSeventeen(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeFifteenOrSixteen(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeNineteenOrTwenty(visualOwner->unitStepState->itemId) != 0) return 2;
                if (ItemData_IsTypeTwentyFour(visualOwner->unitStepState->itemId) != 0) return 2;
                if (func_02048a3c(visualOwner->unitStepState->itemId) != 0) return 2;
            }
            {
                u8 unitSlotA = Unit_GetProperty(b, 2);
                u8 unitSlotB = Unit_GetProperty(a, 2);
                EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry[0], c, unitSlotA, &unitSlotB, 1, 0);
            }
        }
        return 2;
    }
    L774:;
    {
        UnitActionStepStateAccess *visualState = visualOwner->unitStepState;
        u32 animationId = visualState->preparedResources->animationId;
        ActionUnitAccess *actionContext;
        u32 fl;
        switch (animationId < 0xff) {
        default:
            actionContext = visualOwner->actionContext;
            if (visualState->a28.f28_1 && visualState->itemId != 0) fl = 0x40; else fl = 0;
            UnitActor_QueueAnimationByUnit(actionContext->unit, animationId, actionContext->b34, (u8)fl, 0);
            goto wt;
            body:
            scriptContext->task->yield(1);
            wt:
            if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, visualOwner->actionContext->unit) == 0) goto body;
            break;
        case 0:
            break;
        }
        return 2;
    }
    L775:; {
        s32 a;
        ScriptVm_ReadArguments(self, gBattleScriptActionVisualFlagFiveArgumentFormat, &a);
        visualOwner->unitStepState->a28.f28_5 = a;
        visualOwner->unitStepState->a28.f28_6 = 0;
        return 2;
    }
    L776:;
        self->nativeResult = visualOwner->unitStepState->a28.f28_6;
        return 2;
    L777:; {
        s32 linkIndex, stepIndex;
        UnitStepItemAccess *unitLink;
        ScriptVm_ReadArguments(self, gBattleScriptTestActionUnitStepFlagsArgumentFormat, &linkIndex, &stepIndex);
        unitLink = Battle_GetActionUnitEntryByIndex(scriptContext->actionContext, linkIndex);
        if (unitLink == 0) {
            self->nativeResult = 0;
        } else {
            self->nativeResult = 0;
            if (((UnitStepItemAccess *)((u8 *)unitLink + stepIndex * 0x38))->h64 & 6) {
                self->nativeResult = 1;
                goto Ldef;
            }
        }
        return 2;
    }
    L787:; {
        s32 a;
        ScriptVm_ReadArguments(self, gBattleScriptActionVisualFlagEightArgumentFormat, &a);
        visualOwner->unitStepState->a28.f28_8 = (a == 0);
        return 2;
    }
    L78e:; {
        s32 a;
        ScriptVm_ReadArguments(self, gBattleScriptActionVisualFlagNineArgumentFormat, &a);
        visualOwner->unitStepState->a28.f28_9 = (a == 0);
        return 2;
    }
    Ldef:
    return BattleScript_DispatchNative(self, msg);
}
