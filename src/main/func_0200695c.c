#include "types.h"

typedef struct { u32 w0; u16 id; } S;
extern u32 func_02008b58(void);
extern u32 OS_DisableInterrupts(void);
extern void func_02008b6c(u32);
extern void OS_RestoreInterrupts(u32);

s32 func_0200695c(u32 a, S *s, void (*cb)(void), u32 mode)
{
    u32 old;
    if (a != s->id) {
        return -2;
    }
    if (mode != 0) {
        old = func_02008b58();
    } else {
        old = OS_DisableInterrupts();
    }
    s->id = 0;
    if (cb != 0) {
        cb();
    }
    s->w0 = 0;
    if (mode != 0) {
        func_02008b6c(old);
    } else {
        OS_RestoreInterrupts(old);
    }
    return 0;
}
