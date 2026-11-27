#include "types.h"
#pragma opt_lifetimes off

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *u, u32 n);
extern U *UnitRoster_GetArray(void);
extern U *Unit_GetAuxiliaryFullRecordPool(void);
extern U *Unit_GetCompactRecordPool(void);

static inline BOOL z6(U *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

U *Unit_FindFreeRecord(s32 poolSelector)
{
    s32 sel = poolSelector;
    U *compactRecord = 0;
    s32 compactRecordCount;
    U *longRecord = 0;
    s32 recordCount = 0;

    switch (sel) {
    case 0:
        longRecord = UnitRoster_GetArray();
        recordCount = 0x18;
        break;
    case 1:
        longRecord = Unit_GetAuxiliaryFullRecordPool();
        recordCount = 0xc;
        break;
    case 2:
        compactRecord = Unit_GetCompactRecordPool();
        compactRecordCount = 6;
        recordCount = compactRecordCount;
        break;
    }
    if (sel == 2) {
        sel = 0;
        goto c1;
    b1:
        if (z6(compactRecord)) return compactRecord;
        sel++;
        compactRecord = (U *)((u8 *)compactRecord + 0x14);
    c1:
        if (sel < recordCount) goto b1;
        longRecord = longRecord;
    } else {
        sel = 0;
        goto c2;
    b2:
        if (z6(longRecord)) return longRecord;
        sel++;
        longRecord = (U *)((u8 *)longRecord + 0x11c);
    c2:
        if (sel < recordCount) goto b2;
    }
    return 0;
}
