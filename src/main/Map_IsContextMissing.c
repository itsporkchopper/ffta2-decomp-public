#include "types.h"
extern void *gMapControl;
BOOL Map_IsContextMissing(void)
{
    return gMapControl == 0;
}
