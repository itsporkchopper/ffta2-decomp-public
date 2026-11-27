#include "types.h"
typedef struct { u8 p0[0xc]; u32 : 3; u32 f : 1; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
void Map_SetTileHighlightDrawingEnabled(u8 a)
{
    if (Map_IsInitialized() == 0) return;
    gMapControl->f = a;
}
