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
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020086d4(A *);
void func_02008948(A *a) {
    u32 irq;
    A *n;
    irq = func_02008b2c();
    if (a->fn == 0) {
        func_02008b40(irq);
        return;
    }
    n = a->next;
    if (n != 0) {
        n->prev = a->prev;
    } else {
        data_0211ed0c.tail = a->prev;
    }
    if (a->prev != 0) {
        a->prev->next = n;
    } else {
        data_0211ed0c.head = n;
        if (n != 0) {
            func_020086d4(n);
        }
    }
    a->fn = 0;
    a->per_lo = 0;
    a->per_hi = 0;
    func_02008b40(irq);
}
