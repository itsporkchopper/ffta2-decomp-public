#include "sprite_resource.h"

extern u32 SpriteAnim_ResolveDirectionBank(SpriteAnimation *animation, u32 requestedBank);
extern void SpriteAnim_GetLayerResourceIds(SpriteAnimation *animation, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut);
extern u32 List_FindByKey(void *listHead, u32 entryKey);
extern u8 EventScript_GetNormalSpriteAnimationStepOverride(void);
extern u32 SpriteAnimLayer_Update(SpriteAnimManager *manager, SpriteAnimationLayer *layer, u32 a, u32 b, u32 flags, u32 paletteOverride, u32 skipResourceUpdates);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off

void SpriteAnim_Update(SpriteAnimManager *manager, SpriteAnimation *animation)
{
    u32 flags = animation->flags;
    u32 directionBank;
    s32 layerCount;
    u32 allLayersAtEnd;
    u32 layerIndex;
    u32 A;
    u32 layerUpdateFlags;
    u32 allLayerEntriesReady;
    u32 animationEntryAddress;
    u16 resourceId, animationId;
    u32 entryKey;
    u32 layerUpdateResult;

    directionBank = SpriteAnim_ResolveDirectionBank(animation, animation->direction);
    if ((animation->flags & SPRITE_ANIMATION_FLAG_RESOURCES_READY) == 0) {
        layerIndex = A = 0;
        allLayerEntriesReady = 1;
        goto lc;
    lb:
        animationEntryAddress = animation->directionLayerEntries[directionBank][layerIndex];
        if (animationEntryAddress == 0xffffffff) goto lnext;
        if (animationEntryAddress == 0) {
            SpriteAnim_GetLayerResourceIds(animation, A, &resourceId, &animationId);
            if ((s32)layerIndex > 0 && (animation->flags & SPRITE_ANIMATION_FLAG_SHARED_LAYER_KEY)) {
                entryKey = ((animationId << 8) | ((directionBank & 3) << 4) | 1) | (resourceId << 16);
            } else {
                entryKey = (layerIndex | ((animationId << 8) | ((directionBank & 3) << 4))) | (resourceId << 16);
            }
            animation->directionLayerEntries[directionBank][layerIndex] = (u32)List_FindByKey(manager->resourceCache->animationEntries, entryKey);
            animationEntryAddress = animation->directionLayerEntries[directionBank][layerIndex];
            if (animationEntryAddress == 0) allLayerEntriesReady = 0;
        }
        if (animationEntryAddress != 0) {
            animation->layers[A].animationEntry = (void *)animationEntryAddress;
            animation->layers[A].loadedGraphicsId = 0xffff;
            animation->layers[A].loadedPaletteIndex = 0xff;
        }
        A++;
    lnext:
        layerIndex++;
    lc:
        if (layerIndex < SPRITE_ANIMATION_LAYER_COUNT) goto lb;
        if (allLayerEntriesReady == 0) return;
        animation->flags = (animation->flags | SPRITE_ANIMATION_FLAG_RESOURCES_READY) & ~SPRITE_ANIMATION_FLAG_STEP_PARITY;
    }
    if ((animation->flags & SPRITE_ANIMATION_FLAG_ENABLED) == 0) return;
    if (EventScript_GetNormalSpriteAnimationStepOverride() == 0 && (animation->flags & 0x18000000) == 0x18000000) {
        goto done;
    }
    layerCount = animation->layerCount;
    allLayersAtEnd = 1;
    if (layerCount < 2) allLayersAtEnd = 1;
    layerIndex = 0;
    goto kc;
kb:
    layerUpdateFlags = flags;
    if (layerIndex != 0) layerUpdateFlags = layerUpdateFlags & ~SPRITE_ANIMATION_FLAG_NO_PALETTE_UPDATES;
    A = ((animation->flags & 0xc000000) == SPRITE_ANIMATION_FLAG_DOUBLE_STEP) ? 1 : 0;
    if (EventScript_GetNormalSpriteAnimationStepOverride() != 0) A = 0;
again:
    layerUpdateResult = SpriteAnimLayer_Update(manager, &animation->layers[layerIndex], (animation->flags & 0x800) ? 1 : 0, (layerIndex == 0) ? 0 : (A, 1),
                        layerUpdateFlags | ((layerIndex == 0) ? 0x10000 : 0), (layerIndex != 0) ? 0 : animation->paletteOverride, A);
    if (A != 0) {
        A = 0;
        goto again;
    }
    if (layerIndex == 0 && (layerUpdateResult & 1)) {
        animation->flags |= SPRITE_ANIMATION_FLAG_FRAME_LOADED;
        animation->displayDirection = animation->direction;
    }
    if ((layerUpdateResult & 2) == 0) allLayersAtEnd = 0;
    layerIndex++;
kc:
    if ((s32)layerIndex < animation->layerCount) goto kb;
    if (allLayersAtEnd != 0) animation->flags |= SPRITE_ANIMATION_FLAG_FINISHED;
done:
    animation->flags ^= SPRITE_ANIMATION_FLAG_STEP_PARITY;
}
