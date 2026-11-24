#include "types.h"

typedef struct { s32 def; } A;

extern A *data_0211ec28[];

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

s32 func_020080e8(u32 idx, s32 v)
{
    u32 s;
    A *a;
    s32 old;

    s = OS_DisableInterrupts();
    a = data_0211ec28[idx];
    old = a->def;
    a->def = v;
    OS_RestoreInterrupts(s);
    return old;
}
