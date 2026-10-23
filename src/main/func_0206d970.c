#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern void func_020607ec(u8 *, u32);
void func_0206d970(u32 a)
{
    func_020607ec(func_020672ec() + 0x9db8, a);
}
