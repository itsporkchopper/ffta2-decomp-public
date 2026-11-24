#include "types.h"

typedef struct { u32 w0; u16 id; } S;
extern u32 OS_DisableInterrupts_IrqAndFiq(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts_IrqAndFiq(u32);
extern void OS_RestoreInterrupts(u32);

s32 OSi_DoUnlockByWord(u32 a, S *s, void (*cb)(void), u32 mode)
{
    u32 old;
    if (a != s->id) {
        return -2;
    }
    if (mode != 0) {
        old = OS_DisableInterrupts_IrqAndFiq();
    } else {
        old = OS_DisableInterrupts();
    }
    s->id = 0;
    if (cb != 0) {
        cb();
    }
    s->w0 = 0;
    if (mode != 0) {
        OS_RestoreInterrupts_IrqAndFiq(old);
    } else {
        OS_RestoreInterrupts(old);
    }
    return 0;
}
