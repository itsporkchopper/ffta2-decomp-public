#include "types.h"
extern void func_020a24f8(s32);
extern void func_020a2738(s32);
extern void Mem_Free(void *);
void func_0203c288(s32 *p)
{
    if (p == 0) return;
    if (p[1] != -1) func_020a24f8(p[1]);
    if (p[2] != -1) func_020a2738(p[2]);
    Mem_Free(p);
}
