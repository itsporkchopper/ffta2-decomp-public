#include "types.h"
extern u8 *func_020d0be4(void);
extern void func_0208a674(u8 *, u32);
void func_020d0bf8(u32 a)
{
    if (a > 0x7ff) a = 0x7ff;
    func_0208a674(func_020d0be4(), a);
}
