#include "types.h"

extern u8 *gAuction;
extern void func_02102670(void *, int);

void Auction_QueueMainTilemaps(void)
{
    func_02102670(gAuction + 0x48, 0);
    func_02102670(gAuction + 0x70, 2);
}
