#include "types.h"
typedef struct { u32 f0; u32 f4; } S;
extern void OS_UnlockCartridgeAlias(u32);
extern void OS_RestoreInterrupts(u32);
void func_02010ae8(u32 a, S *s) {
    if (s->f0 == 0) {
        OS_UnlockCartridgeAlias(a);
    }
    OS_RestoreInterrupts(s->f4);
}
