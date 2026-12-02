#include "map_projection.h"
#include "sprite_instance.h"
#include "sprite_resource.h"

/* Interleaved X and Z offsets. The tail begins at the first Z. */
extern const s16 gSpriteInstanceFirstDepthCornerXOffset[8];
extern const s16 gSpriteInstanceDepthCornerOffsetTail[7];

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void SpriteInstance_UpdateProjectedPosition(SpriteAnimation *animation, SpriteInstance *instance)
{
    struct {
        s32 savedProjectedZ;
        SpriteInstanceVec3 cornerProjection;
        SpriteInstanceVec3 cornerPosition;
        SpriteInstanceVec3 depthPosition;
        SpriteInstanceVec3 depthProjection;
        SpriteInstanceVec3 surfacePosition;
    } scratch;
    s32 usePieceDepth = (animation->flags & SPRITE_ANIMATION_FLAG_PIECE_DEPTH) != 0;
    s32 preserveDepth = 0;

    if (instance->worldPosition.x == instance->previousWorldPosition.x && instance->worldPosition.z == instance->previousWorldPosition.z && instance->worldPosition.y == instance->previousWorldPosition.y
        && instance->cachedResourceId == animation->resourceId) {
        goto end;
    }
    if (instance->positionCallback != 0) {
        s32 callbackStatus = instance->positionCallback(instance, instance->positionCallbackArg);
        if (callbackStatus < 0) {
            return;
        }
        if (callbackStatus > 0) {
            preserveDepth = 1;
        }
    }
    scratch.savedProjectedZ = instance->projectedPosition.z;
    if (usePieceDepth == 0) {
        u32 resourceId = animation->resourceId;
        if (resourceId == 0x64 || resourceId == 0x129) {
            scratch.surfacePosition.x = instance->worldPosition.x;
            scratch.surfacePosition.z = instance->worldPosition.z;
            scratch.depthPosition = instance->worldPosition;
            scratch.surfacePosition.y = Map_GetSurfaceHeightAtWorldPosition(instance->worldPosition.x, instance->worldPosition.z);
            if (((volatile SpriteInstanceVec3 *)&scratch.surfacePosition)->y > instance->worldPosition.y || animation->resourceId == 0x129) {
                if (animation->resourceId != 0x64) {
                    scratch.surfacePosition.y = ((volatile SpriteInstanceVec3 *)&scratch.surfacePosition)->y - 0x10;
                }
                scratch.depthPosition.y = ((volatile SpriteInstanceVec3 *)&scratch.surfacePosition)->y;
            } else {
                scratch.surfacePosition.y = instance->worldPosition.y;
                scratch.depthPosition.y = instance->worldPosition.y;
                if (animation->resourceId == 0x129) {
                    scratch.surfacePosition.y = ((volatile SpriteInstanceVec3 *)&scratch.surfacePosition)->y - 0x10;
                }
            }
            Map_ProjectWorldPositionVector(instance->projectedPosition.components, scratch.surfacePosition.components);
            Map_ProjectWorldPositionVector(scratch.depthProjection.components, scratch.depthPosition.components);
            instance->projectedPosition.z = scratch.depthProjection.z + Map_GetWorldPositionDepthOffsetThunk(scratch.depthPosition.components);
        } else {
            scratch.surfacePosition.x = instance->worldPosition.x;
            scratch.surfacePosition.z = instance->worldPosition.z;
            scratch.surfacePosition.y = Map_GetSurfaceHeightAtWorldPosition(instance->worldPosition.x, instance->worldPosition.z);
            if (scratch.surfacePosition.y < instance->worldPosition.y) {
                scratch.surfacePosition.y = instance->worldPosition.y;
            }
            Map_ProjectWorldPositionVector(instance->projectedPosition.components, instance->worldPosition.components);
            Map_ProjectWorldPositionVector(scratch.depthProjection.components, scratch.surfacePosition.components);
            instance->projectedPosition.z = scratch.depthProjection.z + Map_GetWorldPositionDepthOffsetThunk(scratch.surfacePosition.components);
        }
    } else {
        u32 depthCornerIndex;
        scratch.cornerPosition.x = instance->worldPosition.x + 0x20;
        scratch.cornerPosition.z = instance->worldPosition.z + 0x20;
        scratch.cornerPosition.y = instance->worldPosition.y;
        Map_ProjectWorldPositionVector(instance->projectedPosition.components, instance->worldPosition.components);
        Map_ProjectWorldPositionVector(scratch.cornerProjection.components, scratch.cornerPosition.components);
        instance->projectedPosition.z = scratch.cornerProjection.z + Map_GetWorldPositionDepthOffsetThunk(instance->worldPosition.components);
        depthCornerIndex = 0;
        goto lc;
lb:
            scratch.cornerPosition.x = instance->worldPosition.x + gSpriteInstanceFirstDepthCornerXOffset[depthCornerIndex * 2];
            scratch.cornerPosition.z = instance->worldPosition.z + gSpriteInstanceDepthCornerOffsetTail[depthCornerIndex * 2];
            Map_ProjectWorldPositionVector(scratch.cornerProjection.components, scratch.cornerPosition.components);
            scratch.cornerProjection.z = scratch.cornerProjection.z + Map_GetWorldPositionDepthOffsetThunk(scratch.cornerPosition.components);
            instance->pieceDepths[depthCornerIndex] = scratch.cornerProjection.z;
            depthCornerIndex++;
lc:
            if (depthCornerIndex < 4) goto lb;
    }
    instance->previousWorldPosition.x = instance->worldPosition.x;
    instance->previousWorldPosition.y = instance->worldPosition.y;
    instance->previousWorldPosition.z = instance->worldPosition.z;
    if (preserveDepth != 0) {
        instance->projectedPosition.z = scratch.savedProjectedZ;
    }
end:
    instance->cachedResourceId = animation->resourceId;
}

// linker-alias: gSpriteInstanceDepthCornerOffsetTail gSpriteInstanceFirstDepthCornerXOffset 2 .rodata
const s16 gSpriteInstanceFirstDepthCornerXOffset[8] = { 0, 32, 32, 0, -32, 32, 32, -32 };
