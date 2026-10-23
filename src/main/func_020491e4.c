#include "types.h"
typedef struct N { struct N *next; u8 p[0x18]; u32 f1c; } N;
typedef struct { N *head; u32 p; u16 n; u16 fl; } S;
typedef struct { u8 p[0xc]; void (*f)(u32); } B;
void func_020491e4(S *s, B *b)
{
    s->fl = 0;
    if (s->head == 0) return;
    for (;;) {
        N *p;
        u32 ok = 1;
        p = s->head;
        goto c;
    l:
        if (p->f1c != 0) { ok = 0; goto d; }
        p = p->next;
    c:
        if (p != 0) goto l;
    d:
        if (ok != 0) break;
        b->f(1);
    }
    s->fl = 1;
}
