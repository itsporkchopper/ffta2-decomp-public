#include "types.h"
#include "map_projection.h"
#include "sprite_resource.h"
#include "unit_actor.h"
#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_lifetimes off
typedef struct { u8 pad[0xa]; s16 layerOffsetX; s16 layerOffsetY; } GroundEffectSpriteCommandPrefix;
extern const u16 gUnitActorGroundEffectFrames3To5[];
extern const u16 gUnitActorGroundEffectFrames6To8[];
extern const u16 gUnitActorGroundEffectFrames9To11[];
extern const u16 gUnitActorDefaultGroundEffectFrames[];
extern u32 UnitActor_GetUnit(UnitActor *);
extern BOOL UnitActor_ShouldSkipGroundEffectsForUnit(u32);
extern BOOL Map_GetTileInfo(u8 *, u32, u32);
extern BOOL UnitActor_IsBaseOrFlagAnimationId(u32);
extern u32 Unit_ResolveSpriteResource(u32 unit, s32 overrideFlag11);
extern BOOL UnitActor_IsFogEnabled(UnitActor *);
extern void SpriteFrame_DrawTransformed(void *, s32, s32, s32, s16, s32, s32, u32, s8, s32, u8, s32, s16 *, u16, s16, u16, s32);
extern s32 SpriteFrame_DrawUnrotated(s32, s32, s32, s32, s16, s32, s8, s32, u8, s32, s32);
extern BOOL SpriteAnim_ResourceDisablesDirectionFlips(u32);
extern u8 Unit_GetFootprintAndRenderVariant(u32);
typedef struct { u8 pad[4]; u32 tileFlags; u8 firstSlopeCode, secondSlopeCode; u8 pad2[2]; } GroundEffectTileInfoView;
void UnitActor_DrawGroundEffects(UnitActorManager *actorManager, UnitActor *actor)
{
    GroundEffectTileInfoView surfaceTileInfo;
    s16 x;
    s32 worldZ;
    s32 tileX;
    s32 worldHeight;
    s32 tileY;
    s32 r6;
    u32 actorFlags;
    u32 updatedActorFlags;
    GroundEffectTileInfoView groundTileInfo;
    if (UnitActor_ShouldSkipGroundEffectsForUnit(UnitActor_GetUnit(actor))) return;
    x = actor->worldX;
    worldZ = actor->worldZ;
    tileY = worldZ / 32;
    tileX = x / 32;
    Map_GetTileInfo((u8 *)&surfaceTileInfo, (u8)tileX, (u8)tileY);
    r6 = Map_GetSurfaceHeightAtWorldPosition(x, worldZ);
    worldHeight = actor->worldHeight;
    if (surfaceTileInfo.tileFlags & 4) return;
    actorFlags = actor->flags;
    if (!(actorFlags & 0x4000)) {
        if (!(actor->instanceFlags & 1)) return;
    }
    if (actorFlags & 4) {
        const u16 *groundEffectFrames;
        u32 r5;
        u32 drawFlags;
        u32 frameCycleLength;
        UnitActor_UpdateProjectedPositionAndDepth(actor, x, r6, worldZ, 1, 0);
        r5 = 1;
        if (actor->animationEntry) {
            if (UnitActor_IsBaseOrFlagAnimationId(actor->animationEntry->animation->animationId)) r5 = 0;
        }
        updatedActorFlags = actor->flags;
        if (updatedActorFlags & 0x400) r5 = 0;
        if (actor->unk_f4 & 0x80) r5 = 0;
        if (r5) return;
        r5 = (updatedActorFlags & 0x100) != 0;
        switch (Unit_ResolveSpriteResource(UnitActor_GetUnit(actor), r5)) {
        case 0x68: case 0x6a: case 0x86:
            groundEffectFrames = gUnitActorGroundEffectFrames3To5; frameCycleLength = 4; break;
        case 0x6e: case 0x70: case 0x71: case 0x77: case 0x81: case 0x82: case 0x83: case 0x84: case 0x85: case 0x8b: case 0x8c:
            groundEffectFrames = gUnitActorGroundEffectFrames6To8; frameCycleLength = 4; break;
        case 0x6b: case 0x6c: case 0x78: case 0x79: case 0x8a:
            groundEffectFrames = gUnitActorGroundEffectFrames9To11; frameCycleLength = 4; break;
        default:
            groundEffectFrames = gUnitActorDefaultGroundEffectFrames; frameCycleLength = 4; break;
        }
        {
            r6 = actor->animationEntry->animation->layers[0].nextCommandIndex;
        lp:
            if ((u32)r6 >= frameCycleLength) {
                r6 = (u16)(r6 - frameCycleLength);
                goto lp;
            }
            drawFlags = 1;
            if (UnitActor_IsFogEnabled(actor)) drawFlags |= 0x40000;
            if (actor->animationEntry->animation->displayDirection == 2 || actor->animationEntry->animation->displayDirection == 3) drawFlags |= 2;
            SpriteFrame_DrawTransformed(actorManager->frameSequenceState.frameRuntime, groundEffectFrames[r6], actor->groundEffectProjectedPosition.x, actor->groundEffectProjectedPosition.y, actor->groundEffectProjectedPosition.z, actor->scale0, 0x1000, drawFlags, 0, 0x15, actor->alpha, 0, 0, 0, 8, actor->color, (s16)(actor->polygonId - 5 + actor->depthOffset));
        }
        return;
    } else {
        s16 layerOffsetY;
        u32 groundEffectFrameId;
        u32 drawFlags;
        u32 usePieceDepth;
        u32 frameSet;
        s32 groundEffectAlpha;
        u32 r5;
        s32 groundOffsetX;
        groundOffsetX = 0;
        drawFlags = 1;
        if (worldHeight < r6) r6 = worldHeight;
        UnitActor_UpdateProjectedPositionAndDepth(actor, x, r6, worldZ, 0, actor->groundEffectCornerDepths);
        r5 = Unit_GetFootprintAndRenderVariant(UnitActor_GetUnit(actor));
        if (r5 <= 1) {
            frameSet = (u32)actorManager->unk_26a4;
            usePieceDepth = 0;
            Map_GetTileInfo((u8 *)&groundTileInfo, (u8)tileX, (u8)tileY);
            if (r5 == 0) {
                groundEffectFrameId = usePieceDepth;
                if (groundTileInfo.tileFlags & 0x40) {
                    if (groundTileInfo.firstSlopeCode == 1) groundEffectFrameId = 1; else groundEffectFrameId = 2;
                    if (groundTileInfo.secondSlopeCode == 3) drawFlags |= 2;
                }
            } else {
                groundEffectFrameId = 3;
                if (groundTileInfo.tileFlags & 0x40) {
                    if (groundTileInfo.firstSlopeCode == 1) groundEffectFrameId = 4; else groundEffectFrameId = 5;
                    if (groundTileInfo.secondSlopeCode == 3) drawFlags |= 2;
                }
            }
        } else {
            frameSet = (u32)actorManager->unk_26a8;
            usePieceDepth = 1;
            groundEffectFrameId = 0;
            if (actor->animationEntry && actor->animationEntry->animation->layers[0].currentCommand) {
                u32 combinedDrawFlags;
                SpriteAnimation *animation = actor->animationEntry->animation;
                combinedDrawFlags = animation->flags;
                if (animation->displayDirection > 1) combinedDrawFlags ^= 2;
                combinedDrawFlags ^= actor->instanceFlags & 0xe00006;
                x = ((GroundEffectSpriteCommandPrefix *)actor->animationEntry->animation->layers[0].currentCommand)->layerOffsetX;
                layerOffsetY = ((GroundEffectSpriteCommandPrefix *)actor->animationEntry->animation->layers[0].currentCommand)->layerOffsetY;
                if (SpriteAnim_ResourceDisablesDirectionFlips(actor->animationEntry->animation->resourceId)) combinedDrawFlags &= ~6;
                if (combinedDrawFlags & 2) x *= -1;
                if (combinedDrawFlags & 4) layerOffsetY *= -1;
                if (combinedDrawFlags & 0x200000) x *= -1;
                if (combinedDrawFlags & 0x400000) layerOffsetY *= -1;
                if (combinedDrawFlags & 0x800000) x = layerOffsetY;
                groundOffsetX = x;
            }
            if (!SpriteAnim_ResourceDisablesDirectionFlips(Unit_ResolveSpriteResource(UnitActor_GetUnit(actor), 1))) {
                if (actor->animationEntry) {
                    if (actor->animationEntry->animation->displayDirection >= 2) drawFlags |= 2;
                }
            }
        }
        r5 = actor->flags;
        if (r5 & 0x4000) groundEffectAlpha = actor->alphaFactor;
        else if (r5 & 0x40) groundEffectAlpha = actor->alphaFactor;
        else groundEffectAlpha = (actor->alphaFactor * actor->alpha) / 31;
        if (frameSet == 0) return;
        if (groundEffectAlpha <= 0) return;
        {
            u8 drawAlphaByte;
            s8 zz = 0;
            s32 polygonId;
            s32 groundProjectedDepth = actor->groundEffectProjectedPosition.z;
            r6 = actor->depthOffset;
            switch (r5 & 2) {
            default:
                polygonId = 0x16;
                break;
            case 0:
                polygonId = 0x15;
                break;
            }
            drawAlphaByte = groundEffectAlpha;
            if (r6 >= 0) r6 = 0;
            SpriteFrame_DrawUnrotated(frameSet, groundEffectFrameId, (s16)(actor->groundEffectProjectedPosition.x + groundOffsetX), actor->groundEffectProjectedPosition.y, (s16)(groundProjectedDepth + r6), drawFlags, zz, polygonId, drawAlphaByte, usePieceDepth, (u32)actor->groundEffectCornerDepths);
        }
    }
}

const u16 gUnitActorDefaultGroundEffectFrames[4] = { 0, 1, 0, 2 };
const u16 gUnitActorGroundEffectFrames3To5[4] = { 3, 4, 3, 5 };
const u16 gUnitActorGroundEffectFrames6To8[4] = { 6, 7, 6, 8 };
const u16 gUnitActorGroundEffectFrames9To11[4] = { 9, 10, 9, 11 };
