#include "types.h"

extern u8 *AuctionSub_FindInactiveSpriteEntry(void);

void AuctionSub_QueueSprite(s16 a, s16 b, s16 c, u8 d, s32 e)
{
    u8 *p = AuctionSub_FindInactiveSpriteEntry();
    *p = 1;
    *(s16 *)(p + 2) = b;
    *(s16 *)(p + 4) = c;
    *(s16 *)(p + 6) = a;
    *(p + 1) = d;
    *(s16 *)(p + 8) = e;
}
