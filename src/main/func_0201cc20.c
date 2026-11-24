#include "types.h"

extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 a);
extern u32 func_0201c0d4(u32 a);
extern u32 func_0201c454(u32 a);
extern void func_0201c47c(u32 a, u32 b);

#pragma opt_lifetimes off
void func_0201cc20(u32 a, u32 b, u32 c)
{
    u32 r4;
    u32 r5;
    if (b == 0) {
        return;
    }
    r5 = OS_DisableInterrupts();
    r4 = func_0201c0d4(b);
    if (a == func_0201c454(c)) {
        func_0201c47c(c, 0);
    }
    func_0201c0d4(r4);
    OS_RestoreInterrupts(r5);
}
