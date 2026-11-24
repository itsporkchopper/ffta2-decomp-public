#include "types.h"
typedef struct { u32 f0; } Obj;
typedef struct { u8 pad0[0x104]; Obj *f104; u32 f108; u8 pad10c[8]; u32 f114; } G;
extern G gCardCommonAndThreadStack;
extern void OS_WakeupThreadDirect(Obj *);
void CARDi_OnFifoRecv(u32 a, u32 b, u32 c) {
    void *p;
    if (a != 0xb) return;
    if (c == 0) return;
    p = &gCardCommonAndThreadStack;
    ((G *)p)->f114 &= ~0x20;
    OS_WakeupThreadDirect(((G *)p)->f104);
}
