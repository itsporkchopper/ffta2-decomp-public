#include "types.h"
extern s32 *gMapControl;
extern s32 Map_IsInitialized(void);
BOOL Map_IsInitializationPending(void)
{
    if (gMapControl == 0) return 0;
    if (Map_IsInitialized() == 0) return 1;
    return 0;
}
