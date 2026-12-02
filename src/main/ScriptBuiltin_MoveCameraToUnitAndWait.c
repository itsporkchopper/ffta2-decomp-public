#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinMoveCameraToUnitAndWaitArgumentFormat[];
extern s32 MapCursor_GetMode(void);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern void MapCursor_SetMode(s32 mode);
extern void MapCursor_SetTilePosition(s32 tileX, s32 tileY);
extern BattleContext *Battle_GetContext(void);
extern void Battle_MoveCameraToUnitAndWait(u8 *actorManager, s32 unit, s32 unused, u32 taskContext);
s32 ScriptBuiltin_MoveCameraToUnitAndWait(void *self, u32 functionId)
{
    s32 unit, b;
    u8 x, y;
    BattleContext *battleContext;
    s32 r;
    ScriptVm_ReadArguments(self, gScriptBuiltinMoveCameraToUnitAndWaitArgumentFormat, &unit, &b);
    r = MapCursor_GetMode();
    if (r != 1 && r != 2) goto no;
    Unit_GetTilePosition(unit, &x, &y);
    MapCursor_SetMode(4);
    MapCursor_SetTilePosition(x, y);
    goto done;
no:
    MapCursor_SetMode(0);
done:
    battleContext = Battle_GetContext();
    Battle_MoveCameraToUnitAndWait((u8 *)&battleContext->actorManager, unit, b, (u32)Battle_GetContext()->task);
    return 2;
}
