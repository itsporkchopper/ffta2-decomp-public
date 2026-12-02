#include "entry_data.h"
extern s32 SaveData_GetFlag(u32);
extern void SaveData_SetFlag(u32, s32);
extern void SaveData_SetByteVariable(u32, u32);
void MenuWidget_ApplyTextContentSaveUpdates(u32 textContentId)
{
    u32 flagIndex;
    MenuTextContentRecord *textContent;
    if (textContentId >= 0x80) {
        return;
    }
    flagIndex = (u16)(textContentId + 0x184);
    if (SaveData_GetFlag(flagIndex) != 0) {
        return;
    }
    SaveData_SetFlag(flagIndex, 1);
    textContent = SystemData_GetMenuTextContentRecord(textContentId);
    if (textContent->setByteVariableId == 0) {
        return;
    }
    SaveData_SetByteVariable(textContent->setByteVariableId, textContent->setByteVariableValue);
}
