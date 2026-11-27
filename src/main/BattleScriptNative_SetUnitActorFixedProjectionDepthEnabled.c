#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211deb4[];
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
extern s32 func_020da504(u8 *);
s32 BattleScriptNative_SetUnitActorFixedProjectionDepthEnabled(void *s)
{
    s32 a, b;
    u8 *e;
    ScriptVm_ReadArguments(s, data_0211deb4, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) {
        *(void **)(e + 0x68) = b != 0 ? (void *)func_020da504 : 0;
    }
    return 2;
}
