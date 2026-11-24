#include "types.h"
typedef struct { u8 p0[7]; u8 f7, f8; } G;
extern G *gMapControl;
BOOL Map_SetCursorTile(u8 a, u8 b)
{
    gMapControl->f7 = a;
    gMapControl->f8 = b;
    return 1;
}
