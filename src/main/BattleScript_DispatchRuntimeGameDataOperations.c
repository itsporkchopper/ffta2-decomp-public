#include "types.h"
typedef struct { u8 pad[0xc]; u32 fc; } O;
#include "script_vm.h"
extern const char gBattleScriptRuntimeOperation12ArgumentFormatStorage[];
extern s32 ScriptBuiltin_DispatchGameDataOperations(void *, u32);
s32 BattleScript_DispatchRuntimeGameDataOperations(void *vmContext, u32 messageId)
{
    ScriptVm *self = vmContext;
    s32 a, b, c, d;
    O *o = self->clientContext;
    if (messageId == 0x12) {
        ScriptVm_ReadArguments(self, gBattleScriptRuntimeOperation12ArgumentFormatStorage, &a, &b, &c, &d);
        self->intResult = o->fc;
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(self, messageId);
}
