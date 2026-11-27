#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } Q;
typedef struct { u8 pad[0x108]; Q *q; } G;
extern G *gMapControl;
extern BOOL func_02090f08();
u8 Map_GetRectangleCutoutCount(void)
{
    if (func_02090f08() == 0) return 0;
    return gMapControl->q->f8;
}
