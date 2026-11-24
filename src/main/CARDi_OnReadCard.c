#include "types.h"
typedef struct { u32 *p0; u8 pad4[0x18]; u32 f1c; u32 f20; u32 f24; u32 f28; u8 pad2c[0xc]; void (*f38)(u32); u32 f3c; u8 pad40[4]; u32 o44; u8 pad48[0x10c - 0x48]; u32 o10c; u8 pad110[4]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern void MI_StopDma(u32);
extern void OS_DisableIrqMask(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void OS_WakeupThreadDirect(void *);
extern void CARDi_SetCardDma(void);
void CARDi_OnReadCard(void) {
    void *p;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    u32 more;
    MI_StopDma(gCardCommonAndThreadStack.f28);
    p = &gCardCommonAndThreadStack;
    ((G *)p)->f1c += 0x200;
    ((G *)p)->f20 += 0x200;
    more = ((((G *)p)->f24 -= 0x200) != 0) ? 1 : 0;
    if (more == 0) {
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        p = &gCardCommonAndThreadStack;
        CARDi_ReadRomIDCore();
        CARDi_CheckPulledOutCore();
        *((G *)p)->p0 = 0;
        cb = ((G *)p)->f38;
        arg = ((G *)p)->f3c;
        irq = OS_DisableInterrupts();
        ((G *)p)->f114 &= ~0x4c;
        OS_WakeupThread(&((G *)p)->o10c);
        if (((G *)p)->f114 & 0x10) {
            OS_WakeupThreadDirect(&((G *)p)->o44);
        }
        OS_RestoreInterrupts(irq);
        if (cb != 0) {
            cb(arg);
        }
    } else {
        CARDi_SetCardDma();
    }
}
