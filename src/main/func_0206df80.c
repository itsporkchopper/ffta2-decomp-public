#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_0205d928(u8 *, u32);
void func_0206df80(u32 a, u32 b)
{
    func_0205d928(func_0205d828(func_020672ec() + 0x9db8, a), b);
}
