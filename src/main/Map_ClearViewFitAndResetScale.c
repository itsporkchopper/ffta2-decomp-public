#include "types.h"
typedef struct { u8 pad[0xc4]; s32 b0 : 1; s32 b1 : 1; s32 viewFitActive : 1; s32 b3 : 1; } G;
typedef struct { u8 pad[0xc4]; u32 viewFitFlags; } G2;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern void Map_SetViewScale(s32);
void Map_ClearViewFitAndResetScale(void)
{
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->viewFitActive == 0) return;
    ((G2 *)gMapControl)->viewFitFlags = 0;
    Map_SetViewScale(0x1000);
}
