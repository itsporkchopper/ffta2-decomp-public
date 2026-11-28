#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
typedef struct { u8 pad0[8]; u32 useCount; void *self; u8 pad1[0x38 - 0x10]; u16 resourceId; u16 paletteIndexOffset; u8 key[0xc]; u32 instanceKeyAddress; u32 instanceFlags; u8 pad2[0x6c - 0x50]; u32 scaleXFx12; u32 scaleYFx12; u8 pad3[0x7a - 0x74]; u8 alpha; u8 pad4; u16 depthOffset; u16 f7e; u16 colorBgr555; } AuctionSpriteContextPrefixView;
extern u8 *gAuctionSpriteSystem;
extern AuctionSpriteContextPrefixView *Auction_FindFreeSpriteContext(u8 *spriteSystem);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern Node *List_Prepend(Node *head, void *node);
AuctionSpriteContextPrefixView *Auction_CreateSpriteContext(u32 resourceId, u32 paletteIndexOffset) {
    AuctionSpriteContextPrefixView *context = Auction_FindFreeSpriteContext(gAuctionSpriteSystem);
    if (context != 0) {
        MI_CpuFill8(context, 0, 0x9c);
        context->useCount = context->useCount + 1;
        context->self = context;
        context->instanceFlags = 1;
        context->alpha = 0x1f;
        context->scaleXFx12 = 0x1000;
        context->scaleYFx12 = 0x1000;
        context->colorBgr555 = 0x8000 - 1;
        context->paletteIndexOffset = paletteIndexOffset;
        context->resourceId = resourceId;
        context->instanceKeyAddress = (u32)context->key;
        *(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8) = List_Prepend(*(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8), context);
    }
    return context;
}
