#include "types.h"

typedef struct O { u8 pad0[0x68d]; u8 b68d; u8 pad68e[0x81c - 0x68e]; s32 *p81c; } O;
extern void Obj_ClearCurrent(O *o);
extern void Obj_DestroyListTextObjects(O *o);
extern void Heap_FreeById(s32 a, s32 *p);
extern void Mem_FreeThunk(void *p);

#pragma opt_strength_reduction off
void Obj_ReleaseListResources(O *o)
{
    s32 i;
    Obj_ClearCurrent(o);
    Obj_DestroyListTextObjects(o);
    if (o->p81c == 0) return;
    i = 0;
    goto cond;
body:
    if (o->p81c[i] != -1) {
        Heap_FreeById(1, &o->p81c[i]);
    }
    i++;
cond:
    if (i < (o->b68d + 2) * 2) goto body;
    Mem_FreeThunk(o->p81c);
    o->p81c = 0;
}
