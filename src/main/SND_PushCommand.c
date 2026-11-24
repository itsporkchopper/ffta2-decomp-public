#include "types.h"
typedef struct N { struct N *next; u32 f[5]; } N;
typedef struct { N *f0; u32 f4; N *f8; N *fc; N *f10; u32 f14; u32 f18; u32 f1c; u32 f20; } G;
extern G gSndCommandState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
void SND_PushCommand(N *n) {
    u32 s = OS_DisableInterrupts();
    N *t = gSndCommandState.fc;
    if (t == 0) { gSndCommandState.f8 = n; gSndCommandState.fc = n; } else { t->next = n; gSndCommandState.fc = n; }
    n->next = 0;
    OS_RestoreInterrupts(s);
}
