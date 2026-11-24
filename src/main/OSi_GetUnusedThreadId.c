#include "types.h"

extern struct { u32 pad[8]; u32 n; } gOsThreadState;

u32 OSi_GetUnusedThreadId(void)
{
    return ++gOsThreadState.n;
}
