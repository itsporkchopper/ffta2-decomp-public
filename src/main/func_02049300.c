#include "types.h"
typedef struct N { struct N *next; struct N *prev; u32 f8; u32 fc; u32 f10; u32 f14; } N;
typedef struct { u32 start; u32 end; u32 f8; N *head; } S;
extern N *func_0204926c(S *s);
s32 func_02049300(S *s, u32 size)
{
    N *n = func_0204926c(s);
    N *p;
    N *last;
    if (n == 0) return -1;
    last = s->head;
    if (last == 0) {
        if (s->end - s->start < size) return -1;
        s->head = n;
        n->f10 = s->end - size;
        n->f14 = size;
        return n->f10;
    }
    p = last;
    goto cond;
body:
    {
        u32 top = (u32)p->prev;
        u32 base = p->f10;
        u32 sz, gap;
        if (top == 0) { sz = p->f14; top = s->end; } else { sz = p->f14; top = ((N *)top)->f10; }
        gap = top - (base + sz);
        if ((s32)gap >= (s32)size) {
            n->f10 = top - size;
            n->f14 = size;
            n->next = p;
            n->prev = p->prev;
            p->prev = n;
            if (n->prev != 0) n->prev->next = n; else s->head = n;
            return n->f10;
        }
        last = p;
        p = p->next;
    }
cond:
    if (p != 0) goto body;
    if ((s32)(last->f10 - s->start) < (s32)size) return -1;
    n->f10 = last->f10 - size;
    n->f14 = size;
    last->next = n;
    n->prev = last;
    return n->f10;
}
