#include "types.h"
extern u16 *gMapControl;
BOOL Map_IsInitialized(void)
{
    if (gMapControl == 0) return 0;
    return *gMapControl >= 2;
}
