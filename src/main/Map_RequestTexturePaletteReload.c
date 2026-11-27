#include "types.h"
typedef struct { u16 f0; u16 p; u32 p2[2]; u32 f0c; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
void Map_RequestTexturePaletteReload(void)
{
    if (Map_IsLoaded() == 0) return;
    if (gMapControl->f0 != 0x10) return;
    gMapControl->f0c |= 0x100;
    gMapControl->f0 = 3;
}
