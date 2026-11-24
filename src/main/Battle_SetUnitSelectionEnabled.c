#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_020adc48(u32);
void Battle_SetUnitSelectionEnabled(u32 a)
{
    *(u32 *)(Battle_GetContext() + 0xc930) &= ~1;
    if (a != 0) {
        *(u32 *)(Battle_GetContext() + 0xc930) |= 1;
    }
    func_020adc48((*(u32 *)(Battle_GetContext() + 0xc930) & 1) != 0);
}
