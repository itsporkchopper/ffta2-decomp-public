#include "types.h"
typedef struct { u8 pad[0xc0]; void *f0c0; } H;
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinIsUnitTileSearchDestinationAllowedArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern H *UnitActor_FindByUnit(u8 *a, s32 b);
extern s32 ScriptBuiltin_EnsureUnitTileSearchRequest(void *, u32);
extern s32 Battle_IsTileSearchDestinationAllowed(void *h, s32 a, s32 b, s32 c);
s32 ScriptBuiltin_IsUnitTileSearchDestinationAllowed(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a, b, c;
    H *h;
    ScriptVm_ReadArguments(self, gScriptBuiltinIsUnitTileSearchDestinationAllowedArgumentFormat, &a, &b, &c);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (h != 0) {
        if (h->f0c0 == 0) ScriptBuiltin_EnsureUnitTileSearchRequest(self, 0x108);
        self->f208 = Battle_IsTileSearchDestinationAllowed(h->f0c0, (u8)b, (u8)c, 0xff);
    }
    return 2;
}
