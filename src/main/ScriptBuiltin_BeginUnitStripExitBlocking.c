#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern s32 MenuGraphics_BeginUnitStripExit(void);
s32 ScriptBuiltin_BeginUnitStripExitBlocking(void *vmContext, u32 functionId)
{
    for (;;) {
        if (MenuGraphics_BeginUnitStripExit() != 0) break;
        Battle_GetContext()->task->yield(1);
    }
    return 2;
}
