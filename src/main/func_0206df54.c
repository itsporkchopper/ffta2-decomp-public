#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void func_0205d870(u8 *, u32);
void func_0206df54(u32 a, u32 b)
{
    func_0205d870(UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a), b);
}
