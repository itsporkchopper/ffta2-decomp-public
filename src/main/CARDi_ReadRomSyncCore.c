#include "types.h"
typedef struct { void (*f0)(void *); } H;
typedef struct { u32 *p0; u8 pad4[0x34]; void (*f38)(u32); u32 f3c; u8 pad40[4]; u32 o44; u8 pad48[0x10c - 0x48]; u32 o10c; u8 pad110[4]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern H gCardRomState;
extern s32 CARDi_ReadFromCache(void *);
extern void CARDi_ReadRomIDCore(void);
extern void CARDi_CheckPulledOutCore(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
extern void OS_WakeupThreadDirect(void *);
void CARDi_ReadRomSyncCore(void) {
    void *p;
    void (*cb)(u32);
    u32 arg;
    u32 irq;
    p = &gCardRomState;
    if (CARDi_ReadFromCache(p) != 0) {
        ((H *)p)->f0(p);
    }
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
}
