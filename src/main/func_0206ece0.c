#include "types.h"
extern u8 *Battle_GetContext(void);
extern void func_0205967c(u8 *a, s32 b);
extern void func_02059694(u8 *a, s32 b);
extern void UnitActor_SetAlpha(u8 *a, s32 b);

void func_0206ece0(void)
{
    u8 *p = *(u8 **)(Battle_GetContext() + 0xc000 + 0x358);
    goto cond;
body:
    func_0205967c(p, 0);
    func_02059694(p, 1);
    UnitActor_SetAlpha(p, 0x1f);
    p = *(u8 **)p;
cond:
    if (p != 0) goto body;
}
