#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinTryGetEntryPlacementTileArgumentFormat[];
extern s32 ResourceLoad_GetEntryPlacementTileCount(void);
extern void ResourceLoad_GetEntryPlacementTile(s32, u8 *, u8 *);
s32 ScriptBuiltin_TryGetEntryPlacementTile(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 n;
    s32 *p1;
    s32 *p2;
    u8 b1;
    u8 b0;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinTryGetEntryPlacementTileArgumentFormat, &n, &p1, &p2);
    if (ResourceLoad_GetEntryPlacementTileCount() <= n) {
        vmView->f208 = 0;
    } else {
        ResourceLoad_GetEntryPlacementTile(n, &b1, &b0);
        *p1 = b1;
        *p2 = b0;
        vmView->f208 = 1;
    }
    return 2;
}
