#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern void func_02043384(u8 *, u32, u32, u32);
void func_0206dd94(u32 a, u32 b, u32 c)
{
    Battle_GetContext()[0xc936] = 1;
    func_02043384(Battle_GetContext() + 0xc594, a, b, c);
}
