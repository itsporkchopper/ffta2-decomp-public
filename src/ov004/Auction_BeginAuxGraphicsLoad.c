#include "types.h"
typedef struct { u8 pad[0xa1]; u8 f : 4; u8 bit : 1; u8 rest : 3; } Cfg;
typedef struct { u32 a; u8 *auxGraphics; } G;
extern G gAuction;
extern Cfg *Auction_GetSavedState(void);
extern u8 *Mem_AllocFromHeap(u32 a, u32 b, u32 c, u32 d);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
void Auction_BeginAuxGraphicsLoad(u32 heapId) {
    u8 *resourceRequest;
    if (Auction_GetSavedState()->bit != 0) return;
    gAuction.auxGraphics = Mem_AllocFromHeap(heapId, 0x6c, 3, 1);
    MI_CpuFill8(gAuction.auxGraphics, 0, 0x6c);
    resourceRequest = gAuction.auxGraphics;
    MI_CpuFill8(resourceRequest, 0, 0x28);
    *(s32 *)(resourceRequest + 0x1c) = -1;
    *(s32 *)(resourceRequest + 0x20) = 5;
    MenuGraphics_BeginResourceLoad(gAuction.auxGraphics, 0x52, 2);
    resourceRequest = gAuction.auxGraphics;
    MI_CpuFill8(resourceRequest + 0x28, 0, 0x24);
    *(s32 *)(resourceRequest + 0x40) = -1;
    *(s32 *)(resourceRequest + 0x44) = 5;
    MenuGraphics_BeginResourceLoad(gAuction.auxGraphics + 0x28, 0x51, 2);
}
