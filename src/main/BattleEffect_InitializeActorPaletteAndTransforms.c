#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma optimization_level 2

typedef struct { u32 actor; u16 *sourcePalette; u16 *outputPalette; u32 paletteByteCount; u32 paletteDestinationAddress; } BattleEffectActorPaletteRecord;
typedef struct BattleEffectActorPaletteResourceView {
    u8 p[0xfc];
    u8 actorSelectionMode;
    u8 colorApplicationMode;
    u8 restoreColorAndPaletteOnRelease : 1;
    u8 colorAndAlphaUpdatesDisabled : 1;
} BattleEffectActorPaletteResourceView;
typedef struct {
    u8 p0[4];
    u8 *emissionNode;
    u8 p8[8];
    BattleEffectActorPaletteResourceView *elementResource;
    u8 p14[0x208];
    BattleEffectActorPaletteRecord actorPaletteRecords[0x12];
} BattleEffectActorPaletteElementView;
extern u32 gBattleEffectActorPaletteTransfersEnabled;
extern struct {
    u8 pad[0x1ef];
    u8 targetSlotCount;
} *gEfxCurrentInstance;
extern u8 gBattleEffectActorPaletteRefreshRequestStorage[];

extern s32 Battle_GetContext(void);
extern s32 EfxElement_InitializeCommonState(u8 *, s32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void UnitActor_SetPivot(u32, u32, s32);
extern u32 UnitActor_GetPaletteData(void *, u32, void *);
extern void *Mem_AllocByCategory(u32, u32);
extern u32 UnitActor_GetPaletteAddress(u32);
extern void UnitActor_SetPaletteUpdatesEnabled(u32, u32);
extern void BattleEffect_UpdateActorPaletteAndTransforms(BattleEffectActorPaletteElementView *);

static inline void add(BattleEffectActorPaletteElementView *element, BattleEffectActorPaletteResourceView *effectDefinition, u8 *battleContext, u32 actorPaletteIndex, u32 actor)
{
    void *sourcePaletteData;
    element->actorPaletteRecords[actorPaletteIndex].actor = actor;
    UnitActor_SetPivot(actor, 0, -8);
    if (effectDefinition->colorApplicationMode == 1 && effectDefinition->colorAndAlphaUpdatesDisabled == 0) {
        element->actorPaletteRecords[actorPaletteIndex].paletteByteCount = UnitActor_GetPaletteData(battleContext + 0x1b8 + 0x9c00, actor, &sourcePaletteData);
        element->actorPaletteRecords[actorPaletteIndex].outputPalette = Mem_AllocByCategory(element->actorPaletteRecords[actorPaletteIndex].paletteByteCount, 0);
        MI_CpuFill8(element->actorPaletteRecords[actorPaletteIndex].outputPalette, 0, element->actorPaletteRecords[actorPaletteIndex].paletteByteCount);
        element->actorPaletteRecords[actorPaletteIndex].paletteDestinationAddress = UnitActor_GetPaletteAddress(actor);
        if (gBattleEffectActorPaletteTransfersEnabled != 0) UnitActor_SetPaletteUpdatesEnabled(actor, 0);
        element->actorPaletteRecords[actorPaletteIndex].sourcePalette = Mem_AllocByCategory(element->actorPaletteRecords[actorPaletteIndex].paletteByteCount, 0);
        MI_CpuCopy8(sourcePaletteData, element->actorPaletteRecords[actorPaletteIndex].sourcePalette, element->actorPaletteRecords[actorPaletteIndex].paletteByteCount);
    }
}

u32 BattleEffect_InitializeActorPaletteAndTransforms(BattleEffectActorPaletteElementView *element, s32 emissionNode, s32 emissionInputFx12)
{
    u32 n;
    u32 x;
    BattleEffectActorPaletteResourceView *effectDefinition;
    u8 *battleContext;
    s32 exclusionIndex;
    u32 actor;
    u32 filteredActorCursor;
    u32 attachmentActor;
    u32 excludedTargetUnit;
    u32 excludedPrimaryAttachmentActor;
    u32 excludedAttachmentActor;
    u32 excludedIndexedAttachmentActor;

    battleContext = (u8 *)Battle_GetContext();
    if (EfxElement_InitializeCommonState((u8 *)element, emissionNode, emissionInputFx12) == 0) return 0;
    effectDefinition = element->elementResource;
    MI_CpuFill8(element->actorPaletteRecords, 0, 0x168);
    MI_CpuFill8(gBattleEffectActorPaletteRefreshRequestStorage, 0, 0x14);
    switch (effectDefinition->actorSelectionMode) {
    case 0:
        n = 0;
        actor = *(u32 *)(battleContext + 0xc358);
        goto c0;
    b0:
        add(element, effectDefinition, battleContext, n, actor);
        actor = *(u32 *)actor;
        n++;
    c0:
        if (actor == 0) break;
        goto b0;
    case 1:
        x = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (x == 0) break;
        add(element, effectDefinition, battleContext, 0, x);
        break;
    case 2:
        x = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (x == 0) break;
        add(element, effectDefinition, battleContext, 0, x);
        break;
    case 3:
        n = Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
        x = Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
        n = Unit_GetByBattleSlot(n);
        x = Unit_GetByBattleSlot(x);
        attachmentActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, n);
        actor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, x);
        n = 0;
        if (attachmentActor != 0) {
            add(element, effectDefinition, battleContext, 0, attachmentActor);
            n++;
        }
        if (actor == 0) break;
        add(element, effectDefinition, battleContext, n, actor);
        break;
    case 4:
        excludedPrimaryAttachmentActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        filteredActorCursor = *(u32 *)(battleContext + 0xc358);
        n = 0;
        goto c4;
    b4:
        if (filteredActorCursor == excludedPrimaryAttachmentActor) { filteredActorCursor = *(u32 *)filteredActorCursor; goto c4; }
        exclusionIndex = 0;
        goto ci4;
    bi4:
        excludedTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(exclusionIndex));
        if (excludedTargetUnit == 0) {
            exclusionIndex = gEfxCurrentInstance->targetSlotCount;
            goto ei4;
        }
        if (filteredActorCursor == UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, excludedTargetUnit)) goto ei4;
        exclusionIndex++;
    ci4:
        if (exclusionIndex < gEfxCurrentInstance->targetSlotCount) goto bi4;
    ei4:
        if (exclusionIndex < gEfxCurrentInstance->targetSlotCount) { filteredActorCursor = *(u32 *)filteredActorCursor; goto c4; }
        add(element, effectDefinition, battleContext, n, filteredActorCursor);
        n++;
        filteredActorCursor = *(u32 *)filteredActorCursor;
    c4:
        if (filteredActorCursor == 0) break;
        goto b4;
    case 5:
        n = 0;
        goto c5;
    b5:
        actor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n)));
        add(element, effectDefinition, battleContext, n, actor);
        n++;
    c5:
        if (n >= gEfxCurrentInstance->targetSlotCount) break;
        goto b5;
    case 6:
        x = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (x != 0) {
            add(element, effectDefinition, battleContext, 0, x);
        }
        n = 1;
        goto c6;
    b6:
        actor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(n - 1)));
        add(element, effectDefinition, battleContext, n, actor);
        n++;
    c6:
        if (n >= gEfxCurrentInstance->targetSlotCount + 1) break;
        goto b6;
    case 7:
        excludedAttachmentActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        actor = *(u32 *)(battleContext + 0xc358);
        n = 0;
        goto c7;
    b7:
        if (actor == excludedAttachmentActor) goto n7;
        add(element, effectDefinition, battleContext, n, actor);
        n++;
    n7:
        actor = *(u32 *)actor;
    c7:
        if (actor == 0) break;
        goto b7;
    case 8:
        excludedIndexedAttachmentActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        actor = *(u32 *)(battleContext + 0xc358);
        n = 0;
        goto c8;
    b8:
        if (actor == excludedIndexedAttachmentActor) goto n8;
        add(element, effectDefinition, battleContext, n, actor);
        n++;
    n8:
        actor = *(u32 *)actor;
    c8:
        if (actor != 0) goto b8;
        break;
    }
    BattleEffect_UpdateActorPaletteAndTransforms(element);
    return 1;
}
