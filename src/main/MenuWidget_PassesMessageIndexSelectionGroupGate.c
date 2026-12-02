#include "types.h"
typedef struct { u16 entryIds[16]; u8 pad[1]; u8 entryFlags; } SceneEntryParametersView;
typedef struct { u8 pad[0x13a0]; SceneEntryParametersView sceneEntryParameters; } SecondarySaveBlockSceneEntryView;
extern SecondarySaveBlockSceneEntryView *SaveData_GetSecondaryBlockThunk(void);
extern void *MenuWidget_GetSavedEntryRecord(u32);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(void *);
s32 MenuWidget_PassesMessageIndexSelectionGroupGate(void)
{
    SceneEntryParametersView *sceneEntryParameters;
    s32 i;
    u8 ineligibleEntryCount;
    sceneEntryParameters = &SaveData_GetSecondaryBlockThunk()->sceneEntryParameters;
    if (sceneEntryParameters->entryFlags & 1) return 0;
    if (sceneEntryParameters->entryIds[0] == 0) return 1;
    ineligibleEntryCount = 0;
    i = 0;
    goto cond;
body:
    if (sceneEntryParameters->entryIds[i] == 0) goto done;
    if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidget_GetSavedEntryRecord(sceneEntryParameters->entryIds[i])) == 0) ineligibleEntryCount++;
    i++;
cond:
    if (i < 8) goto body;
done:
    if (ineligibleEntryCount >= 2) return 0;
    return 1;
}
