#include "types.h"
typedef struct { u32 pad[3]; s32 pad0 : 1; u32 x : 8; s32 f : 1; } G;
typedef struct { u32 pad[3]; u32 a : 8; s32 f : 1; } G2;
extern G2 *gMapControl;
extern s32 Map_IsInitialized();
BOOL Map_IsTexturePaletteReloadPending(void)
{
    if (Map_IsInitialized() == 0) return 0;
    return gMapControl->f != 0;
}
