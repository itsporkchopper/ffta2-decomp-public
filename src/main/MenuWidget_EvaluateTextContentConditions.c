#include "entry_data.h"
extern u32 EventScript_GetSavedEventState(void);
extern u8 SaveData_GetByteVariable(u32 variableIndex);
s32 MenuWidget_EvaluateTextContentConditions(u32 textContentId)
{
    MenuTextContentRecord *textContent;
    s32 ok = 0;
    if (textContentId >= 0x80) return 0;
    textContent = SystemData_GetMenuTextContentRecord(textContentId);
    if (textContent->requiredEventState != 0) {
        if (EventScript_GetSavedEventState() < textContent->requiredEventState) return 0;
        ok = 1;
    }
    if (textContent->requiredByteVariableId != 0) {
        if (SaveData_GetByteVariable(textContent->requiredByteVariableId) < textContent->requiredByteVariableMin) return 0;
        ok = 1;
    }
    if (ok == 0) return 2;
    return 1;
}
