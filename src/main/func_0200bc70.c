#include "types.h"
typedef struct O O;
struct O { u8 pad0[8]; void *p; u32 flags; u32 f10; u8 pad14[4]; u8 q[1]; };
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02007324(void *);
extern s32 func_0200ae98(O *, u32);
extern O *func_0200ba5c(void *);
static inline BOOL fa(O *o) { switch (((volatile O *)o)->flags & 4) { default: return 1; case 0: return 0; } }
void func_0200bc70(O *o) {
    void *p = o->p;
    if (o == 0) return;
    do {
        u32 irq = func_02008b2c();
        o->flags |= 0x40;
        if (fa(o)) {
            func_02007324(o->q);
            func_02008b40(irq);
            return;
        }
        o->flags |= 8;
        func_02008b40(irq);
        if (func_0200ae98(o, o->f10) == 6) return;
        o = func_0200ba5c(p);
    } while (o != 0);
}
