#include "types.h"

typedef struct { u32 x0; u32 x1; u32 x2; u32 x3; u32 y0; u32 y1; u32 y2; u32 y3; u16 color0; u16 color1; u16 color2; u16 color3; } ColoredQuad;
typedef struct { u32 pad[3]; void (*yieldCallback)(int); } AuctionTaskYieldView;
extern void Auction_DrawColoredQuad(ColoredQuad *, int);

void Auction_DrawColoredQuadTask(AuctionTaskYieldView *task)
{
    ColoredQuad quad;
    quad.x0 = 0;
    quad.x1 = 0;
    quad.x2 = 0x100;
    quad.x3 = 0x100;
    quad.y0 = 0;
    quad.y3 = 0;
    quad.y1 = 0xc0;
    quad.y2 = 0xc0;
    quad.color0 = 0x7e10;
    quad.color1 = 0x4000;
    quad.color2 = 0x4000;
    quad.color3 = 0x7e10;
    for (;;) {
        Auction_DrawColoredQuad(&quad, 0x12c);
        task->yieldCallback(1);
    }
}
