#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 result; } S;
extern const char data_0211dc2c[];
extern u32 UnitActor_GetColor(void *);
s32 BattleScriptNative_GetUnitActorColor(S *vm)
{
    s32 unit;
    ScriptVm_ReadArguments(vm, data_0211dc2c, &unit);
    vm->result = UnitActor_GetColor(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit));
    return 2;
}
