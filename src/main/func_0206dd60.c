#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 func_02065d54(u8 *, u32);
u32 func_0206dd60(u32 a)
{
    return func_02065d54(Battle_GetContext() + 0x9db8, a);
}
