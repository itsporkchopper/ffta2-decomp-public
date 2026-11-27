#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de50[];
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Map_GetMovementSurfaceHeight(s32, s32, s32);
s32 BattleScriptNative_GetUnitMovementSurfaceHeight(u8 *s)
{
    s32 b, c, a;
    ScriptVm_ReadArguments(s, data_0211de50, &a, &b, &c);
    *(s32 *)(s + 0x208) = Map_GetMovementSurfaceHeight((s16)b, (s16)c, Unit_GetBattleSlotProperty(a, 0x45));
    return 2;
}
