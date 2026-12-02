#include "types.h"

typedef struct {
    u8 p0[0xc];
    u16 fc;
} U;

extern u32 Unit_GetProperty(U *unit, u32 n);
extern void MI_CpuFill8(void *p, u32 v, u32 n);

static inline BOOL tm40(U *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x40) != 0;
}

void Unit_ClearRecord(U *unit)
{
    u32 recordSize;

    if (unit == 0) return;
    recordSize = 0x11c;
    if (tm40(unit)) recordSize = 0x14;
    MI_CpuFill8(unit, 0, recordSize);
}
