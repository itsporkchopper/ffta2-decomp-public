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
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern u64 OS_GetTick(void);
extern void func_020087b0(A *, u64);
extern void OS_Terminate(void);
void func_020088dc(A *a, u64 t, void (*fn)(u32), u32 arg) {
    u32 irq;
    if (a == 0 || a->fn != 0) {
        OS_Terminate();
    }
    irq = OS_DisableInterrupts();
    a->per_lo = 0;
    a->per_hi = 0;
    a->fn = fn;
    a->arg = arg;
    func_020087b0(a, t + OS_GetTick());
    OS_RestoreInterrupts(irq);
}
