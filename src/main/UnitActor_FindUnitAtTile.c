#include "types.h"
extern void *func_0205d4f8(void);
extern u32 UnitActor_GetUnit(void *a);
u32 UnitActor_FindUnitAtTile(void)
{
    void *p = func_0205d4f8();
    if (p == 0) return 0;
    return UnitActor_GetUnit(p);
}
