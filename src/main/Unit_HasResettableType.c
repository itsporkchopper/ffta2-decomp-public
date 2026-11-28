#include "types.h"

extern u32 Unit_GetProperty(void *r, s32 id);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

BOOL Unit_HasResettableType(void *r)
{
    if (isz(r)) {
        return 0;
    }
    switch (Unit_GetProperty(r, 6)) {
    case 0x9d: case 0x9e: case 0x9f: case 0xa0: case 0xa1: case 0xa2:
        return 1;
    }
    return 0;
}
