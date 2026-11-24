#include "types.h"

typedef struct { s32 def; } A;

extern A *gOsHeapInfoByArena[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

s32 OS_SetCurrentHeap(u32 idx, s32 v)
{
    u32 s;
    A *a;
    s32 old;

    s = OS_DisableInterrupts();
    a = gOsHeapInfoByArena[idx];
    old = a->def;
    a->def = v;
    OS_RestoreInterrupts(s);
    return old;
}
