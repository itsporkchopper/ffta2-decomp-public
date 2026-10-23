#include "types.h"
extern u8 *func_020672ec(void);
extern void func_020fada0(u8 *a);

void func_0206ef60(void)
{
    func_020fada0(func_020672ec() + 0x328 + 0xc400);
}
