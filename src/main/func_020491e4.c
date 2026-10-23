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
        for (p = s->head; p != 0; p = p->next) {
            if (p->f1c != 0) { ok = 0; break; }
        }
        if (ok != 0) break;
        b->f(1);
    }
    s->fl = 1;
}
