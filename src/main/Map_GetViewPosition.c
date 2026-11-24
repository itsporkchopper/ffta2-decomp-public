#include "types.h"
typedef struct { u8 p[0x20]; s16 f20, f22; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized(void);
s32 Map_GetViewPosition(s16 *a, s16 *b)
{
    if (Map_IsInitialized() == 0) return 0;
    *a = gMapControl->f20;
    *b = gMapControl->f22;
    return 1;
}
