#include "types.h"
typedef struct { u32 f0; u32 f4; } S;
extern u32 OS_DisableInterrupts(void);
extern u32 func_02006b30(void *);
extern u32 func_02006a78(u32);
extern void OS_RestoreInterrupts(u32);
extern void WaitByLoop(u32);
void func_02010a8c(u32 a, S *s) {
    for (;;) {
        s->f4 = OS_DisableInterrupts();
        s->f0 = func_02006b30((void *)0x27fffe8) & 0x40;
        if (s->f0 != 0) return;
        if (func_02006a78(a) == 0) return;
        OS_RestoreInterrupts(s->f4);
        WaitByLoop(1);
    }
}
