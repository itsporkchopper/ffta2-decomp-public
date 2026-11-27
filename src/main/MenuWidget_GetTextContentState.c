#include "types.h"
extern void SystemData_GetMenuTextContentRecord(u32 id);
extern u8 *MenuWidget_GetTextContentOrderStorage(u32 id);
extern s32 SaveData_GetFlag(u32 v);
extern s32 MenuWidget_EvaluateTextContentConditions(u32 id);
s32 MenuWidget_GetTextContentState(u32 id)
{
    u8 *p;
    if (id >= 0x80) return 0;
    SystemData_GetMenuTextContentRecord(id);
    p = MenuWidget_GetTextContentOrderStorage(id);
    if (p == 0) return 0;
    if (SaveData_GetFlag((u16)(id + 0x184)) != 0) return 3;
    if (p[0] != 0) return 1;
    if (MenuWidget_EvaluateTextContentConditions(id) != 1) return 0;
    return 2;
}
