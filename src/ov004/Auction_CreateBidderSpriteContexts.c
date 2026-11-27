#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } O;
typedef struct { u16 currentAnimationId; u16 requestedAnimationId; u32 c; u32 contextHandle; } E;

extern void Auction_ResetBidderSpriteStates(void);
extern int Auction_GetBidderListCount(void);
extern int UnitData_GetProperty(int, int, int);
extern u32 Auction_CreateSpriteContext(u32, u32);
extern void Auction_SetSpriteProjectedPosition(u32, int, int, int);
extern void Auction_QueueSpriteAnimationCommand(u32, int, int, int, int);
extern int Auction_IsSpriteCommandQueueEmpty(u32);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
void Auction_CreateBidderSpriteContexts(O *task, int i)
{
    int rb;
    int ra;
    int y;
    E *spriteStates = (E *)(gAuction.p + 0xa10);
    E *spriteState;

    Auction_ResetBidderSpriteStates();
    y = 0x90 - ((Auction_GetBidderListCount() - 1) * 0x30) / 2;
    i = 1;
    goto c1;
b1:
    spriteState = &spriteStates[i];
    spriteState->requestedAnimationId = spriteStates[i].currentAnimationId = 1;
    {
        int bidderId = *(s8 *)(gAuction.p + i * 0x118 + 0x127);
        if (bidderId == 0x20) {
            ra = UnitData_GetProperty(1, 0, 0x57);
            rb = UnitData_GetProperty(1, 0, 0x53);
        } else {
            rb = *(u8 *)(*(u8 **)(gAuction.p + 0x958) + bidderId * 0x30 + 0x2d);
            ra = UnitData_GetProperty(0, rb, 0x58);
            rb = UnitData_GetProperty(0, rb, 0x55);
        }
    }
    rb = Auction_CreateSpriteContext((u16)rb, (u16)ra);
    spriteStates[(u32)i].contextHandle = rb;
    Auction_SetSpriteProjectedPosition(rb, (s16)y, 0x94, -100);
    Auction_QueueSpriteAnimationCommand(rb, spriteState->currentAnimationId, 2, 0, 1);
    y = (s32)((u32)y + 0x30u);
    i++;
c1:
    if (i < Auction_GetBidderListCount()) goto b1;
    for (;;) {
        y = 1;
        i = 1;
        goto c2;
b2:
        if (Auction_IsSpriteCommandQueueEmpty(spriteStates[i].contextHandle) == 1) y++;
        i++;
c2:
        if (i < Auction_GetBidderListCount()) goto b2;
        if (y == Auction_GetBidderListCount()) return;
        task->yieldCallback(1);
    }
}
