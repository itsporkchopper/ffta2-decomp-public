#include "map_projection.h"
#include "unit_actor.h"

/* Interleaved X and Z offsets. The tail begins at the first Z. */
extern const s16 gUnitActorFirstDepthCornerXOffset[4];
extern const s16 gUnitActorDepthCornerOffsetTail[3];
extern u32 UnitActor_GetUnit(UnitActor *actor);
extern BOOL Unit_UsesThreeByThreeFootprint(u32);

/* Keep one loop index for the corner tables and the output array. */
#pragma opt_strength_reduction off
void UnitActor_UpdateProjectedPositionAndDepth(UnitActor *actor, s32 worldX, s32 worldHeight,
    s32 worldZ, u32 applySplashDepthBias, s16 *drawCornerDepths)
{
    struct {
        SpriteInstanceVec3 projectedPosition;
        SpriteInstanceVec3 cornerWorldPosition;
    } scratch;
    u32 i;
    if (worldX == actor->groundEffectWorldPosition.x && worldZ == actor->groundEffectWorldPosition.z
        && worldHeight == actor->groundEffectWorldPosition.y) return;
    actor->groundEffectWorldPosition.x = worldX;
    actor->groundEffectWorldPosition.y = worldHeight;
    actor->groundEffectWorldPosition.z = worldZ;
    Map_ProjectWorldPositionVector(actor->groundEffectProjectedPosition.components,
        actor->groundEffectWorldPosition.components);
    if (Unit_UsesThreeByThreeFootprint(UnitActor_GetUnit(actor)) == 0 || applySplashDepthBias != 0) {
        s32 depthBias;
        actor->groundEffectProjectedPosition.z = actor->groundEffectProjectedPosition.z + Map_GetWorldPositionDepthOffsetThunk(actor->groundEffectWorldPosition.components);
        if (applySplashDepthBias != 0) depthBias = 1; else depthBias = -3;
        actor->groundEffectProjectedPosition.z = actor->groundEffectProjectedPosition.z + depthBias;
        return;
    }
    scratch.cornerWorldPosition.x = actor->groundEffectWorldPosition.x + 0x20;
    scratch.cornerWorldPosition.z = actor->groundEffectWorldPosition.z + 0x20;
    scratch.cornerWorldPosition.y = actor->groundEffectWorldPosition.y;
    Map_ProjectWorldPositionVector(scratch.projectedPosition.components, scratch.cornerWorldPosition.components);
    scratch.projectedPosition.z = scratch.projectedPosition.z + Map_GetWorldPositionDepthOffsetThunk(scratch.cornerWorldPosition.components);
    scratch.projectedPosition.z = scratch.projectedPosition.z - 3;
    actor->groundEffectProjectedPosition.z = scratch.projectedPosition.z;
    i = 0;
    goto cond;
body:
    {
        scratch.cornerWorldPosition.x = actor->groundEffectWorldPosition.x + gUnitActorFirstDepthCornerXOffset[i * 2];
        scratch.cornerWorldPosition.z = actor->groundEffectWorldPosition.z + gUnitActorDepthCornerOffsetTail[i * 2];
        Map_ProjectWorldPositionVector(scratch.projectedPosition.components, scratch.cornerWorldPosition.components);
        scratch.projectedPosition.z = scratch.projectedPosition.z + Map_GetWorldPositionDepthOffsetThunk(scratch.cornerWorldPosition.components);
        scratch.projectedPosition.z = scratch.projectedPosition.z - 3;
        actor->groundEffectCornerDepths[i] = scratch.projectedPosition.z;
        i++;
    }
cond:
    if (i < 2) goto body;
}

// linker-alias: gUnitActorDepthCornerOffsetTail gUnitActorFirstDepthCornerXOffset 2 .rodata
const s16 gUnitActorFirstDepthCornerXOffset[4] = { 0, 32, 32, 0 };
