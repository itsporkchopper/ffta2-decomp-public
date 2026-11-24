#include "types.h"

extern void *Mem_AllocByCategory(s32, s32);
typedef struct { u8 pad[0x2c]; void *p[16]; } O;
extern void func_0203a08c(void);
extern void func_0203a0e0(void *, s32);

void *func_02039440(O *o, s32 i)
{
    if (i != 0) {
        if (o->p[i] != 0) return o->p[i];
        goto alloc;
    } else {
        i = 0;
        goto cond;
body:
        if (o->p[i] == 0) {
alloc:
            o->p[i] = Mem_AllocByCategory(0x54, 0);
            if (o->p[i] == 0) return 0;
            func_0203a08c();
            func_0203a0e0(o->p[i], i);
            return o->p[i];
        }
        i++;
cond:
        if (i < 0x10) goto body;
    }
    return 0;
}
