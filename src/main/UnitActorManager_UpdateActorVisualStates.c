#include "types.h"
#include "unit_actor.h"
#pragma opt_lifetimes off

extern u32 Timing_GetFrameCounter(void);
extern s32 List_Count(void *listHead);
extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern void UnitActor_ApplyPaletteTint(void *actor, u32 tintColorBgr555);
extern void UnitActor_UpdatePaletteEffects(void *actor, s32 tintStrength);
extern u32 Unit_GetStateAnimationId(u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 UnitActor_SwitchAnimation(void *actorManager, void *actor, u32 animationId, u32 direction, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer, u32 secondaryLayerPaletteLoadingEnabled);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 UnitActor_IsBelowFlaggedTileSurface(void *actor);
extern void UnitActor_GetTilePosition(void *actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Unit_GetFootprintAndRenderVariant(void *unit);
extern void UnitActor_UpdateSinglePieceDrawMode(void *actor, u32 singlePieceRequested);
extern void UnitActor_QueueCurrentAnimation(void *actorManager, void *actor);

typedef struct {
    u8 recycledAnimationCachePreferenceEnabled : 1;
    u8 paletteEffectsDisabled : 1;
    u8 palettePulseSuppressed : 1;
    u8 palettePulseHighPhase : 1;
} ActorManagerPaletteBits;

static inline BOOL bit1(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 1) != 0;
}

static inline BOOL bit20(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
}

#define BITS(o) ((ActorManagerPaletteBits *)&(o)->unk_26ad)

void UnitActorManager_UpdateActorVisualStates(UnitActorManager *actorManager)
{
    u8 *r4;
    u32 q;
    UnitActorManager *visualState;
    UnitActor *actor;
    s32 effectStrength;
    u32 frameCount;
    s32 actorIndex;
    s32 surfaceStateChanged;
    s32 paletteUpdateIndex;
    s32 v;
    u8 enteringSurfaceTileX;
    u8 enteringSurfaceTileY;
    u8 leavingSurfaceTileX;
    s32 paletteEffectsEnabled;
    u8 leavingSurfaceTileY;

    if (BITS(actorManager)->palettePulseSuppressed) {
        if (actorManager->unk_26b0 != 0) {
            v = actorManager->unk_26b0 - 1;
            if (v < 0) v = 0;
            actorManager->unk_26b0 = v;
        }
    } else if (actorManager->unk_26b0 < 0x1f) {
        v = actorManager->unk_26b0 + 1;
        if (v > 0x1f) v = 0x1f;
        actorManager->unk_26b0 = v;
    }
    paletteEffectsEnabled = (BITS(actorManager)->paletteEffectsDisabled == 0);
    frameCount = Timing_GetFrameCounter();
    if (frameCount % 60 < 30) {
        actorManager->unk_26ad &= ~8;
        effectStrength = 0;
    } else {
        actorManager->unk_26ad |= 8;
        effectStrength = 0x1f;
    }
    q = Timing_GetFrameCounter();
    paletteUpdateIndex = q % List_Count(actorManager->activeActorHead);
    v = effectStrength * actorManager->unk_26b0;
    effectStrength = v / 31;
    if (effectStrength < 0) effectStrength = 0;
    if (effectStrength > 0x1f) effectStrength = 0x1f;
    visualState = actorManager;
    actor = visualState->activeActorHead;
    actorIndex = 0;
    r4 = (u8 *)actorManager + 0x228;
    goto cond;
body:
    {
        surfaceStateChanged = 0;
        if (paletteEffectsEnabled != 0) {
            switch (visualState->unk_26ac) {
            case 2:
                if (!bit1(actor)) {
                    UnitActor_ApplyPaletteTint(actor, 0x7c00);
                    goto L4d0;
                }
            case 3:
                if (visualState->unk_26ac != 2) {
                    if (bit1(actor)) {
                        UnitActor_ApplyPaletteTint(actor, 0x1f);
                        goto L4d0;
                    }
                }
            case 4:
                if (bit20(actor)) goto L4d0;
                if (bit1(actor)) {
                    UnitActor_ApplyPaletteTint(actor, 0x1f);
                } else {
                    UnitActor_ApplyPaletteTint(actor, 0x7c00);
                }
                goto L4d0;
            default:
                if (paletteUpdateIndex == actorIndex || (actor->flags & 0x2080) != 0) {
                    UnitActor_UpdatePaletteEffects(actor, effectStrength);
                }
            }
        }
    L4d0:
        if (actor->flags & 1) {
            q = Unit_GetStateAnimationId(actor->unit);
            if (UnitActor_SwitchAnimation(actorManager, actor, q, (u8)Unit_GetBattleSlotProperty(actor->unit, 0x30), 0, 0, 0) != 0) {
                actor->flags &= ~1;
            }
        }
        if (Map_IsTexturePaletteReloadPending() == 0) {
            if (UnitActor_IsBelowFlaggedTileSurface(actor) != 0) {
                if (!(actor->flags & 4)) {
                    actor->flags |= 4;
                    UnitActor_GetTilePosition(actor, &enteringSurfaceTileX, &enteringSurfaceTileY);
                    UnitActorManager_QueueFrameSequenceAtTile(&actorManager->frameSequenceState, enteringSurfaceTileX, enteringSurfaceTileY, Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) != 0, 1);
                    actor->groundEffectWorldPosition.x = 0;
                    actor->groundEffectWorldPosition.y = 0;
                    actor->groundEffectWorldPosition.z = 0;
                    surfaceStateChanged = 1;
                }
            } else if (actor->flags & 4) {
                actor->flags &= ~4;
                UnitActor_GetTilePosition(actor, &leavingSurfaceTileX, &leavingSurfaceTileY);
                UnitActorManager_QueueFrameSequenceAtTile(&actorManager->frameSequenceState, leavingSurfaceTileX, leavingSurfaceTileY, Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) != 0, 0);
                actor->groundEffectWorldPosition.x = 0;
                actor->groundEffectWorldPosition.y = 0;
                actor->groundEffectWorldPosition.z = 0;
                surfaceStateChanged = 1;
            }
            if (actor->flags & 4) {
                UnitActor_UpdateSinglePieceDrawMode(actor, 1);
            } else {
                UnitActor_UpdateSinglePieceDrawMode(actor, 0);
            }
        }
        if (surfaceStateChanged != 0 && (actor->flags & 0x100)) {
            UnitActor_QueueCurrentAnimation(actorManager, actor);
        }
    }
    actor = actor->next;
    actorIndex = (s32)((u32)actorIndex + 1u);
cond:
    if (actor != 0) goto body;
    if (actorManager->unk_26ac != 2 && actorManager->unk_26ac != 3 && actorManager->unk_26ac != 4) goto done;
    actorManager->unk_26ac = 0;
done:
    return;
}
