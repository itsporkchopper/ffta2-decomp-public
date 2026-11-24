#include "types.h"

extern struct { u8 pad[0x30]; u32 cb; } gOsThreadState;

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

u32 OS_SetSwitchThreadCallback(u32 cb)
{
    u32 s = OS_DisableInterrupts();
    u32 old = gOsThreadState.cb;

    gOsThreadState.cb = cb;
    OS_RestoreInterrupts(s);
    return old;
}
