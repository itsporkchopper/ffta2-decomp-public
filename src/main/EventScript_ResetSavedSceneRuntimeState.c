#include "save_data.h"

extern void Unit_ClearSavedIndexByteList(void);
extern void Unit_ResetSavedBattleSlotDirectionStorage(void);
extern void SaveData_ClearRecordedUnitAssociationStorage(void);
extern void Map_ResetSavedAnimationStates(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void SaveData_SetSelectedMessageIndex(s32 messageIndex);
extern void EventScript_SetEntryResultRosterFallbackRequested(s32 fallbackRequested);
extern void UnitRoster_ClearSelectionPreferenceMarks(void);

void EventScript_ResetSavedSceneRuntimeState(void)
{
    Unit_ClearSavedIndexByteList();
    Unit_ResetSavedBattleSlotDirectionStorage();
    SaveData_ClearRecordedUnitAssociationStorage();
    Map_ResetSavedAnimationStates();
    SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded = 0;
    SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartBannerRequested = 0;
    SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested = 0;
    SaveData_GetSecondaryBlockThunk()->controlFlags.bit13 = 0;
    SaveData_GetSecondaryBlockThunk()->controlFlags.bit14 = 0;
    SaveData_SetSelectedMessageIndex(0);
    SaveData_GetSecondaryBlockThunk()->lastRecordedUnitCommandAbilityId = 0;
    SaveData_GetSecondaryBlockThunk()->previousRecordedUnitCommandAbilityId = 0;
    EventScript_SetEntryResultRosterFallbackRequested(0);
    UnitRoster_ClearSelectionPreferenceMarks();
}
