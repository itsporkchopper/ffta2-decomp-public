#include "types.h"

typedef struct N { u8 pad[0x18]; struct N *next; } N;
typedef struct O { u8 pad[0xf8]; N *list; } O;

u32 func_0202f388(O *o, N *t)
{
    N *n;
    if (o == 0) return 0;
    n = o->list;
    goto c;
b:
    if (n == t) return 1;
    n = n->next;
c:
    if (n != 0) goto b;
    return 0;
}
