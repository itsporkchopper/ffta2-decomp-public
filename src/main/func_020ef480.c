#include "types.h"
extern u8 *func_02083348(void);
extern void func_020f52e8(void);
void func_020ef480(void)
{
    u8 *p = func_02083348();
    p[0x40]++;
    if (p[0x40] == 0xf1) func_02083348()[0x40] = 1;
    func_020f52e8();
}
