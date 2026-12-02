#include "types.h"

extern s32 Unit_ResolveSelector(u32);
extern u32 SaveData_GetByteVariable(u32);
extern s32 Unit_GetProperty(s32, s32);
extern s32 EventScript_TestTileRectangleOccupancy(s32, u32, u32, u32, u32);

static inline BOOL nz(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }

s32 EventScript_QueryUnitInTileRectangle(u32 selector, s32 packedCorner0, s32 packedCorner1)
{
    s32 unit = 0;
    u32 x0, y0, x1, y1;
    if (selector != 0) unit = Unit_ResolveSelector(selector & 0xff);
    x0 = (packedCorner0 >> 8) & 0xff;
    y0 = packedCorner0 & 0xff;
    x1 = (packedCorner1 >> 8) & 0xff;
    y1 = packedCorner1 & 0xff;
    if (x0 >= 0xc4) x0 = SaveData_GetByteVariable(x0);
    if (y0 >= 0xc4) y0 = SaveData_GetByteVariable(y0);
    if (x1 >= 0xc4) x1 = SaveData_GetByteVariable(x1);
    if (y1 >= 0xc4) y1 = SaveData_GetByteVariable(y1);
    if (nz(unit)) return 0;
    return EventScript_TestTileRectangleOccupancy(unit, x0, y0, x1, y1);
}
