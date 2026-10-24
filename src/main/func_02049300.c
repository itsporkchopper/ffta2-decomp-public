#include "types.h"
#pragma opt_lifetimes off
#pragma opt_common_subs off
typedef struct N { struct N *next; struct N *prev; u32 f8; u32 fc; u32 f10; u32 f14; } N;
typedef struct { u32 start; u32 end; u32 f8; N *head; } S;
extern N *func_0204926c(S *s);
s32 func_02049300(S *s, u32 size)
{
    N *n;
    N *last;
    N *p;
    u32 sz;
    u32 gap;
    u32 nt;
    u32 t;
    n = func_0204926c(s);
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
        if (p->prev == 0) { t = s->end; gap = t - (p->f10 + ((volatile N *)p)->f14); } else { t = p->prev->f10; gap = t - (p->f10 + ((volatile N *)p)->f14); }
        nt = t - size;
        if ((s32)gap >= (s32)size) {
            n->f10 = nt;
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
