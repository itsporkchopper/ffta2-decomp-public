#include "types.h"
extern const char data_0211c528[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_0206eb8c(s32 a);
s32 ScriptBuiltin_ApplyUnitActorDirectionAndPlacement(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c528, &a);
    func_0206eb8c(a);
    return 2;
}
