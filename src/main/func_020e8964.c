#include "types.h"
extern void func_0208a55c(u32 a, u32 b, u32 c);
extern u32 func_0208a5bc(void);
#pragma opt_propagation off
void func_020e8964(void (**o)(u32), u32 b)
{
    u32 one;
    func_0208a55c(b, 0x10, 0);
    one = 1;
w:
    if (func_0208a5bc() == 0) {
        ((void (*)(u32))((u32 *)o)[3])(one);
        goto w;
    }
}
