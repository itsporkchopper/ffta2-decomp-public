#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

void func_0206dc30(void)
{
    *(u16 *)(Battle_GetContext() + 0xc5e2) = 0;
}
