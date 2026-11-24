#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern void Auction_ProcessSpriteCommandQueue(u8 *a, Node *b);
void Auction_ProcessSpriteCommandQueues(u8 *a) {
    Node *n = *(Node **)(a + 0xa000 + 0x4d8);
    goto cond;
body:
    Auction_ProcessSpriteCommandQueue(a, n);
    n = n->next;
cond:
    if (n != 0) goto body;
}
