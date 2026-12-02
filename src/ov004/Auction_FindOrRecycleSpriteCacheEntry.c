#include "auction_state.h"
extern void *List_FindByKey(void *node, void *k);
extern void *List_Remove(void *l, void *k);
extern void SpriteAnim_Release(SpriteAnimManager *manager, SpriteAnimation *animation);
#pragma opt_strength_reduction off
AuctionSpriteCacheEntry *Auction_FindOrRecycleSpriteCacheEntry(AuctionSpriteSystem *spriteSystem, AuctionSpriteContext *context) {
    u32 i;
    AuctionSpriteCacheEntry *cacheEntry;
    i = 0;
    goto cond;
body:
    if (context->entryPool[i].inUse == 0) return &context->entryPool[i];
    i++;
cond:
    if (i < 2) goto body;
    cacheEntry = context->cachedSprites;
    goto c2;
b2:
    cacheEntry = cacheEntry->next;
c2:
    if (cacheEntry->next != 0) goto b2;
    if (List_FindByKey(cacheEntry->animation->instances, &context->instance) != 0) {
        cacheEntry->animation->instances = List_Remove(cacheEntry->animation->instances, &context->instance);
    }
    cacheEntry->inUse = 0;
    context->cachedSprites = List_Remove(context->cachedSprites, cacheEntry);
    SpriteAnim_Release(&spriteSystem->spriteAnimManager, cacheEntry->animation);
    return cacheEntry;
}
