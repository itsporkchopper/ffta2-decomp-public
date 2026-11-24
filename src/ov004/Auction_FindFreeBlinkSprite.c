#include "types.h"

typedef struct { u32 a; u8 *auxGraphics; } G;
extern G gAuction;

typedef struct { s8 active; u8 pad[7]; } E;

E *Auction_FindFreeBlinkSprite(void)
{
    u8 *auxGraphics = gAuction.auxGraphics;
    int i = 0;
    goto cond;
body:
    if (((E *)(auxGraphics + 0x4c))[i].active == 0) return &((E *)(auxGraphics + 0x4c))[i];
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
