#include "entry_data.h"
#include "entry_state.h"
#include "save_data.h"
#include "menu_widget_kinds.h"

typedef struct {
    u32 mask;
    u32 followingRecordWord;
} MenuWidgetFilterMaskView;

typedef struct {
    u8 state;
    u8 followingRecordBytes[7];
} MenuWidgetFilterMappingView;

extern const u8 gMenuWidgetSavedByteChoiceCodesStorage[];
extern const MenuWidgetFilterMaskView gMenuWidgetFirstStateFilterMask[];
extern const MenuWidgetFilterMappingView gMenuWidgetStateFilterMappingTail[];

extern u32 SaveData_GetByteVariable(u32 variableId);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern SaveMainBlock *SaveData_GetMainBlock(void);

#pragma opt_strength_reduction off
s32 MenuWidget_EvaluateSavedByteChoices(u32 *enabledChoices, s32 choiceCount)
{
    s32 choiceIndex;
    s32 hasEnabledChoice = 0;
    u32 savedByteValue;
    if (enabledChoices == 0) return 2;
    savedByteValue = SaveData_GetByteVariable(0x15);
    choiceIndex = 0;
    goto cond;
body:
    if (enabledChoices[choiceIndex] != 0) {
        if (savedByteValue == gMenuWidgetSavedByteChoiceCodesStorage[choiceIndex]) return 1;
        hasEnabledChoice = 1;
    }
    choiceIndex++;
cond:
    if (choiceIndex < choiceCount) goto body;
    if (hasEnabledChoice != 0) return 0;
    return 2;
}
#pragma opt_strength_reduction reset

u8 SaveData_ConvertClampedCalendarDateToDayIndex(u32 month, u32 day)
{
    u8 monthBaseIndex;
    if (month == 0 || day == 0) return 0;
    if (month > 12) month = 12;
    if (day > 0x14) day = 0x14;
    monthBaseIndex = (month - 1) * 20;
    return monthBaseIndex + day;
}

s32 MenuWidget_StateMatchesFilterMask(u32 entryState, u32 filterMask)
{
    u32 mappingIndex = 0;
    goto cond;
body:
    if (entryState == gMenuWidgetStateFilterMappingTail[mappingIndex].state) {
        if (filterMask & gMenuWidgetFirstStateFilterMask[mappingIndex].mask) return 1;
    }
    mappingIndex++;
cond:
    if (mappingIndex < 3) goto body;
    return 0;
}

MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId)
{
    if (entryId >= MENU_WIDGET_SAVED_ENTRY_COUNT) return 0;
    return &SaveData_GetMainBlock()->savedEntryRecords[entryId];
}

void MenuWidget_ClearTypeThreeSavedEntryRecord(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    void *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (entryDefinition->entryKind == 3) MI_CpuFill8(savedEntryRecord, 0, 4);
}

s32 MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    return savedEntryRecord->resultCode != 0;
}

s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    switch (savedEntryRecord->state) {
    case 3: case 4: case 5: case 6: case 7: case 8:
    case 10: case 11: case 12:
        return 1;
    default:
        return 0;
    }
}

s32 MenuWidget_HasEntryResultCodeTwoOrThree(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    switch (savedEntryRecord->resultCode) {
    case 2: case 3:
        return 1;
    }
    return 0;
}

s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    switch (savedEntryRecord->state) {
    default: return 0;
    case 5: case 6: case 8: case 10: case 11: case 12: case 14:
        return 1;
    }
}

s32 MenuWidget_IsEntryStateFour(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    switch (savedEntryRecord->state) {
    default: return 0;
    case 4: return 1;
    }
}

s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *savedEntryRecord)
{
    u32 entryState = savedEntryRecord->state;
    if (entryState != 7 && entryState != 8 && entryState != 12) return 0;
    return 1;
}

void MenuWidget_AggregateEntryGroupState(MenuWidgetEntryGroupSummary *summary)
{
    s32 entryIndex;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 noCodeTwoSeen, sawCodeFourOrFive, sawCodeFourOrSix;
    summary->flags.containsIneligibleEntry = 0;
    noCodeTwoSeen = 1;
    sawCodeFourOrFive = 0;
    sawCodeFourOrSix = sawCodeFourOrFive;
    entryIndex = sawCodeFourOrFive;
    goto cond;
body:
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(summary->entryIds[entryIndex]);
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0) summary->flags.containsIneligibleEntry = 1;
    switch (savedEntryRecord->resultCode) {
    case 2: noCodeTwoSeen = 0; break;
    case 4: sawCodeFourOrFive = 1; sawCodeFourOrSix = 1; break;
    case 5: sawCodeFourOrFive = 1; break;
    case 6: sawCodeFourOrSix = 1; break;
    }
    entryIndex++;
cond:
    if (entryIndex < summary->entryCount) goto body;
    if (summary->flags.containsIneligibleEntry != 0) { summary->resultCode = 1; return; }
    if (sawCodeFourOrFive != 0 && sawCodeFourOrSix != 0) { summary->resultCode = 4; return; }
    if (sawCodeFourOrFive != 0) { summary->resultCode = 5; return; }
    if (sawCodeFourOrSix != 0) { summary->resultCode = 6; return; }
    if (noCodeTwoSeen != 0) summary->resultCode = 3; else summary->resultCode = 2;
}

s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u16 entryId, MenuWidgetEntryGroupSummary *summaryOut)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    MenuEntryDefinition *memberDefinition;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 i;
    s32 representativeIndex;
    MI_CpuFill8(summaryOut, 0, 0x1c);
    if (entryDefinition->groupId == 0) {
        savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
        summaryOut->entryCount = 1;
        summaryOut->representativeEntryId = entryId;
        summaryOut->entryIds[0] = entryId;
        summaryOut->flags.containsIneligibleEntry = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0;
        summaryOut->resultCode = savedEntryRecord->resultCode;
        return 1;
    }
    summaryOut->groupId = entryDefinition->groupId;
    representativeIndex = -1;
    summaryOut->flags.additionalFlag = entryDefinition->unk_62 != 0;
    i = 0;
    goto cond;
body:
    memberDefinition = SystemData_GetMenuEntryDefinition((u16)i);
    if (memberDefinition->groupId == summaryOut->groupId) {
        if (summaryOut->entryCount < 8) summaryOut->entryIds[summaryOut->entryCount] = i;
        if (memberDefinition->entryKind != 5) {
            summaryOut->representativeEntryId = i;
            representativeIndex = summaryOut->entryCount;
        }
        summaryOut->entryCount++;
    }
    i++;
cond:
    if (i < 0x200) goto body;
    if (representativeIndex != 0) {
        summaryOut->entryIds[representativeIndex] = summaryOut->entryIds[0];
        summaryOut->entryIds[0] = summaryOut->representativeEntryId;
    }
    MenuWidget_AggregateEntryGroupState(summaryOut);
    return summaryOut->entryCount;
}

s32 MenuWidget_BuildEntryGroupSummaryFromSceneParameters(u16 entryId, MenuWidgetEntryGroupSummary *summaryOut, u16 *sceneParameters)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    s32 i;
    u32 memberEntryId;
    MI_CpuFill8(summaryOut, 0, 0x1c);
    if (sceneParameters[0] == 0) {
        savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
        summaryOut->entryCount = 1;
        summaryOut->representativeEntryId = entryId;
        summaryOut->entryIds[0] = entryId;
        summaryOut->flags.containsIneligibleEntry = MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(savedEntryRecord) == 0;
        summaryOut->resultCode = savedEntryRecord->resultCode;
        return 1;
    }
    if (((u8 *)sceneParameters)[0x21] & 8) summaryOut->flags.additionalFlag = 1;
    i = 0;
    goto cond;
body:
    memberEntryId = sceneParameters[i];
    if (memberEntryId == 0) goto done;
    summaryOut->entryIds[summaryOut->entryCount] = memberEntryId;
    summaryOut->entryCount++;
    i++;
cond:
    if (i < 8) goto body;
done:
    summaryOut->representativeEntryId = summaryOut->entryIds[0];
    MenuWidget_AggregateEntryGroupState(summaryOut);
    return summaryOut->entryCount;
}
