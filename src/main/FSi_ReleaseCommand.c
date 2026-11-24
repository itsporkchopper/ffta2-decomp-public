#include "types.h"
typedef struct N N;
struct N { N *prev; N *next; u32 pad8; u32 flags; u32 f10; u32 f14; u8 f18[1]; };
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OS_WakeupThread(void *);
void FSi_ReleaseCommand(N *n, u32 v) {
    u32 irq = OS_DisableInterrupts();
    N *a = n->prev;
    N *b = n->next;
    if (a != 0) a->next = b;
    if (b != 0) b->prev = a;
    n->prev = 0;
    n->next = 0;
    n->flags &= ~0x4f;
    n->f14 = v;
    OS_WakeupThread(n->f18);
    OS_RestoreInterrupts(irq);
}
