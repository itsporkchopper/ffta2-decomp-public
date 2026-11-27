#include "types.h"
extern void *SystemData_GetTable(s32 n);
extern void MenuWidget_RefreshEntryConditionState(u32 id);
void MenuWidget_RefreshAllEntryConditionStates(void)
{
    u32 i;
    if (SystemData_GetTable(11) == 0) return;
    i = 0;
    goto cond;
body:
    MenuWidget_RefreshEntryConditionState((u16)i);
    i++;
cond:
    if ((s32)i < 0x200) goto body;
}
