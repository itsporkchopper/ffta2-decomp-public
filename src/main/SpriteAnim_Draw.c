#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off


typedef struct { s16 x, y, z; } SpriteProjectedPositionS16;
typedef struct SpriteAnimInstanceDrawPrefixView {
    struct SpriteAnimInstanceDrawPrefixView *next; u8 p0[0xc]; u32 flags; u8 p1[0xc]; u16 projectedX, projectedY, projectedZ; u8 p2[0x30 - 0x26];
    u32 scaleX, scaleY; s8 pivotX, pivotY, xOffset, yOffset; u16 rotation; u8 alpha, f3f; s16 depthOffset; u8 p3[2]; u16 color; u8 p4[2]; u32 polygonId;
} SpriteAnimInstanceDrawPrefixView;
typedef struct {
    u8 p0[0x1c]; u32 paletteAddress; u8 p1[0x36 - 0x20]; u16 flags; u8 p2[0x44 - 0x38];
} SpriteAnimLayerRenderView;
typedef struct {
    u8 p0[0x30]; SpriteAnimLayerRenderView layers[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 layerCount; u8 direction; u8 p3; u32 flags; u16 resourceId; u8 p5[6]; SpriteAnimInstanceDrawPrefixView *instances;
} SpriteAnimDrawStateView;

extern s32 SpriteAnim_IsDrawable(SpriteAnimDrawStateView *animation);
extern s32 SpriteAnim_DispatchPositionUpdate(SpriteAnimDrawStateView *animation, u32 positionUpdateCallback, u32 positionUpdateArgument);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(u32 resourceId);
extern u32 SpriteAnimLayer_Draw(SpriteAnimLayerRenderView *layer, u32 paletteAddress, u32 polygonId, SpriteProjectedPositionS16 *projectedPosition, u32 flags, u32 color, u32 alpha, s32 pivotX, s32 pivotY,
                         u32 scaleX, u32 scaleY, u32 rotationAngle, u32 usePieceDepth, u16 *pieceDepths, s32 depthOffset, u32 scaleZ);

u32 SpriteAnim_Draw(SpriteAnimDrawStateView *anim, u32 polygonId, u32 positionUpdateArgument, u32 updatePositionCallback, u32 useInstanceDepthTransform, u32 depthOffset, u32 updatePositions)
{
    s32 layerIndex;
    u32 drawFlags;
    SpriteAnimInstanceDrawPrefixView *instance;
    s32 useDepthScaling;
    u32 baseDrawFlags;
    u32 usePieceDepth;
    u32 t;
    SpriteProjectedPositionS16 projectedPosition;

    if (SpriteAnim_IsDrawable(anim) == 0) {
        return polygonId;
    }
    if (updatePositions != 0) {
        SpriteAnim_DispatchPositionUpdate(anim, updatePositionCallback, positionUpdateArgument);
    }
    t = anim->flags;
    instance = anim->instances;
    drawFlags = t;
    if (anim->direction > 1) {
        drawFlags = t ^ 2;
    }
    if (t & 0x80000) usePieceDepth = 1; else usePieceDepth = 0;
    baseDrawFlags = drawFlags;
    goto qcond;
qbody:
    drawFlags = baseDrawFlags;
    t = 0;
    if (instance->f3f & 1) t = 1;
    if (useInstanceDepthTransform != 0 && t == 0) useDepthScaling = 1; else useDepthScaling = 0;
    t = instance->flags;
    if ((t & 1) == 0) goto qnext;
    drawFlags = (drawFlags ^ (t & 0xe00006)) & ~0x2000000;
    drawFlags |= t & 0x2000000;
    if (SpriteAnim_ResourceDisablesDirectionFlips(anim->resourceId) != 0) {
        drawFlags &= ~6;
    }
    layerIndex = 0;
    goto icond;
ibody:
    {
        u32 paletteAddress = anim->layers[0].paletteAddress;
        u32 layerUsePieceDepth, layerPolygonId, layerDepthOffset, scaleZ, alpha;
        if (layerIndex > 0) {
            u32 useLayerPalette;
            if ((anim->flags & 0x10000) != 0 || (anim->layers[layerIndex].flags & 2) != 0) useLayerPalette = 1; else useLayerPalette = 0;
            if (useLayerPalette != 0) paletteAddress = anim->layers[layerIndex].paletteAddress;
            drawFlags &= ~0x40;
        }
        projectedPosition = *(SpriteProjectedPositionS16 *)&instance->projectedX;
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
            layerPolygonId = SpriteAnimLayer_Draw(&anim->layers[layerIndex], paletteAddress, layerPolygonId, &projectedPosition, drawFlags, instance->color, alpha, instance->pivotX, instance->pivotY,
                               instance->scaleX, instance->scaleY, instance->rotation, layerUsePieceDepth, (u16 *)((u8 *)instance + 0x26), layerDepthOffset, scaleZ);
            if (layerIndex != 0) {
                polygonId = layerPolygonId;
            }
        }
    }
    layerIndex++;
icond:
    if (layerIndex < anim->layerCount) goto ibody;
qnext:
    instance = instance->next;
qcond:
    if (instance != 0) goto qbody;
    return polygonId;
}
