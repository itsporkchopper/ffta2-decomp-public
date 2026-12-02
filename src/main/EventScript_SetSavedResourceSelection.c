#include "types.h"
typedef struct { u16 a, b; } ResourceSelectionPair;
#include "save_data.h"
extern SaveEventState *SaveData_GetEventState(void);
extern void MI_CpuFill8(void *, s32, s32);
void EventScript_SetSavedResourceSelection(ResourceSelectionPair *resourceSelectionPairs)
{
    SaveEventState *savedEventState = SaveData_GetEventState();
    if (resourceSelectionPairs != 0) {
        *(ResourceSelectionPair *)&savedEventState->entryDataSelection = resourceSelectionPairs[0];
        *(ResourceSelectionPair *)&savedEventState->modeZeroSceneEntryIndex = resourceSelectionPairs[1];
        if (savedEventState->entryDataSelection == 0) {
            savedEventState->entryDataSelection = 0xffff;
        }
    } else {
        MI_CpuFill8(&savedEventState->entryDataSelection, 0, 8);
    }
}
