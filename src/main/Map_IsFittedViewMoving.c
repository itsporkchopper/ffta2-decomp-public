#include "types.h"
typedef struct { u8 pad[0xc4]; s32 b0 : 1; s32 b1 : 1; s32 viewFitActive : 1; s32 b3 : 1; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
extern s32 Map_IsViewMoving();
BOOL Map_IsFittedViewMoving(void)
{
    if (Map_IsLoaded() == 0) return 0;
    if (gMapControl->viewFitActive == 0) return 0;
    if (gMapControl->b3 != 0 || Map_IsViewMoving() != 0) return 1;
    return 0;
}
