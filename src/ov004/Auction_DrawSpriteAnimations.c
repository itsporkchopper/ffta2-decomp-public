#include "types.h"
typedef struct Node Node;
struct Node { Node *next; };
extern void SpriteAnim_Draw(Node *n, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
void Auction_DrawSpriteAnimations(u8 *a) {
    Node *n = *(Node **)(a + 0x5fa4);
    goto cond;
body:
    SpriteAnim_Draw(n, 0, 0, *(u32 *)(a + 0x5fb4), 0, 0, 1);
    n = n->next;
cond:
    if (n != 0) goto body;
}
