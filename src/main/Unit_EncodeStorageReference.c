#include "types.h"

extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern u8 *UnitRoster_GetArray(void);
extern u8 *Unit_GetAuxiliaryFullRecordPool(void);
extern u8 *Unit_GetCompactRecordPool(void);

static inline BOOL z6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

u32 Unit_EncodeStorageReference(u8 *unit)
{
    u8 *recordCursor;
    s32 i;

    if (z6(unit)) return 0;
    recordCursor = UnitRoster_GetArray();
    i = 0;
    goto c1;
b1:
    if (unit == recordCursor) return (i + 1) << 16;
    i++;
    recordCursor += 0x11c;
c1:
    if (i < 0x18) goto b1;
    recordCursor = Unit_GetAuxiliaryFullRecordPool();
    i = 0;
    goto c2;
b2:
    if (unit == recordCursor) return ((i + 1) << 16) | 0x1000000;
    i++;
    recordCursor += 0x11c;
c2:
    if (i < 0xc) goto b2;
    recordCursor = Unit_GetCompactRecordPool();
    i = 0;
    goto c3;
b3:
    if (unit == recordCursor) return ((i + 1) << 16) | 0x4000000;
    i++;
    recordCursor += 0x14;
c3:
    if (i < 6) goto b3;
    return 0;
}
