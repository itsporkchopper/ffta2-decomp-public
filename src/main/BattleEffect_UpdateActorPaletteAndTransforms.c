#include "types.h"

typedef struct { u32 a, b, c, d; } Q;
typedef struct { u32 actor; u16 *sourcePalette; u16 *outputPalette; u32 paletteByteCount; u32 paletteDestinationAddress; } C;
typedef struct {
    u8 p0[4];
    u8 *emissionNode;
    u8 p8[8];
    struct O *elementResource;
    u8 p14[0x14];
    u32 evaluationIndex;
    u8 p2c[0x1cc];
    Q rotationCurveOutputStorage;
    Q scaleCurveOutputStorage;
    u8 red, green, blue, alpha;
    C actorPaletteRecords[0x12];
} S;
typedef struct O {
    u8 p[0xfc];
    u8 actorSelectionMode;
    u8 colorApplicationMode;
    u8 restoreColorAndPaletteOnRelease : 1;
    u8 colorAndAlphaUpdatesDisabled : 1;
} O;
typedef struct {
    u32 pending;
    u32 unit;
    u32 actor;
    u32 sourcePaletteAddress;
    u32 paletteByteCount;
} D;
extern D gBattleEffectActorPaletteRefreshRequestStorage;
extern struct {
    u8 pad[0x1ef];
    u8 n;
} *gEfxCurrentInstance;

extern s32 Battle_GetContext(void);
extern C *BattleEffect_FindActorPaletteRecord(S *, u32);
extern void MI_CpuCopy8(void *, void *, u32);
extern u32 Curve_EvaluateColorChannels(void *, u32);
extern void Curve_EvaluateVector(void *, void *, u32);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern u32 UnitActor_FindByUnit(void *, u32);
extern void BattleEffect_ApplyActorColorRotationAndScale(O *, S *, u32, s32);
extern void BattleEffect_ApplyPaletteOffsetsAndActorTransforms(O *, S *, C *, u32, u32, u32);

#pragma opt_strength_reduction off
void BattleEffect_UpdateActorPaletteAndTransforms(S *element)
{
    volatile u32 dead;
    u32 paletteRecordIndex;
    u32 paletteExclusionIndex;
    u32 paletteTargetIndex;
    u32 paletteCombinedTargetIndex;
    u32 excludedTargetUnit;
    u32 excludedPaletteActor;
    u32 paletteTargetUnit;
    O *effectDefinition;
    u32 greenOffset;
    u32 yb;
    u32 ic;
    s32 actorColorBgr555;
    u8 *g;
    u32 za;
    C *refreshedPaletteRecord;
    C *paletteRecord;
    u32 redOffset;
    u32 ya;
    Q rotationCurveOutput, scaleCurveOutput;
    Q *qp;
    u32 blueOffset;
    u32 packedCurveColor;
    u32 xb;
    u32 actorCursor;
    u32 attachmentActor;
    u32 selectedTargetActor;
    u32 xa_3;
    u32 filteredActorCursor;
    void *pn;
    u32 colorTargetIndex;
    u32 targetActor;
    u32 combinedColorTargetIndex;
    u32 combinedActor;
    u32 z7;
    u32 z8;
    u32 otherThanAttachmentActorCursor;
    u32 otherThanTargetActorCursor;
    g = (u8 *)Battle_GetContext();
    effectDefinition = element->elementResource;
    if (gBattleEffectActorPaletteRefreshRequestStorage.pending != 0) {
        if (effectDefinition->colorApplicationMode == 1 && effectDefinition->actorSelectionMode == 2) {
            refreshedPaletteRecord = BattleEffect_FindActorPaletteRecord(element, gBattleEffectActorPaletteRefreshRequestStorage.actor);
            if (refreshedPaletteRecord != 0) MI_CpuCopy8((void *)gBattleEffectActorPaletteRefreshRequestStorage.sourcePaletteAddress, refreshedPaletteRecord->sourcePalette, gBattleEffectActorPaletteRefreshRequestStorage.paletteByteCount);
            gBattleEffectActorPaletteRefreshRequestStorage.pending = 0;
        }
    }
    if (effectDefinition->colorAndAlphaUpdatesDisabled == 0) {
        packedCurveColor = Curve_EvaluateColorChannels((u8 *)effectDefinition + 0xb8, element->evaluationIndex);
        *(u32 *)&element->red = packedCurveColor;
        dead = packedCurveColor;
        element->red = element->red << 1;
        if (element->red > 0x1f) element->red = 0x1f;
        element->green = element->green << 1;
        if (element->green > 0x1f) element->green = 0x1f;
        element->blue = element->blue << 1;
        if (element->blue > 0x1f) element->blue = 0x1f;
        actorColorBgr555 = (u16)(element->red | (element->green << 5) | (element->blue << 10));
        element->alpha = element->alpha << 1;
        if (element->alpha == 0) {
            element->alpha = 1;
        } else if (element->alpha > 0x1f) {
            element->alpha = 0x1f;
        }
    }
    Curve_EvaluateVector(&rotationCurveOutput, (u8 *)effectDefinition + 0x50, element->evaluationIndex);
    qp = &element->rotationCurveOutputStorage;
    *qp = rotationCurveOutput;
    element->rotationCurveOutputStorage.c = (u16)element->rotationCurveOutputStorage.c;
    Curve_EvaluateVector(&scaleCurveOutput, (u8 *)effectDefinition + 0x84, element->evaluationIndex);
    qp = &element->scaleCurveOutputStorage;
    *qp = scaleCurveOutput;

    if (effectDefinition->colorApplicationMode == 0) {
        switch (effectDefinition->actorSelectionMode) {
        case 0:
            actorCursor = *(u32 *)(g + 0xc358);
            goto c0;
        b0:
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, actorCursor, actorColorBgr555);
            actorCursor = *(u32 *)actorCursor;
        c0:
            if (actorCursor != 0) goto b0;
            return;
        case 1:
            attachmentActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            if (attachmentActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, attachmentActor, actorColorBgr555);
            return;
        case 2:
            selectedTargetActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            if (selectedTargetActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, selectedTargetActor, actorColorBgr555);
            return;
        case 3:
            xa_3 = Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
            ya = Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
            xa_3 = Unit_GetByBattleSlot(xa_3);
            ya = Unit_GetByBattleSlot(ya);
            xa_3 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, xa_3);
            ya = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, ya);
            if (xa_3 == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, xa_3, actorColorBgr555);
            if (ya == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, ya, actorColorBgr555);
            return;
        case 4:
            za = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            filteredActorCursor = *(u32 *)(g + 0xc358);
            goto c4;
        b4:
            if (filteredActorCursor == za) {
                filteredActorCursor = *(u32 *)filteredActorCursor;
                goto c4;
            }
            pn = &gEfxCurrentInstance;
            ic = 0;
            goto ci4;
        bi4:
            excludedTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(ic));
            if (excludedTargetUnit == 0) {
                ic = (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n;
                goto ei4;
            }
            if (filteredActorCursor == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, excludedTargetUnit)) goto ei4;
            ic++;
        ci4:
            if (ic < (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n) goto bi4;
        ei4:
            if (ic < (*(struct { u8 pad[0x1ef]; u8 n; } **)pn)->n) {
                filteredActorCursor = *(u32 *)filteredActorCursor;
                goto c4;
            }
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, filteredActorCursor, actorColorBgr555);
            filteredActorCursor = *(u32 *)filteredActorCursor;
        c4:
            if (filteredActorCursor != 0) goto b4;
            return;
        case 5:
            colorTargetIndex = 0;
            goto c5;
        b5:
            targetActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(colorTargetIndex)));
            if (targetActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, targetActor, actorColorBgr555);
            colorTargetIndex++;
        c5:
            if (colorTargetIndex < gEfxCurrentInstance->n) goto b5;
            return;
        case 6:
            combinedActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            if (combinedActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, combinedActor, actorColorBgr555);
            combinedColorTargetIndex = 0;
            goto c6;
        b6:
            combinedActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(combinedColorTargetIndex)));
            if (combinedActor == 0) return;
            BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, combinedActor, actorColorBgr555);
            combinedColorTargetIndex++;
        c6:
            if (combinedColorTargetIndex < gEfxCurrentInstance->n) goto b6;
            return;
        case 7:
            z7 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            otherThanAttachmentActorCursor = *(u32 *)(g + 0xc358);
            goto c7;
        b7:
            BattleEffect_FindActorPaletteRecord(element, otherThanAttachmentActorCursor);
            if (otherThanAttachmentActorCursor != z7) BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, otherThanAttachmentActorCursor, actorColorBgr555);
            otherThanAttachmentActorCursor = *(u32 *)otherThanAttachmentActorCursor;
        c7:
            if (otherThanAttachmentActorCursor != 0) goto b7;
            return;
        case 8:
            z8 = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
            otherThanTargetActorCursor = *(u32 *)(g + 0xc358);
            goto c8;
        b8:
            BattleEffect_FindActorPaletteRecord(element, otherThanTargetActorCursor);
            if (otherThanTargetActorCursor != z8) BattleEffect_ApplyActorColorRotationAndScale(effectDefinition, element, otherThanTargetActorCursor, actorColorBgr555);
            otherThanTargetActorCursor = *(u32 *)otherThanTargetActorCursor;
        c8:
            if (otherThanTargetActorCursor != 0) goto b8;
            return;
        }
    } else {
    if (effectDefinition->colorApplicationMode != 1) return;
    redOffset = actorColorBgr555 & 0x1f;
    greenOffset = (u8)((actorColorBgr555 & 0x3e0) >> 5);
    blueOffset = (u8)((actorColorBgr555 & 0x7c00) >> 10);
    switch (effectDefinition->actorSelectionMode) {
    case 0:
        paletteRecordIndex = 0;
        goto d0c;
    d0b:
        paletteRecord = &element->actorPaletteRecords[paletteRecordIndex];
        if (paletteRecord->actor == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteRecordIndex++;
    d0c:
        if (paletteRecordIndex < 0x12) goto d0b;
        return;
    case 1:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        return;
    case 2:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        return;
    case 3:
        xb = Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
        yb = Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b));
        xb = Unit_GetByBattleSlot(xb);
        yb = Unit_GetByBattleSlot(yb);
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, xb);
        yb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, yb);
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
        excludedPaletteActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        goto e4c;
    e4b:
        if (xb == excludedPaletteActor) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        paletteExclusionIndex = 0;
        goto e4ic;
    e4ib:
        paletteTargetUnit = Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteExclusionIndex));
        if (xb == UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, paletteTargetUnit)) goto e4ie;
        paletteExclusionIndex++;
    e4ic:
        if (paletteExclusionIndex < gEfxCurrentInstance->n) goto e4ib;
    e4ie:
        if (paletteExclusionIndex < gEfxCurrentInstance->n) {
            xb = *(u32 *)xb;
            goto e4c;
        }
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        xb = *(u32 *)xb;
    e4c:
        if (xb != 0) goto e4b;
        return;
    case 5:
        paletteTargetIndex = 0;
        goto e5c;
    e5b:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteTargetIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteTargetIndex++;
    e5c:
        if (paletteTargetIndex < gEfxCurrentInstance->n) goto e5b;
        return;
    case 6:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteCombinedTargetIndex = 0;
        goto e6c;
    e6b:
        xb = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(paletteCombinedTargetIndex)));
        if (xb == 0) return;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
        paletteCombinedTargetIndex++;
    e6c:
        if (paletteCombinedTargetIndex < gEfxCurrentInstance->n) goto e6b;
        return;
    case 7:
        excludedPaletteActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)excludedPaletteActor;
        goto e7c;
    e7b:
        if (xb == (u32)g) goto e7n;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
    e7n:
        xb = *(u32 *)xb;
    e7c:
        if (xb != 0) goto e7b;
        return;
    case 8:
        excludedPaletteActor = UnitActor_FindByUnit(g + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(Efx_GetIndexedAttachmentBattleSlot(*(s8 *)(element->emissionNode + 0x10b))));
        xb = *(u32 *)(g + 0xc358);
        g = (u8 *)excludedPaletteActor;
        goto e8c;
    e8b:
        if (xb == (u32)g) goto e8n;
        paletteRecord = BattleEffect_FindActorPaletteRecord(element, xb);
        if (paletteRecord == 0) return;
        BattleEffect_ApplyPaletteOffsetsAndActorTransforms(effectDefinition, element, paletteRecord, redOffset, greenOffset, blueOffset);
    e8n:
        xb = *(u32 *)xb;
    e8c:
        if (xb != 0) goto e8b;
        return;
    }
    }
}
