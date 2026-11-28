#include "types.h"

extern void *UnitActor_GetUnit(void *o);
extern u32 Unit_UsesThreeByThreeFootprint(void *a);
extern u32 Unit_UsesThreeByTwoFootprint(void *a);

typedef struct {
    u8 pad[0x58];
    u16 f58;
} O;

void UnitActor_SetRotation(O *o, u32 x)
{
    void *t = UnitActor_GetUnit(o);
    if (Unit_UsesThreeByThreeFootprint(t) != 0) return;
    if (Unit_UsesThreeByTwoFootprint(t) == 0) {
        o->f58 = x;
    }
}
