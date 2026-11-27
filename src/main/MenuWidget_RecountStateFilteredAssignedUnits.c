#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *, s32);
extern void *func_020f21b8(u32);
extern s32 func_020f2330(void *);
static inline s32 z6(u8 *p) { return Unit_GetProperty(p, 6) == 0; }
static inline s32 t8(u8 *p) { return (Unit_GetProperty(p, 8) & 0x20) != 0; }
void MenuWidget_RecountStateFilteredAssignedUnits(void)
{
    u8 *p;
    s32 i;
    u32 v;
    p = UnitRoster_GetArray();
    data_0211e47c.b0 = 0;
    i = 0;
    goto cond;
body:
    if (z6(p)) goto next;
    if (t8(p)) goto next;
    v = (u16)Unit_GetProperty(p, 0x12);
    if (v == 0) goto next;
    if (func_020f2330(func_020f21b8(v)) != 0) data_0211e47c.b0++;
next:
    i++;
    p += 0x11c;
cond:
    if (i < 0x18) goto body;
}
