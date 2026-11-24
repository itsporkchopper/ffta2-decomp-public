#include "types.h"

typedef struct {
    u32 contextCpsr;
    u32 contextR0;
    u8 pad8[0x5c];
    u32 state;
} T;

extern struct { u8 pad[0x1c]; u32 destructorStack; } gOsThreadState;

extern void OS_InitContext(T *, void *, u32);
extern void OS_LoadContext(T *);
extern void OSi_ExitThread(u32);

void OSi_ExitThread_ArgSpecified(T *thread, u32 arg)
{
    if (gOsThreadState.destructorStack != 0) {
        OS_InitContext(thread, OSi_ExitThread, gOsThreadState.destructorStack);
        thread->contextR0 = arg;
        thread->contextCpsr |= 0x80;
        thread->state = 1;
        OS_LoadContext(thread);
    } else {
        OSi_ExitThread(arg);
    }
}
