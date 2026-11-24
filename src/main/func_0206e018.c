#include "types.h"
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, u32);

extern u32 func_020b5424(u32, u32);
extern void func_0205d9f8(u8 *, u8 *, u8 *);
void func_0206e018(u32 a, u8 *b, u8 *c)
{
    u8 *r = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, a);
    if (r == 0) {
        *b = func_020b5424(a, 0x2e);
        *c = func_020b5424(a, 0x2f);
        return;
    }
    func_0205d9f8(r, b, c);
}
