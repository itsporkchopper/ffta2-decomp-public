#include "unit.h"

extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern Unit *Unit_GetAuxiliaryFullRecordPool(void);
extern void *UnitRoster_FindByProperty(u32 propertySelector, void *propertyValue);

static inline BOOL z6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

void *Unit_FindByTemplate(void *templateId)
{
    Unit *unitCursor;
    s32 i;

    if (templateId == 0) return 0;
    unitCursor = Unit_GetAuxiliaryFullRecordPool();
    i = 0;
    goto cond;
body:
    if (!z6(unitCursor)) {
        if (templateId == (void *)Unit_GetProperty(unitCursor, 4)) return unitCursor;
    }
    i++;
    unitCursor++;
cond:
    if (i < 0xc) goto body;
    return UnitRoster_FindByProperty(4, templateId);
}
