#include "types.h"
typedef struct { u8 p0[0xc]; u32 : 3; u32 tileHighlightDrawingEnabled : 1; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
void Map_SetTileHighlightDrawingEnabled(u8 enabled)
{
    if (Map_IsInitialized() == 0) return;
    gMapControl->tileHighlightDrawingEnabled = enabled;
}
