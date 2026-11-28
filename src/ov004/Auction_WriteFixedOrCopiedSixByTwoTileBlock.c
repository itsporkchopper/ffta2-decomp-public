#include "types.h"
typedef struct { u8 pad[0x5a2]; u16 a; } M;
extern u8 *gAuction;
#pragma opt_strength_reduction off
void Auction_WriteFixedOrCopiedSixByTwoTileBlock(s32 flag) {
    u8 *g = gAuction;
    u16 *m;
    m = *(u16 **)(g + 0x60);
    if (flag != 0) { flag = 0; goto c2; }
    flag = 0;
    goto c1;
b1:
    ((M *)(m + flag))->a = (flag + 0xb9) | 0x2000;
    ((M *)(m + (flag + 0x20)))->a = (flag + 0xd9) | 0x2000;
    flag++;
c1:
    if (flag < 6) goto b1;
    return;
b2:
    ((M *)(m + flag))->a = ((M *)(m + (flag - 10)))->a;
    ((M *)(m + (flag + 0x20)))->a = ((M *)(m + (flag + 0x16)))->a;
    flag++;
c2:
    if (flag < 6) goto b2;
}
