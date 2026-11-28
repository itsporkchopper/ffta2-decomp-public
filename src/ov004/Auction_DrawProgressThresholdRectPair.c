#include "types.h"
#pragma opt_propagation off

typedef struct { u32 a; u32 b; u8 *p; } G;
extern G gAuction;
extern void UiTexture_DrawIndexedRect(u32, int, int, s16, s16, int, int, int);

void Auction_DrawProgressThresholdRectPair(int a, int b, u8 *c, int d, int e, int f, int g)
{
    int t, off; s16 y; int gg; u8 *q;
    if (a == 0 || b == 0) return;
    q = gAuction.p;
    t = a * e;
    y = d - 0x15;
    gg = g;
    off = *(int *)(q + 0x9a4) - 13 + t / 100;
    UiTexture_DrawIndexedRect(*(u32 *)(q + 0x30), 0, 0, off - 3, y, gg, 0, *(int *)(c + 0x44));
    UiTexture_DrawIndexedRect(*(u32 *)(gAuction.p + 0x30), b, 0, off + 1, d - 0xe, gg, 0, *(int *)(c + 0x44));
}