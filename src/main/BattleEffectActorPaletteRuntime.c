#include "efx_attachment_slots.h"
#include "efx_scene_transitions.h"
#include "battle_context.h"
#include "battle_effect_actor_palette_refresh_storage.h"
#include "unit_actor.h"
#include "efx_node.h"

typedef struct BattleEffectActorLinkView {
    struct BattleEffectActorLinkView *next;
} BattleEffectActorLinkView;


typedef struct {
    u8 pad[0x1ef];
    u8 targetSlotCount;
} BattleEffectInstanceView;

u32 gBattleEffectActorPaletteTransfersEnabled = 1;
BattleEffectActorPaletteRefreshRequest gBattleEffectActorPaletteRefreshRequestStorage;

extern BattleEffectInstanceView *gEfxCurrentInstance;

extern BattleContext *Battle_GetContext(void);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern s32 Unit_GetByBattleSlot(s32);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void UnitActor_SetPivot(u32, u32, s32);
extern u32 UnitActor_GetPaletteData(void *, u32, void *);
extern void *Mem_AllocByCategory(u32, u32);
extern void Mem_FreeAny(void *);
extern u32 UnitActor_GetPaletteAddress(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(u32, u32);
extern void UnitActor_SetColor(u32, u32);
extern void UnitActor_SetAlpha(u32, u32);
extern void UnitActor_SetRotation(u32, u32);
extern void UnitActor_SetScale(u32, u32, u32);
extern void UnitActorManager_SetPaletteUpdatesEnabled(u8 *, s32);
extern void TransferQueue_Push(u32, u32, u32, u32);
extern void TransferQueue_PushAndFree(s32, u32, void *, u32);
extern u32 Curve_EvaluateColorChannels(void *, u32);
extern EfxActorPaletteRecord *BattleEffect_FindActorPaletteRecord(EfxActorPaletteElement *, u32);

void BattleEffect_UpdateActorPaletteAndTransforms(EfxActorPaletteElement *element);

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma optimization_level 2
static inline void BattleEffect_AddActorPaletteRecord(EfxActorPaletteElement *element, EfxActorPaletteElementResource *effectDefinition, BattleContext *battleContext, u32 actorPaletteIndex, u32 actor)
{
    void *sourcePaletteData;
    element->actorPalettes[actorPaletteIndex].actor = (void *)actor;
    UnitActor_SetPivot(actor, 0, -8);
    if (effectDefinition->colorApplicationMode == 1 && effectDefinition->colorUpdatesDisabled == 0) {
        element->actorPalettes[actorPaletteIndex].paletteByteCount = UnitActor_GetPaletteData((u8 *)&battleContext->actorManager, actor, &sourcePaletteData);
        element->actorPalettes[actorPaletteIndex].outputPalette = Mem_AllocByCategory(element->actorPalettes[actorPaletteIndex].paletteByteCount, 0);
        MI_CpuFill8(element->actorPalettes[actorPaletteIndex].outputPalette, 0, element->actorPalettes[actorPaletteIndex].paletteByteCount);
        element->actorPalettes[actorPaletteIndex].paletteDestinationAddress = UnitActor_GetPaletteAddress(actor);
        if (gBattleEffectActorPaletteTransfersEnabled != 0) UnitActor_SetPaletteUpdatesEnabled(actor, 0);
        element->actorPalettes[actorPaletteIndex].sourcePalette = Mem_AllocByCategory(element->actorPalettes[actorPaletteIndex].paletteByteCount, 0);
        MI_CpuCopy8(sourcePaletteData, element->actorPalettes[actorPaletteIndex].sourcePalette, element->actorPalettes[actorPaletteIndex].paletteByteCount);
    }
}

s32 BattleEffect_InitializeActorPaletteAndTransforms(EfxActorPaletteElement *element, EfxNode *emissionNode, s32 emissionInputFx12)
{
    u32 n;
    u32 x;
    EfxActorPaletteElementResource *effectDefinition;
    BattleContext *battleContext;
    s32 exclusionIndex;
    u32 actor;
    u32 filteredActorCursor;
    u32 attachmentActor;
    u32 excludedTargetUnit;
    u32 excludedPrimaryAttachmentActor;
    u32 excludedAttachmentActor;
    u32 excludedIndexedAttachmentActor;

    battleContext = Battle_GetContext();
    if (EfxElement_InitializeCommonState(&element->base, emissionNode, emissionInputFx12) == 0) return 0;
    effectDefinition = (EfxActorPaletteElementResource *)element->base.elementResource;
    MI_CpuFill8(element->actorPalettes, 0, 0x168);
    MI_CpuFill8(&gBattleEffectActorPaletteRefreshRequestStorage, 0, sizeof(gBattleEffectActorPaletteRefreshRequestStorage));
    switch (effectDefinition->actorSelection) {
    case 0:
        n = 0;
        actor = (u32)battleContext->actorManager.activeActorHead;
        goto c0;
    b0:
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        actor = (u32)((UnitActor *)actor)->next;
        n++;
    c0:
        if (actor == 0) break;
        goto b0;
    case 1:
        x = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (x == 0) break;
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, 0, x);
        break;
    case 2:
        x = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (x == 0) break;
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, 0, x);
        break;
    case 3:
        n = Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex);
        x = Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex);
        n = Unit_GetByBattleSlot(n);
        x = Unit_GetByBattleSlot(x);
        attachmentActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, n);
        actor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, x);
        n = 0;
        if (attachmentActor != 0) {
            BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, 0, attachmentActor);
            n++;
        }
        if (actor == 0) break;
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        break;
    case 4:
        excludedPrimaryAttachmentActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        filteredActorCursor = (u32)battleContext->actorManager.activeActorHead;
        n = 0;
        goto c4;
    b4:
        if (filteredActorCursor == excludedPrimaryAttachmentActor) { filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next; goto c4; }
        exclusionIndex = 0;
        goto ci4;
    bi4:
        excludedTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(exclusionIndex));
        if (excludedTargetUnit == 0) {
            exclusionIndex = gEfxCurrentInstance->targetSlotCount;
            goto ei4;
        }
        if (filteredActorCursor == UnitActor_FindByUnit((u8 *)&battleContext->actorManager, excludedTargetUnit)) goto ei4;
        exclusionIndex++;
    ci4:
        if (exclusionIndex < gEfxCurrentInstance->targetSlotCount) goto bi4;
    ei4:
        if (exclusionIndex < gEfxCurrentInstance->targetSlotCount) { filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next; goto c4; }
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, filteredActorCursor);
        n++;
        filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next;
    c4:
        if (filteredActorCursor == 0) break;
        goto b4;
    case 5:
        n = 0;
        goto c5;
    b5:
        actor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n)));
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        n++;
    c5:
        if (n >= gEfxCurrentInstance->targetSlotCount) break;
        goto b5;
    case 6:
        x = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (x != 0) {
            BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, 0, x);
        }
        n = 1;
        goto c6;
    b6:
        actor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n - 1)));
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        n++;
    c6:
        if (n >= gEfxCurrentInstance->targetSlotCount + 1) break;
        goto b6;
    case 7:
        excludedAttachmentActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        actor = (u32)battleContext->actorManager.activeActorHead;
        n = 0;
        goto c7;
    b7:
        if (actor == excludedAttachmentActor) goto n7;
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        n++;
    n7:
        actor = (u32)((UnitActor *)actor)->next;
    c7:
        if (actor == 0) break;
        goto b7;
    case 8:
        excludedIndexedAttachmentActor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
        actor = (u32)battleContext->actorManager.activeActorHead;
        n = 0;
        goto c8;
    b8:
        if (actor == excludedIndexedAttachmentActor) goto n8;
        BattleEffect_AddActorPaletteRecord(element, effectDefinition, battleContext, n, actor);
        n++;
    n8:
        actor = (u32)((UnitActor *)actor)->next;
    c8:
        if (actor != 0) goto b8;
        break;
    }
    BattleEffect_UpdateActorPaletteAndTransforms(element);
    return 1;
}
#pragma optimization_level reset
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
#pragma opt_strength_reduction reset

void BattleEffect_ApplyActorColorAndAlpha(EfxActorPaletteElementResource *effectDefinition, u32 actor, u32 color, u32 alpha)
{
    if (effectDefinition->colorUpdatesDisabled == 1) return;
    UnitActor_SetColor(actor, color);
    UnitActor_SetAlpha(actor, alpha);
}

void BattleEffect_QueuePaletteTransferAndSetActorAlpha(EfxActorPaletteElementResource *effectDefinition, u32 actor, u32 destinationAddress, u32 sourceAddress, u32 byteCount, u8 alpha)
{
    if (effectDefinition->colorUpdatesDisabled == 1) return;
    if (gBattleEffectActorPaletteTransfersEnabled != 0) TransferQueue_Push(1, destinationAddress, sourceAddress, byteCount);
    UnitActor_SetAlpha(actor, alpha);
}

void BattleEffect_ApplyActorColorRotationAndScale(EfxActorPaletteElementResource *effectDefinition, EfxActorPaletteElement *element, u32 actor, s32 color)
{
    BattleEffect_ApplyActorColorAndAlpha(effectDefinition, actor, color, element->color.channels[3]);
    UnitActor_SetRotation(actor, (u16)element->actorRotation.z);
    UnitActor_SetScale(actor, element->actorScale.x, element->actorScale.y);
}

void BattleEffect_ApplyPaletteOffsetsAndActorTransforms(EfxActorPaletteElementResource *effectDefinition, EfxActorPaletteElement *element, EfxActorPaletteRecord *paletteRecord, u32 redOffset, u32 greenOffset, u32 blueOffset)
{
    u32 i = 0;
    goto cond;
body:
    {
        u16 sourceColor = paletteRecord->sourcePalette[i];
        u8 sourceGreen = (sourceColor & 0x3e0) >> 5;
        u8 sourceRed = sourceColor & 0x1f;
        u8 sourceBlue = (sourceColor & 0x7c00) >> 10;
        u32 r = (u8)(redOffset + sourceRed);
        u32 g = (u8)(greenOffset + sourceGreen);
        u32 b = (u8)(blueOffset + sourceBlue);
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (b > 0x1f) b = 0x1f;
        paletteRecord->outputPalette[i] = r | (g << 5) | (b << 10);
    }
    i++;
cond:
    if (i < paletteRecord->paletteByteCount / 2) goto body;
    BattleEffect_QueuePaletteTransferAndSetActorAlpha(effectDefinition, (u32)paletteRecord->actor, paletteRecord->paletteDestinationAddress, (u32)paletteRecord->outputPalette, paletteRecord->paletteByteCount, element->color.channels[3]);
    UnitActor_SetRotation((u32)paletteRecord->actor, (u16)element->actorRotation.z);
    UnitActor_SetScale((u32)paletteRecord->actor, element->actorScale.x, element->actorScale.y);
}

s32 BattleEffect_UpdateActorColorAndTransforms(EfxActorPaletteElement *element, struct EfxNode *node, s32 evaluationIncrementFx12)
{
    s32 updateResult = EfxElement_UpdateCommonState(&element->base, node, evaluationIncrementFx12);
    if (updateResult == 0) return updateResult;
    BattleEffect_UpdateActorPaletteAndTransforms(element);
    return updateResult;
}

#pragma opt_strength_reduction off
void BattleEffect_UpdateActorPaletteAndTransforms(EfxActorPaletteElement *element)
{
    volatile u32 dead;
    u32 paletteRecordIndex;
    u32 paletteExclusionIndex;
    u32 paletteTargetIndex;
    u32 paletteCombinedTargetIndex;
    u32 excludedTargetUnit;
    u32 excludedPaletteActor;
    u32 paletteTargetUnit;
    EfxActorPaletteElementResource *effectDefinition;
    u32 greenOffset;
    u32 yb;
    u32 targetSlotIndex;
    s32 actorColorBgr555;
    u8 *battleContextBytes;
    u32 za;
    EfxActorPaletteRecord *refreshedPaletteRecord;
    EfxActorPaletteRecord *paletteRecord;
    u32 redOffset;
    u32 ya;
    EfxElementVec4 rotationCurveOutput, scaleCurveOutput;
    EfxElementVec4 *qp;
    u32 blueOffset;
    u32 packedCurveColor;
    u32 xb;
    u32 actorCursor;
    u32 attachmentActor;
    u32 selectedTargetActor;
    u32 xa_3;
    u32 filteredActorCursor;
    void *currentInstanceRef;
    u32 colorTargetIndex;
    u32 targetActor;
    u32 combinedColorTargetIndex;
    u32 combinedActor;
    u32 z7;
    u32 z8;
    u32 otherThanAttachmentActorCursor;
    u32 otherThanTargetActorCursor;
    battleContextBytes = (u8 *)(u8 *)Battle_GetContext();
    effectDefinition = (EfxActorPaletteElementResource *)element->base.elementResource;
    if (gBattleEffectActorPaletteRefreshRequestStorage.pending != 0) {
        if (effectDefinition->colorApplicationMode == 1 && effectDefinition->actorSelection == 2) {
            refreshedPaletteRecord = BattleEffect_FindActorPaletteRecord(element, gBattleEffectActorPaletteRefreshRequestStorage.actor);
            if (refreshedPaletteRecord != 0) MI_CpuCopy8((void *)gBattleEffectActorPaletteRefreshRequestStorage.sourcePaletteAddress, refreshedPaletteRecord->sourcePalette, gBattleEffectActorPaletteRefreshRequestStorage.paletteByteCount);
            gBattleEffectActorPaletteRefreshRequestStorage.pending = 0;
        }
    }
    if (effectDefinition->colorUpdatesDisabled == 0) {
        packedCurveColor = Curve_EvaluateColorChannels(&effectDefinition->color, element->base.evaluationIndex);
        element->color.rgba = packedCurveColor;
        dead = packedCurveColor;
        element->color.channels[0] = element->color.channels[0] << 1;
        if (element->color.channels[0] > 0x1f) element->color.channels[0] = 0x1f;
        element->color.channels[1] = element->color.channels[1] << 1;
        if (element->color.channels[1] > 0x1f) element->color.channels[1] = 0x1f;
        element->color.channels[2] = element->color.channels[2] << 1;
        if (element->color.channels[2] > 0x1f) element->color.channels[2] = 0x1f;
        actorColorBgr555 = (u16)(element->color.channels[0] | (element->color.channels[1] << 5) | (element->color.channels[2] << 10));
        element->color.channels[3] = element->color.channels[3] << 1;
        if (element->color.channels[3] == 0) {
            element->color.channels[3] = 1;
        } else if (element->color.channels[3] > 0x1f) {
            element->color.channels[3] = 0x1f;
        }
    }
    rotationCurveOutput = Curve_EvaluateVector(&effectDefinition->actorRotation, element->base.evaluationIndex);
    qp = &element->actorRotation;
    *qp = rotationCurveOutput;
    element->actorRotation.z = (u16)element->actorRotation.z;
    scaleCurveOutput = Curve_EvaluateVector(&effectDefinition->actorScale, element->base.evaluationIndex);
    qp = &element->actorScale;
    *qp = scaleCurveOutput;

    if (effectDefinition->colorApplicationMode == 0) {
        switch (effectDefinition->actorSelection) {
        case 0:
            actorCursor = *(u32 *)(battleContextBytes + 0xc358);
            goto c0;
        b0:
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, actorCursor, actorColorBgr555);
            actorCursor = (u32)((UnitActor *)actorCursor)->next;
        c0:
            if (actorCursor != 0) goto b0;
            return;
        case 1:
            attachmentActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
            if (attachmentActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, attachmentActor, actorColorBgr555);
            return;
        case 2:
            selectedTargetActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
            if (selectedTargetActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, selectedTargetActor, actorColorBgr555);
            return;
        case 3:
            xa_3 = Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex);
            ya = Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex);
            xa_3 = Unit_GetByBattleSlot(xa_3);
            ya = Unit_GetByBattleSlot(ya);
            xa_3 = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, xa_3);
            ya = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, ya);
            if (xa_3 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, xa_3, actorColorBgr555);
            if (ya == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, ya, actorColorBgr555);
            return;
        case 4:
            za = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
            filteredActorCursor = *(u32 *)(battleContextBytes + 0xc358);
            goto c4;
        b4:
            if (filteredActorCursor == za) {
                filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next;
                goto c4;
            }
            currentInstanceRef = &gEfxCurrentInstance;
            targetSlotIndex = 0;
            goto ci4;
        bi4:
            excludedTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(targetSlotIndex));
            if (excludedTargetUnit == 0) {
                targetSlotIndex = (*(struct { u8 pad[0x1ef]; u8 n; } **)currentInstanceRef)->n;
                goto ei4;
            }
            if (filteredActorCursor == UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, excludedTargetUnit)) goto ei4;
            targetSlotIndex++;
        ci4:
            if (targetSlotIndex < (*(struct { u8 pad[0x1ef]; u8 n; } **)currentInstanceRef)->n) goto bi4;
        ei4:
            if (targetSlotIndex < (*(struct { u8 pad[0x1ef]; u8 n; } **)currentInstanceRef)->n) {
                filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next;
                goto c4;
            }
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, filteredActorCursor, actorColorBgr555);
            filteredActorCursor = (u32)((UnitActor *)filteredActorCursor)->next;
        c4:
            if (filteredActorCursor != 0) goto b4;
            return;
        case 5:
            colorTargetIndex = 0;
            goto c5;
        b5:
            targetActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(colorTargetIndex)));
            if (targetActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, targetActor, actorColorBgr555);
            colorTargetIndex++;
        c5:
            if (colorTargetIndex < gEfxCurrentInstance->targetSlotCount) goto b5;
            return;
        case 6:
            combinedActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
            if (combinedActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, combinedActor, actorColorBgr555);
            combinedColorTargetIndex = 0;
            goto c6;
        b6:
            combinedActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(combinedColorTargetIndex)));
            if (combinedActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, combinedActor, actorColorBgr555);
            combinedColorTargetIndex++;
        c6:
            if (combinedColorTargetIndex < gEfxCurrentInstance->targetSlotCount) goto b6;
            return;
        case 7:
            z7 = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
            otherThanAttachmentActorCursor = *(u32 *)(battleContextBytes + 0xc358);
            goto c7;
        b7:
            BattleEffect_FindActorPaletteRecord(element, otherThanAttachmentActorCursor);
            if (otherThanAttachmentActorCursor != z7) BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, otherThanAttachmentActorCursor, actorColorBgr555);
            otherThanAttachmentActorCursor = (u32)((UnitActor *)otherThanAttachmentActorCursor)->next;
        c7:
            if (otherThanAttachmentActorCursor != 0) goto b7;
            return;
        case 8:
            z8 = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
            otherThanTargetActorCursor = *(u32 *)(battleContextBytes + 0xc358);
            goto c8;
        b8:
            BattleEffect_FindActorPaletteRecord(element, otherThanTargetActorCursor);
            if (otherThanTargetActorCursor != z8) BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, otherThanTargetActorCursor, actorColorBgr555);
            otherThanTargetActorCursor = (u32)((UnitActor *)otherThanTargetActorCursor)->next;
        c8:
            if (otherThanTargetActorCursor != 0) goto b8;
            return;
        }
    } else {
    if (effectDefinition->colorApplicationMode != 1) return;
    redOffset = actorColorBgr555 & 0x1f;
    greenOffset = (u8)((actorColorBgr555 & 0x3e0) >> 5);
    blueOffset = (u8)((actorColorBgr555 & 0x7c00) >> 10);
    switch (effectDefinition->actorSelection) {
    case 0:
        paletteRecordIndex = 0;
        goto d0c;
    d0b:
        paletteRecord = &element->actorPalettes[paletteRecordIndex];
        if (paletteRecord->actor == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteRecordIndex++;
    d0c:
        if (paletteRecordIndex < 0x12) goto d0b;
        return;
    case 1:
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        return;
    case 2:
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        return;
    case 3:
        xb = Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex);
        yb = Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex);
        xb = Unit_GetByBattleSlot(xb);
        yb = Unit_GetByBattleSlot(yb);
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, xb);
        yb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, yb);
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        if (yb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, yb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        return;
    case 4:
        excludedPaletteActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        xb = *(u32 *)(battleContextBytes + 0xc358);
        goto e4c;
    e4b:
        if (xb == excludedPaletteActor) {
            xb = (u32)((UnitActor *)xb)->next;
            goto e4c;
        }
        paletteExclusionIndex = 0;
        goto e4ic;
    e4ib:
        paletteTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteExclusionIndex));
        if (xb == UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, paletteTargetUnit)) goto e4ie;
        paletteExclusionIndex++;
    e4ic:
        if (paletteExclusionIndex < gEfxCurrentInstance->targetSlotCount) goto e4ib;
    e4ie:
        if (paletteExclusionIndex < gEfxCurrentInstance->targetSlotCount) {
            xb = (u32)((UnitActor *)xb)->next;
            goto e4c;
        }
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        xb = (u32)((UnitActor *)xb)->next;
    e4c:
        if (xb != 0) goto e4b;
        return;
    case 5:
        paletteTargetIndex = 0;
        goto e5c;
    e5b:
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteTargetIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteTargetIndex++;
    e5c:
        if (paletteTargetIndex < gEfxCurrentInstance->targetSlotCount) goto e5b;
        return;
    case 6:
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteCombinedTargetIndex = 0;
        goto e6c;
    e6b:
        xb = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteCombinedTargetIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteCombinedTargetIndex++;
    e6c:
        if (paletteCombinedTargetIndex < gEfxCurrentInstance->targetSlotCount) goto e6b;
        return;
    case 7:
        excludedPaletteActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(element->base.node->attachmentIndex)));
        xb = *(u32 *)(battleContextBytes + 0xc358);
        battleContextBytes = (u8 *)excludedPaletteActor;
        goto e7c;
    e7b:
        if (xb == (u32)battleContextBytes) goto e7n;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
    e7n:
        xb = (u32)((UnitActor *)xb)->next;
    e7c:
        if (xb != 0) goto e7b;
        return;
    case 8:
        excludedPaletteActor = UnitActor_FindByUnit(battleContextBytes + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(element->base.node->attachmentIndex)));
        xb = *(u32 *)(battleContextBytes + 0xc358);
        battleContextBytes = (u8 *)excludedPaletteActor;
        goto e8c;
    e8b:
        if (xb == (u32)battleContextBytes) goto e8n;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
    e8n:
        xb = (u32)((UnitActor *)xb)->next;
    e8c:
        if (xb != 0) goto e8b;
        return;
    }
    }
}
#pragma opt_strength_reduction reset

void BattleEffect_NoopDraw(void)
{
}

#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#define BLK_HEAD(e, f) \
    if ((f)->restoreOnRelease == 1 && (f)->colorUpdatesDisabled == 0) { \
        UnitActor_SetColor((u32)(e)->actor, 0x7fff); \
        UnitActor_SetAlpha((u32)(e)->actor, 0x1f); \
        if ((f)->colorApplicationMode == 1) {

#define CAT(a, b) a##b
#define XCAT(a, b) CAT(a, b)
#define COPY(e, d, bound) \
            {   paletteHalfwordIndex = 0; \
                goto XCAT(cc, __LINE__); \
            XCAT(cb, __LINE__): \
                d[paletteHalfwordIndex] = (e)->sourcePalette[paletteHalfwordIndex]; \
                paletteHalfwordIndex++; \
            XCAT(cc, __LINE__): \
                if (paletteHalfwordIndex < (bound) >> 1) goto XCAT(cb, __LINE__); \
            }

#define BLK_SHOW(e, k) \
            if (gBattleEffectActorPaletteTransfersEnabled != 0) { \
                TransferQueue_PushAndFree(1, (e)->paletteDestinationAddress, ((u16 * volatile *)restorePaletteBuffers)[k], (e)->paletteByteCount); \
            } else { \
                Mem_FreeAny(((u16 * volatile *)restorePaletteBuffers)[k]); \
            }

#define BLK_TAIL(e, f) \
        } \
    } \
    UnitActor_SetRotation((u32)(e)->actor, 0); \
    UnitActor_SetScale((u32)(e)->actor, 0x1000, 0x1000); \
    if ((f)->colorUpdatesDisabled == 0 && gEfxScenePaletteTransitionControlStorage.paletteTransitionActive == 0) { \
        UnitActor_SetPaletteUpdatesEnabled((u32)(e)->actor, 1); \
    }

#define OBJ(fn, ex) \
    (void *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, Unit_GetByBattleSlot(fn(ex)))

#define SEL(self) ((self)->base.node->attachmentIndex)

void BattleEffect_RestoreActorsAndReleasePaletteBuffers(EfxActorPaletteElement *element)
{
    u8 paletteHalfwordIndex;
    EfxActorPaletteElementResource *effectDefinition;
    BattleContext *battleContext;
    u16 *d;
    BattleEffectActorLinkView *actorCursor;
    void *excludedAttachmentActor;
    u16 *restorePaletteBuffers[18];
    void *selectedTargetActor;
    void *selectedActor;
    u8 restoreBufferIndex;
    EfxActorPaletteRecord *paletteRecord;
    u8 i;
    void *attachmentActor;

    battleContext = Battle_GetContext();
    effectDefinition = (EfxActorPaletteElementResource *)element->base.elementResource;
    switch (effectDefinition->actorSelection) {
    case 0:
        i = 0;
        goto c0;
    b0_:
        paletteRecord = &element->actorPalettes[i];
        if (paletteRecord == 0 || paletteRecord->actor == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[i] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[i], element->actorPalettes[i].paletteByteCount)
            BLK_SHOW(paletteRecord, i)
        BLK_TAIL(paletteRecord, effectDefinition)
        i++;
    c0:
        if (i < 0x12) goto b0_;
        d = 0;
        goto fin;
    case 1:
        selectedActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[0], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, 0)
        BLK_TAIL(paletteRecord, effectDefinition)
        goto fin;
    case 2:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[0], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, 0)
        BLK_TAIL(paletteRecord, effectDefinition)
        goto fin;
    case 3:
        {
            s32 a = Efx_GetAttachmentBattleSlot((s8)SEL(element));
            s32 b = Efx_GetIndexedAttachmentBattleSlot((s8)SEL(element));
            a = Unit_GetByBattleSlot(a);
            b = Unit_GetByBattleSlot(b);
            attachmentActor = (void *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, a);
            selectedTargetActor = (void *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, b);
        }
        if (attachmentActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)attachmentActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[0], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, 0)
        BLK_TAIL(paletteRecord, effectDefinition)
        if (selectedTargetActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedTargetActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[1] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[1], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, 1)
        BLK_TAIL(paletteRecord, effectDefinition)
        goto fin;
    case 4:
        excludedAttachmentActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        actorCursor = (BattleEffectActorLinkView *)battleContext->actorManager.activeActorHead;
        restoreBufferIndex = 0;
        goto c4;
    b4:
        if (actorCursor == excludedAttachmentActor) {
            actorCursor = actorCursor->next;
            goto c4;
        }
        i = 0;
        goto cj;
    bj:
        {
            s32 excludedTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(i));
            if (excludedTargetUnit == 0) {
                i = gEfxCurrentInstance->targetSlotCount;
                goto xj;
            }
            if (actorCursor == (void *)UnitActor_FindByUnit((u8 *)&battleContext->actorManager, excludedTargetUnit)) goto xj;
            i++;
        }
    cj:
        if (i < gEfxCurrentInstance->targetSlotCount) goto bj;
    xj:
        if (i < gEfxCurrentInstance->targetSlotCount) {
            actorCursor = actorCursor->next;
            goto c4;
        }
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)actorCursor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[restoreBufferIndex] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[restoreBufferIndex], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, restoreBufferIndex)
            restoreBufferIndex++;
        BLK_TAIL(paletteRecord, effectDefinition)
        actorCursor = actorCursor->next;
    c4:
        if (actorCursor != 0) goto b4;
        d = 0;
        goto fin;
    case 5:
        i = 0;
        goto c5;
    b5:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, i);
        if (selectedActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[i] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[i], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, i)
        BLK_TAIL(paletteRecord, effectDefinition)
        i++;
    c5:
        if (i < gEfxCurrentInstance->targetSlotCount) goto b5;
        d = 0;
        goto fin;
    case 6:
        selectedActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[0], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, 0)
        BLK_TAIL(paletteRecord, effectDefinition)
        i = 0;
        goto c6;
    b6:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, i);
        if (selectedActor == 0) goto fin;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)selectedActor);
        if (paletteRecord == 0) goto fin;
        BLK_HEAD(paletteRecord, effectDefinition)
            restorePaletteBuffers[i + 1] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
            COPY(paletteRecord, restorePaletteBuffers[i + 1], paletteRecord->paletteByteCount)
            BLK_SHOW(paletteRecord, i + 1)
        BLK_TAIL(paletteRecord, effectDefinition)
        i++;
    c6:
        if (i < gEfxCurrentInstance->targetSlotCount) goto b6;
        d = 0;
        goto fin;
    case 7:
        attachmentActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        actorCursor = (BattleEffectActorLinkView *)battleContext->actorManager.activeActorHead;
        i = 0;
        goto c7;
    b7:
        if (actorCursor != attachmentActor) {
            paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)actorCursor);
            if (paletteRecord == 0) goto fin;
            BLK_HEAD(paletteRecord, effectDefinition)
                restorePaletteBuffers[i] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
                COPY(paletteRecord, restorePaletteBuffers[i], paletteRecord->paletteByteCount)
                BLK_SHOW(paletteRecord, i)
                i++;
            BLK_TAIL(paletteRecord, effectDefinition)
        }
        actorCursor = actorCursor->next;
    c7:
        if (actorCursor != 0) goto b7;
        d = 0;
        goto fin;
    case 8:
        attachmentActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, (s8)SEL(element));
        actorCursor = (BattleEffectActorLinkView *)battleContext->actorManager.activeActorHead;
        i = 0;
        goto c8;
    b8:
        if (actorCursor != attachmentActor) {
            paletteRecord = BattleEffect_FindActorPaletteRecord(element, (u32)actorCursor);
            if (paletteRecord == 0) goto fin;
            BLK_HEAD(paletteRecord, effectDefinition)
                restorePaletteBuffers[i] = Mem_AllocByCategory(paletteRecord->paletteByteCount, 2);
                COPY(paletteRecord, restorePaletteBuffers[i], paletteRecord->paletteByteCount)
                BLK_SHOW(paletteRecord, i)
                i++;
            BLK_TAIL(paletteRecord, effectDefinition)
        }
        actorCursor = actorCursor->next;
    c8:
        if (actorCursor != 0) goto b8;
        goto fin;
    }
fin:
    i = 0;
    goto cleanup_cond;
cleanup_body:
    if (element->actorPalettes[i].sourcePalette != 0) {
        Mem_FreeAny(element->actorPalettes[i].sourcePalette);
        element->actorPalettes[i].sourcePalette = 0;
    }
    if (element->actorPalettes[i].outputPalette != 0) {
        Mem_FreeAny(element->actorPalettes[i].outputPalette);
        element->actorPalettes[i].outputPalette = 0;
    }
    i++;
cleanup_cond:
    if (i < 0x12) goto cleanup_body;
}
#undef SEL
#undef OBJ
#undef BLK_TAIL
#undef BLK_SHOW
#undef COPY
#undef XCAT
#undef CAT
#undef BLK_HEAD
#pragma opt_strength_reduction reset
#pragma opt_loop_invariants reset
#pragma opt_propagation reset
#pragma opt_lifetimes reset

void BattleEffect_RequestActorPaletteRefresh(u32 unit, u32 sourcePaletteAddress, u32 paletteByteCount)
{
    BattleContext *battleContext = Battle_GetContext();
    if (gEfxScenePaletteTransitionControlStorage.paletteTransitionActive == 1) {
        UnitActorManager_SetPaletteUpdatesEnabled((u8 *)&Battle_GetContext()->actorManager, 1);
        gEfxScenePaletteTransitionControlStorage.actorPaletteTransfersEnabled = 0;
        return;
    }
    gBattleEffectActorPaletteRefreshRequestStorage.pending = 1;
    gBattleEffectActorPaletteRefreshRequestStorage.unit = unit;
    gBattleEffectActorPaletteRefreshRequestStorage.actor = UnitActor_FindByUnit((u8 *)&battleContext->actorManager, unit);
    gBattleEffectActorPaletteRefreshRequestStorage.sourcePaletteAddress = sourcePaletteAddress;
    gBattleEffectActorPaletteRefreshRequestStorage.paletteByteCount = paletteByteCount;
}

void BattleEffect_SetActorPaletteTransfersSuppressed(s32 suppressed)
{
    u32 transfersEnabled;
    if (suppressed == 0) { transfersEnabled = 1; } else { transfersEnabled = 0; }
    gBattleEffectActorPaletteTransfersEnabled = transfersEnabled;
}
