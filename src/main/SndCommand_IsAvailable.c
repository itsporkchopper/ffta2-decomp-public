#include "types.h"
extern s32 func_02007740(void);
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
BOOL SndCommand_IsAvailable(void) {
    u32 s;
    u32 v;
    if (func_02007740() == 0) return 1;
    s = OS_DisableInterrupts();
    *(vu32 *)0x4fff200 = 0x10;
    v = *(vu32 *)0x4fff200;
    OS_RestoreInterrupts(s);
    if (v != 0) return 1;
    return 0;
}
