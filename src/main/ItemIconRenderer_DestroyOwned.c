#include "types.h"
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x108]; N *f108; } O;
extern void Mem_Free(void *p);
extern void ItemIconRenderer_Destroy(void *p);
void ItemIconRenderer_DestroyOwned(O *o)
{
    N *p = o->f108;
    N *n;
    goto c;
b:
    n = p->next;
    Mem_Free(p);
    p = n;
c:
    if (p != 0) goto b;
    ItemIconRenderer_Destroy(o);
    Mem_Free(o);
}
