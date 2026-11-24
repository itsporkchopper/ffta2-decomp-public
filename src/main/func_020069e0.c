#include "types.h"

typedef struct { u32 w0; u16 id; } S;
extern u32 func_02008b58(void);
extern u32 OS_DisableInterrupts(void);
extern void func_02008b6c(u32);
extern void OS_RestoreInterrupts(u32);
extern s32 func_020097d0(u32, S *);

s32 func_020069e0(u32 a, S *s, void (*cb)(void), u32 mode)
{
    u32 old;
    s32 r;
    if (mode != 0) {
        old = func_02008b58();
    } else {
        old = OS_DisableInterrupts();
    }
    r = func_020097d0(a, s);
    if (r == 0) {
        if (cb != 0) {
            cb();
        }
        s->id = a;
    }
    if (mode != 0) {
        func_02008b6c(old);
    } else {
        OS_RestoreInterrupts(old);
    }
    return r;
}
