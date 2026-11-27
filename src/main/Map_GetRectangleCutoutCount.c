#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } Q;
typedef struct { u8 pad[0x108]; Q *q; } G;
extern G *gMapControl;
extern BOOL Map_HasActiveRectangleCutouts();
u8 Map_GetRectangleCutoutCount(void)
{
    if (Map_HasActiveRectangleCutouts() == 0) return 0;
    return gMapControl->q->f8;
}
