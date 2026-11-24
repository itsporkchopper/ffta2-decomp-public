#include "types.h"
extern void *UnitActor_FindAtTile(void);
extern u32 UnitActor_GetUnit(void *a);
u32 UnitActor_FindUnitAtTile(void)
{
    void *p = UnitActor_FindAtTile();
    if (p == 0) return 0;
    return UnitActor_GetUnit(p);
}
