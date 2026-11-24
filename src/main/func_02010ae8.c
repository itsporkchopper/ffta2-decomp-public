#include "types.h"
typedef struct { u32 f0; u32 f4; } S;
extern void func_02006a6c(u32);
extern void OS_RestoreInterrupts(u32);
void func_02010ae8(u32 a, S *s) {
    if (s->f0 == 0) {
        func_02006a6c(a);
    }
    OS_RestoreInterrupts(s->f4);
}
