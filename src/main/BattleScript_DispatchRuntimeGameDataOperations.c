#include "types.h"
typedef struct { u8 pad[0xc]; u32 fc; } O;
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc4]; O *f2d0; } S;
extern const char gBattleScriptRuntimeOperation12ArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 ScriptBuiltin_DispatchGameDataOperations(S *, s32);
s32 BattleScript_DispatchRuntimeGameDataOperations(S *self, s32 msg)
{
    s32 a, b, c, d;
    O *o = self->f2d0;
    if (msg == 0x12) {
        ScriptVm_ReadArguments(self, gBattleScriptRuntimeOperation12ArgumentFormatStorage, &a, &b, &c, &d);
        self->f208 = o->fc;
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(self, msg);
}
