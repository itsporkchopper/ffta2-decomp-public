#include "types.h"
typedef struct { u8 pad[0x18]; s32 f18, f1c, f20; } A24;
typedef struct { u8 pad[0x1c]; s32 f1c, f20; u32 f24 : 1; } A28;
typedef struct { A24 a1, a2; A28 a3, a4; u8 pad[0x18]; s32 fb0; } G;
extern G *gAuction;
extern G *Mem_AllocFromHeap(u32, s32, u32, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);
void Auction_BeginMainGraphicsLoad(s32 arg)
{
    A24 *p;
    A28 *q;
    gAuction = Mem_AllocFromHeap(arg, 0xb4, 3, 1);
    MI_CpuFill8(gAuction, 0, 0xb4);
    gAuction->fb0 = -1;
    p = &gAuction->a1;
    MI_CpuFill8(p, 0, 0x24);
    p->f18 = -1;
    p->f1c = 5;
    p = &gAuction->a2;
    MI_CpuFill8(p, 0, 0x24);
    p->f1c = -1;
    q = &gAuction->a3;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gAuction->a3.f24 = 1;
    gAuction->a3.f20 = arg;
    q = &gAuction->a4;
    MI_CpuFill8(q, 0, 0x28);
    q->f1c = -1;
    q->f20 = 5;
    gAuction->a4.f24 = 1;
    gAuction->a4.f20 = arg;
    MenuGraphics_BeginResourceLoad(&gAuction->a1, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->a2, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->a3, 0x53, 2);
    MenuGraphics_BeginResourceLoad(&gAuction->a4, 0x53, 2);
}
