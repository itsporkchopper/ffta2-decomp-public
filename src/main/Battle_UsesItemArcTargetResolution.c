#include "types.h"
typedef struct { u8 p0[4]; u16 a; u8 p1[0xe]; u16 b; u8 f0:4; u8 f4:1; } S;
extern BOOL ItemData_IsTypeFifteenOrSixteen(u32 a);
extern S *SystemData_GetAbilityVisualEntry(u32 a);
u32 Battle_UsesItemArcTargetResolution(u32 a, u32 b)
{
    S *s;
    if (ItemData_IsTypeFifteenOrSixteen(a) == 0) return 0;
    s = SystemData_GetAbilityVisualEntry(b);
    if (s->a != 0xffff && s->a != 0xfffd) return 0;
    if (s->b == 0x22) return 0;
    return s->f4;
}
