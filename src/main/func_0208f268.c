#include "types.h"
extern u16 *gMapControl;
extern s32 Map_IsInitialized(void);
BOOL func_0208f268(void)
{
    if (Map_IsInitialized() == 0) return 1;
    return *gMapControl == 2;
}
