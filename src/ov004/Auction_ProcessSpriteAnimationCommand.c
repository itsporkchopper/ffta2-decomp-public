#include "auction_state.h"
extern AuctionSpriteCacheEntry *Auction_FindOrRecycleSpriteCacheEntry(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context);
extern void *List_FindByKey(void *node, u32 k);
extern void *List_Remove(void *l, void *k);
extern void *List_Prepend(void *l, void *k);
extern void SpriteAnim_SetDirection(SpriteAnimation *animation, u32 direction);
extern void SpriteAnim_SetFrame(SpriteAnimation *animation, s32 commandIndex);
extern void SpriteAnim_SetPaused(SpriteAnimation *animation, s32 paused);
extern BOOL SpriteAnim_AreResourcesReady(SpriteAnimation *animation);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern SpriteAnimation *SpriteAnim_Create(SpriteAnimManager *manager, u32 resourceId, u32 animationId, u32 preloadFrameGraphics, u32 useAuxiliaryGraphicsBuffer);
extern void SpriteAnim_AddToActiveList(SpriteAnimManager *manager, SpriteAnimation *animation);
extern void SpriteAnim_TransferRenderState(SpriteAnimManager *manager, SpriteAnimation *destinationAnimation, SpriteAnimation *sourceAnimation);
static inline BOOL bit2(u32 x) { return (x & 2) != 0; }
BOOL Auction_ProcessSpriteAnimationCommand(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context, AuctionSpriteCommand *command) {
    AuctionSpriteCacheEntry *cacheEntry;
    if (context->currentSpriteEntry != 0) {
        context->currentSpriteEntry->animation->layers[0].paletteIndexOffset = context->paletteIndexOffset;
        if (context->currentSpriteEntry->animationId == command->animationId) {
            if (context->currentSpriteEntry->animation->displayDirection != command->direction) {
                SpriteAnim_SetDirection(context->currentSpriteEntry->animation, command->direction & 0xff);
                return 0;
            }
            SpriteAnim_SetFrame(context->currentSpriteEntry->animation, 0);
            SpriteAnim_SetPaused(context->currentSpriteEntry->animation, (command->flags & 1) ? 1 : 0);
            context->currentSpriteEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_LOOPING;
            if (((command->flags & 2) ? 1 : 0) != 0) {
                context->currentSpriteEntry->animation->flags |= SPRITE_ANIMATION_FLAG_LOOPING;
            }
            return SpriteAnim_AreResourcesReady(context->currentSpriteEntry->animation);
            return 0;
        }
    }
    cacheEntry = List_FindByKey(context->cachedSprites, command->animationId);
    if (cacheEntry == 0) {
        cacheEntry = Auction_FindOrRecycleSpriteCacheEntry(spriteSystem, context);
        MI_CpuFill8(cacheEntry, 0, 0x14);
        cacheEntry->inUse = cacheEntry->inUse + 1;
        context->cachedSprites = List_Prepend(context->cachedSprites, cacheEntry);
        cacheEntry->animationId = command->animationId;
        cacheEntry->animation = SpriteAnim_Create(&spriteSystem->spriteAnimManager, context->resourceId, command->animationId, 1, 0);
        SpriteAnim_SetDirection(cacheEntry->animation, command->direction & 0xff);
        cacheEntry->animation->displayDirection = command->direction;
        SpriteAnim_AddToActiveList(&spriteSystem->spriteAnimManager, cacheEntry->animation);
    }
    cacheEntry->animation->layers[0].paletteIndexOffset = context->paletteIndexOffset;
    if (context->currentSpriteEntry != 0) {
        context->currentSpriteEntry->animation->flags &= ~SPRITE_ANIMATION_FLAG_ENABLED;
        SpriteAnim_TransferRenderState(&spriteSystem->spriteAnimManager, cacheEntry->animation, context->currentSpriteEntry->animation);
    }
    context->currentSpriteEntry = cacheEntry;
    cacheEntry->animation->flags |= SPRITE_ANIMATION_FLAG_ENABLED;
    SpriteAnim_SetDirection(context->currentSpriteEntry->animation, command->direction & 0xff);
    context->cachedSprites = List_Remove(context->cachedSprites, context->currentSpriteEntry);
    context->cachedSprites = List_Prepend(context->cachedSprites, context->currentSpriteEntry);
    if (List_FindByKey(context->currentSpriteEntry->animation->instances, (u32)&context->instance) == 0) {
        context->currentSpriteEntry->animation->instances = List_Prepend(context->currentSpriteEntry->animation->instances, &context->instance);
    }
    return 0;
}
