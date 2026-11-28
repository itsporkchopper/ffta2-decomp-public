#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

BOOL Unit_HasResettableType(void *unit)
{
    if (isz(unit)) {
        return 0;
    }
    switch (Unit_GetProperty(unit, 6)) {
    case 0x9d: case 0x9e: case 0x9f: case 0xa0: case 0xa1: case 0xa2:
        return 1;
    }
    return 0;
}
