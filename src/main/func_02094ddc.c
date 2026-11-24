#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void func_0206d8c0();
extern void UnitActor_SetAlphaByUnit();
extern void func_0206e8b4();
typedef struct { u8 p[0x1a]; u8 f1a; } O;
void func_02094ddc(u32 a, s32 b, u32 c)
{
    O *o;
    if (a == 0) return;
    switch (b) {
    case 0:
        func_0206d8c0(a, (u16)(c | (c << 5) | (c << 10)));
        break;
    case 1:
        if (c > 0x1f) c = 0x1f;
        UnitActor_SetAlphaByUnit(a, c);
        o = (O *)Unit_GetProperty(a, 1);
        if (c != 0) o->f1a &= ~1; else o->f1a |= 1;
        break;
    case 2:
        func_0206e8b4(a, 0, 0x7fff, c);
        break;
    }
}
