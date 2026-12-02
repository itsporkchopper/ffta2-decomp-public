#include "types.h"
typedef struct { u8 p0[0xc]; u32 : 2; u32 cursorTileDrawingEnabled : 1; } G;
extern G *gMapControl;
extern s32 Map_IsInitialized();
void Map_SetCursorTileDrawEnabled(u8 enabled)
{
    if (Map_IsInitialized() == 0) return;
    gMapControl->cursorTileDrawingEnabled = enabled;
}
