#include "battle_context.h"
#include "script_vm.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
extern BattleContext *Battle_GetContext(void);
extern void Battle_SaveAndHideUnitWindows(TaskYieldPrefixView *, u8 *, u8 *, u8 *, u32 *, u32 *);
extern void Battle_RestoreUnitWindowSelections(TaskYieldPrefixView *, u32, u32, u8 *, u32, u32, u32);
extern void Scene_StartMenuTaskThunk(void);
extern s32 EventScript_IsSaveTaskIdleThunk(void);
extern s32 EventScript_QueryQueueNonempty(void);
extern void EventScript_RequestQueueStart(void);
s32 ScriptBuiltin_RunSceneMenu(void *vmContext, u32 functionId)
{
    u32 firstWindowUnit, secondWindowUnit;
    u8 savedSelectionDescriptors[0x10];
    u8 savedCursorMode, savedWindowActivityMask;
    Battle_SaveAndHideUnitWindows((*(TaskYieldPrefixView * *)&Battle_GetContext()->task), &savedCursorMode, &savedWindowActivityMask, savedSelectionDescriptors, &firstWindowUnit, &secondWindowUnit);
    Scene_StartMenuTaskThunk();
    goto c;
b:  Battle_GetContext()->task->yield(1);
c:  if (EventScript_IsSaveTaskIdleThunk() == 0) goto b;
    if (EventScript_QueryQueueNonempty() == 1) {
        EventScript_RequestQueueStart();
        for (;;) Battle_GetContext()->task->yield(1);
    }
    Battle_RestoreUnitWindowSelections((*(TaskYieldPrefixView * *)&Battle_GetContext()->task), savedCursorMode, savedWindowActivityMask, savedSelectionDescriptors, firstWindowUnit, secondWindowUnit, 1);
    return 2;
}
