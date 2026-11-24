#include "types.h"

typedef struct Ent {
    u16 *f0;
} Ent;

typedef struct Tab {
    u32 f0;
    Ent **list;
    u32 count;
} Tab;

Ent *UiElement_FindById(Tab *t, u32 id)
{
    u32 i = 0;
    goto cond;
body:
    {
        Ent *e = t->list[i];
        if (*e->f0 == id) {
            return e;
        }
    }
    i++;
cond:
    if (i < ((volatile Tab *)t)->count) goto body;
    return 0;
}
