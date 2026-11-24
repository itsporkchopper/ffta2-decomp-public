#include "types.h"
extern u16 *gMapControl;
extern s32 Map_IsInitialized(void);
BOOL Map_IsLoaded(void)
{
    if (Map_IsInitialized() == 0) return 0;
    return *gMapControl == 0x10;
}
