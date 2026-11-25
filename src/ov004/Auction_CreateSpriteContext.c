#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
typedef struct { u8 pad0[8]; u32 useCount; void *self; u8 pad1[0x38 - 0x10]; u16 resourceId; u16 f3a; u8 key[0xc]; u32 f48; u32 f4c; u8 pad2[0x6c - 0x50]; u32 f6c; u32 f70; u8 pad3[0x7a - 0x74]; u8 f7a; u8 pad4; u16 f7c; u16 f7e; u16 f80; } Elem;
extern u8 *gAuctionSpriteSystem;
extern Elem *Auction_FindFreeSpriteContext(u8 *a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern Node *List_Prepend(Node *l, void *k);
Elem *Auction_CreateSpriteContext(u32 resourceId, u32 b) {
    Elem *context = Auction_FindFreeSpriteContext(gAuctionSpriteSystem);
    if (context != 0) {
        MI_CpuFill8(context, 0, 0x9c);
        context->useCount = context->useCount + 1;
        context->self = context;
        context->f4c = 1;
        context->f7a = 0x1f;
        context->f6c = 0x1000;
        context->f70 = 0x1000;
        context->f80 = 0x8000 - 1;
        context->f3a = b;
        context->resourceId = resourceId;
        context->f48 = (u32)context->key;
        *(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8) = List_Prepend(*(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8), context);
    }
    return context;
}
