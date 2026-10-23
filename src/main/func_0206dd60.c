#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

extern u32 func_02065d54(u8 *, u32);
u32 func_0206dd60(u32 a)
{
    return func_02065d54(func_020672ec() + 0x9db8, a);
}
