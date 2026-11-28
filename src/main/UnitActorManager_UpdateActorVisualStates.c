#include "types.h"
#pragma opt_lifetimes off

extern u32 Timing_GetFrameCounter(void);
extern s32 List_Count(void *listHead);
extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern void UnitActor_ApplyPaletteTint(void *actor, u32 tintColorBgr555);
extern void UnitActor_UpdatePaletteEffects(void *actor, s32 tintStrength);
extern u32 Unit_GetStateAnimationId(u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, s32 propertyId);
extern s32 UnitActor_SwitchAnimation(void *actorManager, void *actor, u32 animationId, u32 direction, u32 e, u32 f, u32 g);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 UnitActor_IsBelowFlaggedTileSurface(void *actor);
extern void UnitActor_GetTilePosition(void *actor, u8 *tileXOut, u8 *tileYOut);
extern s32 Unit_GetFootprintAndRenderVariant(void *unit);
extern void UnitActorManager_QueueFrameSequenceAtTile(u8 *frameSequenceManager, u32 tileX, u32 tileY, u32 c, u32 d);
extern void UnitActor_UpdateSinglePieceDrawMode(void *actor, u32 singlePieceRequested);
extern void UnitActor_QueueCurrentAnimation(void *actorManager, void *actor);

typedef struct ActorVisualStateAccess {
    struct ActorVisualStateAccess *next;
    u32 f4;
    u32 f8;
    u32 unit;
    u8 pad[0xd2 - 0x10];
    u16 d2;
    u16 d4;
    u16 d6;
    u8 pad2[2];
    u16 actorFlags;
} ActorVisualStateAccess;

typedef struct {
    u8 pad[0x5a0];
    ActorVisualStateAccess *head;
    u8 pad2[0x6ac - 0x5a4];
    u8 paletteTintMode;
    u8 recycledAnimationCachePreferenceEnabled : 1;
    u8 paletteEffectsDisabled : 1;
    u8 palettePulseSuppressed : 1;
    u8 palettePulseHighPhase : 1;
    u8 pad3[2];
    u8 palettePulseAmplitude;
} ActorManagerVisualStateAccess;

static inline BOOL bit1(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 1) != 0;
}

static inline BOOL bit20(void *actor)
{
    return (Unit_GetProperty(UnitActor_GetUnit(actor), 8) & 0x20) != 0;
}

#define SS(o) ((ActorManagerVisualStateAccess *)((o) + 0x2000))

void UnitActorManager_UpdateActorVisualStates(u8 *actorManager)
{
    u8 *r4;
    u32 q;
    ActorManagerVisualStateAccess *visualState;
    ActorVisualStateAccess *actor;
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

    if (SS(actorManager)->palettePulseSuppressed) {
        if (SS(actorManager)->palettePulseAmplitude != 0) {
            v = SS(actorManager)->palettePulseAmplitude - 1;
            if (v < 0) v = 0;
            SS(actorManager)->palettePulseAmplitude = v;
        }
    } else if (SS(actorManager)->palettePulseAmplitude < 0x1f) {
        v = SS(actorManager)->palettePulseAmplitude + 1;
        if (v > 0x1f) v = 0x1f;
        SS(actorManager)->palettePulseAmplitude = v;
    }
    paletteEffectsEnabled = (SS(actorManager)->paletteEffectsDisabled == 0);
    frameCount = Timing_GetFrameCounter();
    if (frameCount % 60 < 30) {
        *((u8 *)actorManager + 0x26ad) &= ~8;
        effectStrength = 0;
    } else {
        *((u8 *)actorManager + 0x26ad) |= 8;
        effectStrength = 0x1f;
    }
    q = Timing_GetFrameCounter();
    paletteUpdateIndex = q % List_Count(SS(actorManager)->head);
    v = effectStrength * SS(actorManager)->palettePulseAmplitude;
    effectStrength = v / 31;
    if (effectStrength < 0) effectStrength = 0;
    if (effectStrength > 0x1f) effectStrength = 0x1f;
    visualState = SS(actorManager);
    actor = visualState->head;
    actorIndex = 0;
    r4 = actorManager + 0x228;
    goto cond;
body:
    {
        surfaceStateChanged = 0;
        if (paletteEffectsEnabled != 0) {
            switch (visualState->paletteTintMode) {
            case 2:
                if (!bit1(actor)) {
                    UnitActor_ApplyPaletteTint(actor, 0x7c00);
                    goto L4d0;
                }
            case 3:
                if (visualState->paletteTintMode != 2) {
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
                if (paletteUpdateIndex == actorIndex || (actor->actorFlags & 0x2080) != 0) {
                    UnitActor_UpdatePaletteEffects(actor, effectStrength);
                }
            }
        }
    L4d0:
        if (actor->actorFlags & 1) {
            q = Unit_GetStateAnimationId(actor->unit);
            if (UnitActor_SwitchAnimation(actorManager, actor, q, (u8)Unit_GetBattleSlotProperty(actor->unit, 0x30), 0, 0, 0) != 0) {
                actor->actorFlags &= ~1;
            }
        }
        if (Map_IsTexturePaletteReloadPending() == 0) {
            if (UnitActor_IsBelowFlaggedTileSurface(actor) != 0) {
                if (!(actor->actorFlags & 4)) {
                    actor->actorFlags |= 4;
                    UnitActor_GetTilePosition(actor, &enteringSurfaceTileX, &enteringSurfaceTileY);
                    UnitActorManager_QueueFrameSequenceAtTile(actorManager + 0x228 + 0x2400, enteringSurfaceTileX, enteringSurfaceTileY, Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) != 0, 1);
                    actor->d2 = 0;
                    actor->d4 = 0;
                    actor->d6 = 0;
                    surfaceStateChanged = 1;
                }
            } else if (actor->actorFlags & 4) {
                actor->actorFlags &= ~4;
                UnitActor_GetTilePosition(actor, &leavingSurfaceTileX, &leavingSurfaceTileY);
                UnitActorManager_QueueFrameSequenceAtTile(actorManager + 0x228 + 0x2400, leavingSurfaceTileX, leavingSurfaceTileY, Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) != 0, 0);
                actor->d2 = 0;
                actor->d4 = 0;
                actor->d6 = 0;
                surfaceStateChanged = 1;
            }
            if (actor->actorFlags & 4) {
                UnitActor_UpdateSinglePieceDrawMode(actor, 1);
            } else {
                UnitActor_UpdateSinglePieceDrawMode(actor, 0);
            }
        }
        if (surfaceStateChanged != 0 && (actor->actorFlags & 0x100)) {
            UnitActor_QueueCurrentAnimation(actorManager, actor);
        }
    }
    actor = actor->next;
    actorIndex = (s32)((u32)actorIndex + 1u);
cond:
    if (actor != 0) goto body;
    if (SS(actorManager)->paletteTintMode != 2 && SS(actorManager)->paletteTintMode != 3 && SS(actorManager)->paletteTintMode != 4) goto done;
    SS(actorManager)->paletteTintMode = 0;
done:
    return;
}
