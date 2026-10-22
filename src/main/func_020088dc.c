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
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern u64 func_02008634(void);
extern void func_020087b0(A *, u64);
extern void func_02008e98(void);
void func_020088dc(A *a, u64 t, void (*fn)(u32), u32 arg) {
    u32 irq;
    if (a == 0 || a->fn != 0) {
        func_02008e98();
    }
    irq = func_02008b2c();
    a->per_lo = 0;
    a->per_hi = 0;
    a->fn = fn;
    a->arg = arg;
    func_020087b0(a, t + func_02008634());
    func_02008b40(irq);
}
