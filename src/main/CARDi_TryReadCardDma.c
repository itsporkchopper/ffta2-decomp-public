#include "types.h"
typedef struct { u8 pad0[4]; u32 f4; } S;
typedef struct { u8 pad0[0x1c]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0x118 - 0x2c]; u32 f118; u32 f11c; } G;
typedef struct { u8 pad0[0x60]; u32 f60; } C;
extern G gCardCommonAndThreadStack;
extern C *gCardRomHeaderAddress;
extern u32 OS_GetDTCMAddress(void);
extern u32 Interrupt_DispatchPendingHandler;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void IC_InvalidateRange(u32, u32);
extern void IC_InvalidateAll(void);
extern void DC_StoreRange(u32, u32);
extern void DC_InvalidateRange(u32, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern void DC_FlushAll(void);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_ResetRequestIrqMask(u32);
extern void OS_EnableIrqMask(u32);
extern void CARDi_OnReadCard(void);
extern void CARDi_SetCardDma(void);
static inline BOOL istcm(u32 buf, u32 len)
{
    u32 dtcm = OS_GetDTCMAddress();
    return ((buf + len > (u32)&Interrupt_DispatchPendingHandler) && (buf < 0x2000000)) ||
           ((dtcm < buf + len) && (dtcm + 0x4000 > buf));
}
BOOL CARDi_TryReadCardDma(S *a) {
    G *g = &gCardCommonAndThreadStack;

    u32 r1;
    u32 r5;
    u32 r6;
    u32 r7;
    u32 r8;
    u32 r9;
    u32 r10;

    r1 = r8 = r7 = r6 = 0;
    r9 = g->f20;
    r10 = r9 & 0x1f;
    r5 = g->f24;
    if (r10 == 0) {
        if (g->f28 <= 3) r1 = 1;
    }
    if (r1 != 0) {
        if (!istcm(r9, r5)) r8 = 1;
    }
    if (r8 != 0) {
        if (((g->f1c | r5) & 0x1ff) == 0) r7 = 1;
    }
    if (r7 != 0 && r5 != 0) r6 = 1;
    a->f4 = (gCardRomHeaderAddress->f60 & ~0x7000000) | 0xa1000000;
    if (r6 != 0) {
        u32 irq = OS_DisableInterrupts();
        if (r5 < g->f118) {
            IC_InvalidateRange(r9, r5);
        } else {
            IC_InvalidateAll();
        }
        if (r5 < g->f11c) {
            if (r10 != 0) {
                r9 -= r10;
                DC_StoreRange(r9, 0x20);
                DC_StoreRange(r9 + r5, 0x20);
                r5 += 0x20;
            }
            DC_InvalidateRange(r9, r5);
            DC_WaitWriteBufferEmpty();
        } else {
            DC_FlushAll();
        }
        OS_SetIrqFunction(0x80000, (void *)CARDi_OnReadCard);
        OS_ResetRequestIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(irq);
        CARDi_SetCardDma();
    }
    return r6;
}
