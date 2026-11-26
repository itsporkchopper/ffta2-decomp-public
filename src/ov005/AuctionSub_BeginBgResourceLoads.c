#include "types.h"

typedef struct { u8 pad0[0x18]; s32 a; s32 b; u32 flag; } B24;
typedef struct { u8 pad0[0x1c]; s32 a; s32 pad; } B2;
typedef struct { u8 pad0[0x1c]; s32 a; s32 b; u32 flag : 1; } B28;
typedef struct {
    u8 pad0[0x48];
    B24 b0;
    B24 b1;
    B2 b2;
    B28 b3;
    B28 b4;
    B28 b5;
    B28 b6;
} S;

extern S *gAuctionSub;
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);

void AuctionSub_BeginBgResourceLoads(s32 x)
{
    B24 *p;
    B2 *r;
    B28 *q;

    p = &gAuctionSub->b0;
    MI_CpuFill8(p, 0, 0x24);
    p->a = -1;
    p->b = 5;
    p = &gAuctionSub->b1;
    MI_CpuFill8(p, 0, 0x24);
    p->a = -1;
    p->b = 5;
    gAuctionSub->b0.flag |= 1;
    gAuctionSub->b0.b = x;
    gAuctionSub->b1.flag |= 1;
    gAuctionSub->b1.b = x;
    r = &gAuctionSub->b2;
    MI_CpuFill8(r, 0, 0x24);
    r->a = -1;
    q = &gAuctionSub->b3;
    MI_CpuFill8(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    gAuctionSub->b3.flag = 1;
    gAuctionSub->b3.b = x;
    q = &gAuctionSub->b4;
    MI_CpuFill8(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    gAuctionSub->b4.flag = 1;
    gAuctionSub->b4.b = x;
    q = &gAuctionSub->b5;
    MI_CpuFill8(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    gAuctionSub->b5.flag = 1;
    gAuctionSub->b5.b = x;
    q = &gAuctionSub->b6;
    MI_CpuFill8(q, 0, 0x28);
    q->a = -1;
    q->b = 5;
    gAuctionSub->b6.flag = 1;
    gAuctionSub->b6.b = x;
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b0, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b1, 0x57, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b2, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b3, 0x54, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b4, 0x55, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b5, 0x56, 2);
    MenuGraphics_BeginResourceLoad(&gAuctionSub->b6, 0x53, 2);
}
