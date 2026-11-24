#include "types.h"
typedef struct { u8 pad[0xa1]; u8 f : 4; u8 bit : 1; u8 rest : 3; } Cfg;
typedef struct { u32 a; u8 *p; } G;
extern G gAuction;
extern Cfg *func_020e89a0(void);
extern u8 *Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
void Auction_BeginAuxGraphicsLoad(u32 arg) {
    u8 *t;
    if (func_020e89a0()->bit != 0) return;
    gAuction.p = Mem_AllocFromHeap(arg, 0x6c, 3, 1);
    MI_CpuFill8(gAuction.p, 0, 0x6c);
    t = gAuction.p;
    MI_CpuFill8(t, 0, 0x28);
    *(s32 *)(t + 0x1c) = -1;
    *(s32 *)(t + 0x20) = 5;
    MenuGraphics_BeginResourceLoad(gAuction.p, 0x52, 2);
    t = gAuction.p;
    MI_CpuFill8(t + 0x28, 0, 0x24);
    *(s32 *)(t + 0x40) = -1;
    *(s32 *)(t + 0x44) = 5;
    MenuGraphics_BeginResourceLoad(gAuction.p + 0x28, 0x51, 2);
}
