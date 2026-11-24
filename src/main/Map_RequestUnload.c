#include "types.h"
extern u16 *gMapControl;
extern s32 Map_IsInitialized(void);
extern s32 Map_IsLoaded(void);
void Map_RequestUnload(void)
{
    if (Map_IsInitialized() == 0) return;
    if (Map_IsLoaded() == 0) return;
    *gMapControl = 0x11;
}
