#include "types.h"

extern void func_02039ce4(void *);
extern void func_0203a24c(void *);
extern void Mem_FreeAny(void *);

void EfxSequence_ClearCommands(void **o)
{
    s32 i;
    void *q;
    s32 z;
    func_02039ce4(o);
    i = 0;
    z = i;
    goto cond;
body:
    q = o[i];
    if (q != 0) {
        func_0203a24c(q);
        Mem_FreeAny(q);
        o[i] = (void *)z;
    }
    i++;
cond:
    if (i < 0x18) goto body;
}
