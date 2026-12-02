#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern s32 MapCursor_GetMode(void);
extern void MapCursor_SetMode(s32);
extern void BattleVisual_StartUnitPresentation(s32);
extern s32 BattleVisual_IsPresentationTaskIdle(void);
s32 ScriptBuiltin_RunUnitPresentationAndWait(void *vmContext, u32 functionId)
{
    s32 savedCursorMode = MapCursor_GetMode();
    MapCursor_SetMode(0);
    BattleVisual_StartUnitPresentation(0);
    goto c;
b:
    Battle_GetContext()->task->yield(1);
c:
    if (BattleVisual_IsPresentationTaskIdle() == 0) goto b;
    MapCursor_SetMode(savedCursorMode);
    return 2;
}
