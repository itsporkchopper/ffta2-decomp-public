#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; } P;
typedef struct { P *f0; u8 pad4[0x18]; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; void (*f38)(u32); u32 f3c; u32 f40; u32 o44[0x30]; u32 f104; u32 f108; u32 f10c; u32 f110; u32 f114; u8 pad118[8]; u8 f120[1]; } G;
extern void OSi_ReferSymbol(u32);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(u32 *);
extern void OS_WakeupThreadDirect(u32 *);
extern u32 CARD_GetBackupSectorSize(void);
extern void DC_InvalidateRange(u8 *, u32);
extern void MI_CpuCopy8(u32, u32, u32);
extern void DC_FlushRange(u8 *, u32);
extern void DC_WaitWriteBufferEmpty(void);
extern s32 CARDi_Request(G *, u32, u32);
void CARDi_RequestStreamCommandCore(G *g) {
    // DECL_BEGIN
    u32 mode;
    u32 s;
    u32 limit;
    u32 carg;
    u32 arg;
    s32 n;
    u8 *buf;
    void (*cb)(u32);
    u32 cmd;
    // DECL_END
    cmd = g->f2c;
    mode = g->f34;
    arg = g->f30;
    limit = 0x100;
    OSi_ReferSymbol(0x02000bc4);
    if (cmd == 0xb) {
        limit = CARD_GetBackupSectorSize();
    }
    buf = g->f120;
    for (;;) {
        n = g->f24;
        if (limit < n) n = limit;
        g->f0->f14 = n;
        if (g->f114 & 0x40) {
            ((volatile G *)g)->f114 &= ~0x40;
            g->f0->f0 = 7;
            break;
        }
        switch (mode) {
        case 0:
            DC_InvalidateRange(buf, n);
            g->f0->fc = g->f1c;
            g->f0->f10 = (u32)buf;
            break;
        case 1:
        case 2:
            MI_CpuCopy8(g->f1c, (u32)buf, n);
            DC_FlushRange(buf, n);
            DC_WaitWriteBufferEmpty();
            g->f0->fc = (u32)buf;
            g->f0->f10 = g->f20;
            break;
        case 3:
            g->f0->fc = g->f1c;
            g->f0->f10 = g->f20;
            break;
        }
        if (CARDi_Request(g, cmd, arg) == 0) break;
        if (mode == 2) {
            if (CARDi_Request(g, 9, 1) != 0) {
            } else {
                break;
            }
        } else if (mode == 0) {
            MI_CpuCopy8((u32)buf, g->f20, n);
        }
        g->f1c += n;
        g->f20 += n;
        g->f24 -= n;
        if (g->f24 == 0) break;
    }
    cb = g->f38;
    carg = g->f3c;
    s = OS_DisableInterrupts();
    g->f114 &= ~0x4c;
    OS_WakeupThread(&g->f10c);
    if (g->f114 & 0x10) {
        OS_WakeupThreadDirect(g->o44);
    }
    OS_RestoreInterrupts(s);
    if (cb != 0) {
        cb(carg);
    }
}
