#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern u8 *gAuctionSpriteSystem;
extern void Auction_ReleaseSpriteContext(Node *n);
extern void SpriteAnim_FreeManager(u8 *a);
extern void SpriteResource_FreeCache(u8 *a);
extern void Task_Kill(u32 a);
extern void Mem_Free(u8 *a);
void Auction_DestroySpriteSystem(void) {
    Node *context;
    Node *nextContext;
    if (gAuctionSpriteSystem == 0) return;
    context = *(Node **)(gAuctionSpriteSystem + 0xa000 + 0x4d8);
    goto cond;
body:
    nextContext = context->next;
    Auction_ReleaseSpriteContext(context);
    context = nextContext;
cond:
    if (context != 0) goto body;
    SpriteAnim_FreeManager(gAuctionSpriteSystem + 0x1ec + 0x3c00);
    SpriteResource_FreeCache(gAuctionSpriteSystem);
    Task_Kill(*(u32 *)(gAuctionSpriteSystem + 0xa000 + 0x4dc));
    Task_Kill(*(u32 *)(gAuctionSpriteSystem + 0xa000 + 0x4e0));
    Mem_Free(gAuctionSpriteSystem);
    gAuctionSpriteSystem = 0;
}
