#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_UsesThreeByTwoFootprint(void *a);

typedef struct {
    u8 pad[0x4c];
    u32 f4c;
    u32 f50;
    u8 pad2[0xf4 - 0x54];
    u8 f4;
} O;

void UnitActor_SetScale(O *o, u32 a, u32 b)
{
    void *t = UnitActor_GetUnit(o);
    if (o->f4 & 0x10) return;
    if (Unit_UsesThreeByTwoFootprint(t) == 0) {
        o->f4c = a;
        o->f50 = b;
    }
}
