#include "types.h"

typedef struct {
    u32 b0 : 8;
    u32 b8 : 1;
    u32 b9 : 2;
    u32 b11 : 1;
    u32 b12 : 1;
    u32 b13 : 1;
    u32 b14 : 1;
} P;
typedef struct { u8 pad[0x14cc]; u16 f14cc; u16 f14ce; } Q;

extern void Unit_ClearSavedIndexByteList(void);
extern void Unit_ResetSavedBattleSlotDirectionStorage(void);
extern void SaveData_ClearRecordedUnitAssociationStorage(void);
extern void Map_ResetSavedAnimationStates(void);
extern void *SaveData_GetSecondaryBlockThunk(void);
extern void SaveData_SetSelectedMessageIndex(s32 a);
extern void EventScript_SetEntryResultRosterFallbackRequested(s32 a);
extern void func_020bc948(void);

void EventScript_ResetSavedSceneRuntimeState(void)
{
    Unit_ClearSavedIndexByteList();
    Unit_ResetSavedBattleSlotDirectionStorage();
    SaveData_ClearRecordedUnitAssociationStorage();
    Map_ResetSavedAnimationStates();
    ((P *)SaveData_GetSecondaryBlockThunk())->b8 = 0;
    ((P *)SaveData_GetSecondaryBlockThunk())->b11 = 0;
    ((P *)SaveData_GetSecondaryBlockThunk())->b12 = 0;
    ((P *)SaveData_GetSecondaryBlockThunk())->b13 = 0;
    ((P *)SaveData_GetSecondaryBlockThunk())->b14 = 0;
    SaveData_SetSelectedMessageIndex(0);
    ((Q *)SaveData_GetSecondaryBlockThunk())->f14cc = 0;
    ((Q *)SaveData_GetSecondaryBlockThunk())->f14ce = 0;
    EventScript_SetEntryResultRosterFallbackRequested(0);
    func_020bc948();
}
