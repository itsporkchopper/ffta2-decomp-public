#include "types.h"
typedef struct { u8 p0[4]; u16 a; u8 p1[0x10]; u8 f0:4; u8 f4:1; } S;
extern BOOL ItemData_IsTypeTwentyFour(u32 a);
extern S *SystemData_GetAbilityVisualEntry(u32 a);
u32 Battle_UsesTypeTwentyFourItemArrowCurve(u32 a, u32 b)
{
    S *s;
    if (ItemData_IsTypeTwentyFour(a) == 0) return 0;
    s = SystemData_GetAbilityVisualEntry(b);
    if (s->a != 0xffff) return 0;
    return s->f4;
}
