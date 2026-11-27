#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } A;
typedef struct {
    u16 currentAnimationId;
    u16 requestedAnimationId;
    u8 c;
    u8 d;
    u16 pad;
    s32 contextHandle;
} E;

extern int Auction_GetBidderListCount(void);
extern void Auction_QueueSpriteAnimationCommand(s32, int, int, int, int);

#pragma opt_strength_reduction off
void Auction_ProcessBidderAnimationRequestsTask(A *task)
{
    int i;

    for (;;) {
        i = 0;
        goto cond;
body:
        {
            E *spriteState = (E *)(gAuction.p + 0xa10) + i;
            if (spriteState->contextHandle != 0 && spriteState->requestedAnimationId != spriteState->currentAnimationId) {
                spriteState->currentAnimationId = spriteState->requestedAnimationId;
                Auction_QueueSpriteAnimationCommand(spriteState->contextHandle, spriteState->currentAnimationId, 2, 0, 1);
            }
        }
        i++;
cond:
        if (i < Auction_GetBidderListCount()) goto body;
        task->yieldCallback(1);
    }
}
