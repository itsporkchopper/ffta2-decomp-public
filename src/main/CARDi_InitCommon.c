#include "types.h"
typedef struct { u32 *f0; u8 pad4[4]; volatile s32 f8; volatile s32 fc; u32 f10; u32 f14; s32 f18; u8 pad1c[0x44 - 0x1c]; u32 o44[0x30]; u32 f104; u32 f108; u32 f10c; u32 f110; u32 f114; s32 f118; s32 f11c; } G;
extern G gCardCommonAndThreadStack;
extern u32 gCardIpcArgumentBuffer[];
extern u8 gCardRomBaseOffset[];
extern void MIi_CpuClearFast(u32, u32 *, u32);
extern void DC_FlushRange(u32 *, u32);
extern void MI_CpuCopy8(u32, u32, u32);
extern void OS_CreateThread(u32 *, void *, u32, u8 *, u32, u32);
extern void OS_WakeupThreadDirect(u32 *);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void CARDi_TaskThread(void);
extern void CARDi_OnFifoRecv(u32, u32, u32);
extern void CARD_Enable(u32);
static inline BOOL isNormal(void) {
    return *(vu16 *)0x027ffc40 == 2;
}
void CARDi_InitCommon(void) {
    G *g = (G *)(u32)&gCardCommonAndThreadStack;
    u32 p;
    g->f8 = -3;
    g->fc = 0;
    g->f18 = 0;
    g->f0 = gCardIpcArgumentBuffer;
    MIi_CpuClearFast(0, gCardIpcArgumentBuffer, 0x60);
    DC_FlushRange(gCardIpcArgumentBuffer, 0x60);
    g->f118 = -1;
    g->f11c = -1;
    if (!isNormal()) {
        p = 0x027ffe00;
        MI_CpuCopy8(p, p - 0x380, 0x160);
    }
    g->f108 = 4;
    g->f14 = 0;
    g->f10 = 0;
    g->f110 = 0;
    g->f10c = 0;
    OS_CreateThread(g->o44, CARDi_TaskThread, 0, gCardRomBaseOffset, 0x400, g->f108);
    OS_WakeupThreadDirect(g->o44);
    PXI_SetFifoRecvCallback(0xb, CARDi_OnFifoRecv);
    if (!isNormal()) {
        CARD_Enable(1);
    }
}
