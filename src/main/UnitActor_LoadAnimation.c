#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

extern u32 UnitActor_ArePaletteUpdatesEnabled(UnitActor *);
extern u32 UnitActor_GetDirection(UnitActor *);
extern u32 UnitActor_LoadAnimationBindings(void *, UnitActor *, u32, u32, u32, u32, u32, u32, u32);
extern void UnitActor_SetPaletteUpdatesEnabled(UnitActor *, u32);
extern void *UnitActor_GetUnit(UnitActor *);
extern u32 Unit_GetFootprintAndRenderVariant(void *);
extern u32 Unit_UsesThreeByTwoFootprint(void *);
extern void UnitActor_UpdateSinglePieceDrawMode(UnitActor *, u32);
extern void UnitActor_SetFogEnabled(UnitActor *, u32);

u32 UnitActor_LoadAnimation(void *actorManager, UnitActor *actor, u32 animationId, u32 skipFrameGraphicsPreload, u32 useAuxiliaryGraphicsBuffer, u32 secondaryLayerPaletteLoadingEnabled)
{
    u32 savedPaletteUpdatesEnabled, loadResult;
    savedPaletteUpdatesEnabled = UnitActor_ArePaletteUpdatesEnabled(actor);
    loadResult = UnitActor_LoadAnimationBindings(actorManager, actor, animationId, skipFrameGraphicsPreload, 0, useAuxiliaryGraphicsBuffer, UnitActor_GetDirection(actor), secondaryLayerPaletteLoadingEnabled, savedPaletteUpdatesEnabled);
    if (loadResult == 0) return loadResult;
    UnitActor_SetPaletteUpdatesEnabled(actor, savedPaletteUpdatesEnabled);
    if (Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor)) == 2) {
        if (Unit_UsesThreeByTwoFootprint(UnitActor_GetUnit(actor)) == 0) {
            actor->animationEntry->animation->flags |= SPRITE_ANIMATION_FLAG_PIECE_DEPTH;
        }
    }
    UnitActor_UpdateSinglePieceDrawMode(actor, (actor->flags & 4) != 0);
    UnitActor_SetFogEnabled(actor, (actor->flags & 0x10) != 0);
    return loadResult;
}
