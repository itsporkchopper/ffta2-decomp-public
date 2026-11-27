#include "types.h"
typedef struct { u16 h; u8 b2; u8 pad[5]; } S8;
extern void Battle_SetUnitWindowSelection(s32 d, s32 b, s32 idx, void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_GetProperty(s32 a, s32 b);
void Battle_SetUnitWindowSelectionFromUnit(s32 d, s32 b)
{
    S8 s;
    if (d == 0) {
        Battle_SetUnitWindowSelection(d, b, 0, 0);
        return;
    }
    MI_CpuFill8(&s, 0, 8);
    s.b2 = 2;
    s.h = Unit_GetProperty(d, 9);
    Battle_SetUnitWindowSelection(d, b, 0, &s);
}
