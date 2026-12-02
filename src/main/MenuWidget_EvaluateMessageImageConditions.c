#include "entry_data.h"
extern u32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetFlag(u32 flagIndex);
extern u8 SaveData_GetByteVariable(u32 variableIndex);
extern u32 SaveData_GetCalendarMonth(void);
extern u32 SaveData_GetCalendarDayOfMonth(void);
extern s32 MenuWidget_EvaluateSavedByteChoices(s32 *enabledChoices, s32 choiceCount);
s32 MenuWidget_EvaluateMessageImageConditions(u32 messageImageId)
{
    s32 enabledChoices[6];
    s32 hasPrerequisite = 0;
    MenuMessageImageRecord *messageImage;
    if (messageImageId >= 0x80) return 0;
    messageImage = SystemData_GetMenuMessageImageRecord(messageImageId);
    if (messageImage->requiredEventState != 0) {
        if (EventScript_GetSavedEventState() < messageImage->requiredEventState) return 0;
        hasPrerequisite = 1;
    }
    if (messageImage->requiredSaveFlagId != 0) {
        if (SaveData_GetFlag(messageImage->requiredSaveFlagId) == 0) return 0;
        hasPrerequisite = 1;
    }
    if (messageImage->requiredByteVariableId != 0) {
        if (SaveData_GetByteVariable(messageImage->requiredByteVariableId) < messageImage->requiredByteVariableMin) return 0;
        hasPrerequisite = 1;
    }
    if (messageImage->month != 0) {
        if (messageImage->month != SaveData_GetCalendarMonth()) return 0;
        hasPrerequisite = 1;
    }
    if (messageImage->day != 0) {
        if (messageImage->day != SaveData_GetCalendarDayOfMonth()) return 0;
        hasPrerequisite = 1;
    }
    if (hasPrerequisite == 0) return 2;
    enabledChoices[0] = messageImage->flags.choice0;
    enabledChoices[1] = messageImage->flags.choice1;
    enabledChoices[2] = messageImage->flags.choice2;
    enabledChoices[3] = messageImage->flags.choice3;
    enabledChoices[4] = messageImage->flags.choice4;
    enabledChoices[5] = messageImage->flags.choice5;
    return MenuWidget_EvaluateSavedByteChoices(enabledChoices, 6);
}
