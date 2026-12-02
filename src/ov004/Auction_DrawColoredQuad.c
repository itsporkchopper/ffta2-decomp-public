#include "types.h"

typedef struct { s32 xCoordinates[4]; s32 yCoordinates[4]; u16 colors[4]; } ColoredQuad;

void Auction_DrawColoredQuad(ColoredQuad *quad, int depthRaw)
{
    int i;
    *(vu32 *)0x040004a8 = 0x20000000;
    *(vu32 *)0x040004a4 = 0x1c1f00c0;
    *(vu32 *)0x04000440 = 1;
    *(vu32 *)0x04000444 = 0;
    *(vu32 *)0x04000470 = 0;
    *(vu32 *)0x04000470 = 0;
    *(vu32 *)0x04000470 = -depthRaw;
    *(vu32 *)0x04000500 = 1;
    i = 0;
    goto cond;
body:
    *(vu32 *)0x04000480 = quad->colors[i];
    *(vu32 *)0x0400048c = ((u16)(s16)quad->xCoordinates[i]) | ((u16)(s16)quad->yCoordinates[i] << 16);
    *(vu32 *)0x0400048c = 0;
    i++;
cond:
    if (i < 4) goto body;
    *(vu32 *)0x04000504 = 0;
    *(vu32 *)0x04000448 = 1;
}
