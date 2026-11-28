#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
extern const char gScriptBuiltinReleaseUnitTileSearchRequestArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern void Battle_CancelTileSearchRequest(void);
extern void Mem_Free(void *p);
s32 ScriptBuiltin_ReleaseUnitTileSearchRequest(void *self, u32 functionId)
{
    s32 x;
    H *h;
    ScriptVm_ReadArguments(self, gScriptBuiltinReleaseUnitTileSearchRequestArgumentFormat, &x);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, x);
    if (h != 0) {
        if (h->f0c0 == 0) return 2;
        Battle_CancelTileSearchRequest();
        Mem_Free(h->f0c0);
        h->f0c0 = 0;
    }
    return 2;
}
