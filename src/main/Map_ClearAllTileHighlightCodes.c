#include "types.h"
typedef struct { u8 p0[0x1a]; u16 f1a; } G;
extern G *gMapControl;
extern BOOL Map_GetTileDimensions();
extern void Map_ClearTileHighlightCode();
void Map_ClearAllTileHighlightCodes(void)
{
    u8 w, h;
    u32 i, j;
    if (Map_GetTileDimensions(&w, &h) == 0) return;
    j = 0;
    i = 0;
    goto oc;
ob:
    i = 0;
    goto ic;
ib:
    Map_ClearTileHighlightCode(i, j);
    i = (u8)(i + 1);
ic:
    if (i < w) goto ib;
    j = (u8)(j + 1);
oc:
    if (j < h) goto ob;
    gMapControl->f1a = 0;
}
