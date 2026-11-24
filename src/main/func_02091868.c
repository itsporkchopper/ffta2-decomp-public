#include "types.h"
typedef struct { u32 a0; u32 a1; u32 a2; void *f0c; } S;
extern S gEventScriptState;
extern void Mem_Free(void *p);
void func_02091868(void)
{
    if (gEventScriptState.f0c == 0) return;
    Mem_Free(gEventScriptState.f0c);
    gEventScriptState.f0c = 0;
}
