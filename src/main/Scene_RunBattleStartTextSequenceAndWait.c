#include "save_data.h"

typedef struct BattleStartTextTaskView { u8 pad[0xc]; void (*yieldCallback)(u32); } BattleStartTextTaskView;

extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 EventScript_GetEntryDataHeaderValue(u32 headerValueSelector);
extern void UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(u32 *sequenceArguments);
extern s32 UiWindow_IsBattleStartTextSequenceAbsent(void);

s32 Scene_RunBattleStartTextSequenceAndWait(BattleStartTextTaskView *task)
{
    u32 sequenceArguments[2];
    if (SaveData_GetSecondaryBlockThunk()->controlFlags.battleStartTextRequested == 0) return 0;
    MI_CpuFill8(sequenceArguments, 0, 8);
    sequenceArguments[0] = EventScript_GetEntryDataHeaderValue(3);
    UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(sequenceArguments);
    for (;;) {
        if (UiWindow_IsBattleStartTextSequenceAbsent() != 0) break;
        task->yieldCallback(1);
    }
    return 0;
}
