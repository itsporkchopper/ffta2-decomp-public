#include "types.h"

typedef struct { u8 pad[0x2c]; void *p[16]; } O;
extern void func_0203a0d0(void *);
extern void Mem_FreeAny(void *);

void func_020394d0(O *o, s32 i)
{
    if (i >= 0x10) return;
    if (o->p[i] == 0) return;
    func_0203a0d0(o->p[i]);
    Mem_FreeAny(o->p[i]);
    o->p[i] = 0;
}
