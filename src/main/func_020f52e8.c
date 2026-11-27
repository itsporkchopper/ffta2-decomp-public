#include "types.h"
extern u8 *SaveData_GetMainBlock(void);
extern void *SystemData_GetTable(s32 n);
extern void func_020f46b4(u32 id);
extern void MenuWidget_RefreshEntryConditionState(u32 id);
void func_020f52e8(void)
{
    u8 *p = SaveData_GetMainBlock() + 0x390 + 0x3000;
    u32 i;
    if (SystemData_GetTable(11) == 0) {
        p[2]++;
        return;
    }
    i = 0;
    goto c0;
b0:
    func_020f46b4((u16)i);
    i++;
c0:
    if ((s32)i < 0x200) goto b0;
    i = 0;
    goto c1;
b1:
    MenuWidget_RefreshEntryConditionState((u16)i);
    i++;
c1:
    if ((s32)i < 0x200) goto b1;
}
