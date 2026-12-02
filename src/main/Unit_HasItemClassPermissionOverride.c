#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

extern s32 Unit_GetDataProperty(void *unit, s32 propertyId);

static inline BOOL nz(void *r)
{
    return Unit_GetProperty(r, 4) != 0;
}

BOOL Unit_HasItemClassPermissionOverride(void *r)
{
    if (isz(r)) {
        return 0;
    }
    if (Unit_GetDataProperty(r, 0x7f) == 1) {
        return 1;
    }
    if (nz(r) && Unit_GetDataProperty(r, 0x59) != 0) {
        return 1;
    }
    return 0;
}
