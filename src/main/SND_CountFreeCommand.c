#include "types.h"
typedef struct N { struct N *next; } N;
extern struct { N *f0; u32 f4; N *f8; } gSndCommandState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
u32 SND_CountFreeCommand(void) {
    u32 n;
    u32 s;
    N *p;
    s = OS_DisableInterrupts();
    n = 0;
    p = gSndCommandState.f0;
    while (p != 0) {
        p = p->next;
        n++;
    }
    OS_RestoreInterrupts(s);
    return n;
}
