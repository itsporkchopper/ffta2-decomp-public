#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char data_0211dd64[];
extern void UnitActor_QueueStateAnimationByUnit(void *, s32, s32);
s32 func_020d917c(void *s)
{
    s32 a, b;
    func_01ff9218(s, data_0211dd64, &a, &b);
    UnitActor_QueueStateAnimationByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a, b);
    return 2;
}
