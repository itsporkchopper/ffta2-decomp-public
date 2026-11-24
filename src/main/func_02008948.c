#include "types.h"
typedef struct A {
    void (*fn)(u32);
    u32 arg;
    u32 pad[1];
    u32 fire_lo, fire_hi;
    struct A *prev;
    struct A *next;
    u32 per_lo, per_hi;
    u32 st_lo, st_hi;
} A;
extern struct { u32 pad; A *head; A *tail; } data_0211ed0c;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void OSi_SetTimer(A *);
void func_02008948(A *a) {
    u32 irq;
    A *n;
    irq = OS_DisableInterrupts();
    if (a->fn == 0) {
        OS_RestoreInterrupts(irq);
        return;
    }
    n = a->next;
    if (n == 0) {
        data_0211ed0c.tail = a->prev;
    } else {
        n->prev = a->prev;
    }
    if (a->prev != 0) {
        a->prev->next = n;
    } else {
        data_0211ed0c.head = n;
        if (n != 0) {
            OSi_SetTimer(n);
        }
    }
    a->fn = 0;
    a->per_lo = 0;
    a->per_hi = 0;
    OS_RestoreInterrupts(irq);
}
