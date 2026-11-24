#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u32 SND_GetCurrentCommandTag(void) {
    u32 r;
    u32 s;
    s = OS_DisableInterrupts();
    if (data_0211ed80.f8 == 0) {
        r = data_0211ed80.f4;
    } else {
        r = data_0211ed80.f20;
    }
    OS_RestoreInterrupts(s);
    return r;
}
