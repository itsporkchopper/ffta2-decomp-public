#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinOpenPartyMenuForUnitArgumentFormat[];
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern void Map_GetCursorTile(u8 *, u8 *);
extern void UiWindow_HideSharedMessageWindow(s32);
extern void Battle_SetUnitSelectionEnabled(s32);
extern void MapCursor_SetMode(s32);
extern void PartyMenu_StartOverlayTaskIfAbsent(s32, s32);
s32 ScriptBuiltin_OpenPartyMenuForUnit(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    u8 b1, b0;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinOpenPartyMenuForUnitArgumentFormat, &a);
    Unit_GetTilePosition(a, &b1, &b0);
    Map_GetCursorTile(&b1, &b0);
    UiWindow_HideSharedMessageWindow(0);
    Battle_SetUnitSelectionEnabled(0);
    MapCursor_SetMode(4);
    PartyMenu_StartOverlayTaskIfAbsent(a, 1);
    return 2;
}
