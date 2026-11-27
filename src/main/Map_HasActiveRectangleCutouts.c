#include "types.h"
typedef struct { u8 pad[8]; u8 f8; } Q;
typedef struct { u32 pad[3]; s32 a : 9; s32 f : 1; u8 pad2[0xfc - 0x10 + 0xc]; Q *q; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_HasActiveRectangleCutouts(void)
{
    if (Map_IsLoaded() == 0) return 0;
    if (gMapControl->f == 0) return 0;
    if (gMapControl->q == 0) return 0;
    return gMapControl->q->f8 != 0;
}
