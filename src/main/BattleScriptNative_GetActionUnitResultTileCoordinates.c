#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de44[];
extern u8 *Battle_GetActionUnitEntryByIndex(s32, s32);
s32 BattleScriptNative_GetActionUnitResultTileCoordinates(u8 *s)
{
    u8 *t = *(u8 **)(s + 0x2d0);
    s32 a;
    s32 *b, *c;
    u8 *r;
    ScriptVm_ReadArguments(s, data_0211de44, &a, &b, &c);
    r = Battle_GetActionUnitEntryByIndex(*(s32 *)(t + 8), a);
    *b = r[0x174];
    *c = r[0x175];
    return 2;
}
