#include "types.h"
typedef struct N { struct N *next; } N;
extern struct { N *f0; u32 f4; N *f8; N *fc; N *f10; } data_0211ed80;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
N *func_0200a4a0(void) {
    u32 s = OS_DisableInterrupts();
    N *h = data_0211ed80.f0;
    N *nx;
    if (h == 0) {
        OS_RestoreInterrupts(s);
        return 0;
    }
    nx = h->next;
    data_0211ed80.f0 = nx;
    if (nx == 0) data_0211ed80.f10 = 0;
    OS_RestoreInterrupts(s);
    return h;
}
