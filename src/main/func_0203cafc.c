#include "types.h"
typedef struct N { struct N *next; u8 pad[0x10]; u32 f14; void *f18; } N;
extern void func_0201ffe8(u32 h);
extern void Mem_Free(void *p);
extern void func_0203cac4(void *p);
void func_0203cafc(N *p)
{
    N *n;
    goto cond;
body:
    {
        n = p->next;
        if (p->f14 != 0) func_0201ffe8(p->f14);
        func_0203cac4(p->f18);
        Mem_Free(p);
        p = n;
    }
cond:
    if (p != 0) goto body;
}
