#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptNativeSetUnitActorSceneCaptureExcludedArgumentFormatStorage[];
typedef struct { u8 pad[0xda]; u16 hda; } O;
extern O *UnitActor_FindByUnit(void *, s32);
s32 BattleScriptNative_SetUnitActorSceneCaptureExcluded(void *vm, u32 functionId)
{
    s32 a, b;
    O *o;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorSceneCaptureExcludedArgumentFormatStorage, &a, &b);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (o != 0) {
        if (b != 0) o->hda |= 0x40; else o->hda &= ~0x40;
    }
    return 2;
}
