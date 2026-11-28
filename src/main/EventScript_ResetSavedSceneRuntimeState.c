#include "types.h"

typedef struct {
    u32 b0 : 8;
    u32 b8 : 1;
    u32 b9 : 2;
    u32 battleStartBannerRequested : 1;
    u32 battleStartTextRequested : 1;
    u32 b13 : 1;
    u32 b14 : 1;
} EventSavedSceneControlBitsView;
typedef struct { u8 pad[0x14cc]; u16 lastRecordedUnitCommandAbilityId; u16 previousRecordedUnitCommandAbilityId; } EventSavedCommandAbilityHistoryPrefixView;

extern void Unit_ClearSavedIndexByteList(void);
extern void Unit_ResetSavedBattleSlotDirectionStorage(void);
extern void SaveData_ClearRecordedUnitAssociationStorage(void);
extern void Map_ResetSavedAnimationStates(void);
extern void *SaveData_GetSecondaryBlockThunk(void);
extern void SaveData_SetSelectedMessageIndex(s32 messageIndex);
extern void EventScript_SetEntryResultRosterFallbackRequested(s32 fallbackRequested);
extern void UnitRoster_ClearSelectionPreferenceMarks(void);

void EventScript_ResetSavedSceneRuntimeState(void)
{
    Unit_ClearSavedIndexByteList();
    Unit_ResetSavedBattleSlotDirectionStorage();
    SaveData_ClearRecordedUnitAssociationStorage();
    Map_ResetSavedAnimationStates();
    ((EventSavedSceneControlBitsView *)SaveData_GetSecondaryBlockThunk())->b8 = 0;
    ((EventSavedSceneControlBitsView *)SaveData_GetSecondaryBlockThunk())->battleStartBannerRequested = 0;
    ((EventSavedSceneControlBitsView *)SaveData_GetSecondaryBlockThunk())->battleStartTextRequested = 0;
    ((EventSavedSceneControlBitsView *)SaveData_GetSecondaryBlockThunk())->b13 = 0;
    ((EventSavedSceneControlBitsView *)SaveData_GetSecondaryBlockThunk())->b14 = 0;
    SaveData_SetSelectedMessageIndex(0);
    ((EventSavedCommandAbilityHistoryPrefixView *)SaveData_GetSecondaryBlockThunk())->lastRecordedUnitCommandAbilityId = 0;
    ((EventSavedCommandAbilityHistoryPrefixView *)SaveData_GetSecondaryBlockThunk())->previousRecordedUnitCommandAbilityId = 0;
    EventScript_SetEntryResultRosterFallbackRequested(0);
    UnitRoster_ClearSelectionPreferenceMarks();
}
