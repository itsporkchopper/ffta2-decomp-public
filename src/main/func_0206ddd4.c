#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void func_02043518(u8 *, u32, u32, u32);
void func_0206ddd4(u32 a, u32 b, u32 c)
{
    Battle_GetContext()[0xc936] = 2;
    func_02043518(Battle_GetContext() + 0xc594, a, b, c);
}
