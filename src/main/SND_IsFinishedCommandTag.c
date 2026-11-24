#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; } gSndCommandState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u32 SND_IsFinishedCommandTag(u32 n) {
    u32 s;
    u32 t;
    s = OS_DisableInterrupts();
    t = gSndCommandState.f4;
    if (n > t) {
        if ((n - t) < 0x80000000) n = 0; else n = 1;
    } else {
        n = (t - n) < 0x80000000;
    }
    OS_RestoreInterrupts(s);
    return n;
}
