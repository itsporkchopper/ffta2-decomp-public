#include "types.h"
typedef struct { u8 p0[7]; u8 f7, f8; } G;
extern G *gMapControl;
BOOL Map_SetCursorTile(u8 tileX, u8 tileY)
{
    gMapControl->f7 = tileX;
    gMapControl->f8 = tileY;
    return 1;
}
