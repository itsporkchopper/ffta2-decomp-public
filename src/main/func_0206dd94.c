#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_02043384(u8 *, u32, u32, u32);
void func_0206dd94(u32 a, u32 b, u32 c)
{
    func_020672ec()[0xc936] = 1;
    func_02043384(func_020672ec() + 0xc594, a, b, c);
}
