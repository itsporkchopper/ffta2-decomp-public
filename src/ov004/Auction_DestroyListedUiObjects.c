#include "types.h"

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern void Obj_DestroyById(u8 *);

#pragma opt_strength_reduction off
void Auction_DestroyListedUiObjects(void)
{
    int i = 0;
    goto cond;
body:
    Obj_DestroyById(gAuction.p + 0x9ac + i * 4);
    i++;
cond:
    if (i < *(int *)(gAuction.p + 0x9ec)) goto body;
    *(int *)(gAuction.p + 0x9ec) = 0;
}
