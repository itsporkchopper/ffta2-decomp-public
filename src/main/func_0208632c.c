#include "types.h"

typedef struct N { u32 f0; struct N *next; u32 a; u32 sz; } N;
typedef struct L { N *head; } L;

extern void func_020861ac(void *p, N *n);
extern void func_020858ac(N *n, L *l);
extern void func_02085864(N *n, L *l);

#pragma opt_lifetimes off
void func_0208632c(N *n, L *l, void *p)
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
        func_020861ac(p, n);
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
        func_020858ac(c, l);
        func_020861ac(p, c);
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
        func_020861ac(p, n);
        return;
    }
    func_02085864(n, l);
}
