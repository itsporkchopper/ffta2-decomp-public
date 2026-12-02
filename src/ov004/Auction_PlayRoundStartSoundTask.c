#include "types.h"

typedef struct {
    s32 p0, p4, p8;
    void (*yieldCallback)(s32);
} AuctionSoundTaskContextView;

extern void Auction_PlaySound(s32);

void Auction_PlayRoundStartSoundTask(AuctionSoundTaskContextView *taskContext)
{
    taskContext->yieldCallback(0x20);
    Auction_PlaySound(0x801a);
    taskContext->yieldCallback(0x18);
    Auction_PlaySound(0x801a);
    for (;;) {
        taskContext->yieldCallback(1);
    }
}
