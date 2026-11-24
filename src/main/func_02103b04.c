#include "types.h"
typedef struct N { struct N *next; u8 pad[8]; u32 id; } N;
typedef struct { u8 pad[0x104]; void *tab; N *list; } S;
typedef struct { u8 pad[8]; S *s; } O;
extern void *List_FindByKey(void *t, u32 id);
extern void func_02103e10(N *n);
extern void func_021038b8(void *a, N *n);
#pragma opt_propagation off
void func_02103b04(O *o)
{
    N *n;
    S *s = o->s;
    void *e;
    n = s->list;
    goto cond;
body:
    e = List_FindByKey(s->tab, (u16)n->id);
    if (e != 0) {
        func_02103e10(n);
        func_021038b8(e, n);
    }
    n = n->next;
cond:
    if (n != 0) goto body;
}
