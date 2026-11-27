#include "types.h"
typedef struct { u8 p0[4]; u16 a; u8 p1[0x10]; u8 f0:4; u8 f4:1; } S;
extern BOOL func_02048b50(u32 a);
extern S *SystemData_GetAbilityVisualEntry(u32 a);
u32 func_02048c64(u32 a, u32 b)
{
    S *s;
    if (func_02048b50(a) == 0) return 0;
    s = SystemData_GetAbilityVisualEntry(b);
    if (s->a != 0xffff) return 0;
    return s->f4;
}
