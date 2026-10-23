#include "types.h"
typedef struct N { struct N *next; } N;
typedef struct { u8 p[0x108]; N *f108; } O;
extern void func_0201f188(void *p);
extern void func_02103bb8(void *p);
void func_020d7330(O *o)
{
    N *p = o->f108;
    N *n;
    goto c;
b:
    n = p->next;
    func_0201f188(p);
    p = n;
c:
    if (p != 0) goto b;
    func_02103bb8(o);
    func_0201f188(o);
}
