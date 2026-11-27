#include "types.h"
extern s32 MenuGraphics_GetUnitStripState(void);
BOOL UnitSelection_IsIdle(void)
{
    if (MenuGraphics_GetUnitStripState() == 1) {
        return 1;
    }
    return MenuGraphics_GetUnitStripState() == 0;
}
