#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinHasUnitActorArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *a, s32 b);
s32 ScriptBuiltin_HasUnitActor(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinHasUnitActorArgumentFormat, &a);
    self->f208 = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a) != 0;
    return 2;
}
