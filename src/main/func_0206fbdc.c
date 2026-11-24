#include "types.h"
extern u8 *Battle_GetContext(void);
void func_0206fbdc(u32 a, u32 b)
{
    if (Battle_GetContext() == 0) return;
    *(u32 *)(Battle_GetContext() + 0xc584) = a;
    *(u32 *)(Battle_GetContext() + 0xc588) = b;
}
