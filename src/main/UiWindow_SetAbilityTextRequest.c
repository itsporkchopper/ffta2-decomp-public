#include "ability_data.h"
#include "save_data.h"
extern void UiWindow_SetCurrentTextRequestEnabled(s32 enabled);
extern void UiWindow_AdvanceCurrentTextRequest(void);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiWindow_ReplaceAlternatingTextRequest(s32 messageId, void *textRequestParameters);
extern SaveMenuOptionFlags *SaveData_GetMenuOptionFlags(void);
extern void UiWindow_ReplaceCurrentTextRequestMessage(u32 messageId);

void UiWindow_SetAbilityTextRequest(s32 unused, s32 abilityId, s32 flag)
{
    u32 textRequestParameters[3];
    AbilityDataRecord *abilityData;
    if (flag != 0) {
        UiWindow_SetCurrentTextRequestEnabled(0);
        UiWindow_AdvanceCurrentTextRequest();
    }
    if (abilityId == 0) return;
    if (abilityId < 1) return;
    if (abilityId > 0x335) return;
    abilityData = AbilityData_GetRecord(abilityId);
    if (flag != 0) {
        MI_CpuFill8(textRequestParameters, 0, 12);
        UiWindow_ReplaceAlternatingTextRequest(0, textRequestParameters);
        UiWindow_SetCurrentTextRequestEnabled(1);
    }
    UiWindow_ReplaceCurrentTextRequestMessage((SaveData_GetMenuOptionFlags()->showAbilityHelpMessage != 0) ? abilityData->helpMessageId : (u16)(abilityId + 0x3b8 + 0x800));
}
