#include "types.h"
typedef struct { u8 pad[0xe0]; u16 e0, e2, e4; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_GetUnusedPaletteMemoryRange(u32 *a, u32 *b)
{
    if (Map_IsLoaded() == 0) return 0;
    if (a != 0) *a = gMapControl->e0 + gMapControl->e2;
    if (b != 0) *b = gMapControl->e4 - gMapControl->e2;
    return 1;
}
