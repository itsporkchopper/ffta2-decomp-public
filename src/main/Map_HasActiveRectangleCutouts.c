#include "types.h"
typedef struct { u8 pad[8]; u8 cutoutCount; } Q;
typedef struct { u32 pad[3]; s32 a : 9; s32 rectangleCutoutsEnabled : 1; u8 pad2[0xfc - 0x10 + 0xc]; Q *rectangleCutoutSection; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_HasActiveRectangleCutouts(void)
{
    if (Map_IsLoaded() == 0) return 0;
    if (gMapControl->rectangleCutoutsEnabled == 0) return 0;
    if (gMapControl->rectangleCutoutSection == 0) return 0;
    return gMapControl->rectangleCutoutSection->cutoutCount != 0;
}
