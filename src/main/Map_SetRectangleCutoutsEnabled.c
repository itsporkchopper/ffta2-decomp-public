#include "types.h"
typedef struct { u32 pad[3]; u32 a : 9; u32 rectangleCutoutsEnabled : 1; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
void Map_SetRectangleCutoutsEnabled(u8 enabled)
{
    if (Map_IsLoaded() == 0) return;
    gMapControl->rectangleCutoutsEnabled = enabled;
}
