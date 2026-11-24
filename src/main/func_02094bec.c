#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void func_0206dd28();
extern void UnitActor_SetAlphaByUnit();
typedef struct { u8 p[0x1a]; u8 f1a; } O;
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
void func_02094bec(u32 a, s32 b, s32 c)
{
    O *o;
    if (z6(a)) return;
    o = (O *)Unit_GetProperty(a, 1);
    if (c != 0) {
        func_0206dd28(a, b != 0 ? 0x1f : 0);
        if (o == 0) return;
        if (b != 0) o->f1a &= ~2; else o->f1a |= 2;
    } else {
        UnitActor_SetAlphaByUnit(a, b != 0 ? 0x1f : 0);
        if (o == 0) return;
        if (b != 0) o->f1a &= ~1; else o->f1a |= 1;
    }
}
