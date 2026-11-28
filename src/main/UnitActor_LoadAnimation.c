#include "types.h"

typedef struct { u8 pad[0x144]; u32 animationFlags; } AnimationFlagsAccess;
typedef struct { u8 pad[0x10]; AnimationFlagsAccess *animation; } AnimationCacheEntryAccess;
typedef struct { u8 pad[0x74]; AnimationCacheEntryAccess *animationEntry; u8 pad2[0x62]; u16 actorFlags; } ActorAnimationAccess;

extern u32 UnitActor_ArePaletteUpdatesEnabled(ActorAnimationAccess *);
extern u32 UnitActor_GetDirection(ActorAnimationAccess *);
extern u32 UnitActor_LoadAnimationBindings(void *, ActorAnimationAccess *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(ActorAnimationAccess *, u32);
extern void *UnitActor_GetUnit(ActorAnimationAccess *);
extern u32 func_02065d80(void *);
extern u32 Unit_UsesThreeByTwoFootprint(void *);
extern void UnitActor_UpdateSinglePieceDrawMode(ActorAnimationAccess *, u32);
extern void UnitActor_SetFogEnabled(ActorAnimationAccess *, u32);

u32 UnitActor_LoadAnimation(void *manager, ActorAnimationAccess *actor, u32 animationId, u32 b, u32 c, u32 secondaryLayerPaletteLoadingEnabled)
{
    u32 paletteUpdatesEnabled, loadResult;
    paletteUpdatesEnabled = UnitActor_ArePaletteUpdatesEnabled(actor);
    loadResult = UnitActor_LoadAnimationBindings(manager, actor, animationId, b, 0, c, UnitActor_GetDirection(actor), secondaryLayerPaletteLoadingEnabled, paletteUpdatesEnabled);
    if (loadResult == 0) return loadResult;
    UnitActor_SetPaletteUpdatesEnabled(actor, paletteUpdatesEnabled);
    if (func_02065d80(UnitActor_GetUnit(actor)) == 2) {
        if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) == 0) {
            actor->animationEntry->animation->animationFlags |= 0x80000;
        }
    }
    UnitActor_UpdateSinglePieceDrawMode(actor, (actor->actorFlags & 4) != 0);
    UnitActor_SetFogEnabled(actor, (actor->actorFlags & 0x10) != 0);
    return loadResult;
}
