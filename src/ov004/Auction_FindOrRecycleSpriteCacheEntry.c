#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 inUse; u32 animationId; u8 *animation; };
typedef struct { u8 pad[0x10]; Node pool[2]; u8 pad2[0x94 - 0x38]; Node *cachedSprites; } Ctx;
extern Node *List_FindByKey(Node *l, void *k);
extern Node *List_Remove(Node *l, void *k);
extern void SpriteAnim_Release(void *a, void *b);
#pragma opt_strength_reduction off
Node *Auction_FindOrRecycleSpriteCacheEntry(u8 *spriteSystem, Ctx *context) {
    u32 i;
    Node *cacheEntry;
    i = 0;
    goto cond;
body:
    if (context->pool[i].inUse == 0) return &context->pool[i];
    i++;
cond:
    if (i < 2) goto body;
    cacheEntry = context->cachedSprites;
    goto c2;
b2:
    cacheEntry = cacheEntry->next;
c2:
    if (cacheEntry->next != 0) goto b2;
    if (List_FindByKey(*(Node **)(cacheEntry->animation + 0x150), (u8 *)context + 0x3c) != 0) {
        *(Node **)(cacheEntry->animation + 0x150) = List_Remove(*(Node **)(cacheEntry->animation + 0x150), (u8 *)context + 0x3c);
    }
    cacheEntry->inUse = 0;
    context->cachedSprites = List_Remove(context->cachedSprites, cacheEntry);
    SpriteAnim_Release(spriteSystem + 0x1ec + 0x3c00, cacheEntry->animation);
    return cacheEntry;
}
