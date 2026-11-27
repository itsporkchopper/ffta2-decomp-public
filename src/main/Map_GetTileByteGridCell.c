#include "types.h"
typedef struct { u8 w, h; u8 pad[10]; u8 *d; } G;
extern s32 Map_IsTileCellValid(u32, u32);
extern s32 Map_IsTileDataReady(void);
u8 *Map_GetTileByteGridCell(G *g, u32 x, u32 y)
{
    if (Map_IsTileCellValid(x, y) == 0) return 0;
    if (Map_IsTileDataReady() == 0) return 0;
    if (x >= g->w) return 0;
    if (y >= g->h) return 0;
    return g->d + g->w * y + x;
}
