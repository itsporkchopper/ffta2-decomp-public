#include "types.h"

extern u32 Unit_GetProperty(void *unit, s32 propertyId);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

BOOL Unit_IsChocobo(void *r)
{
    if (isz(r)) {
        return 0;
    }
    switch (Unit_GetProperty(r, 6)) {
    case 0x5c: case 0x5d: case 0x5e: case 0x5f: case 0x60: case 0x61:
        return 1;
    }
    return 0;
}
