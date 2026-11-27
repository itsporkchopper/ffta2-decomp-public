#include "types.h"
extern void BattleMenu_SetChoiceResult(s32);
extern void EventScript_SetSceneActionMode(s32);
extern void EventScript_RunIndexedProgramUntilYield(s32);
extern s32 EventScript_GetQueueCount(void);
extern u32 EventScript_GetPendingSceneResourceEntryId(void);
extern void EventScript_SetPendingSceneResourceEntryId(u32);
extern void SaveData_GetByteVariable(s32);
extern u32 MenuWidget_FindFirstEntryMappedToValueIncludingOverrides(void);
extern void EventScript_ResetSceneLocalVariablesAndFlags(void);
extern s32 SystemData_GetEntryResourceRecord(u32);
extern s32 SystemData_GetMenuEntryDefinition(u32);
extern void EventScript_ResetAndSelectSceneResources(u32, s32, s32);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern s32 EventScript_LoadResourcesFromSavedSelection(s32);
extern s32 EventScript_GetSceneActionMode(void);
s32 EventScript_ProcessSceneAction(s32 a)
{
    s32 r4;
    u32 r5;
    r4 = 0;
    if (a <= 0) return 0;
    if (a <= 6) {
        if (a == 1) BattleMenu_SetChoiceResult(0);
        EventScript_SetSceneActionMode(2);
        EventScript_RunIndexedProgramUntilYield(a - 1);
        if (EventScript_GetQueueCount() != 0) r4 = 1; else r4 = 0;
        goto end;
    }
    EventScript_SetSceneActionMode(4);
    if (a == 12) {
        r5 = EventScript_GetPendingSceneResourceEntryId();
        if (r5 != 0xffff) {
            a = 1;
            EventScript_SetPendingSceneResourceEntryId(0xffff);
            goto L1;
        }
        if (EventScript_GetQueueCount() != 0) return 1;
        return r4;
    }
    if (a == 13) return 1;
    if (a != 8) return r4;
    a = r4;
    SaveData_GetByteVariable(0x15);
    r5 = MenuWidget_FindFirstEntryMappedToValueIncludingOverrides();
L1:
    if (r5 != 0xffff) {
        EventScript_ResetSceneLocalVariablesAndFlags();
        r4 = SystemData_GetEntryResourceRecord(r5);
        EventScript_ResetAndSelectSceneResources(r5, r4, SystemData_GetMenuEntryDefinition(r5));
        EventScript_SetSavedEventFileIndexThunk(0x60);
        if (EventScript_LoadResourcesFromSavedSelection(1) == 0) return 0;
        EventScript_RunIndexedProgramUntilYield(a);
        if (EventScript_GetQueueCount() != 0) r4 = 1; else r4 = 0;
        if (EventScript_GetSceneActionMode() == 2) EventScript_SetSavedEventFileIndexThunk(0x61);
    }
end:
    return r4;
}
