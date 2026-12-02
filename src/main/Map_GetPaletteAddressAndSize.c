#include "types.h"
typedef struct { u8 pad[0xe0]; u16 e0, e2, e4; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_GetPaletteAddressAndSize(u32 *paletteAddressOut, u32 *paletteSizeOut)
{
    if (Map_IsLoaded() == 0) return 0;
    if (paletteAddressOut != 0) *paletteAddressOut = gMapControl->e0;
    if (paletteSizeOut != 0) *paletteSizeOut = gMapControl->e2;
    return 1;
}
