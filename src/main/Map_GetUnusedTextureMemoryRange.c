#include "types.h"
typedef struct { u8 pad[0xd4]; u32 fd4, fd8, fdc; } G;
extern G *gMapControl;
extern s32 Map_IsLoaded();
BOOL Map_GetUnusedTextureMemoryRange(u32 *a, u32 *b)
{
    if (Map_IsLoaded() == 0) return 0;
    if (a != 0) *a = gMapControl->fd4 + gMapControl->fd8;
    if (b != 0) *b = gMapControl->fdc - gMapControl->fd8;
    return 1;
}
