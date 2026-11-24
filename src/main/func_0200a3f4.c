#include "types.h"
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern void func_0200a5a8(u32);
void func_0200a3f4(u32 a, u32 b) {
    u32 s = OS_DisableInterrupts();
    func_0200a5a8(b);
    OS_RestoreInterrupts(s);
}
