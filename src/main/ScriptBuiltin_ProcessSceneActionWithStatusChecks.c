#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinProcessSceneActionWithStatusChecksArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 EventScript_ProcessSceneActionWithStatusChecks(s32 a);
s32 ScriptBuiltin_ProcessSceneActionWithStatusChecks(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    s32 a;
    s32 v;
    ScriptVm_ReadArguments(self, gScriptBuiltinProcessSceneActionWithStatusChecksArgumentFormat, &a);
    switch (a) {
    case 1: v = 1; break;
    case 2: v = 2; break;
    case 3: v = 4; break;
    case 4: v = 3; break;
    default:
        self->f208 = 0;
        return 2;
    }
    self->f208 = EventScript_ProcessSceneActionWithStatusChecks(v) != 0 ? 3 : 0;
    return 2;
}
