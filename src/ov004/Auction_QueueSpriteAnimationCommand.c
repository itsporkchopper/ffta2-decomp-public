#include "types.h"
typedef struct Node Node;
typedef struct { u8 pad0[8]; u32 inUse; u32 commandKind; u32 flags; u16 animationId; u16 direction; } Elem;
extern u8 *gAuctionSpriteSystem;
extern Elem *Auction_FindFreeSpriteCommand(u8 *a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern Node *List_Append(Node *l, void *k);
void Auction_QueueSpriteAnimationCommand(u8 *context, u32 animationId, u32 direction, u32 flagA, u32 flagB) {
    Elem *command = Auction_FindFreeSpriteCommand(gAuctionSpriteSystem);
    if (command == 0) return;
    MI_CpuFill8(command, 0, 0x18);
    command->inUse = command->inUse + 1;
    command->commandKind = 0;
    command->animationId = animationId;
    command->direction = direction;
    if (flagA != 0) command->flags |= 1;
    if (flagB != 0) command->flags |= 2;
    *(Node **)(context + 0x90) = List_Append(*(Node **)(context + 0x90), command);
}
