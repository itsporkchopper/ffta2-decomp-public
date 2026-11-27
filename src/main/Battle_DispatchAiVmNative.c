#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gBattleAiVmNativeDispatchTable[];
extern void *gBattleCurrentUnitAiRuntime;
extern s32 ScriptVm_DispatchNativeFunction(S *, u32, const char *, s32);
extern void Battle_PushAiTileListLevel(void *);
extern void Battle_PopAiTileListLevel(void *);
extern s32 Battle_GetDirectionTowardFilteredUnitOrRandom(void *);
extern s32 Battle_GetAiAbilityEvaluationFlags(void *);
extern s32 ScriptBuiltin_DispatchGameDataOperations(S *, u32);
s32 Battle_DispatchAiVmNative(S *s, u32 msg)
{
    s32 r = ScriptVm_DispatchNativeFunction(s, msg, gBattleAiVmNativeDispatchTable, 0x2c);
    if (r >= 0) return r;
    switch (msg) {
    case 5:
    case 6:
        return 2;
    case 0x545:
        Battle_PushAiTileListLevel(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x546:
        Battle_PopAiTileListLevel(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x571:
        s->f208 = Battle_GetDirectionTowardFilteredUnitOrRandom(gBattleCurrentUnitAiRuntime);
        return 2;
    case 0x563:
        s->f208 = Battle_GetAiAbilityEvaluationFlags(gBattleCurrentUnitAiRuntime);
        return 2;
    }
    return ScriptBuiltin_DispatchGameDataOperations(s, msg);
}
