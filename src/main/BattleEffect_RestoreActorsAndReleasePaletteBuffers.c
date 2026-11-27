#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct BattleEffectActorPaletteResourceView {
    u8 p0[0xfc];
    u8 actorSelectionMode;
    u8 colorApplicationMode;
    u8 restoreColorAndPaletteOnRelease : 1;
    u8 colorAndAlphaUpdatesDisabled : 1;
} BattleEffectActorPaletteResourceView;

typedef struct BattleEffectActorPaletteRecord {
    void *actor;
    u16 *sourcePalette;
    void *outputPalette;
    u32 paletteByteCount;
    void *paletteDestinationAddress;
} BattleEffectActorPaletteRecord;

typedef struct BattleEffectActorLinkView {
    struct BattleEffectActorLinkView *next;
} BattleEffectActorLinkView;

typedef struct BattleEffectActorPaletteElementView {
    u8 p0[4];
    u8 *emissionNode;
    u8 pad8[8];
    BattleEffectActorPaletteResourceView *elementResource;
    u8 pad14[0x21c - 0x14];
    BattleEffectActorPaletteRecord actorPaletteRecords[18];
} BattleEffectActorPaletteElementView;

typedef struct { u8 p[2]; u8 paletteTransitionActive : 1; } BattleEffectScenePaletteTransitionPrefixView;
typedef struct { u8 p[0x1ef]; u8 targetSlotCount; } BattleEffectTargetSlotCountView;

typedef struct L {
    void *tgt;
    u16 *bufs[18];
} L;

extern u32 gBattleEffectActorPaletteTransfersEnabled;
extern BattleEffectScenePaletteTransitionPrefixView gEfxScenePaletteTransitionControlStorage;
extern BattleEffectTargetSlotCountView *gEfxCurrentInstance;
extern u8 *Battle_GetContext(void);
extern s32 Efx_GetAttachmentBattleSlot(s32);
extern s32 Efx_GetIndexedAttachmentBattleSlot(s32);
extern s32 Unit_GetByBattleSlot(s32);
extern void *UnitActor_FindByUnit(u8 *, s32);
extern BattleEffectActorPaletteRecord *BattleEffect_FindActorPaletteRecord(BattleEffectActorPaletteElementView *, void *);
extern void UnitActor_SetColor(void *, s32);
extern void UnitActor_SetAlpha(void *, s32);
extern void UnitActor_SetRotation(void *, s32);
extern void UnitActor_SetScale(void *, s32, s32);
extern void UnitActor_SetPaletteUpdatesEnabled(void *, s32);
extern u16 *Mem_AllocByCategory(u32, s32);
extern void Mem_FreeAny(void *);
extern void TransferQueue_PushAndFree(s32, void *, void *, u32);

#define BLK_HEAD(e, f) \
    if ((f)->restoreColorAndPaletteOnRelease == 1 && (f)->colorAndAlphaUpdatesDisabled == 0) { \
        UnitActor_SetColor((e)->actor, 0x7fff); \
        UnitActor_SetAlpha((e)->actor, 0x1f); \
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
    UnitActor_SetRotation((e)->actor, 0); \
    UnitActor_SetScale((e)->actor, 0x1000, 0x1000); \
    if ((f)->colorAndAlphaUpdatesDisabled == 0 && gEfxScenePaletteTransitionControlStorage.paletteTransitionActive == 0) { \
        UnitActor_SetPaletteUpdatesEnabled((e)->actor, 1); \
    }

#define OBJ(fn, ex) \
    UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, Unit_GetByBattleSlot(fn(ex)))

#define SEL(self) ((self)->emissionNode[0x10b])

void BattleEffect_RestoreActorsAndReleasePaletteBuffers(BattleEffectActorPaletteElementView *element)
{
    u8 paletteHalfwordIndex;
    BattleEffectActorPaletteResourceView *effectDefinition;
    u8 *battleContext;
    u16 *d;
    BattleEffectActorLinkView *it;
    void *excludedAttachmentActor;
    u16 *restorePaletteBuffers[18];
    void *selectedTargetActor;
    void *selectedActor;
    u8 restoreBufferIndex;
    BattleEffectActorPaletteRecord *e;
    u8 i;
    void *t;

    battleContext = Battle_GetContext();
    effectDefinition = element->elementResource;
    switch (effectDefinition->actorSelectionMode) {
    case 0:
        i = 0;
        goto c0;
    b0_:
        e = (BattleEffectActorPaletteRecord *)((u8 *)element + 0x21c + i * 0x14);
        if (e == 0 || e->actor == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[i] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[i], *(u32 *)((u8 *)element + i * 0x14 + 0x228))
            BLK_SHOW(e, i)
        BLK_TAIL(e, effectDefinition)
        i++;
    c0:
        if (i < 0x12) goto b0_;
        d = 0;
        goto fin;
    case 1:
        selectedActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[0], e->paletteByteCount)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, effectDefinition)
        goto fin;
    case 2:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[0], e->paletteByteCount)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, effectDefinition)
        goto fin;
    case 3:
        {
            s32 a = Efx_GetAttachmentBattleSlot((s8)SEL(element));
            s32 b = Efx_GetIndexedAttachmentBattleSlot((s8)SEL(element));
            a = Unit_GetByBattleSlot(a);
            b = Unit_GetByBattleSlot(b);
            t = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, a);
            selectedTargetActor = UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, b);
        }
        if (t == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, t);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[0], e->paletteByteCount)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, effectDefinition)
        if (selectedTargetActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedTargetActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[1] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[1], e->paletteByteCount)
            BLK_SHOW(e, 1)
        BLK_TAIL(e, effectDefinition)
        goto fin;
    case 4:
        excludedAttachmentActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        it = *(BattleEffectActorLinkView **)(battleContext + 0xc000 + 0x358);
        restoreBufferIndex = 0;
        goto c4;
    b4:
        if (it == excludedAttachmentActor) {
            it = it->next;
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
            if (it == UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, excludedTargetUnit)) goto xj;
            i++;
        }
    cj:
        if (i < gEfxCurrentInstance->targetSlotCount) goto bj;
    xj:
        if (i < gEfxCurrentInstance->targetSlotCount) {
            it = it->next;
            goto c4;
        }
        e = BattleEffect_FindActorPaletteRecord(element, it);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[restoreBufferIndex] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[restoreBufferIndex], e->paletteByteCount)
            BLK_SHOW(e, restoreBufferIndex)
            restoreBufferIndex++;
        BLK_TAIL(e, effectDefinition)
        it = it->next;
    c4:
        if (it != 0) goto b4;
        d = 0;
        goto fin;
    case 5:
        i = 0;
        goto c5;
    b5:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, i);
        if (selectedActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[i] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[i], e->paletteByteCount)
            BLK_SHOW(e, i)
        BLK_TAIL(e, effectDefinition)
        i++;
    c5:
        if (i < gEfxCurrentInstance->targetSlotCount) goto b5;
        d = 0;
        goto fin;
    case 6:
        selectedActor = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        if (selectedActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[0] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[0], e->paletteByteCount)
            BLK_SHOW(e, 0)
        BLK_TAIL(e, effectDefinition)
        i = 0;
        goto c6;
    b6:
        selectedActor = OBJ(Efx_GetIndexedAttachmentBattleSlot, i);
        if (selectedActor == 0) goto fin;
        e = BattleEffect_FindActorPaletteRecord(element, selectedActor);
        if (e == 0) goto fin;
        BLK_HEAD(e, effectDefinition)
            restorePaletteBuffers[i + 1] = Mem_AllocByCategory(e->paletteByteCount, 2);
            COPY(e, restorePaletteBuffers[i + 1], e->paletteByteCount)
            BLK_SHOW(e, i + 1)
        BLK_TAIL(e, effectDefinition)
        i++;
    c6:
        if (i < gEfxCurrentInstance->targetSlotCount) goto b6;
        d = 0;
        goto fin;
    case 7:
        t = OBJ(Efx_GetAttachmentBattleSlot, (s8)SEL(element));
        it = *(BattleEffectActorLinkView **)(battleContext + 0xc000 + 0x358);
        i = 0;
        goto c7;
    b7:
        if (it != t) {
            e = BattleEffect_FindActorPaletteRecord(element, it);
            if (e == 0) goto fin;
            BLK_HEAD(e, effectDefinition)
                restorePaletteBuffers[i] = Mem_AllocByCategory(e->paletteByteCount, 2);
                COPY(e, restorePaletteBuffers[i], e->paletteByteCount)
                BLK_SHOW(e, i)
                i++;
            BLK_TAIL(e, effectDefinition)
        }
        it = it->next;
    c7:
        if (it != 0) goto b7;
        d = 0;
        goto fin;
    case 8:
        t = OBJ(Efx_GetIndexedAttachmentBattleSlot, (s8)SEL(element));
        it = *(BattleEffectActorLinkView **)(battleContext + 0xc000 + 0x358);
        i = 0;
        goto c8;
    b8:
        if (it != t) {
            e = BattleEffect_FindActorPaletteRecord(element, it);
            if (e == 0) goto fin;
            BLK_HEAD(e, effectDefinition)
                restorePaletteBuffers[i] = Mem_AllocByCategory(e->paletteByteCount, 2);
                COPY(e, restorePaletteBuffers[i], e->paletteByteCount)
                BLK_SHOW(e, i)
                i++;
            BLK_TAIL(e, effectDefinition)
        }
        it = it->next;
    c8:
        if (it != 0) goto b8;
        goto fin;
    }
fin:
    i = 0;
    e = (BattleEffectActorPaletteRecord *)((u8 *)element + 0x220);
    it = (BattleEffectActorLinkView *)((u8 *)element + 0x224);
    goto cleanup_cond;
cleanup_body:
    if (*(u16 **)((u8 *)e + i * 0x14) != 0) {
        Mem_FreeAny(*(u16 **)((u8 *)e + i * 0x14));
        *(u16 **)((u8 *)e + i * 0x14) = 0;
    }
    if (*(void **)((u8 *)it + i * 0x14) != 0) {
        void **outputPalettePointerSlot = (void **)((u8 *)it + i * 0x14);
        Mem_FreeAny(*(void **)((u8 *)it + i * 0x14));
        *outputPalettePointerSlot = 0;
    }
    i++;
cleanup_cond:
    if (i < 0x12) goto cleanup_body;
}
