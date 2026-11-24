#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020fada0(u8 *a);

void func_0206ef60(void)
{
    func_020fada0(Battle_GetContext() + 0x328 + 0xc400);
}
