#include "types.h"
extern u8 *func_020d0be4(void);
extern void func_0208a6a4(u8 *, u32, u32);
void func_020d0c20(u32 a, u32 b)
{
    if (a > 0x7ff) a = 0x7ff;
    func_0208a6a4(func_020d0be4(), a, b);
}
