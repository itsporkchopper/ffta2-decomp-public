#include "types.h"
extern u8 *Battle_GetContext(void);
void Battle_SetDrawViewRoll(u32 a)
{
    if (Battle_GetContext() == 0) return;
    *(u32 *)(Battle_GetContext() + 0xc58c) = a;
}
