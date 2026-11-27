#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern u32 SaveData_GetByteVariable(u32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 EventScript_TestTileRectangleOccupancy(s32, u32, u32, u32, u32);

static inline BOOL nz(s32 h) { return Unit_GetProperty(h, 6) == 0; }

s32 EventScript_QueryUnitInTileRectangle(u32 a, s32 b, s32 c)
{
    s32 h = 0;
    u32 p, q, r, s;
    if (a != 0) h = Unit_ResolveSelector(a & 0xff);
    p = (b >> 8) & 0xff;
    q = b & 0xff;
    r = (c >> 8) & 0xff;
    s = c & 0xff;
    if (p >= 0xc4) p = SaveData_GetByteVariable(p);
    if (q >= 0xc4) q = SaveData_GetByteVariable(q);
    if (r >= 0xc4) r = SaveData_GetByteVariable(r);
    if (s >= 0xc4) s = SaveData_GetByteVariable(s);
    if (nz(h)) return 0;
    return EventScript_TestTileRectangleOccupancy(h, p, q, r, s);
}
