#include "types.h"
extern const char gScriptBuiltinMoveCameraToUnitAndWaitArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 MapCursor_GetMode(void);
extern void Unit_GetTilePosition(s32 a, u8 *b, u8 *c);
extern void MapCursor_SetMode(s32 a);
extern void MapCursor_SetTilePosition(s32 a, s32 b);
extern u8 *Battle_GetContext(void);
extern void Battle_MoveCameraToUnitAndWait(u8 *p, s32 a, s32 b, u32 c);
s32 ScriptBuiltin_MoveCameraToUnitAndWait(void *self, u32 functionId)
{
    s32 a, b;
    u8 x, y;
    u8 *g;
    s32 r;
    ScriptVm_ReadArguments(self, gScriptBuiltinMoveCameraToUnitAndWaitArgumentFormat, &a, &b);
    r = MapCursor_GetMode();
    if (r != 1 && r != 2) goto no;
    Unit_GetTilePosition(a, &x, &y);
    MapCursor_SetMode(4);
    MapCursor_SetTilePosition(x, y);
    goto done;
no:
    MapCursor_SetMode(0);
done:
    g = Battle_GetContext();
    Battle_MoveCameraToUnitAndWait(g + 0x1b8 + 0x9c00, a, b, *(u32 *)(Battle_GetContext() + 0xc000 + 0x90c));
    return 2;
}
