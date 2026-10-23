#include "types.h"
extern u8 *data_02131b7c;
extern void func_020b26d8(u8 *);
void func_020f86dc(void)
{
    if (data_02131b7c == 0) return;
    func_020b26d8(data_02131b7c);
}
