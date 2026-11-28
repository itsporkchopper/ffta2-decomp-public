#include "types.h"
extern u8 *Battle_GetContext(void);
void Battle_SetCurrentUnit(u32 unitAddress)
{
    *(u32 *)(Battle_GetContext() + 0xc918) = unitAddress;
    *(u32 *)(Battle_GetContext() + 0xc930) |= 0x60;
}
