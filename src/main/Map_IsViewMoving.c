#include "types.h"
typedef struct { u8 p0[0x78]; u16 f78; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_IsViewMoving(void)
{
    if (Map_IsLoaded() == 0) return 0;
    return gMapControl->f78 != 0;
}
