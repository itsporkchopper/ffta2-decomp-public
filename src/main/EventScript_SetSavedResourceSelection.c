#include "types.h"
typedef struct { u16 a, b; } Pt;
typedef struct { u8 p[0x14]; Pt entryDataAndBattleScriptSelection, eventFileIndicesByMode; } Q;
extern Q *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_SetSavedResourceSelection(Pt *resourceSelectionPairs)
{
    Q *savedEventState = SaveData_GetEventState();
    if (resourceSelectionPairs != 0) {
        savedEventState->entryDataAndBattleScriptSelection = resourceSelectionPairs[0];
        savedEventState->eventFileIndicesByMode = resourceSelectionPairs[1];
        if (savedEventState->entryDataAndBattleScriptSelection.a == 0) {
            savedEventState->entryDataAndBattleScriptSelection.a = 0xffff;
        }
    } else {
        MI_CpuFill8(&savedEventState->entryDataAndBattleScriptSelection, 0, 8);
    }
}
