#include "types.h"
typedef struct Node Node;
struct Node { Node *next; u32 pad4; u32 used; u32 pad; u8 *obj; };
typedef struct { u8 pad0[8]; s32 useCount; u8 pad1[0x90 - 12]; Node *commands; Node *cachedSprites; } Elem;
extern u8 *gAuctionSpriteSystem;
extern Node *List_Remove(Node *l, void *k);
extern void SpriteAnim_Release(u8 *a, u8 *o);
void Auction_ReleaseSpriteContext(Elem *context) {
    Node *entry;
    Node *nextEntry;
    context->useCount = context->useCount - 1;
    if (context->useCount > 0) return;
    *(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8) = List_Remove(*(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8), context);
    entry = context->commands;
    goto c1;
b1:
    nextEntry = entry->next;
    entry->used = 0;
    context->commands = List_Remove(context->commands, entry);
    entry = nextEntry;
c1:
    if (entry != 0) goto b1;
    entry = context->cachedSprites;
    goto c2;
b2:
    SpriteAnim_Release(gAuctionSpriteSystem + 0x1ec + 0x3c00, entry->obj);
    entry = context->cachedSprites = List_Remove(context->cachedSprites, entry);
c2:
    if (entry != 0) goto b2;
}
