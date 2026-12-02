#include "battle_context.h"
#include "save_data.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern BattleContext *Battle_GetContext(void);
extern void MenuWidget_ClearItemRewardCount(void);
extern void MenuWidget_SetEntryResultBonusSelector(u32);
extern void SaveData_SetByteVariable(u32, u32);
extern s32 SaveData_GetByteVariable(u32);
extern void BattleMapObject_RefreshAuxPlayback(void *);
static inline BOOL fl(void) { return (*(volatile u32 *)&Battle_GetContext()->battleFlags & 8) != 0; }
void BattleVisual_RecordUnitPresentationSequenceCompletion(u8 recorded)
{
    s32 incrementedCount;
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded) return;
    SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded = recorded;
    if (fl()) MenuWidget_ClearItemRewardCount();
    MenuWidget_SetEntryResultBonusSelector(0);
    SaveData_SetByteVariable(0x171, 0);
    incrementedCount = SaveData_GetByteVariable(0x192) + 1;
    if (incrementedCount > 0x64) incrementedCount = 0x64;
    SaveData_SetByteVariable(0x192, (u8)incrementedCount);
    BattleMapObject_RefreshAuxPlayback(Battle_GetContext()->mapObjectManager);
}
