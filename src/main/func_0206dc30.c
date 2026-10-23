#include "types.h"
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *, u32);

void func_0206dc30(void)
{
    *(u16 *)(func_020672ec() + 0xc5e2) = 0;
}
