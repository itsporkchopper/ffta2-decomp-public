#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off


typedef struct { s16 x, y, z; } V;
typedef struct Q {
    struct Q *next; u8 p0[0xc]; u32 flags; u8 p1[0xc]; u16 projectedX, projectedY, projectedZ; u8 p2[0x30 - 0x26];
    u32 scaleX, scaleY; s8 pivotX, pivotY, xOffset, yOffset; u16 rotation; u8 alpha, f3f; s16 f40; u8 p3[2]; u16 color; u8 p4[2]; u32 polygonId;
} Q;
typedef struct {
    u8 p0[0x1c]; u32 paletteAddress; u8 p1[0x36 - 0x20]; u16 flags; u8 p2[0x44 - 0x38];
} E;
typedef struct {
    u8 p0[0x30]; E layers[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 layerCount; u8 direction; u8 p3; u32 flags; u16 resourceId; u8 p5[6]; Q *instances;
} A;

extern s32 SpriteAnim_IsDrawable(A *a);
extern s32 SpriteAnim_DispatchPositionUpdate(A *a, u32 b, u32 c);
extern s32 SpriteAnim_ResourceDisablesDirectionFlips(u32 v);
extern u32 SpriteAnimLayer_Draw(E *x, u32 a, u32 b, V *v, u32 flags, u32 f44, u32 f3e, s32 f38, s32 f39,
                         u32 f30, u32 f34, u32 f3c, u32 r9, u16 *p, s32 lr, u32 ip);

u32 SpriteAnim_Draw(A *anim, u32 polygonId, u32 c, u32 updatePositionCallback, u32 e, u32 depthOffset, u32 updatePositions)
{
    s32 i;
    u32 drawFlags;
    Q *instance;
    s32 r8;
    u32 baseDrawFlags;
    u32 usePieceDepth;
    u32 t;
    V projectedPosition;

    if (SpriteAnim_IsDrawable(anim) == 0) {
        return polygonId;
    }
    if (updatePositions != 0) {
        SpriteAnim_DispatchPositionUpdate(anim, updatePositionCallback, c);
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
    if (e != 0 && t == 0) r8 = 1; else r8 = 0;
    t = instance->flags;
    if ((t & 1) == 0) goto qnext;
    drawFlags = (drawFlags ^ (t & 0xe00006)) & ~0x2000000;
    drawFlags |= t & 0x2000000;
    if (SpriteAnim_ResourceDisablesDirectionFlips(anim->resourceId) != 0) {
        drawFlags &= ~6;
    }
    i = 0;
    goto icond;
ibody:
    {
        u32 paletteAddress = anim->layers[0].paletteAddress;
        u32 layerUsePieceDepth, layerPolygonId, layerDepthOffset, scaleZ, alpha;
        if (i > 0) {
            u32 useLayerPalette;
            if ((anim->flags & 0x10000) != 0 || (anim->layers[i].flags & 2) != 0) useLayerPalette = 1; else useLayerPalette = 0;
            if (useLayerPalette != 0) paletteAddress = anim->layers[i].paletteAddress;
            drawFlags &= ~0x40;
        }
        projectedPosition = *(V *)&instance->projectedX;
        projectedPosition.x = projectedPosition.x + instance->xOffset;
        projectedPosition.y = projectedPosition.y + instance->yOffset;
        if (e != 0) {
            projectedPosition.z = projectedPosition.z + instance->f40;
        }
        alpha = instance->alpha;
        if (alpha != 0) {
            scaleZ = r8 != 0 ? 0x80000 : 0x1000;
            if (r8 != 0) {
                layerDepthOffset = instance->f40 + (updatePositions != 0 ? instance->polygonId - 5 : 0);
            } else {
                layerDepthOffset = depthOffset;
            }
            layerUsePieceDepth = i == 0 ? usePieceDepth : 0;
            layerPolygonId = i == 0 ? instance->polygonId : polygonId;
            layerPolygonId = SpriteAnimLayer_Draw(&anim->layers[i], paletteAddress, layerPolygonId, &projectedPosition, drawFlags, instance->color, alpha, instance->pivotX, instance->pivotY,
                               instance->scaleX, instance->scaleY, instance->rotation, layerUsePieceDepth, (u16 *)((u8 *)instance + 0x26), layerDepthOffset, scaleZ);
            if (i != 0) {
                polygonId = layerPolygonId;
            }
        }
    }
    i++;
icond:
    if (i < anim->layerCount) goto ibody;
qnext:
    instance = instance->next;
qcond:
    if (instance != 0) goto qbody;
    return polygonId;
}
