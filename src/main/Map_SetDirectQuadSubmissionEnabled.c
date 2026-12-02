#include "types.h"
typedef struct { u32 p[3]; u32 stateFlags; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized(void);
void Map_SetDirectQuadSubmissionEnabled(u32 enabled)
{
    if (Map_IsInitialized() == 0) return;
    gMapControl->stateFlags = (gMapControl->stateFlags & ~0x400) | ((enabled << 31) >> 21);
}
