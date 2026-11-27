#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off

typedef struct { u8 pad[0xc]; void (*wait)(u32 n); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } G;
typedef struct {
    u32 magicEffectHandle;
    u16 weaponAnimationId;
    u16 tileHeightDifferenceClass;
    void *animationScriptVm;
    u8 itemEffectResourceStorage[0x94];
} O;
typedef struct { u8 pad[0x21c]; void *nativeDispatcher; } Obj;
typedef struct {
    u16 magicResourceId;
    u8 magicResourceVariant;
    u8 pad3;
    u16 weaponAnimationOperation;
    u8 pad6[0xe];
    u16 animationScriptResourceId;
    u8 pad16a : 4;
    u8 waitForItemEffectResources : 1;
    u8 pad16b : 3;
} R;
typedef struct {
    u8 pad0[0x10];
    u8 targetTileX;
    u8 targetTileY;
    u16 h12a : 3;
    u16 scriptVariantIndex : 5;
    u16 h12c : 8;
    u8 pad14[0x20 - 0x14];
    u32 animationAbilityId;
    u8 pad24[0x2c - 0x24];
    u16 h2c;
    u16 itemId;
    u16 h30;
    u8 pad32[2];
    u8 animationDirection;
    u8 b35;
    u16 overrideAbilityId;
    u32 f38;
} S;
typedef struct { u8 pad[0x1c]; float f1c; u8 pad2[4]; float f24; u8 pad3[0x3c - 0x28]; float f3c; u8 pad4[4]; float f44; u8 pad5[0x9e - 0x48]; u16 h9e; } Q;
typedef struct { u8 *actor; u16 itemId; } T;

extern u16 BattleVisual_GetEffectiveAbilityId(S *s);
extern u16 BattleVisual_GetStoredAbilityId(S *s);
extern R *SystemData_GetAbilityVisualEntry(u32 id);
extern void AbilityEntry_GetData(u32 id);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *UnitActor_FindByUnit(void *g, u32 h);
extern s32 UnitActor_IsHideMarked(u8 *h);
extern s32 Unit_TestFlag(u32 h, u32 k);
extern void UnitActor_QueueFadeByUnit(u32 h, u32 k, u32 z);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(void *g, u32 h);
extern void UnitActor_SetHideMark(u8 *h, u32 z);
extern void UnitActor_SetVisible(u8 *h, u32 z);
extern void UnitActor_SetAnimationPaused(u8 *h, u32 z);
extern void BattleVisual_PlayFlaggedUnitEffects(S *s, Vt *v);
extern void BattleVisual_PlayAnimationAndUnitEffect(u32 a, u32 b, u32 c, Vt *v);
extern s32 BattleVisual_UsesReactionAbilityPresentation(S *s);
extern s32 Battle_UsesItemArcTargetResolution(u32 a, u32 b);
extern s32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 a, u32 b);
extern Q *Battle_GetPrimaryActionUnitList(S *s);
extern void Unit_GetTilePosition(u32 h, u8 *a, u8 *b);
extern void Battle_LoadArrowFrameFromTilePositions(u32 a, u32 b, u32 c, u32 d, u32 e, Vt *v);
extern void Battle_LoadArrowFrameFromWorldPositions(u32 a, u32 b, u32 c, u32 d, u32 e, Vt *v);
extern float _fmul(float a, float b);
extern s32 _ffix(float a);
extern void *File_ReadAllocated(void *a, void *b, Vt *v, u32 z);
extern void *ScriptVm_Create(void *a, u32 b, void *c);
extern void OS_SPrintf(void *d, const void *s, u32 a);
extern const u8 gBattleMburstScriptPath[];
extern const u8 gBattleSpaScriptPathFmt[];
extern const u8 gBattleVisualActionAnimationScriptArgumentFormat[];
extern void BattleScript_DispatchNative(void);
extern u16 Map_ClassifyTileHeightDifference(u32 a, u32 b, u32 c, u32 d);
extern u32 UnitActor_PrepareWeaponAnimationLayers(void *g, u8 *h, u32 a, u16 b, u16 c, u8 d, s32 e, Vt *v);
extern void ResourceHeap_EnsureAllocatedRegion(void);
extern s32 BattleVisual_UsesActionAnimationEffects(S *s);
extern void BattleVisual_RequestActionItemEffectResources(S *s, void *l);
extern s32 BattleVisual_AreEffectHandlesReadyOrAbsent(void *l);
extern void BattleVisual_CreateItemEffectInstances(S *s, void *l);
extern void UnitActor_QueueTurnByUnit(u32 h, u32 a, u32 n);
extern u32 UnitActor_PrepareAbilityAnimation(void *g, u8 *h, u32 a, u32 b, u32 c, s32 *d, Vt *v);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u8 d, u32 e);
extern void UnitActor_QueueAnimationWaitByUnit(u32 h);
extern void *Task_Create(u32 a, void *cb, u32 b, u32 c);
extern void BattleVisual_PlayActorAnimationSoundsTask(void *v);
extern void *BattleScript_LoadProgramAndCreateVm(Vt *v, u32 a);
extern void ScriptVm_PushArguments(void *o, const void *f, u32 a, u32 b);
extern s32 ScriptVm_CallFunction(void *o, u32 a, u32 b);
extern u32 Efx_RequestMagicResource(u32 a, u32 b);
extern void Efx_WaitForHandleReadyOrAbsent(u32 a, Vt *v);
extern void Task_Kill(void *p);

#define WAIT_FREE() do { a0->vt->wait(1); } while (*(s32 *)(Battle_GetContext() + 0x3000 + 0xdd0) != 0)
#define WAIT_LOAD(n) goto c##n; b##n: a0->vt->wait(1); c##n: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0) goto b##n;

u32 BattleVisual_PrepareAndPlayActionAnimations(G *a0, S *s, O *animationResources)
{
    struct { u8 pb[4]; s32 xx; u32 x; s32 flag; T tt; u8 scriptPathBuffer[0x40]; } animationWorkspace;
    void *animationSoundTask;
    R *abilityVisualEntry;
    u8 *actingUnitActor;
    u32 visualAbilityId;

    animationWorkspace.flag = 0;
    visualAbilityId = BattleVisual_GetEffectiveAbilityId(s);
    if (s->h2c & 0x10) visualAbilityId = s->overrideAbilityId;
    abilityVisualEntry = SystemData_GetAbilityVisualEntry(visualAbilityId);
    MI_CpuFill8(animationResources, 0, 0xa0);
    *(u32 *)animationResources->itemEffectResourceStorage = 0;
    animationSoundTask = 0;
    if (s->f38 != 0) {
        actingUnitActor = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        if (UnitActor_IsHideMarked(actingUnitActor) != 0) {
            if (Unit_TestFlag(s->f38, 0xe) == 0) {
                UnitActor_QueueFadeByUnit(s->f38, 0x10, 1);
                WAIT_LOAD(1)
                UnitActor_SetHideMark(actingUnitActor, 0);
                UnitActor_SetVisible(actingUnitActor, 1);
                UnitActor_QueueFadeByUnit(s->f38, 0x10, 0);
                WAIT_LOAD(2)
                UnitActor_SetAnimationPaused(actingUnitActor, 1);
            }
        }
    }
    BattleVisual_PlayFlaggedUnitEffects(s, a0->vt);
    if (s->h2c & 4) BattleVisual_PlayAnimationAndUnitEffect(s->f38, 3, s->animationDirection, a0->vt);
    if (BattleVisual_UsesReactionAbilityPresentation(s) != 0) goto end;
    if (Battle_UsesItemArcTargetResolution(s->itemId, visualAbilityId) != 0) {
        Q *arrowUnitResult = Battle_GetPrimaryActionUnitList(s);
        if (arrowUnitResult == 0) {
            Unit_GetTilePosition(s->f38, &animationWorkspace.pb[3], &animationWorkspace.pb[2]);
            Battle_LoadArrowFrameFromTilePositions(animationWorkspace.pb[3], animationWorkspace.pb[2], s->targetTileX, s->targetTileY, 0, a0->vt);
        } else {
            s32 v0 = _ffix(_fmul(100.0f, arrowUnitResult->f1c));
            s32 v1 = _ffix(_fmul(100.0f, arrowUnitResult->f24));
            s32 v2 = _ffix(_fmul(100.0f, arrowUnitResult->f3c));
            s32 v3 = _ffix(_fmul(100.0f, arrowUnitResult->f44));
            Battle_LoadArrowFrameFromWorldPositions((s16)v0, (s16)v1, (s16)v2, (s16)v3, 0, a0->vt);
        }
    } else if (Battle_UsesTypeTwentyFourItemArrowCurve(s->itemId, visualAbilityId) != 0) {
        Battle_LoadArrowFrameFromTilePositions(0, 0, 0, 0, 1, a0->vt);
    }
    if (s->b35 != 7 && s->b35 != 8) goto notgame;
    animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated((void *)gBattleMburstScriptPath, &animationWorkspace.x, a0->vt, 1), 0x800, BattleScript_DispatchNative);
    goto afterstr;
notgame:
    {
        u32 scriptVariantIndex = s->scriptVariantIndex;
        if (scriptVariantIndex != 0 && scriptVariantIndex <= 4) {
            OS_SPrintf(animationWorkspace.scriptPathBuffer, gBattleSpaScriptPathFmt, scriptVariantIndex);
            animationResources->animationScriptVm = ScriptVm_Create(File_ReadAllocated(animationWorkspace.scriptPathBuffer, &animationWorkspace.xx, a0->vt, 1), 0x800, BattleScript_DispatchNative);
        }
    }
afterstr:
    animationResources->weaponAnimationId = 0xff;
    if (s->f38 != 0 && s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
        u8 *weaponAnimationActor = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        u16 r9;
        Q *primaryUnitResult;
        Unit_GetTilePosition(s->f38, &animationWorkspace.pb[1], &animationWorkspace.pb[0]);
        animationResources->tileHeightDifferenceClass = Map_ClassifyTileHeightDifference(animationWorkspace.pb[1], animationWorkspace.pb[0], s->targetTileX, s->targetTileY);
        r9 = 0;
        primaryUnitResult = Battle_GetPrimaryActionUnitList(s);
        if (primaryUnitResult != 0) {
            if (s->b35 == 1) r9 = primaryUnitResult->h9e;
        }
        if ((s->h2c & 1) && s->h30 == 0x340) {
            animationResources->weaponAnimationId = 0xfffe;
        } else {
            u32 r10 = s->b35 == 1;
            u16 storedAbilityId = BattleVisual_GetStoredAbilityId(s);
            animationResources->weaponAnimationId = UnitActor_PrepareWeaponAnimationLayers((u8 *)a0 + 0x1b8 + 0x9c00, weaponAnimationActor, s->itemId, r9, storedAbilityId, (u8)animationResources->tileHeightDifferenceClass, r10, a0->vt);
        }
        if (abilityVisualEntry->waitForItemEffectResources) {
            ResourceHeap_EnsureAllocatedRegion();
            if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
                if (BattleVisual_UsesActionAnimationEffects(s) != 0) BattleVisual_RequestActionItemEffectResources(s, animationResources->itemEffectResourceStorage);
            }
            do { a0->vt->wait(1); } while (BattleVisual_AreEffectHandlesReadyOrAbsent(animationResources->itemEffectResourceStorage) == 0);
        }
        if (abilityVisualEntry->weaponAnimationOperation == 0xffff || abilityVisualEntry->weaponAnimationOperation == 0xfffd) {
            WAIT_FREE();
            a0->vt->wait(1);
            BattleVisual_CreateItemEffectInstances(s, animationResources->itemEffectResourceStorage);
            a0->vt->wait(1);
        }
        if (s->animationAbilityId == 0) {
            UnitActor_QueueTurnByUnit(s->f38, s->animationDirection, 4);
            do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
            WAIT_FREE();
            return 0;
        }
    }
    {
        u32 abilityAnimationId;
        AbilityEntry_GetData((u16)s->animationAbilityId);
        actingUnitActor = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
        if (actingUnitActor != 0 && s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
            if ((s->h2c & 1) && s->h30 == 0x340) {
                abilityAnimationId = 7;
            } else {
                abilityAnimationId = UnitActor_PrepareAbilityAnimation((u8 *)a0 + 0x1b8 + 0x9c00, actingUnitActor, s->itemId, (u16)s->animationAbilityId, BattleVisual_GetStoredAbilityId(s), &animationWorkspace.flag, a0->vt);
            }
        } else {
            abilityAnimationId = 0xff;
        }
        if (s->f38 != 0) UnitActor_QueueTurnByUnit(s->f38, s->animationDirection, 4);
        if (abilityAnimationId != 0xff) {
            u8 *animationSoundActor;
            WAIT_FREE();
            do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
            if (s->b35 != 4 && s->b35 != 5 && s->b35 != 6) {
                void *createdSoundTask;
                u8 *soundTaskStartContext;
                animationSoundActor = UnitActor_FindByUnit((u8 *)a0 + 0x1b8 + 0x9c00, s->f38);
                UnitActor_QueueAnimationByUnit(s->f38, abilityAnimationId, s->animationDirection, animationWorkspace.flag != 0 ? 0x40 : 0, 0);
                goto cA;
bA: a0->vt->wait(1);
cA: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0) goto bA;
                UnitActor_QueueAnimationWaitByUnit(s->f38);
                soundTaskStartContext = Battle_GetContext();
                *(s8 *)(soundTaskStartContext + 0xc000 + 0x93c) = *(s8 *)(soundTaskStartContext + 0xc900 + 0x3c) + 1;
                createdSoundTask = Task_Create(0xc, BattleVisual_PlayActorAnimationSoundsTask, 0x400, 0xa9);
                ((T **)createdSoundTask)[2] = &animationWorkspace.tt;
                animationWorkspace.tt.actor = animationSoundActor;
                animationSoundTask = createdSoundTask;
                animationWorkspace.tt.itemId = s->itemId;
            }
        }
    }
    if (s->b35 != 7 && s->b35 != 8 && abilityVisualEntry->animationScriptResourceId != 0) {
        if (BattleVisual_UsesActionAnimationEffects(s) != 0) animationResources->animationScriptVm = BattleScript_LoadProgramAndCreateVm(a0->vt, abilityVisualEntry->animationScriptResourceId);
    }
    animationResources->magicEffectHandle = 0;
    if (abilityVisualEntry->magicResourceId != 0 && BattleVisual_UsesActionAnimationEffects(s) != 0) {
        Obj *animationScriptVm = animationResources->animationScriptVm;
        u32 magicResourceVariant = abilityVisualEntry->magicResourceVariant;
        if (animationScriptVm != 0) {
            animationScriptVm->nativeDispatcher = BattleScript_DispatchNative;
            ScriptVm_PushArguments(animationResources->animationScriptVm, gBattleVisualActionAnimationScriptArgumentFormat, s->f38, s->animationDirection);
            {
                s32 scriptEntryResult = ScriptVm_CallFunction(animationResources->animationScriptVm, 0, 1);
                if (scriptEntryResult > 0) magicResourceVariant = (u8)scriptEntryResult;
            }
        }
        if (s->b35 == 5) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x80, magicResourceVariant);
        else if (s->b35 == 6) animationResources->magicEffectHandle = Efx_RequestMagicResource(0x146, magicResourceVariant);
        else animationResources->magicEffectHandle = Efx_RequestMagicResource(abilityVisualEntry->magicResourceId, magicResourceVariant);
    }
    if (animationResources->magicEffectHandle != 0) Efx_WaitForHandleReadyOrAbsent(animationResources->magicEffectHandle, a0->vt);
    WAIT_FREE();
    if (s->f38 != 0) {
        do { a0->vt->wait(1); } while (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, s->f38) == 0);
    }
    if (animationSoundTask != 0) {
        u8 *soundTaskEndContext;
        a0->vt->wait(1);
        Task_Kill(animationSoundTask);
        soundTaskEndContext = Battle_GetContext();
        *(s8 *)(soundTaskEndContext + 0xc000 + 0x93c) = *(s8 *)(soundTaskEndContext + 0xc900 + 0x3c) - 1;
    }
end:
    return animationResources->magicEffectHandle;
}
