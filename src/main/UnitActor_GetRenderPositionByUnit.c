#include "types.h"
typedef struct { u16 a, b; } Pt;
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);
u32 UnitActor_GetRenderPositionByUnit(u32 a, u16 *o)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    *(Pt *)o = *(Pt *)(r + 0x3c);
    o[2] = *(u16 *)(r + 0x40);
    return 1;
}
