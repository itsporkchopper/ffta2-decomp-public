#include "types.h"
typedef struct { u32 p[3]; u32 f0c; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized(void);
void Map_SetLayerDrawingEnabled(u32 a)
{
    if (Map_IsInitialized() == 0) return;
    gMapControl->f0c = (gMapControl->f0c & ~1) | (a & 1);
    if (a != 0) gMapControl->f0c |= 0x80;
}
