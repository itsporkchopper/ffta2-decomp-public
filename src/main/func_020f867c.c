#include "types.h"
extern u8 *data_02131b7c;
extern void func_020f8434();
extern void func_020b1cfc(s32, s32, void *, s32);
void func_020f867c(void)
{
    if (data_02131b7c != 0) return;
    func_020b1cfc(0, 0xe4, func_020f8434, 0);
}
