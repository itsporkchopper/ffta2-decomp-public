#include "types.h"
extern void func_02006190(void);
extern void MI_CpuCopy8(u32 a, u32 b, u32 c);
extern void func_02006230(void);
void func_01ff94b0(u32 a, u32 b, u32 c)
{
    func_02006190();
    MI_CpuCopy8(a, b, c);
    func_02006230();
}
