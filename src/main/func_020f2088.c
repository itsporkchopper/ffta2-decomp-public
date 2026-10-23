#include "types.h"
extern u8 *func_020bd270(void);
extern void func_0208a6a4(void *p, u32 n, u32 v);
void func_020f2088(u32 n, u32 v)
{
    u8 *b = func_020bd270();
    if (n > 0x19b) n = 0x19b;
    func_0208a6a4(b + 0x1a8 + 0x2400, n, v);
}
