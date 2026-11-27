#include "types.h"
typedef struct { u32 a, b, c; } C;
typedef struct { u8 pad[0xf4]; void *f; } S;
extern S *gMapControl;
extern s32 Map_IsTileDataReady(void);
extern C *Map_GetCell(void *, u32, u32);
void Map_SetCellFlags(u32 x, u32 y, u32 m, s32 set)
{
    C *c;
    if (Map_IsTileDataReady() == 0) return;
    c = Map_GetCell(gMapControl->f, x, y);
    if (c == 0) return;
    if (set != 0) {
        c->b |= m;
    } else {
        c->b &= ~m;
    }
}
