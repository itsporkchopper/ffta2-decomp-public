#include "types.h"

extern u8 gAuction[];
extern void HitRects_Unregister(void *);

void Auction_UnregisterInputHitRects(void)
{
    HitRects_Unregister(*(u8 **)(gAuction + 8) + 0x1ac + 0x8c00);
}
