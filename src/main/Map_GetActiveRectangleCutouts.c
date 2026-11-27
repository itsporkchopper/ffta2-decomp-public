#include "types.h"
typedef struct { u8 pad[0xc]; u8 fc[1]; } Q;
typedef struct { u8 pad[0x108]; Q *q; } G;
extern G *gMapControl;
extern BOOL Map_HasActiveRectangleCutouts();
u8 *Map_GetActiveRectangleCutouts(void)
{
    if (Map_HasActiveRectangleCutouts() == 0) return 0;
    return gMapControl->q->fc;
}
