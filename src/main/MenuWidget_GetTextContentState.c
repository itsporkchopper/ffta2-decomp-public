#include "entry_data.h"
extern u8 *MenuWidget_GetTextContentOrderStorage(u32 textContentId);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern s32 MenuWidget_EvaluateTextContentConditions(u32 textContentId);
s32 MenuWidget_GetTextContentState(u32 textContentId)
{
    u8 *textContentOrderStorage;
    if (textContentId >= 0x80) return 0;
    SystemData_GetMenuTextContentRecord(textContentId);
    textContentOrderStorage = MenuWidget_GetTextContentOrderStorage(textContentId);
    if (textContentOrderStorage == 0) return 0;
    if (SaveData_GetFlag((u16)(textContentId + 0x184)) != 0) return 3;
    if (textContentOrderStorage[0] != 0) return 1;
    if (MenuWidget_EvaluateTextContentConditions(textContentId) != 1) return 0;
    return 2;
}
