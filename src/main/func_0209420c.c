#include "types.h"
extern u8 *Battle_GetContext(void);
extern u32 func_020b4e18(u32, u32);
extern u32 UnitActor_FindByUnit();
extern void func_0205cddc();
extern void func_020baa44();
static inline BOOL f8(u32 a) { return (func_020b4e18(a, 8) & 8) != 0; }
void func_0209420c(u32 a)
{
    u8 *p = Battle_GetContext() + 0x1b8;
    u32 r;
    if (f8(a)) {
        r = UnitActor_FindByUnit(p + 0x9c00, a);
        if (r != 0) func_0205cddc(p + 0x9c00, r);
    }
    func_020baa44(a);
}
