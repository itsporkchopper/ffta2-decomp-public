#include "types.h"

typedef struct { u8 pad[0x150]; u8 *f150; } I;
typedef struct N { struct N *next; u8 pad[0xc]; I *p10; } N;
typedef struct { u8 pad[0x78]; N *f78; } O;

extern u8 *List_FindByKey(u8 *, u8 *);

N *UnitActor_FindCacheEntryWithoutInstance(O *o)
{
    N *p = o->f78;
    for (;;) {
        if (List_FindByKey(p->p10->f150, (u8 *)o + 0x1c) == 0) return p;
        p = p->next;
    }
}
