#include "types.h"
typedef struct N N;
struct N { N *prev; N *next; u32 pad8; u32 flags; u32 f10; u32 f14; u8 f18[1]; };
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
void func_0200ae3c(N *n, u32 v) {
    u32 irq = func_02008b2c();
    N *a = n->prev;
    N *b = n->next;
    if (a != 0) a->next = b;
    if (b != 0) b->prev = a;
    n->prev = 0;
    n->next = 0;
    n->flags &= ~0x4f;
    n->f14 = v;
    func_02007324(n->f18);
    func_02008b40(irq);
}
