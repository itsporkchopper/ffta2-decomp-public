#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeGetTileSurfaceWorldPositionArgumentFormat[];
extern s32 Map_GetTileSurfaceWorldPosition(s16 *, s16 *, s16 *, u8, u8);
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 BattleScriptNative_GetTileSurfaceWorldPosition(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    s32 *c, *d, *e;
    s16 x, y, z;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetTileSurfaceWorldPositionArgumentFormat, &a, &b, &c, &d, &e);
    vmView->f208 = Map_GetTileSurfaceWorldPosition(&x, &y, &z, a, b);
    *c = x;
    *d = y;
    *e = z;
    return 2;
}
