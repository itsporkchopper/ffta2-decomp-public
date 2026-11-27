#include "types.h"
typedef struct { u8 pad[0xda]; u16 f; } O;
extern u32 UnitActor_GetUnit(O *);
extern u32 Unit_TestFlag(u32, u32);
extern void UnitActor_SetHideMark(O *, u32);
extern void UnitActor_SetVisible(O *, u32);
extern u32 UnitActor_GetUnitFlagRenderMode(u32);
void UnitActor_ApplyUnitStateRenderFlags(O *o)
{
    u32 r4 = UnitActor_GetUnit(o);
    u32 r;
    o->f &= ~0x1c00;
    if (Unit_TestFlag(r4, 9) != 0 || Unit_TestFlag(r4, 0x18) != 0) {
        o->f |= 0x400;
    }
    if (Unit_TestFlag(r4, 0xe) != 0) {
        UnitActor_SetHideMark(o, 1);
        UnitActor_SetVisible(o, 0);
    }
    if (Unit_TestFlag(r4, 0xb) != 0) {
        o->f |= 0x100;
    } else {
        o->f &= ~0x100;
    }
    r = UnitActor_GetUnitFlagRenderMode(r4);
    if (r == 1) goto one;
    if (r == 2) o->f |= 0x1000;
    return;
one:
    o->f |= 0x800;
}
