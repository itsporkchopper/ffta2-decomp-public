#include "types.h"
typedef struct { u8 p0[0x10]; u8 f10[8]; } X;
typedef struct { u8 p0[0x1a]; u16 f1a; } G;
typedef struct { u8 n : 4; } E;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern E *Map_GetTileByteGridCell();
void Map_SetTileHighlightCode(s32 a, s32 b, u8 c)
{
    E *e;
    s32 n;
    if (Map_IsLoaded() == 0) return;
    e = Map_GetTileByteGridCell((u8 *)gMapControl + 0x10, a, b);
    if (e == 0) return;
    n = e->n;
    if (n == c) return;
    if (n == 0) {
        gMapControl->f1a++;
    } else if (c == 0) {
        gMapControl->f1a--;
    }
    e->n = c;
}
