#include "entry_data.h"

extern s32 SaveData_GetFlag(u32);

s32 MenuWidget_IsMessageIndexFlagEnabled(s32 messageIndex)
{
    u32 requiredSaveFlagId;
    s32 requiredFlagSet;
    if (messageIndex == 0) return 0;
    requiredSaveFlagId = SystemData_GetMessageIndexRecord(messageIndex)->requiredSaveFlagId;
    requiredFlagSet = 0;
    if (requiredSaveFlagId != 0) {
        if (SaveData_GetFlag(requiredSaveFlagId) == 0) return 0;
        requiredFlagSet = 1;
    }
    if (requiredFlagSet == 0) return 0;
    return 1;
}
