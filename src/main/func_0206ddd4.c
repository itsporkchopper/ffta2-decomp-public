#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_02043518(u8 *, u32, u32, u32);
void func_0206ddd4(u32 a, u32 b, u32 c)
{
    func_020672ec()[0xc936] = 2;
    func_02043518(func_020672ec() + 0xc594, a, b, c);
}
