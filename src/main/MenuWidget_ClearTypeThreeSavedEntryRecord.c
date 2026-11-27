#include "types.h"
extern u8 *SystemData_GetMenuEntryDefinition(void);
extern void *MenuWidget_GetSavedEntryRecord(u32 i);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
void MenuWidget_ClearTypeThreeSavedEntryRecord(u32 i)
{
    u8 *q = SystemData_GetMenuEntryDefinition();
    void *p = MenuWidget_GetSavedEntryRecord(i);
    if (*q == 3) MI_CpuFill8(p, 0, 4);
}
