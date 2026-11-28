#include "types.h"

typedef struct { u8 pad[0x144]; u32 animationFlags; } UnitActorLoadSpriteAnimationFlagsPrefixView;
typedef struct { u8 pad[0x10]; UnitActorLoadSpriteAnimationFlagsPrefixView *animation; } UnitActorLoadAnimationCachePrefixView;
typedef struct { u8 pad[0x74]; UnitActorLoadAnimationCachePrefixView *animationEntry; u8 pad2[0x62]; u16 actorFlags; } UnitActorLoadAnimationActorPrefixView;

extern u32 UnitActor_ArePaletteUpdatesEnabled(UnitActorLoadAnimationActorPrefixView *);
extern u32 UnitActor_GetDirection(UnitActorLoadAnimationActorPrefixView *);
extern u32 UnitActor_LoadAnimationBindings(void *, UnitActorLoadAnimationActorPrefixView *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActorLoadAnimationActorPrefixView *, u32);
extern void *UnitActor_GetUnit(UnitActorLoadAnimationActorPrefixView *);
extern u32 Unit_GetFootprintAndRenderVariant(void *);
extern u32 Unit_UsesThreeByTwoFootprint(void *);
extern void UnitActor_UpdateSinglePieceDrawMode(UnitActorLoadAnimationActorPrefixView *, u32);
extern void UnitActor_SetFogEnabled(UnitActorLoadAnimationActorPrefixView *, u32);

u32 UnitActor_LoadAnimation(void *actorManager, UnitActorLoadAnimationActorPrefixView *actor, u32 animationId, u32 b, u32 c, u32 secondaryLayerPaletteLoadingEnabled)
{
    u32 savedPaletteUpdatesEnabled, loadResult;
    savedPaletteUpdatesEnabled = UnitActor_ArePaletteUpdatesEnabled(actor);
    loadResult = UnitActor_LoadAnimationBindings(actorManager, actor, animationId, b, 0, c, UnitActor_GetDirection(actor), secondaryLayerPaletteLoadingEnabled, savedPaletteUpdatesEnabled);
    if (loadResult == 0) return loadResult;
    UnitActor_SetPaletteUpdatesEnabled(actor, savedPaletteUpdatesEnabled);
    if (Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) == 2) {
        if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) == 0) {
            actor->animationEntry->animation->animationFlags |= 0x80000;
        }
    }
    UnitActor_UpdateSinglePieceDrawMode(actor, (actor->actorFlags & 4) != 0);
    UnitActor_SetFogEnabled(actor, (actor->actorFlags & 0x10) != 0);
    return loadResult;
}
