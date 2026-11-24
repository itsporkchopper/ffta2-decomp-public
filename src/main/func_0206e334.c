#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
extern void func_02063fd0(u8 *a, s32 b);

void func_0206e334(s32 a)
{
    u8 *h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h == 0) return;
    if (*(u16 *)(h + 0xd8) == 1) {
        func_02063fd0(h, 1);
    } else {
        func_02063fd0(h, 0);
    }
}
