#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_SetColorByUnit();
extern void UnitActor_SetAlphaByUnit();
extern void UnitActor_BlendPaletteByUnit();
typedef struct { u8 p[0x1a]; u8 f1a; } O;
void EventScript_SetUnitAppearance(u32 a, s32 b, u32 c)
{
    O *o;
    if (a == 0) return;
    switch (b) {
    case 0:
        UnitActor_SetColorByUnit(a, (u16)(c | (c << 5) | (c << 10)));
        break;
    case 1:
        if (c > 0x1f) c = 0x1f;
        UnitActor_SetAlphaByUnit(a, c);
        o = (O *)Unit_GetProperty(a, 1);
        if (c != 0) o->f1a &= ~1; else o->f1a |= 1;
        break;
    case 2:
        UnitActor_BlendPaletteByUnit(a, 0, 0x7fff, c);
        break;
    }
}
