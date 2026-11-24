#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { N *head; } L;

extern void Pool_FreeEntry(void *p, N *n);
extern void DList_Remove(N *n, L *l);
extern void DList_Append(N *n, L *l);

#pragma opt_lifetimes off
void Heap_InsertFreeRegion(N *n, L *l, void *p)
{
    N *c;
    N *m;
    N *h;

    h = l->head;
    c = h;
    goto c1;
b1:
    if (n->a == c->a + c->sz) {
        goto f1;
    }
    c = c->next;
c1:
    if (c != 0) goto b1;
f1:
    if (c != 0) {
        c->sz = c->sz + n->sz;
        Pool_FreeEntry(p, n);
        m = l->head;
        goto c2;
b2:
        if (m->a == c->a + c->sz) {
            goto f2;
        }
        m = m->next;
c2:
        if (m != 0) goto b2;
f2:
        if (m == 0) return;
        m->a = c->a;
        m->sz = m->sz + c->sz;
        DList_Remove(c, l);
        Pool_FreeEntry(p, c);
        return;
    }
    c = h;
    goto c3;
b3:
    if (c->a == n->a + n->sz) {
        goto f3;
    }
    c = c->next;
c3:
    if (c != 0) goto b3;
f3:
    if (c != 0) {
        c->a = n->a;
        c->sz = c->sz + n->sz;
        Pool_FreeEntry(p, n);
        return;
    }
    DList_Append(n, l);
}
