#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } data_0211e47c;
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
u32 MenuWidget_GetStateFilteredAssignedUnitCount(void)
{
    if (data_0211e47c.b0 == -1) {
        MenuWidget_RecountStateFilteredAssignedUnits();
        if (data_0211e47c.b0 == -1) return 0;
    }
    return (u8)data_0211e47c.b0;
}
