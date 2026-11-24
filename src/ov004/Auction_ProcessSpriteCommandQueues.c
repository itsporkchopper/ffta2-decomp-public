#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern void Auction_ProcessSpriteCommandQueue(u8 *a, Node *b);
void Auction_ProcessSpriteCommandQueues(u8 *spriteSystem) {
    Node *context = *(Node **)(spriteSystem + 0xa000 + 0x4d8);
    goto cond;
body:
    Auction_ProcessSpriteCommandQueue(spriteSystem, context);
    context = context->next;
cond:
    if (context != 0) goto body;
}
