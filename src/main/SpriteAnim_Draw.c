#include "sprite_resource.h"
#include "sprite_instance.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off


extern s32 SpriteAnim_IsDrawable(SpriteAnimation *animation);
extern s32 SpriteAnim_DispatchPositionUpdate(SpriteAnimation *animation, u32 positionUpdateCallback, u32 positionUpdateArgument);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(u32 resourceId);

u32 SpriteAnim_Draw(SpriteAnimation *animation, u32 polygonId, u32 positionUpdateArgument, u32 updatePositionCallback, u32 useInstanceDepthTransform, u32 depthOffset, u32 updatePositions)
{
    s32 layerIndex;
    u32 drawFlags;
    SpriteInstance *instance;
    s32 useDepthScaling;
    u32 baseDrawFlags;
    u32 usePieceDepth;
    u32 t;
    SpriteInstanceVec3 projectedPosition;

    if (SpriteAnim_IsDrawable(animation) == 0) {
        return polygonId;
    }
    if (updatePositions != 0) {
        SpriteAnim_DispatchPositionUpdate(animation, updatePositionCallback, positionUpdateArgument);
    }
    t = animation->flags;
    instance = animation->instances;
    drawFlags = t;
    if (animation->displayDirection > 1) {
        drawFlags = t ^ 2;
    }
    if (t & SPRITE_ANIMATION_FLAG_PIECE_DEPTH) usePieceDepth = 1; else usePieceDepth = 0;
    baseDrawFlags = drawFlags;
    goto qcond;
qbody:
    drawFlags = baseDrawFlags;
    t = 0;
    if (instance->depthScalingFlags & SPRITE_INSTANCE_DEPTH_SCALING_DISABLED) t = 1;
    if (useInstanceDepthTransform != 0 && t == 0) useDepthScaling = 1; else useDepthScaling = 0;
    t = instance->flags;
    if ((t & SPRITE_INSTANCE_FLAG_VISIBLE) == 0) goto qnext;
    drawFlags = (drawFlags ^ (t & 0xe00006)) & ~0x2000000;
    drawFlags |= t & 0x2000000;
    if (SpriteAnim_ResourceDisablesDirectionFlips(animation->resourceId) != 0) {
        drawFlags &= ~6;
    }
    layerIndex = 0;
    goto icond;
ibody:
    {
        u32 paletteAddress = animation->layers[0].paletteAddress;
        u32 layerUsePieceDepth, layerPolygonId, layerDepthOffset, scaleZ;
        u8 alpha;
        if (layerIndex > 0) {
            u32 useLayerPalette;
            if ((animation->flags & SPRITE_ANIMATION_FLAG_LAYER_PALETTES) != 0 || (animation->layers[layerIndex].layerFlags & SPRITE_ANIMATION_LAYER_FLAG_OWN_PALETTE) != 0) useLayerPalette = 1; else useLayerPalette = 0;
            if (useLayerPalette != 0) paletteAddress = animation->layers[layerIndex].paletteAddress;
            drawFlags &= ~SPRITE_ANIMATION_FLAG_SINGLE_PIECE;
        }
        projectedPosition = instance->projectedPosition;
        projectedPosition.x = projectedPosition.x + instance->xOffset;
        projectedPosition.y = projectedPosition.y + instance->yOffset;
        if (useInstanceDepthTransform != 0) {
            projectedPosition.z = projectedPosition.z + instance->depthOffset;
        }
        alpha = instance->alpha;
        if (alpha != 0) {
            scaleZ = useDepthScaling != 0 ? 0x80000 : 0x1000;
            if (useDepthScaling != 0) {
                layerDepthOffset = instance->depthOffset + (updatePositions != 0 ? instance->polygonId - 5 : 0);
            } else {
                layerDepthOffset = depthOffset;
            }
            layerUsePieceDepth = layerIndex == 0 ? usePieceDepth : 0;
            layerPolygonId = layerIndex == 0 ? instance->polygonId : polygonId;
            layerPolygonId = SpriteAnimLayer_Draw(&animation->layers[layerIndex], paletteAddress, layerPolygonId, &projectedPosition, drawFlags, instance->color, alpha, instance->pivotX, instance->pivotY,
                               instance->scaleX, instance->scaleY, instance->rotation, layerUsePieceDepth, instance->pieceDepths, layerDepthOffset, scaleZ);
            if (layerIndex != 0) {
                polygonId = layerPolygonId;
            }
        }
    }
    layerIndex++;
icond:
    if (layerIndex < animation->layerCount) goto ibody;
qnext:
    instance = instance->next;
qcond:
    if (instance != 0) goto qbody;
    return polygonId;
}
